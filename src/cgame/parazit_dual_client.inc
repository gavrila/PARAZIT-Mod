// PARAZIT 4.2.0 Dual Weapons: client presentation (first-person, third-person,
// spectator, per-hand events/effects). Included once by cg_weapons.cpp after
// the stock static weapon-position/weapon-animation helpers.

namespace {

constexpr float DUAL_HAND_SIDE = 7.2f;
constexpr float DUAL_HAND_FORWARD = 1.6f;
constexpr float DUAL_HAND_DROP = 5.6f;
constexpr float DUAL_RECOIL_DURATION_MS = 95.0f;
constexpr float DUAL_RECOIL_KICK = 1.7f;
constexpr float DUAL_PI = 3.14159265358979323846f;

struct DualClientFx {
    bool init;
    int variant;
    int weapon;
    parazit::dual::SmallTracker tracker;
    int lastFireTime[2];
    int lastReloadBegan;
    int lastFrameSeq;
    int tracerCounter;
    int lastLife;
};

DualClientFx cg_dualFx[MAX_CLIENTS];

DualClientFx &CG_DualFx(int clientNum) {
    return cg_dualFx[clientNum];
}

void CG_DualFxReset(int clientNum, int variant, int weapon) {
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) return;
    DualClientFx &fx = cg_dualFx[clientNum];
    fx.init = true;
    fx.variant = variant;
    fx.weapon = weapon;
    fx.tracker.reset();
    fx.lastFireTime[0] = fx.lastFireTime[1] = -100000;
    fx.lastReloadBegan = -100000;
    fx.lastFrameSeq = -1;
    fx.tracerCounter = 0;
}

weaponInfo_t *CG_DualMediaForFeed(int feedWeapon, int clientNum) {
    if (feedWeapon <= WP_NONE || feedWeapon >= WP_NUM_WEAPONS) return nullptr;
    if (!cg_weapons[feedWeapon].registered) CG_RegisterWeapon(feedWeapon, qfalse);
    weaponInfo_t *media = CG_WeaponMediaForPlayer(feedWeapon, clientNum);
    if (!media && feedWeapon > WP_NONE && feedWeapon < WP_NUM_WEAPONS) media = &cg_weapons[feedWeapon];
    if (!media || !media->weaponModel[W_FP_MODEL].model) return nullptr;
    return media;
}

team_t CG_DualTeamFor(centity_t *cent, const playerState_t *ps) {
    team_t team = TEAM_ALLIES;
    if (ps) {
        team = (team_t)ps->persistant[PERS_TEAM];
    } else if (cent && cent->currentState.clientNum >= 0 && cent->currentState.clientNum < MAX_CLIENTS) {
        team = cgs.clientinfo[cent->currentState.clientNum].team;
    }
    if (team != TEAM_AXIS && team != TEAM_ALLIES) team = TEAM_ALLIES;
    if (cent && cent->currentState.weapon != WP_SATCHEL &&
        (cent->currentState.powerups & (1 << PW_OPS_DISGUISED))) {
        team = (team == TEAM_AXIS) ? TEAM_ALLIES : TEAM_AXIS;
    }
    return team;
}

template <typename ModelT>
qhandle_t CG_DualModelSkin(const ModelT &model, team_t team) {
    if (team == TEAM_AXIS && model.skin[TEAM_AXIS]) return model.skin[TEAM_AXIS];
    if (team == TEAM_ALLIES && model.skin[TEAM_ALLIES]) return model.skin[TEAM_ALLIES];
    return model.skin[0];
}

