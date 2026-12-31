#include <algorithm>
#include <array>
#include <cctype>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <deque>
#include <filesystem>
#include <fstream>
#include <functional>
#include <limits>
#include <list>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <sstream>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include <bgame/parazit_compat.h>
#include <bgame/impl.h>
#include <game/g_local.h>
#include <game/parazit_main_ext.h>
#include <game/parazit_review.h>
#include <game/przac/przac_server.h>
#include <bgame/parazit_auth_shared.h>
#include <bgame/przac_common.h>
#include <game/parazit_globals.h>
#include <game/g_parazit.h>
#include <game/Client.h>
#include <game/UserManager.h>
#include <game/Privilege.h>
#include <bgame/parazit_csv_rules.h>
#include <bgame/ncs_transport.h>
#include <sqlite3/sqlite3.h>

///////////////////////////////////////////////////////////////////////////////

namespace parazit {

///////////////////////////////////////////////////////////////////////////////

// Helper function to validate hexadecimal strings
static bool isValidHexString(const char* str, size_t expectedLen) {
	if (str == NULL) return false;
	if (strlen(str) != expectedLen) return false;
	for (size_t i = 0; i < expectedLen; i++) {
		char c = str[i];
		if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F'))) {
			return false;
		}
	}
	return true;
}

static bool MatchesAutoRole(const char* entries, const std::string& guid,
                            const std::string& nonce, const char* proof) {
	std::istringstream configured(entries);
	std::string entry;
	while (configured >> entry) {
		if (entry.size() != parazit_auth::GUID_LENGTH + 1 + parazit_auth::ROLE_KEY_LENGTH ||
		    entry[parazit_auth::GUID_LENGTH] != ':' ||
		    Q_stricmp(entry.substr(0, parazit_auth::GUID_LENGTH).c_str(), guid.c_str())) {
			continue;
		}

		const std::string key = entry.substr(parazit_auth::GUID_LENGTH + 1);
		if (parazit_auth::isRoleHex(key, parazit_auth::ROLE_KEY_LENGTH)) {
			const std::string expected = parazit_auth::roleProof(key, nonce, guid);
			unsigned int difference = 0;
			for (size_t i = 0; i < expected.size(); ++i) {
				difference |= expected[i] ^ proof[i];
			}
			if (!difference) return true;
		}
	}
	return false;
}

void RequestAutoRoleProof(int clientNum) {
	gentity_t& ent = g_entities[clientNum];
	if (!ent.client || ent.client->pers.connected != CON_CONNECTED ||
	    !ent.client->pers.autoRolePending || (ent.r.svFlags & SVF_BOT) ||
	    !g_sessions[clientNum] || !g_sessions[clientNum]->isAuthenticated()) {
		return;
	}

	auto& pers = ent.client->pers;
	pers.autoRolePending = false;
	if (!g_autoShoutcaster.string[0] && !g_autoReferee.string[0]) return;

	uint8_t nonce[parazit_auth::ROLE_NONCE_LENGTH / 2];
	sqlite3_randomness(sizeof(nonce), nonce);
	parazit_sha1::toHex(nonce, sizeof(nonce), pers.autoRoleNonce);
	trap_SendServerCommand(clientNum, va("%s %s", parazit_auth::CMD_ROLE_CHALLENGE, pers.autoRoleNonce));
}

static void ApplyAutoRoles(int clientNum) {
	if (clientNum < 0 || clientNum >= level.maxclients || trap_Argc() != 2) return;
	gentity_t& ent = g_entities[clientNum];
	if (!ent.client || ent.client->pers.connected != CON_CONNECTED ||
	    (ent.r.svFlags & SVF_BOT) || !ent.client->pers.autoRoleNonce[0] ||
	    !g_sessions[clientNum] || !g_sessions[clientNum]->isAuthenticated()) {
		return;
	}

	const std::string nonce = ent.client->pers.autoRoleNonce;
	ent.client->pers.autoRoleNonce[0] = '\0';
	char proof[parazit_auth::ROLE_PROOF_LENGTH + 2];
	trap_Argv(1, proof, sizeof(proof));
	if (!isValidHexString(proof, parazit_auth::ROLE_PROOF_LENGTH)) return;
	trap_SendServerCommand(clientNum, parazit_auth::CMD_ROLE_ACK);

	const std::string& guid = g_sessions[clientNum]->getGuid();
	auto& sess = ent.client->sess;
	const bool shoutcaster = !sess.shoutcaster &&
		MatchesAutoRole(g_autoShoutcaster.string, guid, nonce, proof);
	const bool referee = sess.referee == RL_NONE &&
		MatchesAutoRole(g_autoReferee.string, guid, nonce, proof);

	if (shoutcaster) {
		sess.shoutcaster = 1;
		trap_SendServerCommand(clientNum, "print \"Automatic shoutcaster access granted.\n\"");
	}
	if (referee) {
		sess.referee = RL_REFEREE;
		sess.spec_invite |= TEAM_AXIS | TEAM_ALLIES;
		trap_SendServerCommand(clientNum, "print \"Automatic referee access granted.\n\"");
	}
	if (shoutcaster || referee) {
		G_LogPrintf("[Auto roles] Client %d granted%s%s\n", clientNum,
		            shoutcaster ? " shoutcaster" : "", referee ? " referee" : "");
		ClientUserinfoChanged(clientNum);
	}
}

///////////////////////////////////////////////////////////////////////////////

// Called from ClientCommand BEFORE the ent->client check
// This is critical for authentication - the authenticate command arrives
// before the client is fully connected (ent->client may be NULL)
// Reports are private account-bound evidence, not an automatic enforcement signal.
static bool CanReviewReports(int slot) {
    return authenticatedPlayerId(slot) > 0 && getClientLevel(slot) > 0 &&
           hasClientPrivilege(slot, priv::base::reportReview);
}

static void ReportReply(int slot, const std::string& message) {
    const std::string clean = ReportClean(message.c_str(), 180);
    char request[32];
    trap_Argv(0, request, sizeof(request));
    if (!Q_stricmp(request, "myreports"))
        trap_SendServerCommand(slot, va("cp \"%s\"", clean.c_str()));
    trap_SendServerCommand(slot, va("print \"%s\n\"", clean.c_str()));
    trap_SendServerCommand(slot, va("xreportui \"%s\"", clean.c_str()));
}

static bool ReportArg(int arg, int64_t limit, int64_t& value) {
    char buffer[32];
    trap_Argv(arg, buffer, sizeof(buffer));
    return strlen(buffer) < sizeof(buffer)-1 && ReportNumber(buffer, limit, value);
}

