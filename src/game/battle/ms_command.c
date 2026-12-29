/* tu_198 0x1d00d8-0x1d2170: low; ~Ms (config/tu_map.tsv) */
/* Carries out a battle command when its turn comes. MsParseCommand, called by MsCommandCueProcess, picks its motions,
 * camera and effect number and handles escape, party switch, weapon and armor change, summon and dismissal. The rest
 * exchanges party members, brings in an aeon and later restores the party. It also chooses between the full and the
 * short aeon effect, the underwater effect and the language versions, and sorts the command menus. */
#include "common.h"
#include "ffx/battle_ids.h"
#include "ms_load.h"
#include "ms_move.h"
#include "ffx/battle_core_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"

/* Motion selectors in the PAL action table (file 10070). Many different
 * commands reuse each animation, including monster-only sequences. */
enum {
    MOTION_ATTACK = 1, MOTION_ITEM = 2, MOTION_CAST = 3, MOTION_SKILL = 4,
    MOTION_STEAL = 14, MOTION_MUG = 15, MOTION_SUMMON = 17,
    MOTION_AEON_DEATH = 22, MOTION_STATUS_ATTACK = 23, MOTION_BREAK = 24,
    MOTION_GRENADE = 28, MOTION_DELTA_ATTACK = 29, MOTION_QUICK_HIT = 30
};

enum { SUMMON_ENTER, SUMMON_DISMISS, SUMMON_DEATH };

int MsInsertChrCommand(int id, int target, int mode);
void MsExchangeParty(void);
float MsPointLen2D(float *a, float *b);

extern int MsCheckCommand3029(u16 *);
extern int MsSetSaveCommandUse(int, int, int);
extern int MsLimitCommandProcess(int, BtlChr *, BattleCommand *, int);
extern void MsCheckChrNear(int, BtlChr *);
extern void MsSetMotionAttackWait(int);
extern int MsEffectRead(int, int);
extern void MsSetMotionReturn(int);
extern void MsWeaponReadSet(BtlChr *, int, int);
extern int MsCalcEscape(int, BtlChr *);
extern float MsGetEscapeDir(int);
extern void MsEscapeAll(void);
extern void MsExchangeSummon(int, int);
extern s32 MsInsertScriptCommand(int, int, int);

#ifdef FFX_TARGET_SEP28
extern char g_MsParseCommandFmt[], g_MsParseCameraFmt[];
#endif