// Active local predicted dual variants (stats) or remote selected variant
// (CS_PLAYERS). Always validated against the current wire weapon.
int CG_DualVariantForClientImpl(int clientNum, int weapon, parazit::dual::State *stateOut) {
    using namespace parazit::dual;
    if (clientNum < 0 || clientNum >= MAX_CLIENTS || weapon <= WP_NONE || weapon >= WP_NUM_WEAPONS) return 0;
    const int64_t now = static_cast<int64_t>(static_cast<uint32_t>(cg.time));
    if (cg.snap && cg.snap->ps.clientNum == clientNum && cg.predictedPlayerState.clientNum == clientNum &&
        cg.predictedPlayerState.weapon == weapon) {
        Variant dv{};
        State st{};
        if (readStateFromStats(cg.predictedPlayerState.stats, weapon, now, dv, st)) {
            if (stateOut) *stateOut = st;
            return variantId(dv);
        }
        // Local client not currently holding the dual variant (e.g. third person
        // snapshot still shows base weapon before stats): trust server snapshot.
        if (cg.snap->ps.weapon == weapon) {
            if (readStateFromStats(cg.snap->ps.stats, weapon, now, dv, st)) {
                if (stateOut) *stateOut = st;
                return variantId(dv);
            }
        }
    }
    if (!cgs.clientinfo[clientNum].infoValid) return 0;
    const int id = cgs.clientinfo[clientNum].dualVariant;
    if (variantForIdAndWeapon(id, weapon) == Variant::None) return 0;
    return id;
}

bool CG_DualStateForClient(int clientNum, int weapon, parazit::dual::Variant &v, parazit::dual::State &st) {
    using namespace parazit::dual;
    const int id = CG_DualVariantForClientImpl(clientNum, weapon, &st);
    if (id <= 0) return false;
    if (!readStateFromStats((cg.snap && cg.snap->ps.clientNum == clientNum && cg.predictedPlayerState.clientNum == clientNum)
            ? cg.predictedPlayerState.stats : cg.snap->ps.stats, weapon,
            static_cast<int64_t>(static_cast<uint32_t>(cg.time)), v, st)) {
        if (!readStateFromStats(cg.snap->ps.stats, weapon,
                static_cast<int64_t>(static_cast<uint32_t>(cg.time)), v, st)) {
            v = variantFromId(id);
            st = State{};
        }
    }
    return true;
}

void CG_DualWorldHandMuzzle(int clientNum, int hand, vec3_t out) {
    vec3_t forward, right, up;
    if (clientNum == cg.clientNum && !cg.renderingThirdPerson) {
        if (cg.refdef_current) {
            VectorCopy(cg.refdef_current->viewaxis[0], forward);
            VectorCopy(cg.refdef_current->viewaxis[1], right);
            VectorCopy(cg.refdef_current->viewaxis[2], up);
            VectorCopy(cg.refdef_current->vieworg, out);
            VectorMA(out, 19.0f, forward, out);
            VectorMA(out, hand == 0 ? DUAL_HAND_SIDE : -DUAL_HAND_SIDE, right, out);
            VectorMA(out, -DUAL_HAND_DROP + 1.0f, up, out);
            return;
        }
    }
    const bool localThird = (clientNum == cg.clientNum);
    vec3_t origin, angles;
    if (localThird) {
        VectorCopy(cg.predictedPlayerState.origin, origin);
        VectorCopy(cg.predictedPlayerState.viewangles, angles);
        origin[2] += cg.predictedPlayerState.viewheight;
    } else {
        const centity_t &cent = cg_entities[clientNum];
        VectorCopy(cent.lerpOrigin, origin);
        VectorCopy(cent.lerpAngles, angles);
        origin[2] += 40.0f;
    }
    AngleVectors(angles, forward, right, up);
    VectorCopy(origin, out);
    VectorMA(out, 18.0f, forward, out);
    VectorMA(out, hand == 0 ? 5.5f : -5.5f, right, out);
    VectorMA(out, -2.0f, up, out);
}

