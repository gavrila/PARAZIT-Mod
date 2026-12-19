// Spectator MultiView. Reuse the native private snapshot-merge portals and
// player-slot bitmask; the legacy playerstate-overwriting window UI stays off.
#include <bgame/impl.h>
#include <bgame/parazit_multiview_rules.h>

static_assert(MAX_MVCLIENTS == parazit::MultiViewSlotLimit, "MultiView wire mask");
static_assert(MULTIVIEW_MAXVIEWS >= parazit::MultiViewWindowLimit, "MultiView capacity");

static bool G_MultiViewViewerAllowed(gentity_t *ent) {
    if (!ent || !ent->inuse || !ent->client ||
        ent->client->pers.connected != CON_CONNECTED ||
        !g_parazitMultiView.integer || level.intermissiontime || level.intermissionQueued)
        return false;
    const auto &cl = *ent->client;
    const bool freeSpectator = cl.sess.sessionTeam == TEAM_SPECTATOR &&
        cl.sess.spectatorState == SPECTATOR_FREE &&
        !(cl.ps.pm_flags & (PMF_LIMBO | PMF_FOLLOW));
    if (!freeSpectator) return false;
    // A portal merges an entire PVS, not just the requested player. Require
    // authorization for BOTH teams; a locked team must never be exposed.
    return parazit::MultiViewAccess(true, true, true,
        G_allowFollow(ent, TEAM_AXIS) != qfalse,
        G_allowFollow(ent, TEAM_ALLIES) != qfalse);
}

static bool G_MultiViewTargetAllowed(gentity_t *viewer, int id) {
    if (!parazit::MultiViewSlotAllowed(id, level.maxclients)) return false;
    const auto &target = g_entities[id];
    return &target != viewer && target.inuse && target.client &&
        target.client->pers.connected == CON_CONNECTED &&
        (target.client->sess.sessionTeam == TEAM_AXIS ||
         target.client->sess.sessionTeam == TEAM_ALLIES) &&
        !(target.client->ps.pm_flags & (PMF_LIMBO | PMF_FOLLOW));
}

static int G_MultiViewGlobalCount() {
    int count = 0;
    for (int i = 0; i < level.maxclients; ++i) {
        const auto *client = g_entities[i].client;
        if (client) count += client->pers.mvCount;
    }
    return count;
}

void G_smvClearViews(gentity_t *ent) {
    if (!ent || !ent->client) return;
    for (auto &view : ent->client->pers.mv)
        if (view.fActive) G_smvRemoveEntityInMVList(ent, &view);
    ent->client->pers.mvCount = 0;
    G_smvUpdateClientCSList(ent);
}

qboolean G_smvCommands(gentity_t *ent, char *cmd) {
    const bool all = !Q_stricmp(cmd, "mvall");
    const bool axis = !Q_stricmp(cmd, "mvaxis");
    const bool allies = !Q_stricmp(cmd, "mvallies");
    const bool add = !Q_stricmp(cmd, "mvadd");
    const bool del = !Q_stricmp(cmd, "mvdel");
    const bool none = !Q_stricmp(cmd, "mvnone");
    const bool toggle = !Q_stricmp(cmd, "mvactivate");
    if (!all && !axis && !allies && !add && !del && !none && !toggle) return qfalse;
    if (!ent || !ent->client) return qtrue;
    // Cleanup is permitted even if a setting or permission has changed.
    if (none || (toggle && ent->client->pers.mvCount > 0)) {
        G_smvClearViews(ent);
        return qtrue;
    }
    if (del) {
        G_smvDel_cmd(ent);
        return qtrue;
    }
    if (!g_parazitMultiView.integer) {
        CP("print \"MultiView is disabled on this server.\\n\"");
        return qtrue;
    }
    if (!G_MultiViewViewerAllowed(ent)) {
        G_smvClearViews(ent);
        CP("print \"MultiView requires free spectator mode and permission to view both teams.\\n\"");
        return qtrue;
    }
    if (add) G_smvAdd_cmd(ent);
    else if (axis) G_smvAddTeam_cmd(ent, TEAM_AXIS);
    else if (allies) G_smvAddTeam_cmd(ent, TEAM_ALLIES);
    else {
        G_smvAddTeam_cmd(ent, TEAM_ALLIES);
        G_smvAddTeam_cmd(ent, TEAM_AXIS);
    }
    return qtrue;
}

static int G_MultiViewCommandID() {
    if (trap_Argc() != 2) return -1;
    char str[MAX_TOKEN_CHARS];
    trap_Argv(1, str, sizeof(str));
    if (str[0] < '0' || str[0] > '9') return -1;
    char *end = nullptr;
    const long id = strtol(str, &end, 10);
    if (*end || id < 0 || id >= MAX_MVCLIENTS || id >= level.maxclients) return -1;
    return static_cast<int>(id);
}

void G_smvAdd_cmd(gentity_t *ent) {
    const int id = G_MultiViewCommandID();
    if (!G_MultiViewTargetAllowed(ent, id)) {
        CP("print \"Invalid MultiView player slot (0-31; active players only).\\n\"");
        return;
    }
    G_smvAddView(ent, id);
}

void G_smvDel_cmd(gentity_t *ent) {
    const int id = G_MultiViewCommandID();
    if (id < 0 || !G_smvLocateEntityInMVList(ent, id, qtrue))
        CP("print \"MultiView slot is not currently viewed.\\n\"");
}