// Map-local, server-only review telemetry. It neither consumes nor modifies
// legacy XP/accuracy/PRZAC verdicts and never runs a punishment path.
static bool ReviewNormalMode() {
    return g_parazitSuspiciousStats.integer != 0 &&
        !(g_headshot.integer & (HEADSHOT_ONLY | HEADSHOT_INSTAGIB)) &&
        !cvars::bg_sniperWar.ivalue;
}

static void ReviewCheckConfig() {
    if (level.parazitReviewConfig == g_parazitSuspiciousStats.modificationCount &&
        level.parazitReviewHeadshotConfig == g_headshot.modificationCount &&
        level.parazitReviewSniperMode == cvars::bg_sniperWar.ivalue) return;
    level.parazitReviewConfig = g_parazitSuspiciousStats.modificationCount;
    level.parazitReviewHeadshotConfig = g_headshot.modificationCount;
    level.parazitReviewSniperMode = cvars::bg_sniperWar.ivalue;
    level.parazitReviewGeneration = level.parazitReviewGeneration == INT_MAX ? 1 :
        level.parazitReviewGeneration + 1;
    for (auto& sample : level.parazitReviewSamples) sample = {};
}

void ReviewResetSlot(int slot) {
    if (slot < 0 || slot >= MAX_CLIENTS) return;
    level.parazitReviewSamples[slot] = {};
    level.parazitReviewLastCommand[slot] = 0;
}

static bool ReviewTeam(int team) { return team == TEAM_AXIS || team == TEAM_ALLIES; }

void ReviewSync() {
    ReviewCheckConfig();
    if (!ReviewNormalMode()) return;
    for (int slot = 0; slot < level.maxclients && slot < MAX_CLIENTS; ++slot) {
        auto& sample = level.parazitReviewSamples[slot];
        if (sample.userId && (authenticatedPlayerId(slot) != sample.userId ||
            level.clients[slot].sess.sessionTeam != sample.team)) sample = {};
    }
}

static int ReviewWeapon(int weapon) {
    switch (weapon) {
        case WP_MP40: return 0;
        case WP_THOMPSON: return 1;
        case WP_STEN: return 2;
        default: return -1;
    }
}

static bool ReviewMatchActive() {
    return ReviewNormalMode() && cvars::gameState.ivalue == GS_PLAYING &&
        level.match_pause == PAUSE_NONE && !level.intermissionQueued &&
        !level.intermissiontime;
}

static int ReviewPlayer(const gentity_t* player, bool requireAlive) {
    if (!player || !player->inuse || !player->client || player->s.number < 0 ||
        player->s.number >= MAX_CLIENTS || player->s.number >= level.maxclients ||
        !ReviewTeam(player->client->sess.sessionTeam)) return 0;
    if (requireAlive && (player->health <= 0 ||
        (player->client->ps.pm_flags & PMF_LIMBO))) return 0;
    return authenticatedPlayerId(player->s.number);
}

ReviewShot ReviewBeginShot(const gentity_t* shooter) {
    ReviewShot shot = {};
    if (!g_parazitSuspiciousStats.integer) return shot;
    ReviewCheckConfig();
    if (!ReviewMatchActive() || !shooter) return shot;
    const int weapon = ReviewWeapon(shooter->s.weapon);
    if (weapon < 0) return shot;
    const int user = ReviewPlayer(shooter, true);
    if (!user) return shot;
    shot.userId = user;
    shot.team = shooter->client->sess.sessionTeam;
    shot.weaponIndex = weapon;
    shot.generation = level.parazitReviewGeneration;
    return shot;
}

void ReviewObserveHit(ReviewShot* shot, const gentity_t* shooter,
                      const gentity_t* target, int mod, bool head) {
    if (!shot || shot->userId <= 0 || shot->targetId || !ReviewMatchActive() ||
        !shooter || shooter == target || shot->weaponIndex < 0 ||
        shot->weaponIndex >= ReviewWeaponCount || ReviewPlayer(shooter, true) != shot->userId ||
        shooter->client->sess.sessionTeam != shot->team) return;
    const int expectedMods[ReviewWeaponCount] = { MOD_MP40, MOD_THOMPSON, MOD_STEN };
    if (mod != expectedMods[shot->weaponIndex]) return;
    const int targetId = ReviewPlayer(target, true);
    if (!targetId || targetId == shot->userId || target->client->sess.sessionTeam == shot->team) return;
    shot->targetId = targetId;
    shot->head = head;
}

void ReviewEndShot(const gentity_t* shooter, const ReviewShot& shot) {
    if (!shot.userId) return;
    ReviewCheckConfig();
    if (!ReviewMatchActive() || shot.generation != level.parazitReviewGeneration ||
        shot.weaponIndex < 0 || shot.weaponIndex >= ReviewWeaponCount ||
        ReviewPlayer(shooter, false) != shot.userId ||
        shooter->client->sess.sessionTeam != shot.team) return;
    auto& sample = level.parazitReviewSamples[shooter->s.number];
    if (sample.userId != shot.userId || sample.team != shot.team) {
        sample = {};
        sample.userId = shot.userId;
        sample.team = shot.team;
    }
    ReviewRecord(sample.weapon[shot.weaponIndex], shot.targetId, shot.head);
}

static bool CanReviewEvidence(int slot) {
    return authenticatedPlayerId(slot) > 0 && getClientLevel(slot) > 0 &&
        hasClientPrivilege(slot, priv::base::evidenceReview);
}

static void ReviewPrint(int slot, const std::string& message) {
    trap_SendServerCommand(slot, va("print \"%s\n\"", ReportClean(message.c_str(), 360).c_str()));
}