void CG_DualFlashOnTag(const refEntity_t *gun, const weaponInfo_t *media, qhandle_t flashModel, int renderfx, bool addLight) {
    if (!gun || !media || !flashModel) return;
    refEntity_t flash{};
    flash.reType = RT_MODEL;
    flash.hModel = flashModel;
    flash.renderfx = renderfx;
    vec3_t angles = {0.f, 0.f, static_cast<float>(crandom() * 10.0)};
    AnglesToAxis(angles, flash.axis);
    CG_PositionRotatedEntityOnTag(&flash, gun, "tag_flash");
    trap_R_AddRefEntityToScene(&flash);
    if (addLight && (media->flashDlightColor[0] || media->flashDlightColor[1] || media->flashDlightColor[2])) {
        trap_R_AddLightToScene(flash.origin, 190.0f, 0.85f, media->flashDlightColor[0],
            media->flashDlightColor[1], media->flashDlightColor[2], 0, 0);
    }
}

// Draw one first-person hand assembly (hands + real stock weapon + parts).
// Reuses the stock view media, tags and frames; never uses negative scale.
void CG_DualDrawHandAssembly(const weaponInfo_t *media, team_t team, const vec3_t origin,
                             const vec3_t axis[3], int oldframe, int frame, float backlerp,
                             bool showHands, bool drawFlash, bool firstPerson, bool addParts,
                             const refEntity_t *flashParentOverride, qhandle_t flashModelOverride,
                             centity_t *partCent, refEntity_t *outGun) {
    if (!media || !axis) return;
    const int renderfx = firstPerson ? (RF_DEPTHHACK | RF_FIRST_PERSON | RF_MINLIGHT) : RF_MINLIGHT;
    const int modelIndex = firstPerson ? W_FP_MODEL : W_TP_MODEL;
    const qhandle_t gunModel = media->weaponModel[modelIndex].model;
    if (!gunModel) return;

    refEntity_t hand{};
    refEntity_t gun{};
    bool haveHand = false;
    if (showHands && firstPerson && media->handsModel) {
        hand.reType = RT_MODEL;
        hand.hModel = media->handsModel;
        hand.renderfx = renderfx;
        VectorCopy(origin, hand.origin);
        AxisCopy(axis, hand.axis);
        if (media->scaleFirstPerson) {
            VectorScale(hand.axis[0], media->scaleFirstPerson, hand.axis[0]);
        }
        hand.frame = frame;
        hand.oldframe = oldframe;
        hand.backlerp = backlerp;
        trap_R_AddRefEntityToScene(&hand);
        haveHand = true;
    }

    gun.reType = RT_MODEL;
    gun.hModel = gunModel;
    gun.customSkin = CG_DualModelSkin(media->weaponModel[modelIndex], team);
    gun.renderfx = renderfx;
    if (haveHand) {
        CG_PositionEntityOnTag(&gun, &hand, "tag_weapon", 0, NULL);
    } else {
        VectorCopy(origin, gun.origin);
        AxisCopy(axis, gun.axis);
    }
    gun.frame = 0;
    gun.oldframe = 0;
    gun.backlerp = 0.0f;
    trap_R_AddRefEntityToScene(&gun);
    if (outGun) *outGun = gun;

    if (haveHand && addParts && firstPerson) {
        for (int i = W_PART_1; i < W_MAX_PARTS; ++i) {
            const partModel_t &pm = media->partModels[W_FP_MODEL][i];
            if (!pm.model || !pm.tagName || !pm.tagName[0]) continue;
            refEntity_t part{};
            part.reType = RT_MODEL;
            part.hModel = pm.model;
            part.customSkin = CG_DualModelSkin(pm, team);
            part.renderfx = renderfx;
            CG_PositionEntityOnTag(&part, &hand, pm.tagName, 0, NULL);
            if (!partCent) continue;
            if (!CG_GetPartFramesFromWeap(partCent, &part, &hand, i, const_cast<weaponInfo_t *>(media))) continue;
            trap_R_AddRefEntityToScene(&part);
        }
    }

    if (drawFlash) {
        const qhandle_t fm = flashModelOverride ? flashModelOverride : media->flashModel[modelIndex];
        CG_DualFlashOnTag(flashParentOverride ? flashParentOverride : &gun, media, fm, renderfx, true);
    }
}

} // namespace