int MsParseCommand(BattleCommand *ent)
{
    int cmd_id;
    int show_title;
    int use_mp;
    int commandType;
    int idx;
    int mot;
    int req_mcam;
    int camera;
    int cameraArg;
    int itemCamera;
    int itemEndCamera;
    int skillCamera;
    int skillEndCamera;
    int countParticipation;
    int moveActors;
#ifdef FFX_TARGET_JP
    enum { mot_atk = 2 };
#else
    int mot_atk;
    int doubleAttackDistance;
#endif
    int do_act = -1;
    int id = ent->id;
    BattleActionData *cmd;
    BtlChr *c;
    BtlChr *wsp;
    int castCamera;
    int castEndCamera;
    int target_dir;
    int i;
    int eff_num;
    u16 cmd_u16;

    idx = ent->actionIndex;
    moveActors = 1;
    countParticipation = -1;
    cmd = MsGetCommand(id, 1, -1, &ent->actions[idx], &cmd_id);
    c = MsGetChr(id);

    show_title = -1;
    {
        u16 c16 = cmd_id;
        btl.effectTitle = cmd_id;
        btl.parsedCommandId = cmd_id;
        use_mp = -1;
        commandType = 0;
        mot = -1;
#ifndef FFX_BTL_LEGACY
        mot_atk = 2;
#endif
        req_mcam = 0;
#ifndef FFX_TARGET_JP
        doubleAttackDistance = 0;
#ifdef FFX_BTL_LEGACY
        mot_atk = 2;
#endif
#endif
        camera = 0xFFFF;
        cameraArg = 0xFFFF;

        btl.suppressInputCue = (cmd->flags >> 29) & 1;
        btl.musicLowered = (cmd->flags >> 30) & 1;
        c->hitEffectOn = moveActors;
        c->hitSoundOn = moveActors;
        c->currentCommandId = c16;
        c->soundHitCount = countParticipation;
    }
    c->params.actionsTaken = MsCheckRange(c->params.actionsTaken + 1, 1, 0xFF);
    c->nearMotion = 0;
    c->deferEffectCamera = (cmd->targeting >> 14) & 1;
    c->magicLevel = MsCommandKindMode(id, cmd);

    if (idx == 0) {
        c->params.doublecast = MsCheckCommand3029(ent->actions[0].commandIds);
    }
#ifndef FFX_TARGET_JP
    if (c->params.doublecast != 0) {
        btl.doublecastActions++;
    }
#endif
    if (c->flags & BTL_CHR_FIXED_IN_ACTION) {
        MsSetBtlChrWeight(id, -1);
    }

    if (MsGetRamChrMonster(id) != 0) {
        itemCamera = 0x2E;
        castCamera = 0x2C;
        castEndCamera = 0x2D;
        itemEndCamera = 0x2F;
        skillCamera = 0x85;
        skillEndCamera = 0x86;
    } else {
        if (MsGetRamChrSummon(id) != 0) {
            castCamera = 0x78;
            castEndCamera = 0x79;
            skillCamera = 0x7A;
            skillEndCamera = 0x7B;
        } else {
            skillCamera = 0x3B;
            castCamera = 0x1B;
            skillEndCamera = 0x3C;
            castEndCamera = 0x34;
        }
        itemCamera = 0x32;
        itemEndCamera = 0x33;
    }

    wsp = MsGetWeaponSpecial(id, 0);
    if (wsp != 0) {
        wsp->targets = c->targets;
    }
    if (c->actionKind == BTL_ACTION_SUMMON) {
        target_dir = 0;
        castCamera = 0xFFFF;
        castEndCamera = 0x89;
    } else {
        target_dir = c->targets;
    }
    btl.touchIgnoredChrs = c->targets;
    if (btl.musicLowered != 0) {
        MsMusicVolume(0x65, 0x1E);
    }
    MsSetTargetDir(id, target_dir);
    if ((cmd->flags >> 22) & 1) {
        c->params.dieAfterAction = 1;
    }
    if (!((cmd->flags >> BTL_ACTION_CAST_EFFECT) & 1)) {
        c->castEffectOn = 0;
    }
    for (i = 0; i < 4; i++) {
        /* The reset also covers the motion padding and both camera arguments. */
        c->presentation.motion[i] = 0xFF;
        c->presentation.camera[i] = 0xFFFF;
    }
    eff_num = MsGetMagicEffNum(id, cmd_id, cmd);
    MsSetSaveCommandUse(id, cmd_id, 1);
#ifdef FFX_TARGET_SEP28
    {
#if defined(_R5900) || defined(__R5900__)
        /* Without a1 the switch key is reloaded with lhu instead of andi in the delay slot. */
        register int command __asm__("$5") = cmd_id;
#else
        int command = cmd_id;
#endif
        cmd_u16 = command;
        printf(g_MsParseCommandFmt, command, btl.touchIgnoredChrs);
    }
#else
    cmd_u16 = cmd_id;
#endif
    switch (cmd_u16) {
    case BTL_CMD_PROVOKE:
        MsSetVoiceCheck(id, 0xD, 1, 0, 0);
        break;
    case BTL_CMD_THREATEN:
        MsSetVoiceCheck(id, 0xE, 1, 0, 0);
        break;
    }
    MsLimitCommandProcess(id, c, ent, idx);

    switch (cmd->motionType) {
#ifndef FFX_TARGET_JP
    case MOTION_QUICK_HIT:
        doubleAttackDistance = 1;
        mot_atk = 0x50;
        /* fallthrough */
#endif
    case MOTION_ATTACK:
        MsCheckChrNear(id, c);
        commandType = 1;
        if (MsGetRamChrMonster(id) == 0) {
            camera = id + 0x7B;
            if (id <= BTL_YOJIMBO) {
                camera = id + 0x1D;
            }
            cameraArg = 0x1A;
        } else {
            camera = 0x31;
            cameraArg = 0x1A;
        }
        if (c->flags & BTL_CHR_NO_ACTION_MOTION) {
            do_act = 0;
            c->presentation.motion[0] = mot_atk;
            c->presentation.camera[BTL_CAMERA_FIRST] = camera;
            show_title = 0;
            c->presentation.camera[BTL_CAMERA_FIRST_ARG] = cameraArg;
            MsSetMotionAttackWait(id);
        } else {
            req_mcam = 1;
            mot = mot_atk;
        }
        break;
    case MOTION_STATUS_ATTACK:
        MsCheckChrNear(id, c);
        do_act = 0;
        c->presentation.camera[0] = skillCamera;
        c->presentation.motion[0] = 0xA;
        c->presentation.camera[1] = skillEndCamera;
        c->presentation.motion[1] = 2;
        commandType = 3;
        show_title = 0;
        use_mp = 0;
        moveActors = 0;
        MsEffectRead(id, eff_num);
        break;
    case MOTION_BREAK:
        MsCheckChrNear(id, c);
        do_act = 0;
        c->presentation.camera[0] = skillCamera;
        c->presentation.motion[0] = 0xA;
        c->presentation.camera[1] = skillEndCamera;
        c->presentation.motion[1] = 0x42;
        commandType = 3;
        show_title = 0;
        use_mp = 0;
        moveActors = 0;
        MsEffectRead(id, eff_num);
        break;
    case 5:
        c->presentation.motion[0] = 0x13;
        c->presentation.camera[0] = 0x37;
        do_act = 0;
        show_title = 0;
        MsSetMotionReturn(id);
        break;
    case 6:
        c->presentation.motion[0] = 0x14;
        c->presentation.camera[0] = 0x38;
        do_act = 0;
        show_title = 0;
        MsSetMotionReturn(id);
        break;
    case 7:
        c->presentation.motion[0] = 0x15;
        c->presentation.camera[0] = 0x39;
        do_act = 0;
        show_title = 0;
        MsSetMotionReturn(id);
        break;
    case 8:
        c->presentation.motion[0] = 0x16;
        c->presentation.camera[0] = 0x3A;
        do_act = 0;
        show_title = 0;
        MsSetMotionReturn(id);
        break;
    case 18:
        c->presentation.motion[0] = 0x17;
        c->presentation.camera[0] = 0x7E;
        do_act = 0;
        show_title = 0;
        MsSetMotionReturn(id);
        break;
    case 19:
        c->presentation.motion[0] = 0x18;
        c->presentation.camera[0] = 0x7F;
        do_act = 0;
        show_title = 0;
        MsSetMotionReturn(id);
        break;
    case 20:
        c->presentation.motion[0] = 0x19;
        c->presentation.camera[0] = 0x80;
        do_act = 0;
        show_title = 0;
        MsSetMotionReturn(id);
        break;
    case 21:
        c->presentation.motion[0] = 0x1A;
        c->presentation.camera[0] = 0x81;
        do_act = 0;
        show_title = 0;
        MsSetMotionReturn(id);
        break;
    case MOTION_STEAL:
        req_mcam = 1;
        commandType = 1;
        mot = BTL_MOTION_STEAL;
        camera = 0x40;
        break;
    case MOTION_MUG:
        req_mcam = 1;
        commandType = 1;
        mot = BTL_MOTION_MUG;
        camera = 0x41;
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        c->presentation.motion[0] = cmd->motionType + 0x14;
        c->presentation.camera[0] = castCamera;
        show_title = 0;
        do_act = 0;
        commandType = 2;
        use_mp = 0;
        c->presentation.motion[1] = cmd->motionType + 0x19;
        c->presentation.camera[1] = castEndCamera;
        MsEffectRead(id, eff_num);
        break;
    case 25:
    case 26:
    case 27:
        c->presentation.motion[0] = cmd->motionType + 0x2B;
        c->presentation.camera[0] = castCamera;
        do_act = 0;
        show_title = 0;
        use_mp = 0;
        commandType = 2;
        c->presentation.motion[1] = cmd->motionType + 0x2E;
        c->presentation.camera[1] = castEndCamera;
        MsEffectRead(id, eff_num);
        break;
    case MOTION_GRENADE:
        c->presentation.camera[0] = itemCamera;
        do_act = 0;
        c->presentation.motion[0] = 0xFF;
        c->presentation.camera[1] = itemEndCamera;
        c->presentation.motion[1] = 0x22;
        show_title = 0;
        commandType = 2;
        MsEffectRead(id, eff_num);
        break;
    case MOTION_ITEM:
        c->presentation.camera[0] = itemCamera;
        do_act = 0;
        c->presentation.motion[0] = 6;
        c->presentation.camera[1] = itemEndCamera;
        c->presentation.motion[1] = 7;
        show_title = 0;
        commandType = 2;
        MsEffectRead(id, eff_num);
        break;
    case MOTION_CAST:
        c->presentation.motion[0] = 4;
        c->presentation.motion[1] = 5;
        c->presentation.camera[0] = castCamera;
        c->presentation.camera[1] = castEndCamera;
        do_act = 0;
        show_title = 0;
        use_mp = 0;
        commandType = 2;
        MsEffectRead(id, eff_num);
        break;
    case MOTION_SUMMON:
        c->presentation.camera[0] = castCamera;
        c->presentation.camera[1] = castEndCamera;
        commandType = 2;
        do_act = 0;
        show_title = 0;
        use_mp = 0;
        MsEffectRead(id, eff_num);
        break;
    case 16:
        c->presentation.motion[0] = 0x2A;
        c->presentation.motion[1] = 0x2B;
        c->presentation.camera[0] = castCamera;
        c->presentation.camera[1] = castEndCamera;
        do_act = 0;
        show_title = 0;
        use_mp = 0;
        commandType = 2;
        MsEffectRead(id, eff_num);
        break;
    case MOTION_DELTA_ATTACK:
        c->presentation.motion[0] = 0x4C;
        c->presentation.motion[1] = 0x4D;
        c->presentation.camera[0] = castCamera;
        c->presentation.camera[1] = castEndCamera;
        do_act = 0;
        show_title = 0;
        use_mp = 0;
        commandType = 2;
        MsEffectRead(id, eff_num);
        break;
    case MOTION_SKILL:
        c->presentation.camera[0] = skillCamera;
        do_act = 0;
        c->presentation.motion[0] = 0xA;
        c->presentation.camera[1] = skillEndCamera;
        c->presentation.motion[1] = 0xB;
        commandType = 2;
        show_title = 0;
        use_mp = 0;
        MsEffectRead(id, eff_num);
        break;
    case MOTION_AEON_DEATH:
        c->specialWeaponMotionPending = 1;
        c->presentation.motion[0] = 0x4B;
        c->presentation.motion[1] = 0x2B;
        c->presentation.camera[0] = castCamera;
        c->presentation.camera[1] = castEndCamera;
        do_act = 0;
        show_title = 0;
        use_mp = 0;
        commandType = 2;
        MsEffectRead(id, eff_num);
        break;
    default:
        switch (cmd_u16) {
        case BTL_CMD_BOOST:
            c->presentation.motion[0] = 0x4A;
            c->presentation.camera[0] = 0x47;
            do_act = 0;
            show_title = 0;
            MsSetMotionReturn(id);
            break;
        case BTL_CMD_DEFEND:
        case BTL_CMD_SENTINEL:
        case BTL_CMD_SHIELD:
            c->presentation.motion[0] = 0x35;
            c->presentation.camera[0] = 0x77;
            do_act = 0;
            show_title = 0;
            MsSetMotionReturn(id);
            break;
        case BTL_CMD_GUARD:
            c->presentation.motion[0] = 0x3E;
            c->presentation.camera[0] = 0x7D;
            do_act = 0;
            show_title = 0;
            MsSetMotionReturn(id);
            break;
        case BTL_CMD_WEAPON:
            c->presentation.motion[0] = 0x2E;
            c->presentation.camera[0] = 0x82;
            c->presentation.motion[1] = 0x2F;
            do_act = 0;
            show_title = 0;
            MsWeaponReadSet(c, 0, ent->actions[idx].commandIds[1]);
            break;
        case BTL_CMD_ARMOR:
            c->presentation.motion[0] = 0x2E;
            c->presentation.camera[0] = 0x82;
            c->presentation.motion[1] = 0x2F;
            do_act = 0;
            show_title = 0;
            MsWeaponReadSet(c, 1, ent->actions[idx].commandIds[1]);
            break;
        case BTL_CMD_ESCAPE:
            if (MsCalcEscape(id, c) != 0) {
                MsLimitTypeEscapeCheck(id, c);
                mot = 0x11;
                c->directionChangeFlag = 0;
                req_mcam = 1;
                camera = 0x35;
                c->targetDirection = MsGetEscapeDir(id);
                c->params.statusFlags &= ~(1 << BTL_ST_POISON);
                c->actionKind = BTL_ACTION_ESCAPE;
            } else {
                mot = 0x37;
                req_mcam = 1;
                camera = 0x35;
            }
            break;
        case BTL_CMD_FLEE:
            req_mcam = 1;
            btl.ending.bytes.checkPartyPosition = 1;
            do_act = 0;
            c->actionKind = BTL_ACTION_FLEE;
            camera = 0x35;
            c->params.statusFlags &= ~(1 << BTL_ST_POISON);
            MsEscapeAll();
            MsSetVoiceCheck(id, 0xF, 1, 0, 0);
            break;
        case BTL_CMD_SWITCH:
            countParticipation = 0;
            cmd_u16 = ent->actions[idx].commandIds[1];
            do_act = 0;
            req_mcam = 1;
            btl.ending.bytes.checkPartyPosition = 1;
            c->actionKind = BTL_ACTION_SWITCH;
            MsExchangeChr(id, cmd_u16, 0, 0);
            camera = 0x36;
            MsSetVoiceCheck(cmd_u16, 0xB, 1, 0, 0);
            break;
        case BTL_CMD_MAGUS_SISTERS:
            do_act = 0;
            btl.commandEndPending = 0;
            MsExchangeSummon(id, BTL_MAGUS_FIRST);
            use_mp = 0;
            req_mcam = 1;
            msSetEndDir(c);
            break;
        case BTL_CMD_SUMMON:
        case BTL_CMD_GRAND_SUMMON:
            cmd_u16 = ent->actions[idx].commandIds[1];
            do_act = 0;
            btl.commandEndPending = 0;
            use_mp = 0;
            MsExchangeSummon(id, cmd_u16);
            req_mcam = 1;
            msSetEndDir(c);
            break;
        case BTL_CMD_DISMISS:
        case BTL_CMD_DISMISS_ALT:
            do_act = 0;
            req_mcam = 1;
            MsInsertChrCommand(MsCheckMegas(id), id, SUMMON_DISMISS);
            break;
        case BTL_CMD_COMBINE_POWERS:
            MsInsertScriptCommand(BTL_MAGUS_FIRST, id, BTL_CMD_DELTA_ATTACK);
            break;
        }
        break;
    }

    c->moveActors = moveActors;
    c->commandType = commandType;
    if (commandType == 2 && (c->shown == 0 || c->condition.bytes.stone != 0)) {
        c->presentation.motion[0] = 0xFF;
        c->presentation.motion[1] = 0xFF;
    }
    if (do_act != 0) {
        MsActionRequest(id, BTL_NO_ACTOR, BTL_EVENT_START_MOTION, 0, BTL_REQUEST_SCRIPT_ONLY, 0);
        MsPopBtlPos(c);
    }
    if (use_mp != 0) {
        MsUseChrMpLimit(id);
    }
    if (show_title != 0) {
        MsMenuOpenTitleWindow(cmd_id, 0x3C);
    }
#ifndef FFX_TARGET_JP
    c->nextDoubleAttackDistance = doubleAttackDistance;
#endif
    if (mot >= 0) {
        c->attackMotionType = 0;
        MsResetChrPos(id, c);
        MsSetMotion(id, mot, 1, 1, 1, 0, 0);
    }
#ifndef FFX_TARGET_JP
    c->nextDoubleAttackDistance = 0;
#endif
    MsAtelRequestCamera(0, id, 0x3D, 0xFFFF, 0, 1, 0, 0);
    if (req_mcam != 0) {
#ifdef FFX_TARGET_SEP28
        if (btl.debugTrace != 0) {
            printf(g_MsParseCameraFmt, c->id, c->currentCommandId, camera, cameraArg);
        }
#endif
        MsAtelRequestMagicCamera(0, id, c->currentCommandId, camera, cameraArg, 0, 1, 0, 0);
    }
    if (countParticipation != 0 && id < 8) {
        btlgetdata.participated[id] = 1;
    }
    return (s8)c->actionPending;
}