void G_smvAddTeam_cmd(gentity_t *ent, int team) {
    if (!G_MultiViewViewerAllowed(ent) || (team != TEAM_AXIS && team != TEAM_ALLIES)) return;
    for (int i = 0; i < level.numConnectedClients; ++i) {
        if (ent->client->pers.mvCount >= parazit::MultiViewWindowLimit) break;
        const int id = level.sortedClients[i];
        if (G_MultiViewTargetAllowed(ent, id) && g_entities[id].client->sess.sessionTeam == team)
            G_smvAddView(ent, id);
    }
}

void G_smvAddView(gentity_t *ent, int id) {
    if (!G_MultiViewViewerAllowed(ent) || !G_MultiViewTargetAllowed(ent, id) ||
        G_smvLocateEntityInMVList(ent, id, qfalse)) return;
    if (!parazit::MultiViewCapacity(ent->client->pers.mvCount, G_MultiViewGlobalCount(),
            level.num_entities < ENTITYNUM_MAX_NORMAL - 64)) {
        CP("print \"MultiView capacity reached (four views per spectator).\\n\"");
        return;
    }
    for (auto &view : ent->client->pers.mv) {
        if (view.fActive) continue;
        auto *portal = G_Spawn();
        if (!portal) return;
        view.camera = portal;
        view.entID = id;
        view.fActive = qtrue;
        ++ent->client->pers.mvCount;
        portal->classname = "misc_portal_surface";
        portal->r.svFlags = SVF_PORTAL | SVF_SINGLECLIENT;
        portal->r.singleClient = ent->s.number;
        portal->s.eType = ET_PORTAL;
        portal->target_ent = &g_entities[id];
        portal->TargetFlag = id;
        portal->tagParent = ent;
        VectorClear(portal->r.mins);
        VectorClear(portal->r.maxs);
        G_SetOrigin(portal, ent->s.origin);
        VectorCopy(portal->target_ent->r.currentOrigin, portal->s.origin2);
        trap_LinkEntity(portal);
        G_smvUpdateClientCSList(ent);
        return;
    }
}

qboolean G_smvLocateEntityInMVList(gentity_t *ent, int id, qboolean remove) {
    if (!ent || !ent->client || !parazit::MultiViewSlotAllowed(id, level.maxclients)) return qfalse;
    for (auto &view : ent->client->pers.mv) {
        if (view.fActive && view.entID == id) {
            if (remove) G_smvRemoveEntityInMVList(ent, &view);
            return qtrue;
        }
    }
    return qfalse;
}

void G_smvRemoveEntityInMVList(gentity_t *ent, mview_t *view) {
    if (!ent || !ent->client || !view || !view->fActive) return;
    auto *portal = view->camera;
    view->entID = -1;
    view->fActive = qfalse;
    view->camera = nullptr;
    if (ent->client->pers.mvCount > 0) --ent->client->pers.mvCount;
    if (portal && portal->inuse && portal->tagParent == ent) G_FreeEntity(portal);
    G_smvUpdateClientCSList(ent);
}

unsigned int G_smvGenerateClientList(gentity_t *ent) {
    unsigned int mask = 0;
    if (ent && ent->client)
        for (const auto &view : ent->client->pers.mv)
            if (view.fActive) mask |= parazit::MultiViewBit(view.entID);
    return mask;
}

void G_smvRegenerateClients(gentity_t *ent, int) {
    // Slot IDs may now refer to other players. Require new explicit selection.
    G_smvClearViews(ent);
    if (ent && ent->client) ent->client->pers.mvReferenceList = 0;
}

void G_smvUpdateClientCSList(gentity_t *ent) {
    if (ent && ent->client)
        ent->client->ps.powerups[PW_MVCLIENTLIST] = static_cast<int>(G_smvGenerateClientList(ent));
}

void G_smvRemoveInvalidClients(gentity_t *ent, int team) {
    if (!ent || !ent->client) return;
    for (auto &view : ent->client->pers.mv) {
        if (!view.fActive) continue;
        if (!G_MultiViewViewerAllowed(ent) || !G_MultiViewTargetAllowed(ent, view.entID) ||
            g_entities[view.entID].client->sess.sessionTeam == team)
            G_smvRemoveEntityInMVList(ent, &view);
    }
}

void G_smvAllRemoveSingleClient(int id) {
    for (int i = 0; i < level.maxclients; ++i)
        if (g_entities[i].client) G_smvLocateEntityInMVList(&g_entities[i], id, qtrue);
}

qboolean G_smvRunCamera(gentity_t *ent) {
    // Do not mistake unrelated map or missile portals for MultiView.
    auto *viewer = ent->tagParent;
    if (!viewer || !viewer->client) return qfalse;
    mview_t *entry = nullptr;
    for (auto &view : viewer->client->pers.mv) {
        if (view.fActive && view.camera == ent) { entry = &view; break; }
    }
    if (!entry) return qfalse;
    const int id = entry->entID;
    if (!G_MultiViewViewerAllowed(viewer) || !G_MultiViewTargetAllowed(viewer, id) ||
        ent->target_ent != &g_entities[id] || ent->TargetFlag != id ||
        ent->r.singleClient != viewer->s.number) {
        G_smvRemoveEntityInMVList(viewer, entry);
        return qtrue;
    }
    // Merge only the authorized viewer's snapshot. The streamlined client
    // does not need the legacy private stats packed into ammo slots.
    G_SetOrigin(ent, viewer->s.origin);
    VectorCopy(ent->target_ent->r.currentOrigin, ent->s.origin2);
    trap_LinkEntity(ent);
    return qtrue;
}