static bool HandleReviewStats(int slot, const char* cmd) {
    if (Q_stricmp(cmd, "reviewstats")) return false;
    if (slot < 0 || slot >= MAX_CLIENTS || slot >= level.maxclients ||
        level.clients[slot].pers.connected != CON_CONNECTED) return true;
    int& last = level.parazitReviewLastCommand[slot];
    if (last && level.time >= last && level.time - last < 2000) return true;
    last = level.time;
    if (!CanReviewEvidence(slot)) { ReviewPrint(slot, "Evidence review permission required."); return true; }
    ReviewCheckConfig();
    if (!ReviewNormalMode()) {
        ReviewPrint(slot, "Review statistics disabled or unavailable in special headshot modes.");
        return true;
    }
    int64_t target = -1;
    if (trap_Argc() != 2 || !ReportArg(1, MAX_CLIENTS-1, target) || target >= level.maxclients) {
        ReviewPrint(slot, "Usage: /reviewstats <connected player slot>");
        return true;
    }
    const int user = authenticatedPlayerId(static_cast<int>(target));
    const auto& sample = level.parazitReviewSamples[target];
    if (!user || sample.userId != user || !ReviewTeam(sample.team) ||
        level.clients[target].sess.sessionTeam != sample.team) {
        ReviewPrint(slot, "No current review sample for this connected player.");
        return true;
    }
    const auto name = ReportClean(level.clients[target].pers.netname, 48);
    ReviewPrint(slot, va("Map-local SMG review for slot %d %s. Statistical hints only, not a cheat verdict.",
        static_cast<int>(target), name.c_str()));
    const char* names[ReviewWeaponCount] = {"MP40", "Thompson", "Sten"};
    for (int weapon = 0; weapon < ReviewWeaponCount; ++weapon) {
        const auto& c = sample.weapon[weapon];
        if (!ReviewCountersValid(c)) continue;
        const unsigned hints = ReviewHints(c);
        const char* qualifier = !ReviewEnough(c) ? "insufficient sample" :
            hints == (ReviewHighHits | ReviewHighHeads) ? "high hit and head ratios" :
            hints == ReviewHighHits ? "high human-hit ratio" :
            hints == ReviewHighHeads ? "high head ratio" : "no statistical hint";
        ReviewPrint(slot, va("%s: shots %u, human hits %u (%u%%), heads %u (%u%% of hits), opponents %u%s - %s",
            names[weapon], c.shots, c.hits, ReviewPercent(c.hits,c.shots), c.heads,
            ReviewPercent(c.heads,c.hits), ReviewOpponentCount(c),
            ReviewOpponentCount(c) >= ReviewMinOpponents ? "+" : "", qualifier));
    }
    ReviewPrint(slot, "All eligible shots are counted; only direct confirmed enemy human hits qualify. Map, skill, rules and latency affect ratios. Never punish from these hints alone.");
    return true;
}

// Fixed, bounded snapshot fields; never return raw anti-cheat details or IDs.
static void EvidenceReply(int slot, int64_t request, const std::string& status,
                          const std::string& target = "", const std::string& prz = "",
                          const std::string& reports = "", const std::string& mp40 = "",
                          const std::string& thompson = "", const std::string& sten = "") {
    std::string command = "xevidence " + std::to_string(request);
    for (const auto* field : {&status, &target, &prz, &reports, &mp40, &thompson, &sten}) {
        // Use a single-space placeholder because older engines may discard an empty quoted arg.
        const auto clean = ReportClean(field->c_str(), 112);
        command += " \"" + (clean.empty() ? std::string(" ") : clean) + "\"";
    }
    trap_SendServerCommand(slot, command.c_str());
}

static std::string EvidenceRatio(const char* weapon, const ReviewCounters& c) {
    if (!ReviewCountersValid(c)) return std::string(weapon) + ": unavailable";
    const auto hints = ReviewHints(c);
    const char* label = !ReviewEnough(c) ? "insufficient" : hints ? "review hint" : "no hint";
    return va("%s: shots %u, hits %u (%u%%), heads %u (%u%%), opponents %u%s - %s",
        weapon, c.shots, c.hits, ReviewPercent(c.hits,c.shots), c.heads,
        ReviewPercent(c.heads,c.hits), ReviewOpponentCount(c),
        ReviewOpponentCount(c) >= ReviewMinOpponents ? "+" : "", label);
}

static bool HandleEvidenceDashboard(int slot, const char* cmd) {
    if (Q_stricmp(cmd, "evidenceview")) return false;
    if (slot < 0 || slot >= MAX_CLIENTS || slot >= level.maxclients ||
        level.clients[slot].pers.connected != CON_CONNECTED) return true;
    int64_t target = -1, hash = 0, request = 0;
    if (trap_Argc() != 4 || !ReportArg(3, INT_MAX, request) || !request) return true;
    int& last = level.parazitReviewLastCommand[slot];
    if (last && level.time >= last && level.time - last < 2000) return true;
    last = level.time;
    if (!g_parazitEvidenceDashboard.integer || !CanReviewEvidence(slot)) {
        EvidenceReply(slot, request, "Dashboard disabled or evidence review permission required.");
        return true;
    }
    if (!ReportArg(1, MAX_CLIENTS-1, target) || target >= level.maxclients ||
        !ReportArg(2, UINT32_MAX, hash)) {
        EvidenceReply(slot, request, "Select a connected player."); return true;
    }
    const int user = authenticatedPlayerId(static_cast<int>(target));
    char name[64];
    Q_strncpyz(name, Info_ValueForKey(level.csPlayersData[target], "n"), sizeof(name));
    if (!user || !*name || ReportNameHash(name) != static_cast<uint32_t>(hash)) {
        EvidenceReply(slot, request, "Player unavailable or list changed. Select again.");
        return true;
    }
    const auto displayName = ReportClean(name, 48);
    const std::string who = va("Slot %d - %s", static_cast<int>(target), displayName.empty() ? "Player" : displayName.c_str());
    const std::string przStatus = ReportClean(przac::Server::getStatusString(static_cast<int>(target)), 24);
    const auto* pd = przac::Server::getPlayerData(static_cast<int>(target));
    std::string prz = "PRZAC: " + przStatus;
    if (pd && przStatus != "DISABLED" && przStatus != "UNKNOWN") {
        prz += va(" | recorded events %d | memory %s", (std::max)(0,pd->violations),
            przac::Server::getMemoryStatusString(static_cast<int>(target)));
    }
    std::string reports = "Cheating allegations (90d): unavailable";
    if (!CanReviewReports(slot)) reports = "Cheating allegations: separate report review permission required";
    else if (g_parazitPlayerReports.integer && g_database && g_database->isOpened()) {
        ReportReviewCounts counts = {};
        if (g_database->countTargetCheatingReports(user, static_cast<int64_t>(time(nullptr)), counts)) {
            reports = va("Allegations (90d): open %lld, reviewing %lld, resolved %lld, dismissed %lld",
                static_cast<long long>(counts.status[0]), static_cast<long long>(counts.status[1]),
                static_cast<long long>(counts.status[2]), static_cast<long long>(counts.status[3]));
        }
    }
    ReviewCheckConfig();
    const auto& sample = level.parazitReviewSamples[target];
    std::string mp40 = "SMG review: disabled or no current authenticated sample", thompson, sten;
    if (ReviewNormalMode() && sample.userId == user &&
        level.clients[target].sess.sessionTeam == sample.team && ReviewTeam(sample.team)) {
        mp40 = EvidenceRatio("MP40", sample.weapon[0]);
        thompson = EvidenceRatio("Thompson", sample.weapon[1]);
        sten = EvidenceRatio("Sten", sample.weapon[2]);
    }
    EvidenceReply(slot, request, "Private snapshot. Indicators and allegations are not proof.", who,
        prz, reports, mp40, thompson, sten);
    return true;
}