int MsCheckCommand3029(u16 *p) {
    int r = 0;
    int i;
    u16 *q;
    if (p != 0) {
        for (i = 0; i < 2; i++) {
            q = p + i;
            if (*q == BTL_CMD_DOUBLECAST) {
                r = 1;
                break;
            }
        }
    }
    return r;
}

void MsCheckChrNear(int id, BtlChr *c) {
    if (c->nearMotionSet != 0) {
        c->nearMotion = c->nearMotionSet;
    } else {
        c->nearMotion = MsCheckTargetsNear(id, c, c->targets);
    }
}

/* One dismissal command covers all three sisters. */
int MsCheckMegas(int x) {
    if (x == BTL_SANDY || x == BTL_MINDY) {
        x = BTL_CINDY;
    }
    return x;
}


#ifdef FFX_TARGET_SEP28
extern char g_MsPartyChangeFmt[];
#endif

/* A positive mode brings in a summon,
 * a negative mode restores the member replaced by that summon. */
int MsExchangeChr(int outgoing, int incoming, int mode, int inputState)
{
    BtlChr *ca = MsGetChr(outgoing);
    BtlChr *cb = MsGetChr(incoming);
    int i;

    if (outgoing != BTL_NO_ACTOR && ca->inUse != 0) {
#ifndef FFX_TARGET_JP
        ca->returnPosition.formation = ca->movePosition.formation;
        ca->returnPosition.kind = ca->movePosition.kind;
        ca->returnPosition.index = ca->movePosition.index;
#endif
        if (ca->condition.bytes.escaped == 0) {
            ca->participation.bytes.active = 0;
            ca->switchedOut = 1;
            ca->directionChangeFlag = 0;
            MsProvOff(outgoing);
            MsThreatOff(outgoing, ca);
            MsCleanInputCue(outgoing, 1);
#ifdef FFX_TARGET_JP
            ca->returnPosition.formation = ca->movePosition.formation;
            ca->returnPosition.kind = ca->movePosition.kind;
            ca->returnPosition.index = ca->movePosition.index;
#endif
            if (mode > 0) {
                ca->participation.bytes.awayForSummon = 1;
                ca->f1A = 1;
                MsSetBtlChrWeight(outgoing, -1);
                btl.summoner = incoming;
                btl.exchangedForSummonId = outgoing;
                ca->battlePosition.formation = cb->battlePosition.formation;
                ca->battlePosition.kind = 12;
                ca->battlePosition.index = incoming;
                MsSetDirThetaMode(ca);
                if (incoming != BTL_NO_ACTOR) {
                    ca->battleDirections[BTL_FACING_SUMMON] = cb->battleDirections[cb->battleDirectionIndex];
                }
                MsSetMotion(outgoing, 3, 1, 1, 1, 0, 0);
            } else {
                ca->dying = 0;
                ca->battlePosition.kind += BTL_POS_ESCAPE_DELTA;
                MsSetMotion(outgoing, 0x12, 1, 1, 1, 0, 0);
            }
            MsPushBtlPos(ca);
        }
        MsEffectWeaponFree(outgoing);
        MsSEPchrClear(ca, 1);
        for (i = 0; i < BTL_MAIN_PARTY; i++) {
            if (btl.activeParty[i] == outgoing) {
                btl.activeParty[i] = incoming;
                break;
            }
        }
        for (i = 0; i < 17; i++) {
            if (btl.reserves[i] == incoming) {
                btl.reserves[i] = outgoing;
                break;
            }
        }
    } else {
        ca = 0;
    }

#ifdef FFX_TARGET_SEP28
    if (btl.debugTrace != 0) {
        printf(g_MsPartyChangeFmt, outgoing, incoming, cb->inUse);
    }
#endif
    if (incoming != BTL_NO_ACTOR && cb->inUse != 0) {
        s32 modelId = cb->modelId;
        s32 motionGroup = cb->motionGroupId;
        int cue_type;
        if (cb->condition.bytes.escaped != 0) {
            cue_type = ATTACH_ESCAPED_PLAYER;
#ifndef FFX_TARGET_JP
            MsPushBtlPos(cb);
#endif
        } else {
            if (mode <= 0 && ca != 0) {
                cb->battlePosition.formation = ca->returnPosition.formation;
                cb->battlePosition.kind = ca->returnPosition.kind;
                cb->battlePosition.index = ca->returnPosition.index;
                cb->distance = ca->distance;
                cb->battleDirections[0] = ca->battleDirections[0];
                cb->battleDirections[1] = ca->battleDirections[1];
                cb->centerChrFlag = ca->centerChrFlag;
                cb->params.ctb = 0;
            }
            MsPushBtlPos(cb);
            cb->switchedOut = 0;
            cb->participation.bytes.active = 1;
            if (mode > 0) {
                MsSummonLimitSave(cb);
                cue_type = ATTACH_SUMMON;
                cb->bindEffectPending = 0;
                cb->appearMotionFlag = 4;
            } else {
                btlgetdata.present[incoming] = 1;
                if (mode < 0) {
                    cb->participation.bytes.awayForSummon = 0;
                    cb->f1A = 0;
                    cue_type = ATTACH_NONE;
                    msSetChrBodyHit(cb, 3, 1);
                    MsSetDirThetaMode(cb);
                    MsStatusEffectCheck(incoming);
                } else {
                    cb->normalCalc.bytes.temporary = 1;
                    cue_type = ATTACH_SWITCHED_PLAYER;
                }
            }
        }
        MsBtlReadCueRegist(READ_WEAPON_BANK, incoming, incoming, 0, ATTACH_NONE);
        MsBtlReadCueRegist(READ_MODEL, incoming, incoming, modelId, ATTACH_NONE);
        MsBtlReadCueRegist(READ_MOTION_GROUP, incoming, incoming, motionGroup, cue_type);
        MsBtlReadCueRegistChrWeapon(incoming, 3);
        if (outgoing != BTL_NO_ACTOR && mode >= 0) {
            cb->params.commandInputActive = 1;
            MsInsertInputCue(incoming, 0, 1, 0, outgoing, inputState);
        }
    }
    return incoming;
}

