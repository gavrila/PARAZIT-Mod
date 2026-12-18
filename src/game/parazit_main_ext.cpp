#include <bgame/parazit_compat.h>
#include <bgame/impl.h>
#include <game/g_local.h>
#include <game/parazit_main_ext.h>
#include <game/przac/przac_server.h>
#include <bgame/parazit_auth_shared.h>
#include <bgame/przac_common.h>
#include <game/parazit_globals.h>
#include <game/Client.h>
#include <game/UserManager.h>
#include <game/Privilege.h>
#include <ctime>
#include <climits>
#include <sqlite3/sqlite3.h>
#include <sstream>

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
    trap_SendServerCommand(slot, va("print \"%s\n\"", clean.c_str()));
    trap_SendServerCommand(slot, va("xreportui \"%s\"", clean.c_str()));
}

static bool ReportArg(int arg, int64_t limit, int64_t& value) {
    char buffer[32];
    trap_Argv(arg, buffer, sizeof(buffer));
    return strlen(buffer) < sizeof(buffer)-1 && ReportNumber(buffer, limit, value);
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
    ReportReply(slot, rows.size() == 10 ? va("For older reports use /%s %lld (console).", cmd,
        static_cast<long long>(rows.back().id)) : "History shown in console.");
    return true;
}

qboolean OnClientCommand(int clientNum, const char* cmd) {
	if (HandlePlayerReport(clientNum, cmd)) return qtrue;
	const bool profileRequest = !Q_stricmp(cmd, "parazit_profile_request");
	const bool profileSave = !Q_stricmp(cmd, "parazit_profile_save");
	if (profileRequest || profileSave) {
		if (clientNum >= 0 && clientNum < level.maxclients &&
		    level.clients[clientNum].pers.connected == CON_CONNECTED) {
			int& previous = level.clients[clientNum].pers.lastProfileRequestTime;
			if (previous && level.time >= previous && level.time - previous < 250) return qtrue;
			previous = level.time;
			const int user = authenticatedPlayerId(clientNum);
			if (user && profileSave && g_database && trap_Cvar_VariableIntegerValue("g_parazitPersistentStats") &&
			    trap_Argc() == 3) {
				char avatar[4], title[33];
				trap_Argv(1, avatar, sizeof(avatar));
				trap_Argv(2, title, sizeof(title));
				for (char* ch = title; *ch; ++ch) {
					if (*ch < 32 || *ch > 126 || *ch == '^' || *ch == '"' || *ch == '\\') *ch = ' ';
				}
				if (avatar[0] >= '0' && avatar[0] <= '2' && !avatar[1]) {
					g_database->setPlayerProfile(user, avatar[0] - '0', title);
				}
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
			restorePlayerReconnect(clientNum);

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
		if (clientNum >= 0 && clientNum < MAX_CLIENTS) {
			// The renderer reloads cgame without a new engine ClientBegin.
			przac::Server::clientBegin(clientNum, true);
			G_SendParazitCS( clientNum );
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