static bool HandlePlayerReport(int slot, const char* cmd) {
    const bool clear = !Q_stricmp(cmd, "reportclear");
    const bool prepare = !Q_stricmp(cmd, "reportprepare");
    const bool submit = !Q_stricmp(cmd, "reportsubmit");
    const bool mine = !Q_stricmp(cmd, "myreports");
    const bool list = !Q_stricmp(cmd, "reports");
    const bool status = !Q_stricmp(cmd, "reportstatus");
    if (!clear && !prepare && !submit && !mine && !list && !status) return false;
    if (slot < 0 || slot >= MAX_CLIENTS || slot >= level.maxclients ||
        level.clients[slot].pers.connected != CON_CONNECTED) return true;
    auto& selection = level.parazitReportSelection[slot];
    // Always invalidate previous selection on a new selection attempt, even if rate-limited.
    if (clear || prepare) { selection.reporterId = 0; selection.targetId = 0; }
    if (clear) return true;
    if (selection.lastCommand && level.time >= selection.lastCommand &&
        level.time - selection.lastCommand < 750) return true;
    selection.lastCommand = level.time;
    const int user = authenticatedPlayerId(slot);
    if (!g_parazitPlayerReports.integer) { ReportReply(slot, "Player reporting is disabled."); return true; }
    if (!user || !g_database || !g_database->isOpened()) {
        ReportReply(slot, "Player reporting requires an authenticated account and available database.");
        return true;
    }
    const int argc = trap_Argc();
    const int64_t now = static_cast<int64_t>(time(nullptr));
    if (prepare) {
        int64_t target = -1, hash = 0;
        if ((argc != 2 && argc != 3) || !ReportArg(1, MAX_CLIENTS-1, target) ||
            target >= level.maxclients || target == slot ||
            (argc == 3 && !ReportArg(2, UINT32_MAX, hash))) {
            ReportReply(slot, "Choose a connected player other than yourself."); return true;
        }
        const int account = authenticatedPlayerId(static_cast<int>(target));
        char name[64];
        Q_strncpyz(name, Info_ValueForKey(level.csPlayersData[target], "n"), sizeof(name));
        if (!account || account == user || !*name ||
            (argc == 3 && ReportNameHash(name) != static_cast<uint32_t>(hash))) {
            ReportReply(slot, "Player unavailable or list changed. Select again."); return true;
        }
        selection.reporterId = user; selection.targetId = account;
        selection.targetSlot = static_cast<int>(target); selection.selectedAt = level.time;
        const auto clean = ReportClean(name, 48);
        ReportReply(slot, va("Selected player %d: %s. Choose reason and submit within 60 seconds.",
                            selection.targetSlot, clean.empty() ? "Player" : clean.c_str()));
        return true;
    }
    if (submit) {
        int64_t category = 0;
        if ((argc != 2 && argc != 3) || !ReportArg(1, ReportCategories, category) ||
            !ReportCategory(static_cast<int>(category))) {
            ReportReply(slot, "Usage: reportsubmit <category 1-5> [description]"); return true;
        }
        if (selection.reporterId != user || !selection.targetId ||
            selection.targetSlot == slot || level.time < selection.selectedAt ||
            level.time - selection.selectedAt > 60000 ||
            authenticatedPlayerId(selection.targetSlot) != selection.targetId) {
            selection.reporterId = selection.targetId = 0;
            ReportReply(slot, "Selection expired or player changed. Select again."); return true;
        }
        PlayerReport row;
        row.reporter = user; row.target = selection.targetId; row.category = static_cast<int>(category);
        row.created = now;
        row.matchSeconds = level.timeCurrent >= level.startTime ? (level.timeCurrent-level.startTime)/1000 : 0;
        row.reporterName = ReportClean(level.clients[slot].pers.netname, 64);
        row.targetName = ReportClean(level.clients[selection.targetSlot].pers.netname, 64);
        row.map = ReportClean(level.rawmapname, 64);
        if (row.reporterName.empty()) row.reporterName = "Player";
        if (row.targetName.empty()) row.targetName = "Player";
        if (row.map.empty()) row.map = "Unknown";
        char description[ReportDescriptionMax+1] = {};
        if (argc == 3) trap_Argv(2, description, sizeof(description));
        row.description = ReportClean(description, ReportDescriptionMax);
        const auto result = g_database->submitReport(row);
        selection.reporterId = selection.targetId = 0;
        if (result == ReportInsert::Saved) {
            ReportReply(slot, va("Report #%lld saved for private review.", static_cast<long long>(row.id)));
            for (int i=0; i<level.maxclients; ++i)
                if (i != slot && CanReviewReports(i))
                    trap_SendServerCommand(i, va("print \"New player report #%lld. Use /reports.\n\"", static_cast<long long>(row.id)));
        } else if (result == ReportInsert::Limited) {
            ReportReply(slot, "Report not saved: cooldown, duplicate or daily limit. Select again later.");
        } else ReportReply(slot, "Report could not be saved. Select again later.");
        return true;
    }
    if ((list || status) && !CanReviewReports(slot)) {
        ReportReply(slot, "Report review permission required."); return true;
    }
    if (status) {
        int64_t id = 0, value = 0;
        if (argc != 3 || !ReportArg(1, INT64_MAX, id) || !id || !ReportArg(2, 3, value)) {
            ReportReply(slot, "Usage: reportstatus <id> <0=open 1=reviewing 2=resolved 3=dismissed>");
        } else if (g_database->updateReport(id, user, static_cast<int>(value), now)) {
            ReportReply(slot, "Report status updated. No automatic penalty applied.");
        } else ReportReply(slot, "Report not found or update unavailable.");
        return true;
    }
    int64_t before = 0;
    if (argc > 2 || (argc == 2 && (!ReportArg(1, INT64_MAX, before) || !before))) {
        ReportReply(slot, "Usage: reports or myreports [before report ID]"); return true;
    }
    std::vector<PlayerReport> rows;
    if (!g_database->readReports(mine ? user : 0, before, now, rows)) {
        ReportReply(slot, "Report history unavailable."); return true;
    }
    if (rows.empty()) { ReportReply(slot, "No reports found."); return true; }
    for (const auto& row : rows) {
        const auto reporter = ReportClean(row.reporterName.c_str(),64);
        const auto target = ReportClean(row.targetName.c_str(),64);
        const auto map = ReportClean(row.map.c_str(),64);
        const auto description = ReportClean(row.description.c_str(),ReportDescriptionMax);
        trap_SendServerCommand(slot, va("print \"#%lld %s | %s | %s%s%s | %s @ %ds | UTC %lld | %s\n\"",
            static_cast<long long>(row.id), ReportStatus(row.status), ReportCategory(row.category),
            mine ? "" : reporter.c_str(), mine ? "" : " -> ", target.c_str(),
            map.c_str(), row.matchSeconds, static_cast<long long>(row.created), description.c_str()));
    }
    if (mine) {
        const auto &recent = rows.front();
        ReportReply(slot, va("My reports (%d) - #%lld %s, %s. Details in console.",
            int(rows.size()), static_cast<long long>(recent.id), ReportCategory(recent.category), ReportStatus(recent.status)));
        return true;
    }
    ReportReply(slot, rows.size() == 10 ? va("For older reports use /%s %lld (console).", cmd,
        static_cast<long long>(rows.back().id)) : "History shown in console.");
    return true;
}