void MsExchangeSummon(int summoner, int aeon) {
    int j;
    int i;

    g_BtlSummonExchanged = 1;
    for (i = 0; i < BTL_PLAYER_SLOTS; i++) {
        BtlChr *c = MsGetChr(i);
        c->participation.bytes.savedActive = c->participation.bytes.active;
    }
    for (i = 0; i < 17; i++) {
        btl.savedReserves[i] = btl.reserves[i];
    }
    for (i = 0; i < BTL_MAIN_PARTY; i++) {
        u8 id = btl.activeParty[i];
        btl.savedParty[i] = id;
        if (id != summoner && id != BTL_NO_ACTOR) {
            MsExchangeChr(id, BTL_NO_ACTOR, 0, 0);
        }
    }
    MsGetChr(aeon)->params.summonerId = summoner;
    if ((u32)(aeon - BTL_MAGUS_FIRST) < 3) {
        MsExchangeChr(summoner, aeon, 1, 0);
        i = 0;
        for (j = BTL_MAGUS_FIRST; j <= BTL_MAGUS_LAST; j++, i++) {
            g_BtlParty[i] = j;
            if (j != aeon) {
                MsGetChr(j)->params.summonerId = summoner;
                MsExchangeChr(BTL_NO_ACTOR, j, 1, 0);
            }
        }
    } else {
        MsExchangeChr(summoner, aeon, 1, 0);
    }
    MsChangeMonsterDir();
    MsInsertChrCommand(aeon, summoner, SUMMON_ENTER);
}