// Exported helpers (declared in cg_local.h) --------------------------------

int CG_DualVariantForClientForWeapon(int clientNum, int weapon) {
    return CG_DualVariantForClientImpl(clientNum, weapon, nullptr);
}

// Per-hand event: dedupe (sequence + hand mask) and drive sound/brass/smoke.
void CG_DualFireEvent(centity_t *cent, int eventParm) {
    using namespace parazit::dual;
    if (!cent) return;
    int clientNum = (cent == &cg.predictedPlayerEntity) ? cg.clientNum : cent->currentState.clientNum;
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) return;
    uint16_t seq14 = 0;
    uint8_t mask = 0;
    unpackFireEvent(eventParm, seq14, mask);
    if (!mask) return;

    const int weapon = cent->currentState.weapon;
    const int variantIdNow = CG_DualVariantForClientImpl(clientNum, weapon, nullptr);
    if (variantIdNow <= 0) return;
    const Variant dv = variantFromId(variantIdNow);
    const weapon_t feed = feedWeapon(dv);
    weaponInfo_t *media = CG_DualMediaForFeed(feed, clientNum);
    if (!media) return;

    DualClientFx &fx = CG_DualFx(clientNum);
    const int life = (cg.snap && cg.snap->ps.clientNum == clientNum)
        ? cg.predictedPlayerState.persistant[PERS_SPAWN_COUNT] : 0;
    const int lastShot = (fx.lastFireTime[0] > fx.lastFireTime[1]) ? fx.lastFireTime[0] : fx.lastFireTime[1];
    bool reset = !fx.init || fx.variant != variantIdNow || fx.weapon != weapon ||
        (life != 0 && fx.lastLife != 0 && fx.lastLife != life) ||
        (cent->currentState.eFlags & EF_DEAD) ||
        (fx.tracker.initialized && fx.tracker.last > 64 && seq14 == 1) ||
        (fx.tracker.initialized && seq14 <= fx.tracker.last &&
         static_cast<int>(fx.tracker.last) - static_cast<int>(seq14) < 256 &&
         lastShot > -50000 && cg.time - lastShot > 1200);
    if (reset) {
        CG_DualFxReset(clientNum, variantIdNow, weapon);
        fx.lastLife = life;
    } else if (life != 0) {
        fx.lastLife = life;
    }
    const uint8_t fresh = fx.tracker.accept(seq14, mask);
    if (!fresh) return;

    cent->muzzleFlashTime = cg.time;
    const bool local = (clientNum == cg.clientNum);
    const bool both = (fresh == Both);
    vec3_t muzzleR{}, muzzleL{};
    CG_DualWorldHandMuzzle(clientNum, 0, muzzleR);
    CG_DualWorldHandMuzzle(clientNum, 1, muzzleL);
    for (int hand = 0; hand < 2; ++hand) {
        if (fresh & (1 << hand)) fx.lastFireTime[hand] = cg.time;
    }

    // One stock fire sound per event (both hands mix to a single sound so
    // simultaneous fire never doubles/clips volume).
    int soundCount = 0;
    for (int c = 0; c < 4; ++c) { if (!media->flashSound[c]) break; ++soundCount; }
    if (soundCount > 0) {
        const int pick = rand() % soundCount;
        vec3_t sndOrg;
        if (fresh == Both) {
            VectorAdd(muzzleR, muzzleL, sndOrg);
            VectorScale(sndOrg, 0.5f, sndOrg);
        } else if (fresh & Left) {
            VectorCopy(muzzleL, sndOrg);
        } else {
            VectorCopy(muzzleR, sndOrg);
        }
        trap_S_StartSound(sndOrg, clientNum, CHAN_WEAPON, media->flashSound[pick]);
    }

    const bool launcherVar = isLauncherVariant(dv);
    for (int hand = 0; hand < 2; ++hand) {
        if (!(fresh & (1 << hand))) continue;
        vec3_t org;
        VectorCopy(hand == 0 ? muzzleR : muzzleL, org);
        if (!launcherVar && cg_brassTime.integer > 0 && cent->currentState.weapon == weapon) {
            VectorCopy(org, ejectBrassCasingOrigin);
            CG_MachineGunEjectBrassNew(cent);
        }
        if (hand == 0 || fresh == Both) {
            if (launcherVar || (rand() & 1)) {
                CG_ParticleImpactSmokePuffExtended(cgs.media.smokeParticleShader, org,
                    520, 6, 14, 22, 0.18f, 4.0f);
            }
        }
        if (local && !cg.demoPlayback) {
            // Subtle per-hand camera kick via the shared view recoil channel,
            // scaled by the server-mirrored g_parazitDualRecoil CVAR.
            const int recoilPct = cvars::parazitDualRecoil.ivalue;
            if (launcherVar) CG_DualWeaponFireRecoil(WP_KAR98, recoilPct);
            else CG_DualWeaponFireRecoil(weapon, recoilPct);
        }
    }
}