static int lastSecurityPanelRequest[MAX_CLIENTS];
static int lastAdminPanelRequest[MAX_CLIENTS];
static int lastReportExportRequest[MAX_CLIENTS];

// Private moderator export of recent sanitized report history. The CSV is
// written inside the server mod folder; no personal paths or credentials are
// returned to the client, and only a relative path is reported.
static bool HandleReportExport(int slot, const char* cmd) {
    if (Q_stricmp(cmd, "reportexport")) return false;
    if (slot < 0 || slot >= MAX_CLIENTS || slot >= level.maxclients ||
        level.clients[slot].pers.connected != CON_CONNECTED) return true;
    int& last = lastReportExportRequest[slot];
    if (last && level.time >= last && level.time - last < 5000) return true;
    last = level.time;
    if (!CanReviewReports(slot)) {
        ReportReply(slot, "Report review permission required for export.");
        return true;
    }
    if (!g_database || !g_database->isOpened()) {
        ReportReply(slot, "Report export unavailable: database is not open.");
        return true;
    }
    const int64_t now = static_cast<int64_t>(time(nullptr));
    std::vector<PlayerReport> rows;
    if (!g_database->readReportsForExport(now - 90LL * 86400, rows, 1000)) {
        ReportReply(slot, "Report export failed while reading private reports.");
        return true;
    }
    namespace fs = std::filesystem;
    char home[512] = {}, game[64] = {};
    trap_Cvar_VariableStringBuffer("fs_homepath", home, sizeof(home));
    trap_Cvar_VariableStringBuffer("fs_game", game, sizeof(game));
    for (char* p = game; *p; ++p) {
        const bool safe = (*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z') ||
                          (*p >= '0' && *p <= '9') || *p == '_' || *p == '-';
        if (!safe) *p = '_';
    }
    if (!*home || !*game) {
        ReportReply(slot, "Report export failed: server mod path is unavailable.");
        return true;
    }
    const fs::path directory = fs::path(home) / game / "przac" / "reports";
    std::error_code error;
    fs::create_directories(directory, error);
    if (error) {
        ReportReply(slot, "Report export failed: cannot create private reports directory.");
        return true;
    }
    const std::string filename = "reports-" + std::to_string(static_cast<long long>(now)) + ".csv";
    const fs::path target = directory / filename;
    {
        std::ofstream out(target, std::ios::out | std::ios::binary | std::ios::trunc);
        if (!out.good()) {
            ReportReply(slot, "Report export failed: cannot write CSV file.");
            return true;
        }
        out << parazit::CsvReportHeader();
        for (const auto& row : rows) out << parazit::CsvReportRow(row);
        out.flush();
        if (!out.good()) {
            out.close();
            fs::remove(target, error);
            ReportReply(slot, "Report export failed while writing CSV file.");
            return true;
        }
    }
    ReportReply(slot, va("Exported %d private report rows to przac/reports/%s (review permission only).",
        int(rows.size()), filename.c_str()));
    return true;
}

static bool PanelRequestArg(int64_t& request) {
    if (trap_Argc() != 2) return false;
    char buffer[24];
    trap_Argv(1, buffer, sizeof(buffer));
    request = 0;
    if (!*buffer || strlen(buffer) > 10) return false;
    for (const char* p = buffer; *p; ++p) {
        if (*p < '0' || *p > '9') return false;
        request = request * 10 + (*p - '0');
    }
    return request > 0 && request <= 2147483647;
}

// Read-only PRZAC security panel. Regular players only receive their own
// protection state; aggregate rule/event details require evidenceReview.
static bool HandleSecurityPanel(int slot, const char* cmd) {
    if (Q_stricmp(cmd, "securitypanel")) return false;
    if (slot < 0 || slot >= MAX_CLIENTS || slot >= level.maxclients ||
        level.clients[slot].pers.connected != CON_CONNECTED) return true;
    int64_t request = 0;
    if (!PanelRequestArg(request)) return true;
    int& last = lastSecurityPanelRequest[slot];
    if (last && level.time >= last && level.time - last < 1000) return true;
    last = level.time;
    const bool enabled = trap_Cvar_VariableIntegerValue("przac_enable") != 0;
    const bool reviewer = CanReviewEvidence(slot);
    int connected = 0, reporting = 0, flagged = 0, totalViolations = 0;
    for (int i = 0; i < level.maxclients; ++i) {
        if (level.clients[i].pers.connected != CON_CONNECTED || (g_entities[i].r.svFlags & SVF_BOT)) continue;
        ++connected;
        const char* state = przac::Server::getStatusString(i);
        if (state && Q_stricmp(state, "UNKNOWN") && Q_stricmp(state, "DISABLED") && Q_stricmp(state, "CONNECTED"))
            ++reporting;
        const auto* data = przac::Server::getPlayerData(i);
        if (data && data->violations > 0) {
            ++flagged;
            totalViolations += (std::max)(0, data->violations);
        }
    }
    const int retention = std::clamp(trap_Cvar_VariableIntegerValue("przac_logRetentionDays"), 1, 3650);
    const char* ownState = przac::Server::getStatusString(slot);
    const std::string summary = enabled
        ? va("PRZAC protection: ENABLED | connected humans %d | reporting %d", connected, reporting)
        : "PRZAC protection: DISABLED by server policy";
    const std::string status = ReportClean(va("Your client status: %s%s", ownState ? ownState : "UNKNOWN",
        enabled ? "" : " | protection disabled"), 180);
    std::string history;
    if (reviewer) {
        history = va("Moderator view: flagged clients %d | recorded events %d | MD5 rules %d | log retention %d days",
            flagged, totalViolations, przac::Server::getMd5RuleCount(), retention);
    } else {
        history = va("Detection history is private. EvidenceReview permission required. Log retention %d days.", retention);
    }
    trap_SendServerCommand(slot, va("xsecuritypanel %lld \"%s\" \"%s\" \"%s\"",
        static_cast<long long>(request), ReportClean(summary.c_str(), 180).c_str(),
        status.c_str(), ReportClean(history.c_str(), 180).c_str()));
    return true;
}

// Read-only administration dashboard. Sensitive server configuration,
// credentials and raw logs are never returned to the client.
static bool HandleAdminPanel(int slot, const char* cmd) {
    if (Q_stricmp(cmd, "adminpanel")) return false;
    if (slot < 0 || slot >= MAX_CLIENTS || slot >= level.maxclients ||
        level.clients[slot].pers.connected != CON_CONNECTED) return true;
    int64_t request = 0;
    if (!PanelRequestArg(request)) return true;
    int& last = lastAdminPanelRequest[slot];
    if (last && level.time >= last && level.time - last < 1000) return true;
    last = level.time;
    const int adminLevel = getClientLevel(slot);
    if (adminLevel <= 0) {
        trap_SendServerCommand(slot, va("xadminpanel %lld \"Player\" \"Authentication required.\" \"Administration panel requires an authenticated server role.\"",
            static_cast<long long>(request)));
        return true;
    }
    int humans = 0, spectators = 0, axis = 0, allies = 0;
    for (int i = 0; i < level.maxclients; ++i) {
        if (level.clients[i].pers.connected != CON_CONNECTED || (g_entities[i].r.svFlags & SVF_BOT)) continue;
        ++humans;
        const int team = level.clients[i].sess.sessionTeam;
        if (team == TEAM_SPECTATOR) ++spectators;
        else if (team == TEAM_AXIS) ++axis;
        else if (team == TEAM_ALLIES) ++allies;
    }
    char nextMap[64] = "rotation";
    trap_Cvar_VariableStringBuffer("nextmap", nextMap, sizeof(nextMap));
    const int backupRetention = std::clamp(trap_Cvar_VariableIntegerValue("g_parazitBackupRetention"), 1, 100);
    const int users = g_database && g_database->isOpened() ? g_database->getUserCount() : -1;
    const std::string role = va("Admin level %d", adminLevel);
    const std::string summary = va("Players: %d humans (%d Axis, %d Allies, %d spec) | map: %s | next: %s",
        humans, axis, allies, spectators, level.rawmapname ? level.rawmapname : "unknown", nextMap);
    const std::string status = va("Database: %s (%d accounts) | manual backup only | retention %d | prompt server-authoritative",
        users >= 0 ? "open" : "unavailable", users >= 0 ? users : 0, backupRetention);
    trap_SendServerCommand(slot, va("xadminpanel %lld \"%s\" \"%s\" \"%s\"",
        static_cast<long long>(request), ReportClean(role.c_str(), 64).c_str(),
        ReportClean(summary.c_str(), 220).c_str(), ReportClean(status.c_str(), 220).c_str()));
    return true;
}

qboolean OnClientCommand(int clientNum, const char* cmd) {
    // Bounded NCS/XCS acknowledgement. Only clients that advertised
    // ncsproto=1 enter the acknowledged transport, so legacy clients never
    // change behaviour.
    if (!Q_stricmp(cmd, "ncsack")) {
        if (clientNum >= 0 && clientNum < MAX_CLIENTS && clientNum < level.maxclients &&
            trap_Argc() == 3) {
            char epochText[24], sequenceText[24];
            trap_Argv(1, epochText, sizeof(epochText));
            trap_Argv(2, sequenceText, sizeof(sequenceText));
            auto& sync = level.ncsClient[clientNum];
            const int epoch = ParazitNcsParseRequest(epochText);
            const int sequence = ParazitNcsParseRequest(sequenceText);
            if (sync.supportsAck && sync.awaiting > 0 &&
                epoch == ParazitNcsEpoch(level.startTime) && sequence == sync.awaiting) {
                sync.awaiting = 0;
            }
        }
        return qtrue;
    }

	if (HandleReviewStats(clientNum, cmd) || HandleEvidenceDashboard(clientNum, cmd)) return qtrue;
	if (HandleSecurityPanel(clientNum, cmd) || HandleAdminPanel(clientNum, cmd)) return qtrue;
	if (HandleReportExport(clientNum, cmd)) return qtrue;
	if (HandlePlayerReport(clientNum, cmd)) return qtrue;
	const bool profileRequest = !Q_stricmp(cmd, "parazit_profile_request");
	const bool profileSave = !Q_stricmp(cmd, "parazit_profile_save");
	const bool profilePrestige = !Q_stricmp(cmd, "parazit_profile_prestige");
	if (profileRequest || profileSave || profilePrestige) {
		if (clientNum >= 0 && clientNum < level.maxclients &&
		    level.clients[clientNum].pers.connected == CON_CONNECTED) {
			int& previous = level.clients[clientNum].pers.lastProfileRequestTime;
			// A full profile response can contain over twenty reliable commands.
			// Repeated reads must not congest the game command channel; keep
			// the existing short guard for explicit save/prestige actions.
			const int minInterval = profileRequest ? 2000 : 250;
			if (previous && level.time >= previous && level.time - previous < minInterval) return qtrue;
			previous = level.time;
			const int user = authenticatedPlayerId(clientNum);
			if (user && profileSave && g_database && trap_Cvar_VariableIntegerValue("g_parazitPersistentStats") &&
			    (trap_Argc() == 3 || trap_Argc() == 4)) {
				char avatar[4], title[33], privacy[4] = {};
				trap_Argv(1, avatar, sizeof(avatar));
				trap_Argv(2, title, sizeof(title));
				if (trap_Argc() == 4) trap_Argv(3, privacy, sizeof(privacy));
				for (char* ch = title; *ch; ++ch) {
					if (*ch < 32 || *ch > 126 || *ch == '^' || *ch == '"' || *ch == '\\') *ch = ' ';
				}
				int privacyMask = -1;
				if (privacy[0] >= '0' && privacy[0] <= '3' && !privacy[1]) privacyMask = privacy[0] - '0';
				if (avatar[0] >= '0' && avatar[0] <= '2' && !avatar[1]) {
					g_database->setPlayerProfile(user, avatar[0] - '0', title, privacyMask);
				}
			}
			if (user && profilePrestige && g_database && trap_Cvar_VariableIntegerValue("g_parazitPersistentStats")) {
				int step = trap_Cvar_VariableIntegerValue("g_parazitRankStep");
				if (step <= 0) step = 100;
				step = (std::min)(step, 100000);
				int prestige = 0;
				const bool claimed = g_database->claimPrestige(user, int64_t(step) * 12, prestige, std::time(nullptr));
				trap_SendServerCommand(clientNum, claimed
					? va("print \"Prestige %d unlocked. Your permanent service record was updated.\\n\"", prestige)
					: "print \"Prestige requires another completed rank cycle.\\n\"");
			}
			sendPlayerProfile(clientNum);
		}
		return qtrue;
	}

	if (!Q_stricmp(cmd, parazit_auth::CMD_ROLE_PROOF)) {
		ApplyAutoRoles(clientNum);
		return qtrue;
	}

	// Handle authenticate command - this is the parazitguid authentication
	if (Q_stricmp(cmd, "authenticate") == 0) {
		// Validate client number - reject invalid indices
		if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
			return qtrue; // Command handled (error case - invalid client)
		}

		gentity_t* ent = &g_entities[clientNum];
		
		// Skip authentication for bots - they don't run cgame and shouldn't send this
		if (ent->r.svFlags & SVF_BOT) {
			G_LogPrintf("[PARAZIT Authentication] Client %d: authenticate command from bot - ignoring\n", clientNum);
			return qtrue;
		}

		char guid[64];
		char hwid[64];
		trap_Argv(1, guid, sizeof(guid));
		trap_Argv(2, hwid, sizeof(hwid));

		// Get client name if available
		const char* clientName = (ent->client) ? ent->client->pers.netname : "connecting";

		G_LogPrintf("[PARAZIT Authentication] Client %d (%s): authenticate received\n", clientNum, clientName);

		// Validate GUID and HWID format (SHA1 hex = 40 chars)
		if (isValidHexString(guid, parazit_auth::GUID_LENGTH) && isValidHexString(hwid, parazit_auth::HWID_LENGTH)) {
            const bool enforceLives = g_gametype.integer != GT_WOLF_LMS &&
                g_enforcemaxlives.integer &&
                (g_maxlives.integer > 0 || g_axismaxlives.integer > 0 || g_alliedmaxlives.integer > 0);
            // A fresh authenticated identity is checked here; unauthenticated
            // placeholder GUIDs never match a real Max-Lives entry.
            if (enforceLives && !g_clientObjects[clientNum].authenticated &&
                G_FilterMaxLivesPacket(guid)) {
                trap_DropClient(clientNum, "Max Lives Enforcement Temp Ban. You will be able to reconnect when the next round starts.", 0);
                return qtrue;
            }
			// Check for duplicate parazitguid - reject if another client already authenticated with the same GUID
			for (int i = 0; i < level.numConnectedClients; i++) {
				int otherNum = level.sortedClients[i];
				if (otherNum == clientNum)
					continue;
				if (g_clientObjects[otherNum].authenticated && !g_clientObjects[otherNum].authGuid.empty()) {
					if (!Q_stricmp(guid, g_clientObjects[otherNum].authGuid.c_str())) {
						G_LogPrintf("[PARAZIT Authentication] Client %d (%s): Duplicate PARAZIT GUID detected (already in use by client %d)\n",
							clientNum, clientName, otherNum);
						trap_DropClient(clientNum, "Duplicate GUID detected.", 0);
						return qtrue;
					}
				}
			}

			// Session authentication binds connectedUsers to the confirmed GUID
			// and applies the database level/mute state before reporting success.
			if (!parazit::g_database || !parazit::g_sessions[clientNum]) {
				G_LogPrintf("[PARAZIT Authentication] Client %d: authentication service unavailable\n", clientNum);
				trap_DropClient(clientNum, "Authentication unavailable", 0);
				return qtrue;
			}
			if (g_sessions[clientNum]->isAuthenticated() &&
			    Q_stricmp(guid, g_sessions[clientNum]->getGuid().c_str())) {
				trap_DropClient(clientNum, "Authenticated identity changed during the connection.", 0);
				return qtrue;
			}
			if (!parazit::g_sessions[clientNum]->onGuidReceived(guid, hwid)) {
				return qtrue;
			}

			Client& clientObject = g_clientObjects[clientNum];
			clientObject.authGuid = guid;
			clientObject.authHwid = hwid;
			clientObject.authenticated = true;
			clientObject.authWarningShown = false;
            if (enforceLives && ent->client && ent->client->pers.connected == CON_CONNECTED)
                AddMaxLivesGUID(guid);
			restorePlayerReconnect(clientNum);
			::G_ParazitAI420ClientAuthenticated(clientNum);

			G_LogPrintf("[PARAZIT Authentication] Client %d (%s): authenticated successfully (GUID: %.8s..., level: %d)\n",
				clientNum, clientName, guid, connectedUsers[clientNum]->authLevel);

			// G_InitSessionData may have tried restoring XP with a PENDING GUID.
			if (g_xpSave.integer) {
				clientObject.xpRestore();
			}
			RequestAutoRoleProof(clientNum);
		} else {
			G_LogPrintf("[PARAZIT Authentication] Client %d (%s): authentication FAILED - invalid format (GUID len=%d, HWID len=%d)\n",
				clientNum, clientName, (int)strlen(guid), (int)strlen(hwid));
		}
		return qtrue;
	}
	
	// Handle PRZAC heartbeat command
	if (Q_stricmp(cmd, PARAZIT_WIRE_PRZAC_HEARTBEAT) == 0) {
		przac::Server::handleHeartbeat(clientNum);
		return qtrue;
	}
	
	// Memory reports contain only a fixed rule ID or scan state, never raw memory.
	// The engine supplies the reporting client's slot; no target ID is accepted.
	if (Q_stricmp(cmd, PARAZIT_WIRE_PRZAC_MEMORY_HIT) == 0 ||
		Q_stricmp(cmd, PARAZIT_WIRE_PRZAC_MEMORY_STATUS) == 0) {
		if (trap_Argc() == 2) {
			char token[34]; // Expose oversized tokens instead of accepting a prefix.
			trap_Argv(1, token, sizeof(token));
			if (Q_stricmp(cmd, PARAZIT_WIRE_PRZAC_MEMORY_HIT) == 0) {
				przac::Server::handleMemoryHit(clientNum, token);
			} else {
				przac::Server::handleMemoryStatus(clientNum, token);
			}
		}
		return qtrue;
	}

	// Handle PRZAC module scan data
	if (Q_stricmp(cmd, PARAZIT_WIRE_PRZAC_MODULE_MD5) == 0) {
		if (trap_Argc() == 4) {
			// One extra byte exposes oversized arguments instead of accepting
			// their truncated valid prefix. Slot identity comes from the engine.
			char md5[34], sha1[42], basename[256];
			trap_Argv(1, md5, sizeof(md5));
			trap_Argv(2, sha1, sizeof(sha1));
			trap_Argv(3, basename, sizeof(basename));
			przac::Server::handleModuleMd5(clientNum, md5, sha1, basename);
		}
		return qtrue;
	}

	// Supplemental SHA-256 digest and advisory Windows Authenticode report.
	// Older clients never send this command; old servers never advertise it.
	if (Q_stricmp(cmd, PARAZIT_WIRE_PRZAC_MODULE_DIGEST) == 0) {
		if (trap_Argc() == 6) {
			char basename[256], md5[34], sha256[66], trust[16], publisher[256];
			trap_Argv(1, basename, sizeof(basename));
			trap_Argv(2, md5, sizeof(md5));
			trap_Argv(3, sha256, sizeof(sha256));
			trap_Argv(4, trust, sizeof(trust));
			trap_Argv(5, publisher, sizeof(publisher));
			przac::Server::handleModuleDigest(clientNum, basename, md5, sha256, trust, publisher);
		}
		return qtrue;
	}

	if (Q_stricmp(cmd, PARAZIT_WIRE_PRZAC_MODULE) == 0) {
		if (trap_Argc() != 3) return qtrue;
		char moduleName[256];
		char checksum[64];
		trap_Argv(1, moduleName, sizeof(moduleName));
		trap_Argv(2, checksum, sizeof(checksum));
		przac::Server::checkModuleSignature(clientNum, moduleName, checksum);
		return qtrue;
	}
	
	if (Q_stricmp(cmd, PARAZIT_WIRE_PRZAC_MODULE_COMPLETE) == 0) {
		if (trap_Argc() == 2) {
			char value[7];
			trap_Argv(1, value, sizeof(value));
			if (strcmp(value, "begin") == 0) {
				przac::Server::handleModuleStart(clientNum);
			} else if (value[0] && strlen(value) <= 4 && strspn(value, "0123456789") == strlen(value)) {
				const auto count = static_cast<unsigned int>(atoi(value));
				if (count <= 4096) przac::Server::handleModuleComplete(clientNum, count);
			}
		}
		return qtrue;
	}

	// Capture failures accept only a fixed reason for this client's own request.
	if (Q_stricmp(cmd, PARAZIT_WIRE_PRZAC_SS_FAILED) == 0) {
		if (trap_Argc() == 2) {
			char reason[16];
			trap_Argv(1, reason, sizeof(reason));
			przac::Server::handleScreenshotFailed(clientNum, reason);
		}
		return qtrue;
	}

	// Handle PRZAC screenshot complete
	if (Q_stricmp(cmd, PARAZIT_WIRE_PRZAC_SS_COMPLETE) == 0) {
		przac::Server::handleScreenshotComplete(clientNum);
		return qtrue;
	}
	
	// Handle PRZAC screenshot data chunk
	if (Q_stricmp(cmd, PARAZIT_WIRE_PRZAC_SS_DATA) == 0) {
		char chunkNumStr[16];
		char sizeStr[16];
		char hexData[1024];
		
		trap_Argv(1, chunkNumStr, sizeof(chunkNumStr));
		trap_Argv(2, sizeStr, sizeof(sizeStr));
		trap_Argv(3, hexData, sizeof(hexData));
		
		int chunkSize = atoi(sizeStr);
		
		// Validate chunk size
		if (chunkSize <= 0 || chunkSize > PRZAC_CMD_DATA_CHUNK_SIZE) {
			return qtrue;
		}
		
		// Validate hex data length
		int hexLen = strlen(hexData);
		int expectedHexLen = chunkSize * 2;
		if (hexLen != expectedHexLen || hexLen % 2 != 0) {
			return qtrue;
		}
		
		// Convert hex to binary
		unsigned char binaryData[PRZAC_CMD_DATA_CHUNK_SIZE];
		for (int i = 0; i < chunkSize; i++) {
			char hexByte[3] = { hexData[i*2], hexData[i*2+1], '\0' };
			unsigned int byte;
			if (sscanf(hexByte, "%02x", &byte) != 1) {
				return qtrue;
			}
			binaryData[i] = (unsigned char)byte;
		}
		
		przac::Server::handleScreenshotData(clientNum, binaryData, chunkSize);
		return qtrue;
	}
	
	// Handle PRZAC CVAR response
	if (Q_stricmp(cmd, PARAZIT_WIRE_PRZAC_CVAR_RESP) == 0) {
		char cvarName[64];
		char cvarValue[256];
		trap_Argv(1, cvarName, sizeof(cvarName));
		trap_Argv(2, cvarValue, sizeof(cvarValue));
		przac::Server::handleCvarResponse(clientNum, cvarName, cvarValue);
		return qtrue;
	}
	
	// Handle PRZAC violation reports
	if (Q_stricmp(cmd, PARAZIT_WIRE_PRZAC_VIOLATION) == 0) {
		if (trap_Argc() != 3) return qtrue;
		char violationType[64];
		char details[256];
		trap_Argv(1, violationType, sizeof(violationType));
		trap_Argv(2, details, sizeof(details));
		if (Q_stricmp(violationType, "gamehack") == 0) {
			if (cvar::objects::g_przacCheckWallhack.ivalue && cvar::objects::g_przacAntiTamper.ivalue)
				przac::Server::reportGamehack(clientNum, details);
			return qtrue;
		}
		
		przacViolationType_t type = PRZAC_VIOLATION_TAMPER;
		if (Q_stricmp(violationType, "tamper") == 0) {
			type = PRZAC_VIOLATION_TAMPER;
		}
		
		G_LogPrintf("[PRZAC] Violation from client %d: %s - %s\n", clientNum, violationType, details);
		przac::Server::reportViolation(clientNum, type, details);
		return qtrue;
	}

	// Handle parazit_request command - client requests NCS/XCS resend
	// This is needed after vid_restart: the cgame module is reloaded and all
	// NCS/XCS data is lost, but the server doesn't call ClientBegin again.
	if (Q_stricmp(cmd, PARAZIT_WIRE_STATE_REQUEST) == 0) {
		if (clientNum >= 0 && clientNum < MAX_CLIENTS && clientNum < level.maxclients) {
            const int argc = trap_Argc();
            int requestId = 0;
            if (argc == 2) {
                char value[24];
                trap_Argv(1, value, sizeof(value));
                requestId = ParazitNcsParseRequest(value);
                if (requestId < 0) return qtrue;
            } else if (argc != 1) {
                return qtrue;
            }
            auto& sync = level.ncsClient[clientNum];
            const bool fresh = ParazitNcsNewRequest(requestId, sync.requestId);
            const bool legacy = requestId == 0 && !sync.requestId &&
                level.time >= sync.legacyRequestTime;
            if (fresh || legacy) {
                // The renderer reloads cgame without a new engine ClientBegin.
                przac::Server::clientBegin(clientNum, true);
                G_SendParazitCS( clientNum );
                sync.requestId = requestId;
                sync.legacyRequestTime = level.time + 2000;
                // A renderer reload may have discarded the previous ACK marker.
                sync.markerRetries = 0;
                sync.nextSendTime = level.time;
                sync.requestReplyTime = 0;
            }
            if (requestId > 0 && requestId == sync.requestId &&
                level.time >= sync.requestReplyTime) {
                sync.requestReplyTime = level.time + 1000;
                trap_SendServerCommand(clientNum, va("parazit_sync_started %d", requestId));
            }
		}
		return qtrue;
	}

	// Handle old "auth" command (legacy MAC/version check) - silently ignore
	// This command is sent by CG_Authenticate() and is no longer needed
	// We handle it here to prevent "unknown cmd auth" warnings
	if (Q_stricmp(cmd, "auth") == 0) {
		// Silently handled - legacy command, no longer needed
		return qtrue;
	}

	return qfalse; // Command not handled, continue normal processing
}

///////////////////////////////////////////////////////////////////////////////

} // namespace parazit