void MsEscapeAll(void) {
    int i;
    for (i = 0; i < BTL_MAIN_PARTY; i++) {
        u8 id = g_BtlParty[i];
        if (id != BTL_NO_ACTOR) {
            BtlChr *c = MsGetChr(id);
            c->directionChangeFlag = 0;
            if (c->participation.bytes.active != 0 && c->condition.bytes.death == 0 && c->condition.bytes.stone == 0) {
                MsLimitTypeEscapeCheck(id, c);
                c->battlePosition.kind += BTL_POS_ESCAPE_DELTA;
                MsSetMotion(id, 0x12, 1, 1, 1, 0, 0);
                MsPushBtlPos(c);
            }
        }
    }
}

s32 MsInsertScriptCommand(int id, int afterId, int command) {
    BattleCommand e;
    MsGetChr(id)->actionPending = 0;
    MsStructClear(&e, sizeof(e));
    e.actionCount = 1;
    e.actions[0].commandIds[0] = command;
    e.actions[0].targets = btl.scriptTargets;
    e.actionIndex = 0;
    e.actions[0].commandIds[1] = 0;
    MsInsertInputCue(id, 0, 0, 0, afterId, 1);
    MsInsertCommandCue(id, &e, BTL_ACTION_SCRIPT, 0, 0, BTL_CUE_READY, afterId);
    return btl.scriptTargets;
}