// Visual tracer origin follows the firing hand (gameplay trace unchanged).
void CG_DualAdjustTracerStart(int sourceEntityNum, vec3_t start) {
    if (sourceEntityNum < 0 || sourceEntityNum >= MAX_CLIENTS) return;
    const int weapon = (sourceEntityNum == cg.clientNum)
        ? cg.predictedPlayerState.weapon
        : cg_entities[sourceEntityNum].currentState.weapon;
    const int variantIdNow = CG_DualVariantForClientImpl(sourceEntityNum, weapon, nullptr);
    if (variantIdNow <= 0 || !cg_dualFx[sourceEntityNum].init) return;
    const int last = (cg_dualFx[sourceEntityNum].lastFireTime[0] > cg_dualFx[sourceEntityNum].lastFireTime[1])
        ? cg_dualFx[sourceEntityNum].lastFireTime[0] : cg_dualFx[sourceEntityNum].lastFireTime[1];
    if (cg.time - last > 400) return;
    int hand = cg_dualFx[sourceEntityNum].tracerCounter & 1;
    cg_dualFx[sourceEntityNum].tracerCounter++;
    vec3_t right;
    if (sourceEntityNum == cg.clientNum && cg.refdef_current) {
        VectorCopy(cg.refdef_current->viewaxis[1], right);
    } else {
        vec3_t angles;
        VectorCopy(cg_entities[sourceEntityNum].lerpAngles, angles);
        AngleVectors(angles, NULL, right, NULL);
    }
    VectorMA(start, hand == 0 ? 4.5f : -4.5f, right, start);
}