int MsGetSummonMagicEffect(int id, int cmd, int mode, int *outKind, int *outLowerMusic) {
    const SummonEffects *p = &g_BtlEffectTables.summons[id - BTL_VALEFOR];
    int kind;
    int lowerMusic;
    int ret = 0;
    kind = 0;
    lowerMusic = 0;

    switch (mode) {
    case SUMMON_ENTER:
        if (((g_SaveMenu.options.flags >> SAVE_OPTION_FULL_MAGIC_EFFECT) & 1) || MsGetSaveCommandUse(id, cmd) == 0) {
            ret = p->first.magicEffect;
            lowerMusic = p->first.lowerMusic;
        } else {
            ret = p->repeat.magicEffect;
            lowerMusic = p->repeat.lowerMusic;
        }
        kind = BTL_ACTION_SUMMON;
        break;
    case SUMMON_DISMISS:
        ret = p->dismiss.magicEffect;
        lowerMusic = p->dismiss.lowerMusic;
        kind = BTL_ACTION_DISMISS;
        break;
    case SUMMON_DEATH:
        ret = p->death.magicEffect;
        lowerMusic = p->death.lowerMusic;
        kind = BTL_ACTION_AEON_DEATH;
        break;
    }
    if (outKind != 0) {
        *outKind = kind;
    }
    if (outLowerMusic != 0) {
        *outLowerMusic = lowerMusic;
    }
    return ret;
}

int MsInsertChrCommand(int id, int target, int mode) {
    BattleCommand e;
    int kind;
    int lower;
    BtlChr *chr = MsGetChr(id);
    int flag;
    int effect;
    BattleActionData *cmd;
    int command = BTL_CMD_SUMMON_AEON;

    effect = MsGetSummonMagicEffect(id, command, mode, &kind, &lower);
    if (mode == SUMMON_ENTER) {
        if (btl.noEffectLoad != 0 || btl.noSummonEffect != 0 || effect == 0) {
            effect = 0;
            chr->bindEffectPending = 1;
        }
    }
    chr->actionPending = 0;
    e.actionCount = 1;
    e.actions[0].commandIds[0] = command;
    e.actions[0].targets = 1 << target;
    e.actionIndex = 0;
    e.actions[0].commandIds[1] = 0;
    flag = 0;
    cmd = &MsGetRomPlyCommand(command, 0)->action;
    cmd->flags = (cmd->flags & ~0x40000000) | ((lower & 1) << 30);
    cmd->flags = (cmd->flags & ~0x08000000) | 0x08000000;
    cmd->targeting |= 0x40;
    cmd->magicEffect[0] = effect;
    cmd->magicEffect[1] = effect;
    switch (mode) {
    case SUMMON_DISMISS:
        cmd->motionType = MOTION_ITEM;
        break;
    case SUMMON_DEATH:
        cmd->motionType = MOTION_AEON_DEATH;
        flag = BTL_CUE_DEATH_RETURN;
        if (chr->deathReturn == 0) {
            flag = 0;
        }
        break;
    case SUMMON_ENTER:
        MsExchangeParty();
        /* fallthrough */
    default:
        cmd->motionType = MOTION_SUMMON;
        break;
    }
    MsInsertInputCue(id, flag, 0, 1, target, 1);
    MsInsertCommandCue(id, &e, kind, flag, 1, 0, target);
    return effect;
}

void MsFreePlayer(int id);
void MsExchangePlayer(int summonId);

void MsReturnSummon(s32 reset)
{
    BtlChr *chr;
    s32 index;
    u8 id;

    if (btl.summoner != 0)
    {
        for (index = 0; index < BTL_MAIN_PARTY; index++)
        {
            id = btl.activeParty[index];
            if (id != BTL_NO_ACTOR)
            {
                chr = MsGetChr(id);
                MsSummonLimitLoad(chr);
                if ((reset != 0) && (chr->params.currentHp <= 0))
                {
                    MsRelife(id, chr, 0);
                }
                MsFreePlayer(id);
            }
        }
        MsReturnParty();
        MsExchangePlayer(btl.summoner);
        MsChangeMonsterDir();
        btl.ending.bytes.checkPartyPosition = 1;
        btl.summoner = 0;
        btl.exchangedForSummonId = -1;
    }
}

void MsReturnParty(void) {
    int i;
    if (btl.summonExchanged != 0) {
        btl.summonExchanged = 0;
        for (i = 0; i < BTL_MAIN_PARTY; i++) {
            u8 id = btl.savedParty[i];
            btl.activeParty[i] = id;
            if (id != BTL_NO_ACTOR) {
                MsGetChr(id);
            }
        }
        for (i = 0; i < 17; i++) {
            btl.reserves[i] = btl.savedReserves[i];
        }
    }
}

void MsExchangeParty(void) {
    int i;

    for (i = 0; i < BTL_MAIN_PARTY; i++) {
        u8 t = btl.savedParty[i];
        btl.savedParty[i] = btl.activeParty[i];
        btl.activeParty[i] = t;
    }
    for (i = 0; i < 17; i++) {
        u8 t = btl.savedReserves[i];
        btl.savedReserves[i] = btl.reserves[i];
        btl.reserves[i] = t;
    }
    for (i = 0; i < BTL_PLAYER_SLOTS; i++) {
        BtlChr *c = MsGetChr(i);
        s8 t = c->participation.bytes.savedActive;
        c->participation.bytes.savedActive = c->participation.bytes.active;
        c->participation.bytes.active = t;
    }
}

void MsActivateSavedParty(void) {
    int i;
    for (i = 0; i < BTL_MAIN_PARTY; i++) {
        int id = g_BtlPartySaved[i];
        if (id != BTL_NO_ACTOR) {
            BtlChr *c = MsGetChr(id);
            if (c->condition.bytes.escaped == 0) {
                c->participation.bytes.active = 1;
            }
        }
    }
}

void MsFreePlayer(int id) {
    BtlChr *c = MsGetChr(id);
    c->participation.bytes.active = 0;
    MsCleanInputCue(id, 0);
    if (btl.turnEndActor == id) {
        btl.turnEndActor = -1;
    }
    if (c->chr != 0) {
        MsBtlChrFree(id, 7);
    }
}

void MsExchangePlayer(int summonId) {
    int i;
    for (i = 0; i < BTL_MAIN_PARTY; i++) {
        u8 id = btl.activeParty[i];
        if (id != BTL_NO_ACTOR) {
            BtlChr *c = MsGetChr(id);
            int k = id == btl.exchangedForSummonId ? -1 : 0;
            c->battlePosition.formation = c->returnPosition.formation;
            c->battlePosition.kind = c->returnPosition.kind;
            c->battlePosition.index = c->returnPosition.index;
            MsExchangeChr(BTL_NO_ACTOR, id, k, 0);
        }
    }
}

int MsCommandKindMode(int id, BattleActionData *p) {
    int r = 1;
    if (id == BTL_YUNA || id == BTL_LULU) {
        u32 f = p->flags;
        if ((f >> 20) & 1) {
            r = 0;
        } else if ((f >> 21) & 1) {
            r = 2;
        }
    }
    return r;
}