// ---------------------------------------------------------------------------
// First-person dual view model
// ---------------------------------------------------------------------------
static void CG_DualPoseHand(bool left, const vec3_t baseOrigin, const vec3_t baseAngles,
                            int handIndex, int clientNum, float reloadPhase,
                            vec3_t outOrigin, vec3_t outAngles, vec3_t outAxis[3]) {
    vec3_t fwd, right, up;
    if (cg.refdef_current) {
        VectorCopy(cg.refdef_current->viewaxis[0], fwd);
        VectorCopy(cg.refdef_current->viewaxis[1], right);
        VectorCopy(cg.refdef_current->viewaxis[2], up);
    } else {
        AngleVectors(cg.refdefViewAngles, fwd, right, up);
    }
    float pitch = baseAngles[PITCH];
    float yaw = baseAngles[YAW] + (left ? 4.2f : -4.2f);
    float roll = baseAngles[ROLL] + (left ? -2.0f : 2.0f);
    float kick = 0.0f, pitchKick = 0.0f;
    const DualClientFx &fx = cg_dualFx[clientNum];
    if (fx.init) {
        const float elapsed = float(cg.time - fx.lastFireTime[handIndex]);
        if (elapsed >= 0.0f && elapsed < DUAL_RECOIL_DURATION_MS) {
            parazit::dual::Pose p{};
            p.offset = {0.0f, 0.0f, 0.0f};
            p.angles = {0.0f, 0.0f, 0.0f};
            const auto rp = parazit::dual::recoil(p, elapsed, DUAL_RECOIL_DURATION_MS, DUAL_RECOIL_KICK);
            kick = rp.offset.x;
            pitchKick = rp.angles.x;
        }
    }
    vec3_t o;
    VectorCopy(baseOrigin, o);
    const float side = left ? -DUAL_HAND_SIDE : DUAL_HAND_SIDE;
    VectorMA(o, DUAL_HAND_FORWARD + kick, fwd, o);
    VectorMA(o, side, right, o);
    VectorMA(o, -DUAL_HAND_DROP, up, o);
    if (reloadPhase >= 0.0f) {
        const float dip = sinf(reloadPhase * DUAL_PI);
        VectorMA(o, -2.6f * dip, fwd, o);
        VectorMA(o, -3.4f * dip, up, o);
        VectorMA(o, (left ? -1.4f : 1.4f) * dip, right, o);
        pitch -= 15.0f * dip;
        roll += (left ? -9.0f : 9.0f) * dip;
    }
    VectorCopy(o, outOrigin);
    outAngles[PITCH] = pitch + pitchKick;
    outAngles[YAW] = yaw;
    outAngles[ROLL] = roll;
    AnglesToAxis(outAngles, outAxis);
}

void CG_DualDrawFirstPerson(playerState_t *ps) {
    using namespace parazit::dual;
    if (!ps || !cg.snap) return;
    if (ps->clientNum != cg.clientNum) return;
    if (ps->pm_type != PM_NORMAL || ps->stats[STAT_HEALTH] <= 0) return;
    if (ps->pm_flags & (PMF_LIMBO | PMF_FOLLOW)) return;
    if (ps->eFlags & (EF_PLAYDEAD | EF_ZOOMING)) return;
    const int64_t now = static_cast<int64_t>(static_cast<uint32_t>(cg.time));
    Variant dv{};
    State st{};
    if (!readStateFromStats(ps->stats, ps->weapon, now, dv, st)) return;
    const weapon_t feed = feedWeapon(dv);
    weaponInfo_t *media = CG_DualMediaForFeed(feed, ps->clientNum);
    if (!media) return;
    const team_t team = CG_DualTeamFor(&cg.predictedPlayerEntity, ps);

    const Profile prof = profileFor(dv, cgs.clientinfo[ps->clientNum].skill,
        cvars::parazitDualAmmo.ivalue, cvars::parazitDualReload.ivalue);
    float reloadPhase = -1.0f;
    if (st.reloading && prof.reloadMs > 0) {
        int remaining = static_cast<int>(st.reloadEnds - now);
        if (remaining < 0) remaining = 0;
        if (remaining > prof.reloadMs) remaining = prof.reloadMs;
        reloadPhase = float(prof.reloadMs - remaining) / float(prof.reloadMs);
    }

    vec3_t origin, angles;
    CG_CalculateWeaponPosition(origin, angles);
    const float fovOffset = (cg_fov.integer > 90) ? -0.2f * (cg_fov.integer - 90) : 0.0f;
    vec3_t fwd, right, up;
    if (cg.refdef_current) {
        VectorCopy(cg.refdef_current->viewaxis[0], fwd);
        VectorCopy(cg.refdef_current->viewaxis[1], right);
        VectorCopy(cg.refdef_current->viewaxis[2], up);
        VectorMA(origin, cg_gun_x.value, fwd, origin);
        VectorMA(origin, cg_gun_y.value, right, origin);
        VectorMA(origin, cg_gun_z.value + fovOffset, up, origin);
    }

    int oldframe = 0, frame = 0;
    float backlerp = 0.0f;
    if (cg_gun_frame.integer) {
        oldframe = frame = cg_gun_frame.integer;
        backlerp = 0.0f;
    } else {
        CG_WeaponAnimation(ps, media, &oldframe, &frame, &backlerp);
    }
    const bool showHands = cg_parazitDualHands.integer != 0 && media->handsModel != 0;
    const DualClientFx &fx = cg_dualFx[ps->clientNum];
    for (int hand = 0; hand < 2; ++hand) {
        const bool left = (hand == 1);
        vec3_t hOrigin, hAngles, hAxis[3];
        CG_DualPoseHand(left, origin, angles, hand, ps->clientNum, reloadPhase, hOrigin, hAngles, hAxis);
        const bool flash = fx.init && (cg.time - fx.lastFireTime[hand] < MUZZLE_FLASH_TIME);
        CG_DualDrawHandAssembly(media, team, hOrigin, hAxis, oldframe, frame, backlerp,
            showHands, flash, true, true, nullptr, 0, &cg.predictedPlayerEntity, nullptr);
    }
}