void MsSortCommand(BtlPlyWin *window) {
    /* Row 18 follows the party windows and holds the parallel sort keys. */
    BtlPlyWin *keys = &btl_ply_win[BTL_PLAYER_SLOTS];

    MsSortCommandList(window->commands, keys->commands, sizeof(window->commands) / sizeof(u16));
    MsSortCommandList(window->left, keys->left, sizeof(window->left) / sizeof(u16));
    MsSortCommandList(window->right, keys->right, sizeof(window->right) / sizeof(u16));
    MsSortCommandList(window->group2, keys->group2, sizeof(window->group2) / sizeof(u16));
    MsSortCommandList(window->group1, keys->group1, sizeof(window->group1) / sizeof(u16));
    MsSortCommandList(window->group3, keys->group3, sizeof(window->group3) / sizeof(u16));
    MsSortCommandList(window->group14, keys->group14, sizeof(window->group14) / sizeof(u16));
    MsSortCommandList(window->group4, keys->group4, sizeof(window->group4) / sizeof(u16));
}

void MsSortCommandList(u16 *src, u16 *dst, int n) {
    int i;
    int v;
    int t;

    for (i = 0; i < n; i++) {
        int k = src[i];
        v = 0x100;
        if (k != SLOT_EMPTY && (k >> 12) == TABLE_COMMAND) {
            v = MsGetRomPlyCommand(k, 0)->commandOrder;
        }
        dst[i] = v;
    }
    do {
        v = 0;
        for (i = 0; i < n - 1; i++) {
            if (dst[i + 1] < dst[i]) {
                t = dst[i + 1];
                dst[i + 1] = dst[i];
                dst[i] = t;
                t = src[i + 1];
                src[i + 1] = src[i];
                src[i] = t;
                v = 1;
            }
        }
    } while (v);
}

float MsGetChrWidth(int id);
float MsPointLen2D(float *a, float *b);

int MsCheckTargetsNear(int id, BtlChr *c, int mask) {
    float pos0[4];
    float pos1[4];
    int ret = 0;

    if (c->flags & BTL_CHR_ATTACK_NEAR) {
        int cnt = 0;
        float w0;
        int i;

        MsGetChrPos(id, pos0);
        w0 = MsGetChrWidth(id);
        for (i = 0; i < BTL_CHR_MAX; i++) {
            if (!((mask >> i) & 1)) {
                continue;
            }
            cnt++;
            if (i == id && c->ownAttackNear != 0) {
                continue;
            }
            MsGetChrBtlPos(i, pos1);
            if (MsPointLen2D(pos0, pos1) - w0 - MsGetChrWidth(i) < 12.0) {
                u8 saved;
                MsGetChrBtlPos(i, pos0);
                saved = c->attackNormalFrame;
                c->attackNormalFrame = c->attackNearFrame;
                MsGetMoveTargetPos(id, c, BTL_MOVE_PREDICTED_TARGET, pos1, 0);
                c->attackNormalFrame = saved;
                if (MsPointLen2D(pos0, pos1) < 0.2) {
                    ret = 1;
                }
            }
        }
        if (cnt >= 2) {
            ret = 0;
        }
    }
    return ret;
}

void MsComBufInit(void) {
    g_BtlComBufCount = 0;
}

int MsComBufAdd(int commandId, int effect0, int effect1) {
    int r = 0;
    int n = g_BtlComBufCount;
    if (n < 8) {
        MagicEffectOverride *e = &g_BtlComBufEntries[n];
        r = 1;
        g_BtlComBufCount = n + 1;
        e->commandId = commandId;
        e->magicEffect[0] = effect0;
        e->magicEffect[1] = effect1;
    }
    return r;
}

int MsGetMagicEffNum(int id, int cmd, BattleActionData *p) {
    int idx;
    int res;

    if ((u32)(p->commandOwner - BTL_VALEFOR) < BTL_PLAYER_SLOTS - BTL_VALEFOR) {
        if (((g_SaveMenu.options.flags >> SAVE_OPTION_FULL_MAGIC_EFFECT) & 1) || MsGetSaveCommandUse(id, cmd) == 0) {
            idx = 0;
        } else {
            idx = 1;
        }
    } else {
        idx = g_BtlUnderwater;
    }
    res = p->magicEffect[idx];
#if !defined(FFX_TARGET_OPM) && !defined(FFX_TARGET_JP)
    /* Localized reels each have a land and underwater effect. */
    if (p->overdriveKind == BTL_OD_ELEMENT_REELS || p->overdriveKind == BTL_OD_ATTACK_REELS ||
        p->overdriveKind == BTL_OD_STATUS_REELS || p->overdriveKind == BTL_OD_AUROCHS_REELS) {
        int reelEffects[2];
        switch (FFXGetLang()) {
        case 2:
            reelEffects[0] = 0x2B3;
            reelEffects[1] = 0x2B4;
            break;
        case 0:
        case 3:
            reelEffects[0] = 0x2B9;
            reelEffects[1] = 0x2BA;
            break;
        case 4:
            reelEffects[0] = 0x2B7;
            reelEffects[1] = 0x2B8;
            break;
        case 5:
            reelEffects[0] = 0x2B5;
            reelEffects[1] = 0x2B6;
            break;
        default:
            reelEffects[0] = p->magicEffect[0];
            reelEffects[1] = p->magicEffect[1];
            break;
        }
        res = reelEffects[idx];
    } else
#endif
    {
        int i;
        MagicEffectOverride *e = g_BtlComBufEntries;
        for (i = 0; i < g_BtlComBufCount; i++, e++) {
            if (cmd == e->commandId) {
                res = e->magicEffect[idx];
            }
        }
    }
    return res;
}