// Spectator first-person approximation for a followed remote dual player.
void CG_DualAddSpectatorViewWeapon(const centity_t &target, const refdef_t &view) {
    using namespace parazit::dual;
    const int clientNum = target.currentState.clientNum;
    const int weapon = target.currentState.weapon;
    const int id = CG_DualVariantForClientForWeapon(clientNum, weapon);
    if (id <= 0) return;
    const Variant dv = variantFromId(id);
    weaponInfo_t *media = CG_DualMediaForFeed(feedWeapon(dv), clientNum);
    if (!media) return;
    const team_t team = CG_DualTeamFor(const_cast<centity_t *>(&target), nullptr);
    const bool showHands = cg_parazitDualHands.integer != 0 && media->handsModel != 0;
    int animIndex = (target.currentState.eFlags & EF_FIRING) ? WEAP_ATTACK1 : WEAP_IDLE1;
    if (media->weapAnimations[animIndex].numFrames <= 0) animIndex = WEAP_IDLE1;
    const animation_t &animation = media->weapAnimations[animIndex];
    const int frame = animation.numFrames > 0 ? animation.firstFrame : 0;
    const DualClientFx &fx = cg_dualFx[clientNum];
    for (int hand = 0; hand < 2; ++hand) {
        const bool left = (hand == 1);
        vec3_t o, a, ax[3];
        VectorCopy(view.vieworg, o);
        VectorMA(o, DUAL_HAND_FORWARD, view.viewaxis[0], o);
        VectorMA(o, (left ? -DUAL_HAND_SIDE : DUAL_HAND_SIDE), view.viewaxis[1], o);
        VectorMA(o, -DUAL_HAND_DROP, view.viewaxis[2], o);
        VectorCopy(view.viewaxis[0], ax[0]);
        VectorCopy(view.viewaxis[1], ax[1]);
        VectorCopy(view.viewaxis[2], ax[2]);
        RotatePointAroundVector(ax[0], view.viewaxis[2], view.viewaxis[0], left ? 4.2f : -4.2f);
        CrossProduct(ax[2], ax[0], ax[1]);
        if (VectorNormalize(ax[1]) < 0.1f) AxisCopy(view.viewaxis, ax);
        const bool flash = fx.init && (cg.time - fx.lastFireTime[hand] < MUZZLE_FLASH_TIME);
        CG_DualDrawHandAssembly(media, team, o, ax, frame, frame, 0.0f,
            showHands, flash, true, false, nullptr, 0, nullptr, nullptr);
    }
}

// ---------------------------------------------------------------------------
// Third-person dual weapons: both real weapon models on player tags.
// ---------------------------------------------------------------------------
void CG_DualAddThirdPersonWeapons(centity_t *cent, refEntity_t *parent, weaponInfo_t *media,
                                  int variantIdNow, refEntity_t *rightGunOut) {
    if (!cent || !parent || !media) return;
    const parazit::dual::Variant dv = parazit::dual::variantFromId(variantIdNow);
    if (dv == parazit::dual::Variant::None) return;
    const team_t team = CG_DualTeamFor(cent, nullptr);
    const int modelIndex = W_TP_MODEL;
    const qhandle_t gunModel = media->weaponModel[modelIndex].model;
    if (!gunModel) return;

    refEntity_t gunR{}, gunL{};
    gunR.reType = RT_MODEL;
    gunR.hModel = gunModel;
    gunR.customSkin = CG_DualModelSkin(media->weaponModel[modelIndex], team);
    gunR.renderfx = parent->renderfx | RF_MINLIGHT;
    CG_PositionEntityOnTag(&gunR, parent, "tag_weapon", 0, NULL);
    CG_AddWeaponWithPowerups(&gunR, cent->currentState.powerups, NULL, cent);
    if (rightGunOut) *rightGunOut = gunR;

    gunL = gunR;
    CG_PositionEntityOnTag(&gunL, parent, "tag_weapon2", 0, NULL);
    CG_AddWeaponWithPowerups(&gunL, cent->currentState.powerups, NULL, cent);
    refEntity_t *gunLptr = &gunL;

    // Launcher attachments (holder + grenade) on both rifles, matching the
    // stock WP_GPG40/WP_M7 third-person attachment chain.
    if (parazit::dual::isLauncherVariant(dv) && media->modModels[1]) {
        refEntity_t holderR{}, holderL{};
        holderR.reType = RT_MODEL;
        holderR.hModel = media->modModels[1];
        holderR.renderfx = gunR.renderfx;
        CG_PositionEntityOnTag(&holderR, &gunR, "tag_flash", 0, NULL);
        trap_R_AddRefEntityToScene(&holderR);
        if (dv == parazit::dual::Variant::CarbineGrenade && media->missileModel) {
            refEntity_t proj{};
            proj.reType = RT_MODEL;
            proj.hModel = media->missileModel;
            proj.renderfx = gunR.renderfx;
            CG_PositionEntityOnTag(&proj, &holderR, "tag_prj", 0, NULL);
            trap_R_AddRefEntityToScene(&proj);
        }
        holderL = holderR;
        CG_PositionEntityOnTag(&holderL, gunLptr, "tag_flash", 0, NULL);
        trap_R_AddRefEntityToScene(&holderL);
        if (dv == parazit::dual::Variant::CarbineGrenade && media->missileModel) {
            refEntity_t proj{};
            proj.reType = RT_MODEL;
            proj.hModel = media->missileModel;
            proj.renderfx = gunR.renderfx;
            CG_PositionEntityOnTag(&proj, &holderL, "tag_prj", 0, NULL);
            trap_R_AddRefEntityToScene(&proj);
        }
    }

    // Per-hand muzzle flashes for third-person / remote / local third person.
    const int clientNum = cent->currentState.clientNum;
    const DualClientFx &fx = (clientNum >= 0 && clientNum < MAX_CLIENTS) ? cg_dualFx[clientNum] : cg_dualFx[0];
    const bool rightFlash = fx.init && (cg.time - fx.lastFireTime[0] < MUZZLE_FLASH_TIME);
    const bool leftFlash = fx.init && (cg.time - fx.lastFireTime[1] < MUZZLE_FLASH_TIME);
    if (rightFlash) CG_DualFlashOnTag(&gunR, media, media->flashModel[W_TP_MODEL], gunR.renderfx, true);
    if (leftFlash) CG_DualFlashOnTag(&gunL, media, media->flashModel[W_TP_MODEL], gunL.renderfx, true);
}

void CG_DualResetAll(void) {
    memset(cg_dualFx, 0, sizeof(cg_dualFx));
}
