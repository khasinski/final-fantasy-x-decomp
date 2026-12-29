/* tu_195 0x1c8c80-0x1ccc10: low; ~Ms (config/tu_map.tsv) */
/* Main loop of the battle. MsBattleProcess, called by the main loop in sg_main.c for every game frame, counts CTB
 * down, gives the next character its turn, starts queued commands, ends finished ones and leads through victory,
 * defeat or escape to the end of the battle. The rest chooses targets for commands, builds the forced commands of
 * Berserk, Confuse, Provoke and Doom, and handles Mimic; memory clear and fill helpers are at the end. */
#include "common.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_number_event.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_fx_ext.h"
#include "ffx/battle_ids.h"
#include "ffx/effect_overlay.h"
#include "ffx/op_pad.h"

enum {
    PAD_RESTART_BATTLE = OP_PAD_L1 | OP_PAD_L2 | OP_PAD_R1 | OP_PAD_R2 | OP_PAD_CROSS,
    PAD_FACE_BUTTONS = OP_PAD_TRIANGLE | OP_PAD_CIRCLE | OP_PAD_CROSS | OP_PAD_SQUARE,
    MUSIC_FANFARE = 0x8A,
    MUSIC_GAME_OVER = 0x8C,
    MOTION_VICTORY = 0x2D
};

enum BattleCameraRequest {
    CAM_TARGET = 0x19,
    CAM_COMMAND_END = 0x1C,
    CAM_INPUT = 0x3E,
    CAM_VICTORY = 0x42,
    CAM_DEFEAT = 0x43,
    CAM_PARTY_GONE = 0x44,
    CAM_MONSTERS_GONE = 0x45,
    CAM_MIX = 0x46,
    CAM_RESET_TARGET = 0x84
};

/* BtlChr.actionState controls damage and cleanup independently of the
 * command queue, which can wait for a target, a defense or a payment. */
enum ActorActionState {
    ACTION_IDLE = 0,
    ACTION_FINISH = 1,
    ACTION_STARTED = 2,
    ACTION_EXECUTING = 3,
    ACTION_WAIT_CUE = 4,
    ACTION_WAIT_HIT_EFFECTS = 5
};

enum {
    MESSAGE_OUT_OF_RANGE = 0x300E,
    MESSAGE_COPYCAT_FAILED = 0x3016,
    MESSAGE_MIX_FAILED = 0x3017,
    MOTION_MIX_START = 0x1D,
    MOTION_MIX_FAILED = 0x22
};

/* Bits 2 and 3 of BattleActionData.targeting determine how a chosen
 * target expands to a mask after range and event filtering. */
enum TargetScope {
    TARGET_SINGLE = 0,
    TARGET_GROUP = 1,
    TARGET_ALL = 2,
    TARGET_SELF = 3
};

enum {
    TARGET_ALLOW_DEAD_BIT = 6,
    TARGET_NORMAL_ACTOR_BIT = 10,
    TARGET_EVENT_ACTOR_BIT = 11,
    TARGET_EXCLUDE_SELF = 0x100,
    TARGET_EXPLICIT_ID = 0x200,
    ACTION_RESET_HEAD_TARGET_BIT = 27,
    ACTION_COPYABLE_BIT = 28
};

void MsBattleProcess_Status(void);
void MsBattleProcess_ChrDamage(void);
void MsBattleProcess_InputCue(void);
void MsDebugCameraSleep(int sleep);
void MsBattleProcess_DebugStatus(void);

int MsInsertInputCue(int id, int priority, int turnInput, int sub, int afterId, int cueState);
int MsInsertCommandCue(int id, BattleCommand *command, int kind, int priority, int sub, int cueState, int afterId);
int MsGetChrCursorFlag(int id);
int MsGetChrDist(int id);

extern void MsBtlReadManage(void);
extern int MsSEP3Dprocess(void);
extern int MsResetNormalCalc(void);
extern int MsStoneEffectProcess(void);
extern void TOControlBtlWindow(void);
extern void MsLimitTypeProcess(void);
extern int MsMessageCueProcess(void);
extern void MsNumberCalcProcess(void);
extern void MsMoveChr(void);
extern void MsEffectStart(void);
extern int TkCheckSoftWareReset(void);
extern void opd_exit_from_ovl(void);
extern void MsCameraInit(void);
extern void MsBattleAllFree(void);
extern void MsEnvInit(void);
extern void MsBattleInit(void);
extern void MsBattleExe(int, int, int, int);
extern void MsAtelResetMoveCameraID(int);
extern void SndSetReverbPlaySwitch(int);
extern void TOAllClearMessageWindow(void);
extern void MsBtlGetTerm(void);
extern void MsSetSaveData(void);
extern void MsBattleFree(void);
extern int AtelBattleEndCallback(int, int, int, int);
extern int func_204B198(void);
#if defined(FFX_TARGET_OPM) || defined(FFX_TARGET_SEP28)
extern char g_MsBattlePadFmt[], g_MsBattlePositionCheckFmt[];
#endif

#ifdef FFX_TARGET_SEP28
extern char g_MsBattleAbortFmt[], g_MsBattleResultFmt[], g_MsBattleRequestFmt[];
extern char g_MsTargetsCheckFmt[], g_MsMimicFmt[], g_MsMimicFlagFmt[], g_MsMimicCheckFmt[], g_MsMimicTargetsFmt[];
extern char g_MsCommandActionFmt[], g_MsActionErrorFmt[], g_MsActionFarFmt[];
extern char g_MsChrDamageEndFmt[];
extern char g_MsSummonDeathFmt[], g_MsResultFanfareFmt[], g_MsEndTimeFmt[];
extern int AtelGetPlayStatusOtakara(void);
#endif

/* JP checks these flags separately and does not wait on system messages. */
#ifdef FFX_TARGET_JP
#define BATTLE_STONE_BUSY (btl.effects.bytes.stoneCount != 0 || btl.effects.bytes.stoneMoves != 0)
#define BATTLE_END_MUSIC (btl.ending.bytes.fanfare != 0 || btl.ending.bytes.gameOver != 0)
#define BATTLE_SYSTEM_MESSAGE() 0
#else
#define BATTLE_STONE_BUSY (btl.effects.packed & BATTLE_STONE_BUSY_MASK)
#define BATTLE_END_MUSIC ((btl.ending.packed & BATTLE_END_MUSIC_MASK) != 0)
#define BATTLE_SYSTEM_MESSAGE() MsSystemMessageCheck()
#endif

void MsBattleProcess(void)
{
    int pad;
    int dbg;

    MsBtlReadManage();
#ifndef FFX_TARGET_JP
    dbg = g_FFXPcFlag;
    if (dbg == 1) {
        MsDebugCameraSleep((s8)btl.debugCameraSleepOn); /* EE loads a signed byte. */
    }
#endif
    if (MsBattleGetStatus() != 0) {
#ifndef FFX_TARGET_JP
        if (TODebugGetPadPrintFlag() != 0) {
            MsBattleProcess_DebugStatus();
        }
#endif
        pad = TkGetControlerHist(0, 0, 0);
        btl.padButtons = pad;
        btl.sep3dBusy = MsSEP3Dprocess();
        btl.framesSinceAction++;
        btl.hasPreviewCommand = 0;
        btl.lastChrSound = 0;
        btl.lastRegSound = 0;
        if (btl.pauseCount != 0) {
            btl.pauseCount--;
        }
        if (btl.titleWindowFrames > 0) {
            btl.titleWindowFrames--;
            if (btl.titleWindowFrames <= 0) {
                MsMenuCloseTitleWindow(0);
            }
        }
        if (btl.ending.bytes.checkPartyPosition != 0) {
            btl.ending.bytes.partyMoving = MsCheckPlyBtlPosAll();
            if (btl.ending.bytes.partyMoving == 0) {
                btl.ending.bytes.checkPartyPosition = 0;
                MsResetNormalCalc();
            }
        }
        MsSEPtransProcess();
        if (MsBattleCanProgress() != 0 && btl.battlePhase == BTL_PHASE_MAIN) {
            MsBattleProcess_Order();
        }
        MsBattleProcess_ChrDamage();
        MsSetDeathAll();
        MsStoneEffectProcess();
        btl.hitMotionActive = MsCheckChrHitMotionAll();
        if (btl.phaseDelay != 0) {
            btl.phaseDelay--;
        }
#ifndef FFX_TARGET_JP
        if (btl.endDelay != 0) {
            btl.endDelay--;
        }
#endif
        if (MsBattleCanProgress() != 0) {
            if (btl.phaseDelay == 0) {
                MsBattleProcess_Status();
            }
            if (btl.battlePhase == BTL_PHASE_MAIN) {
                MsBattleProcess_InputCue();
            }
        }
        TOControlBtlWindow();
        MsCommandCueProcess();
        MsLimitTypeProcess();
        MsMessageCueProcess();
        MsNumberCalcProcess();
        MsMoveChr();
        MsMotionPosCheckAll();
        MsEffectStart();
        if (TkCheckSoftWareReset() != 0 && MsCheckSoftResetOk() != 0) {
            btl.battleResult = BTL_RESULT_SOFT_RESET;
        }
#ifndef FFX_TARGET_JP
        if (g_FFXPcFlag == 1) {
            if ((pad & OP_PAD_START) && MsCheckSoftResetOk() != 0) {
#ifdef FFX_TARGET_SEP28
                printf(g_MsBattleAbortFmt, pad);
#endif
                btl.battlePhase = BTL_PHASE_MAIN;
                btl.battleResult = BTL_RESULT_ABORT;
            }
            if (btl.battlePhase == BTL_PHASE_MAIN && (pad & PAD_RESTART_BATTLE) == PAD_RESTART_BATTLE) {
                opd_exit_from_ovl();
                MsNowMusicStop();
                MsCameraInit();
                if (pad & OP_PAD_CIRCLE) {
                    MsBattleAllFree();
                    MsEtEffectFree();
                    MsBattleMemInit();
                    MsEnvInit();
                    MsBattleInit();
                    MsEffectInit();
                }
                MsBattleExe(0, btl.fieldIndex, btl.groupIndex, btl.memberIndex);
                return;
            }
        }
#endif
        if (btl.battlePhase == BTL_PHASE_FINISHED || btl.battleResult == BTL_RESULT_ABORT ||
            btl.battleResult == BTL_RESULT_SOFT_RESET) {
#ifdef FFX_TARGET_SEP28
            printf(g_MsBattleResultFmt, btl.battleResult, btl.battlePhase, AtelGetNowEventJumpMapNo());
#endif
            MsAtelResetMoveCameraID(2);
            SndSetReverbPlaySwitch(0);
            Sg_SetKeepFps(btl.savedKeepFps);
            TOAllClearMessageWindow();
            AtelGetNowEventJumpMapNo();
            MsBtlGetTerm();
            if (btl.noSaveUpdate == 0) {
                MsSetSaveData();
            }
            MsBattleFree();
            AtelBattleEndCallback(btl.startedByScript, ((btl.currentField->id) << 16) | btl.currentMember->sceneId, btl.battleMapNo, btl.battleResult);
            btl.startedByScript = 0;
        }
        btl.previousPadButtons = btl.padButtons;
    } else {
#ifndef FFX_TARGET_JP
        if (dbg == 1 && FFXIsDebug() != 0 &&
            ((pad = TkGetControlerHist(0, 0, 0)) & PAD_RESTART_BATTLE) == PAD_RESTART_BATTLE) {
#if defined(FFX_TARGET_OPM) || defined(FFX_TARGET_SEP28)
            printf(g_MsBattlePadFmt, pad, func_204B198());
#endif
            TOAllClearMessageWindow();
            MsBattleLabelExe(func_204B198(), 0, 0);
        }
#endif
        if (btl.encountRequest != 0) {
#ifdef FFX_TARGET_SEP28
            printf(g_MsBattleRequestFmt, btl.fieldIndex, btl.groupIndex, btl.memberIndex);
#endif
            MsBattleExe(0, btl.fieldIndex, btl.groupIndex, btl.memberIndex);
        }
    }
    MsEventEffectProcess();
}

s32 MsBattleCanProgress(void) {
    if ((btl.pauseCount != 0) || (btl.hitMotionActive != 0) || (btl.turnEndActor >= 0) || (btl.messages.count != 0) || (btl.cameraState != 0)) {
        return 0;
    }
    if (btl.pendingOverdriveUnlocks != 0) {
        return 0;
    }
#ifdef FFX_TARGET_JP
    if (BATTLE_STONE_BUSY) {
        return 0;
    }
    return -1;
#else
    return BATTLE_STONE_BUSY ? 0 : -1;
#endif
}

int MsCheckSoftResetOk(void) {
    int r = 0;
    if (MsBtlReadCueLevel() == 0 && MsSEPtransAmount() == 0 && msVoiceCheckStanby(1) == 0 &&
        btl.battlePhase == BTL_PHASE_MAIN && MsEffectCheck() == 0 && btl.encountEffectKey == 0 && btl.effectWait == 0) {
        if (MsStoneEffectCheck() == 0) {
            r = -1;
        }
    }
    return r;
}

int MsCheckPlyBtlPosAll(void) {
    int r = 1;
    int i;
    if (MsBtlReadCueLevel() == 0) {
        r = 0;
        for (i = 0; i < BTL_PLAYER_SLOTS; i++) {
            if (MsGetChr(i)->adjustPos == 0) {
                continue;
            }
            btl.touchIgnoredChrs |= 1 << i;
            r = 1;
            break;
        }
    }
    return r;
}

int MsCheckChrBtlPosAll(void) {
    int r = 0;
    int i = 0;
    while (i < BTL_CHR_MAX) {
        if (MsGetChr(i)->adjustPos != 0) {
            btl.effects.bytes.actorId = i;
            r = 1;
            btl.effects.bytes.effectId = 0xFE;
            break;
        }
        i++;
    }
    return r;
}

int MsCheckChrMotionAll(int mode) {
    int r = 0;
    int i;
    for (i = 0; i < BTL_PLAYER_SLOTS; i++) {
        BtlChr *c = MsGetChr(i);
        if (c->motionPlaying == 0 && (c->dying == 0 || mode != 2)) {
            continue;
        }
        if (mode != 0) {
            btl.touchIgnoredChrs |= 1 << i;
        }
        r = 1;
        break;
    }
    return r;
}

void MsSetBtlTarget(int id, int targets) {
    GameState *g = &btl;
    g->requestedTargets = targets;
    if (g->facedTargets != targets) {
        if (g->commandQueue.count == 0 || g->retargetDuringCommand != 0) {
            MsSetTargetDir(id, targets);
            MsSetHeadTarget(id, targets);
            MsAtelRequestCamera(0, id, CAM_TARGET, 0xFFFF, 1, 1, 0, 0);
            g->facedTargets = g->requestedTargets;
        }
    }
}

void MsResetBtlTarget(int id) {
    if (btl.commandQueue.count == 0) {
        MsSetHeadTarget(id, 0);
        MsAtelRequestCamera(0, id, CAM_RESET_TARGET, 0xFFFF, 0, 1, 0, 0);
    }
    /* A signed store folds the original lui/ori pair into a single li. */
    *(u32 *)&btl.facedTargets = 0xFFFFFFFF;
}

void MsSetMenuCommand(BattleCommand *e) {
    btl.hasPreviewCommand = 1;
    btl.previewCommand = *e;
}

int MsSetBtlCommand(BattleCommand *command, int gil, int sub) {
    int r = -1;
    btl.ending.bytes.f2127 = 0;
    if (command != 0) {
        int id = command->id;
        BtlChr *c = MsGetChr(id);
        btl.commandGil = gil;
        if (MsBtlChrNumCheck(id) != 0 && (u32)sub < 2) {
            if (MsRegistCommandCue(id, command, 0, 0, sub) != 0) {
                return 0;
            }
            MsDeleteInputCue(id, c->inputCueIndex, 0, 0);
        }
    }
    return r;
}

int MsInsertBtlCommand(BattleCommand *command, int priority, int sub, int afterId) {
    if (command != 0) {
        int id = command->id;
        BtlChr *chr = MsGetChr(id);
        if (MsBtlChrNumCheck(id) != 0 && (u32)sub < 2) {
            if (MsInsertInputCue(id, priority, 0, sub, afterId, 1) != 0) {
                if (MsInsertCommandCue(id, command, 0, priority, sub, 0, afterId) != 0) {
                    return 0;
                }
                MsDeleteInputCue(id, chr->inputCueIndex, 0, 0);
            }
        }
    }
    return -1;
}


int MsGetEndBattleStatus(int unused) {
    int status = BTL_RESULT_PENDING;
    int alive = 0;
    int active = 0;
    int i;

    for (i = 0; i < BTL_MAIN_PARTY; i++) {
        u8 id = g_BtlParty[i];
        if (id != BTL_NO_ACTOR) {
            BtlChr *c = MsGetChr(id);
            if (c->existFlag != 0 && c->blowExistFlag != 0 && c->params.currentHp > 0 && (c->condition.packed & BATTLE_DEATH_OR_STONE_MASK) == 0) {
                alive++;
                if (c->participation.bytes.active != 0) {
                    active++;
                }
            }
        }
    }
    if (alive == 0) {
        status = BTL_RESULT_DEFEAT;
    } else if (active == 0) {
        status = BTL_RESULT_PARTY_GONE;
    } else {
        int allDead = 1;
        for (i = 0; i < BTL_MON_COUNT; i++) {
            BtlChr *m = MsGetMon(i);
            if (m->participation.bytes.active != 0 && m->existFlag != 0 && (m->condition.packed & BATTLE_DEATH_OR_STONE_MASK) == 0) {
                allDead = 0;
            }
        }
        if (allDead != 0) {
            status = btl.defeatedMonsters ? BTL_RESULT_VICTORY : BTL_RESULT_MONSTERS_GONE;
        }
    }
    if (btl.ending.bytes.result != BTL_RESULT_PENDING) {
        status = btl.ending.bytes.result;
    }
    return status;
}

void MsSetEndDirAll(void) {
    int i;
    for (i = 0; i < BTL_CHR_MAX; i++) {
        msSetEndDir(MsGetChr(i));
    }
}

void msSetEndDir(BtlChr *c) {
    c->targetDirection = c->battleDirections[c->battleDirectionIndex] + 3.1415927f;
}

extern void MsSetPartyRelifeTime(void);
extern int MsDeathYoujinbou(int);
extern int MsInsertChrCommand(int, int, int);
extern void MsReturnSummon(int);
#ifdef FFX_BTL_LEGACY
extern void MsCommandReturnChrStatusAll(void);
#else
extern void MsCommandReturnChrStatusAll(int);
#endif
extern s32 MsAtelRequestSystemCheckExe(int, int, Actor *, int *);
extern int AtelGetPlayStatusFanfare(void);
extern int AtelGetPlayStatusGameOver(void);
extern int AtelGetStatusWinFadeOut(void);
extern s32 MsLimitTypeWinCheck(void);
extern int op_et_battle_genko_counter_get(void);
extern int MsSEP3DfadeOutAll(int);
extern int MsEventEffectRead(int);
extern int MsEventEffectStart(int);
extern void Sg_FadeOut(int);

/* Confirm the result once the last command and its damage numbers are
 * gone. An aeon may return control to the party instead of ending battle. */
void MsBattleProcess_Status(void)
{
    BtlChr *c;
    int st;
    int result;
#ifdef FFX_TARGET_JP
    if (btl.endDelay != 0) {
        btl.endDelay--;
    }
#endif
    st = btl.battlePhase;
    switch (st) {
    case BTL_PHASE_MAIN:
        if (MsGetEndBattleStatus(0) != BTL_RESULT_PENDING) {
            btl.battlePhase = BTL_PHASE_CONFIRM_RESULT;
        }
        break;
    case BTL_PHASE_CONFIRM_RESULT:
        if (btl.commandQueue.count == 0 && btl.numberCount == 0) {
            int summoner;
            result = MsGetEndBattleStatus(0);
            summoner = btl.summoner;
            if (summoner != 0 && btl.noSummonReturn == 0 &&
                (result == BTL_RESULT_DEFEAT || result == BTL_RESULT_PARTY_GONE)) {
                int actor = MsCheckMegas(summoner);
                c = MsGetChr(actor);
                MsSetPartyRelifeTime();
                MsDeathYoujinbou(actor);
                {
                    if (c->params.deathMode == 1) {
                        MsInsertChrCommand(actor, c->deathSourceId, BTL_ACTION_AEON_DEATH);
                    } else {
                        MsReturnSummon(0);
#if !defined(FFX_BTL_LEGACY)
                        MsCommandReturnChrStatusAll(0);
#endif
                    }
                }
#ifdef FFX_TARGET_SEP28
                printf(g_MsSummonDeathFmt, actor, btl.summonExchanged, c->params.deathMode, result);
#endif
                btl.battlePhase = BTL_PHASE_MAIN;
            } else if (result != BTL_RESULT_PENDING) {
                btl.battlePhase = BTL_PHASE_WAIT_RESULT_AUDIO;
            } else {
                btl.battlePhase = BTL_PHASE_MAIN;
            }
        }
        if (btl.battlePhase != BTL_PHASE_WAIT_RESULT_AUDIO) {
            break;
        }
    case BTL_PHASE_WAIT_RESULT_AUDIO:
        if (SndIsReadStatus() != 0 || SndGetStreamState() != 0 || SndIsReadShoutVoiceStatus() != 0 || BATTLE_SYSTEM_MESSAGE() != 0) {
            break;
        }
        {
            result = MsGetEndBattleStatus(0);
            btl.battlePhase = BTL_PHASE_PREPARE_END_MUSIC;
            btl.ending.bytes.result = result;
            MsAtelRequestSystemCheckExe(4, 1, 0, 0);
#ifdef FFX_TARGET_SEP28
            printf(g_MsResultFanfareFmt, result, 2, AtelGetPlayStatusFanfare(), 1);
#endif
        }
    case BTL_PHASE_PREPARE_END_MUSIC: {
        GameState *g = &btl;
        if (g->cameraState != 0 || SndIsReadStatus() != 0 || SndGetStreamState() != 0 || SndIsReadShoutVoiceStatus() != 0 || BATTLE_SYSTEM_MESSAGE() != 0) {
            break;
        }
        TOAllCloseMessageWindow();
        {
            int wait = 0;
            st = BTL_PHASE_WAIT_ACTOR_POSITIONS;
            switch (g->ending.bytes.result) {
            case BTL_RESULT_VICTORY:
                if (AtelGetPlayStatusFanfare() == 1) {
                    g->musicFadeFrames = 12;
                    g->endMusic = MUSIC_FANFARE;
                    g->ending.bytes.fanfare = 1;
                    wait = 10;
                    st = BTL_PHASE_FADE_MUSIC;
                }
                break;
            case BTL_RESULT_DEFEAT:
                if (AtelGetPlayStatusGameOver() != 0) {
                    g->musicFadeFrames = 20;
                    g->endMusic = MUSIC_GAME_OVER;
                    g->ending.bytes.gameOver = 1;
                    wait = 30;
                    st = BTL_PHASE_FADE_MUSIC;
                }
                break;
            case BTL_RESULT_MONSTERS_GONE:
                wait = 30;
                break;
            }
            btl.battlePhase = st;
            btl.phaseDelay = wait;
        }
        break;
    }
    case BTL_PHASE_FADE_MUSIC:
        btl.battlePhase = BTL_PHASE_READ_END_MUSIC;
        btl.phaseDelay = btl.musicFadeFrames;
        SndMusicVolumeFadeOut(SndGetNowPlayMusic(), btl.musicFadeFrames);
        return;
    case BTL_PHASE_READ_END_MUSIC: {
        /* DEBT(STACK): EE GCC reserves outgoing stack slots even for a
         * disabled trace. Sep 28 has 32 bytes here, other builds have 16. */
        int trace = 0;
        if (trace) {
#ifdef FFX_TARGET_SEP28
            printf(g_MsEndTimeFmt, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
#else
            printf(g_MsDebugStatusCounterFmt, 0, 0, 0, 0, 0, 0, 0, 0);
#endif
        }
        btl.phaseDelay = 10;
        MsMusicReadStart(btl.endMusic);
        btl.battlePhase = BTL_PHASE_WAIT_ACTOR_POSITIONS;
        break;
    }
    case BTL_PHASE_WAIT_END_MUSIC:
        if (MsMusicSync(btl.endMusic) != 0) {
            btl.battlePhase = BTL_PHASE_START_RESULT;
        }
        break;
    case BTL_PHASE_WAIT_ACTOR_POSITIONS: {
        int busy = 0;
        int i;
        for (i = 0; i < BTL_CHR_MAX; i++) {
            c = MsGetChr(i);
            if (MsCheckRestMotion(i, c) != 0) {
                MsSetMotion(i, 0, 0, 0, 1, 0, 0);
            }
            if (c->condition.bytes.stone == 0 && c->shown != 0) {
                if (c->adjustPos != 0 || c->directionFramesLeft != 0 || c->moveMode != 0 || (c->directionChangeFlag != 0 && c->directionChangeEffect != 0)) {
                    btl.effects.bytes.actorId = i;
                    busy = 1;
                    btl.effects.bytes.effectId = 0xFD;
#if defined(FFX_TARGET_OPM) || defined(FFX_TARGET_SEP28)
                    printf(g_MsBattlePositionCheckFmt, i, c->adjustPos, c->directionFramesLeft, c->moveMode, c->directionChangeFlag, c->directionChangeEffect);
#endif
                    break;
                }
            }
        }
        if (busy != 0) {
            break;
        }
        if (BATTLE_END_MUSIC) {
            btl.battlePhase = BTL_PHASE_WAIT_END_MUSIC;
            break;
        }
        btl.battlePhase = BTL_PHASE_START_RESULT;
    }
    case BTL_PHASE_START_RESULT: {
        int sys = -1;
        int cam = -1;
        int endDelay = 0;
        int fadeFrames = 10;
        btl.battlePhase = BTL_PHASE_WAIT_RESULT;
        btl.battleResult = btl.ending.bytes.result;
        MsSetEndDirAll();
        MsEffectSepClearAll();
        switch (btl.battleResult) {
        case BTL_RESULT_DEFEAT:
            fadeFrames = 45;
            endDelay = 60;
            sys = 1;
            cam = CAM_DEFEAT;
            break;
        case BTL_RESULT_VICTORY:
            sys = 0;
            endDelay = 88;
            cam = CAM_VICTORY;
            break;
        case BTL_RESULT_PARTY_GONE:
        case BTL_RESULT_ABORT:
            sys = 2;
            cam = CAM_PARTY_GONE;
            break;
        case BTL_RESULT_MONSTERS_GONE:
            sys = 3;
            cam = CAM_MONSTERS_GONE;
            break;
        }
        if (sys >= 0) {
            MsAtelRequestSystemCheckExe(sys, 1, 0, 0);
        }
        if (AtelGetStatusWinFadeOut() == 0 && btl.ending.bytes.gameOver == 0) {
            btl.ending.bytes.waitForEffects = 1;
            if (btl.battleResult != BTL_RESULT_VICTORY || btl.ending.bytes.fanfare == 0) {
                endDelay = 0;
            }
        } else {
            if (cam >= 0) {
                MsAtelRequestCamera(0, BTL_NO_ACTOR, cam, 0xFFFF, 1, 1, 0, 0);
            }
        }
        btl.endDelay = endDelay;
        btl.ending.bytes.fadeFrames = fadeFrames;
        btl.phaseDelay = 0;
        MsLimitTypeWinCheck();
        {
            int gameOver = btl.ending.bytes.gameOver;
            if (gameOver != 0 && btl.noEffectLoad == 0) {
                btl.gameOverPhase = 1;
                /* Require a pad release before accepting a press. An unsigned
                 * store expands the original li into a lui/ori pair. */
                *(s32 *)&btl.previousPadButtons = -1;
            }
        }
#ifdef FFX_TARGET_SEP28
        printf(g_MsEndTimeFmt, btl.battleResult, btl.endDelay, btl.ending.bytes.waitForEffects,
               btl.ending.bytes.fanfare, btl.startedByScript, 0, AtelGetPlayStatusOtakara(),
               AtelGetStatusWinFadeOut(), btl.ending.bytes.gameOver);
#endif
    }
    case BTL_PHASE_WAIT_RESULT:
        if (btl.ending.bytes.waitForEffects != 0) {
            int i;
            for (i = 0; i < BTL_CHR_MAX; i++) {
                c = MsGetChr(i);
                if (c->motionPlaying != 0 || c->dying != 0) {
                    break;
                }
            }
            if (i >= BTL_CHR_MAX && op_et_battle_genko_counter_get() == 0) {
                btl.ending.bytes.waitForEffects = 0;
            }
        }
        if (btl.battleResult == BTL_RESULT_VICTORY && btl.ending.bytes.fanfare != 0) {
            int i;
            for (i = 0; i < BTL_PLAYER_SLOTS; i++) {
                c = MsGetChr(i);
                if (c->participation.bytes.active != 0 && c->existFlag != 0 && c->winPose != 0 && c->victoryMotionStarted == 0 && c->condition.bytes.stone == 0 && c->params.statusTurns[BTL_SLEEP] == 0 && c->condition.bytes.death == 0) {
                    c->victoryMotionStarted = 1;
                    MsSetMotion(i, MOTION_VICTORY, 0, 0, 1, 0, 0);
                }
            }
        }
        if (btl.endDelay == 0) {
            btl.sep3dOff = 1;
            MsSEP3DfadeOutAll(10);
        }
        if (btl.gameOverPhase != 0) {
            switch (MsEventEffectGetStat()) {
            case EFFECT_STATE_IDLE:
                if (btl.cameraState == 0 && SndGetStreamState() == 0 && MsStoneEffectCheck() == 0 && BATTLE_SYSTEM_MESSAGE() == 0) {
                    int id = btl.gameOverEffect;
                    if (btl.forceEffectZero != 0) {
                        id = 0;
                    }
                    MsEventEffectRead(id);
                }
                break;
            case EFFECT_STATE_WAIT_READY:
                MsEventEffectStart(0);
                btl.endDelay = 60;
                break;
            case EFFECT_STATE_READY: {
                int pad = btl.padButtons;
                if (btl.endDelay != 0) {
                    return;
                }
                if (btl.previousPadButtons == 0 && (pad & PAD_FACE_BUTTONS) != 0) {
                    btl.gameOverPhase = -1;
                }
                break;
            }
            }
        }
        if (btl.endDelay != 0 || btl.gameOverPhase > 0 || btl.ending.bytes.waitForEffects != 0 || btl.cameraState != 0 || btl.pendingOverdriveUnlocks != 0 ||
            SndGetStreamState() != 0 || BATTLE_SYSTEM_MESSAGE() != 0 || MsStoneEffectCheck() != 0) {
            break;
        }
        if (AtelGetStatusWinFadeOut() != 0 || btl.ending.bytes.gameOver != 0) {
            btl.battlePhase = BTL_PHASE_WAIT_END;
            btl.endDelay = btl.ending.bytes.fadeFrames;
            Sg_FadeOut(btl.ending.bytes.fadeFrames);
            if (btl.ending.bytes.gameOver != 0) {
                AtelBGSepFade(btl.ending.bytes.fadeFrames, 0);
                SndMusicVolumeFadeOut(SndGetNowPlayMusic(), btl.ending.bytes.fadeFrames);
            }
        } else {
            btl.battlePhase = BTL_PHASE_WAIT_END;
        }
    case BTL_PHASE_WAIT_END:
        if (btl.endDelay != 0 || btl.sep3dBusy != 0 || SndGetStreamState() != 0 || BATTLE_SYSTEM_MESSAGE() != 0) {
            break;
        }
        if (btl.gameOverPhase != 0) {
            MsEffectForceFree(btl.gameOverEffect);
            btl.battlePhase = BTL_PHASE_WAIT_GAME_OVER_EFFECT;
        } else {
            btl.battlePhase = BTL_PHASE_FINISHED;
        }
        break;
    case BTL_PHASE_WAIT_GAME_OVER_EFFECT:
        if (MsEventEffectGetStat() == EFFECT_STATE_IDLE) {
            btl.battlePhase = BTL_PHASE_FINISHED;
        }
        break;
    }
}

u8 *MsOrderCalc(int *n);
int MsRegistInputCue(int id, int priority, int turnInput, int sub);
int MsLimitTypeTurnCheck(int id, BtlChr *c);

/* Actors already at zero CTB claim input first. The clock advances
 * only on frames where nobody is ready to act. */
int MsBattleProcess_Order(void) {
    int count;
    u8 *order;
    BtlChr *c;
    int i;

    /* EE reads a signed byte even for this zero test. */
    if ((s8)btl.pad11[0] != 0 || btl.commandQueue.inputCount != 0) {
        return 0;
    }
    MsOrderInit();
    for (i = 0; i < BTL_CHR_MAX; i++) {
        c = MsGetChr(i);
        if (c->inputCueCount == 0 && c->participation.bytes.active != 0 && c->condition.bytes.death == 0 && !((c->params.statusFlags >> BTL_ST_STONE) & 1) && c->params.ctb == 0 && c->actionOn != 0) {
            MsOrderRegist(i);
        }
    }
    order = MsOrderCalc(&count);
    if (count > 0) {
        if (MsRegistInputCue(*order, 0, 1, 0) != 0) {
            c = MsGetChr(*order);
            MsLimitTypeTurnCheck(*order, c);
        }
    } else {
        btl.commandQueue.ctbTicks++;
        if ((s8)btl.commandQueue.ctbTicks >= (s8)btl.commandQueue.ctbInterval) {
            btl.commandQueue.ctbTicks = 0;
            for (i = 0; i < BTL_CHR_MAX; i++) {
                c = MsGetChr(i);
                if (c->inputCueCount == 0 && c->participation.bytes.active != 0 && c->condition.bytes.death == 0 && !((c->params.statusFlags >> BTL_ST_STONE) & 1)) {
                    int next_ctb;
                    if (c->params.regenCounter < 0xFF) {
                        c->params.regenCounter++;
                    }
                    next_ctb = c->params.ctb;
                    next_ctb = next_ctb - 1;
                    if (next_ctb <= 0) {
                        next_ctb = 0;
                        c->commandCtbCost = BTL_CTB_DEFAULT_RANK;
                        if (c->actionOn == 0) {
                            next_ctb = c->params.baseCtb;
                        }
                    } else if (btl.forceCtbOne != 0) {
                        next_ctb = 1;
                    }
                    c->params.ctb = next_ctb;
                }
            }
        }
    }
    return -1;
}

int MsCheckChrDamageEnd(BtlChr *c) {
    int r = 0;
    int v;
    if (btl.damageNumbersPending == 0 && c->hitEffectCount == 0 && btl.nextEffectCount == 0) {
        v = ACTION_FINISH;
        r = 1;
    } else {
        v = ACTION_WAIT_HIT_EFFECTS;
    }
    c->actionState = v;
    return r;
}

extern void MsPoisonProcess(int, BtlChr *);
extern void MsEffectFree(int);
extern void MsSetChrPosAfterSummon(int, int, int);
extern void MsSetEscapeFlagAll(int);
extern int MsMagicEffectEnd(int);


void MsBattleProcess_ChrDamage(void)
{
    int i;

    if (MsBtlReadCueLevel() != 0 || MsSEPtransAmount() != 0) {
        return;
    }
    for (i = 0; i < BTL_CHR_MAX; i++) {
        BtlChr *c = MsGetChr(i);
        int done;
        int aeonReturned;
        BattleCommand *cmd;

        if (c->actionState == ACTION_IDLE || c->actionState == ACTION_WAIT_CUE) {
            continue;
        }
        if (c->actionState == ACTION_WAIT_HIT_EFFECTS) {
            MsCheckChrDamageEnd(c);
        } else if ((s8)c->actionPending == 0) { /* Without s8 the load becomes lbu. */
            if (c->effectState == EFFECT_STATE_IDLE || c->effectState == EFFECT_STATE_RELEASE) {
                if (btl.titleWindowFrames > 0 && btl.titleWindowDuration - 0x14 < btl.titleWindowFrames) {
                    continue;
                }
                if (btl.waitPartyDying != 0) {
                    if (MsCheckPartyDying() != 0) {
                        continue;
                    }
                    btl.waitPartyDying = 0;
                }
                if (i == btl.turnEndActor && ((c->targets >> i) & 1) && btl.damageNumbersPending != 0) {
                    continue;
                }
#ifdef FFX_TARGET_SEP28
                printf(g_MsChrDamageEndFmt, i, c->effectState, c->inputCueCount, c->commandCueCount);
#endif
                /* Drain pending hits and release their damage slots. */
                while (MsSetDamage(i, BTL_SELECT_ACTIVE, 0x400) != 0) {
                }
                cmd = MsGetChrCommand2(i);
                if (cmd->actionIndex + 1 >= cmd->actionCount) {
                    MsPoisonProcess(i, c);
                }
                MsCheckChrDamageEnd(c);
            }
        }
        if (c->actionState != ACTION_FINISH) {
            continue;
        }
        done = 1;
        aeonReturned = 0;
        MsEffectFree(i);
        MsMenuCloseTitleWindow(0);
        MsStructClear(&c->command, sizeof(c->command));
        cmd = MsGetChrCommand2(i);
        if (cmd != 0) {
            cmd->actionIndex++;
            if (cmd->actionIndex < cmd->actionCount) {
                done = 0;
                c->actionState = ACTION_WAIT_CUE;
                cmd->cueState = BTL_CUE_READY;
            }
        }
        MsEffectCameraCall(-1, 0);
        MsEffectCameraEnd(1);
        if (btl.keepScreenFocus == 0) {
            MsScreenFocusResetAll();
        }
        switch (c->actionKind) {
        case BTL_ACTION_SUMMON:
            btl.chrMotionOutStarted = 0;
            MsSetChrPosAfterSummon(btl.exchangedForSummonId, btl.summoner, 1);
            MsSetVoiceCheck(btl.summoner, 0xC, 1, 0, 0);
            break;
        case BTL_ACTION_AEON_DEATH:
            aeonReturned = 1;
            MsReturnSummon(0);
            break;
        case BTL_ACTION_DISMISS:
            MsReturnSummon(1);
            break;
        case BTL_ACTION_ESCAPE:
            MsSetEscapeFlag(i, c, 1);
            break;
        case BTL_ACTION_FLEE:
            MsSetEscapeFlagAll(1);
            break;
        case BTL_ACTION_SWITCH:
            MsBtlChrFree(i, 0xC);
            break;
        case BTL_ACTION_CHECK_POSITION:
            btl.ending.bytes.checkPartyPosition = 1;
            break;
        }
        if (btl.musicLowered != 0) {
            btl.musicLowered = 0;
            MsMusicVolume(0x7F, 0x1E);
        }
        btl.parsedCommandId = SLOT_EMPTY;
        btl.touchIgnoredChrs = 0;
        btl.effects.bytes.cursorActive = 0;
        btl.reflected = 0;
        btl.retargetDuringCommand = 0;
        btl.suppressInputCue = 0;
        btl.effects.bytes.stoneEnabled = 1;
#ifndef FFX_BTL_LEGACY
        btl.streamStandbyId = 0;
        btl.lastMessage = 0;
#endif
        MsMagicEffectEnd(i);
#ifdef FFX_BTL_LEGACY
        MsCommandReturnChrStatusAll();
#else
        MsCommandReturnChrStatusAll(-1);
#endif
        MsBattleSpecialCameraFree();
        MsResetAfterImage(c);
        c->castEffectOn = 1;
        c->soundHitCount = -1;
        c->actionKind = 0;
        c->damageFlags = 0;
        c->commandRunning = 0;
        if (c->flags & BTL_CHR_FIXED_IN_ACTION) {
            MsSetBtlChrWeight(i, 1);
        }
        if (done != 0) {
            c->actionState = ACTION_IDLE;
            c->params.doublecast = 0;
#ifndef FFX_TARGET_JP
            btl.doublecastActions = 0;
#endif
            c->weakMotionOff = 0;
            MsDeleteCommandCue(i, c->commandCueIndex, 0);
            MsSetChrWeak(i, -1);
        }
        if (MsCheckRestMotion(i, c) != 0) {
            MsSetMotion(i, 0, 0, 0, 1, 0, 0);
        }
        /* A void prototype moves the commandEndPending load from v1 to v0. */
        EE_PROTO(int (*)(int), Sg_Blur)(0);
        {
            int endPending = btl.commandEndPending;
            if (endPending != 0 && (MsGetEndBattleStatus(0) == 0 || btl.commandQueue.inputCount != 0 || aeonReturned != 0 || btl.forceActionEndCamera != 0)) {
                btl.framesSinceAction = 0;
                btl.commandEndPending = 0;
#ifdef FFX_TARGET_JP
                MsAtelRequestCamera(0, i, CAM_COMMAND_END, 0xFFFF, 1, 1, 0, 0);
#else
#ifdef FFX_BTL_LEGACY
                if (btl.commandQueue.count == 0) {
#else
                if (btl.commandQueue.count == 0 || btl.forceActionEndCamera != 0) {
#endif
                    MsAtelRequestCamera(0, i, CAM_COMMAND_END, 0xFFFF, 1, 1, 0, 0);
                } else {
                    btl.pendingCameraRequest = 1;
                }
#endif
            }
        }
        btl.forceActionEndCamera = 0;
    }
}

int MsCheckRestMotion(int id, BtlChr *c) {
    if (c->directionChangeFlag != 0 && c->commandCueCount == 0 && c->adjustPos == 0 && c->motionPlaying == 0 && c->directionChangeEffect != 0 && g_BtlTurnEndActor != id) {
        return 1;
    }
    return 0;
}

void MsSetDeathAll(void) {
    int i;
    for (i = 0; i < BTL_CHR_MAX; i++) {
        MsSetDeath(i, 1);
    }
}

extern char g_MsSendMenuErrMsg[];
extern int MsCheckRegenBeforeAction(BtlChr *);
extern int MsCheckStatusBeforeAction(int, BtlChr *);
extern void TOSetBtlActiveChr(int);


/* Recheck the front of the queue after applying status effects. They
 * can remove the actor or supply a forced command in place of input. */
void MsBattleProcess_InputCue(void)
{
    BattleCommand ent;

    if (btl.suppressInputCue != 0) {
        return;
    }
    while (1) {
        GsEnt8 *cue = MsGetInputCue();
        int id;
        BtlChr *c;
        int regen;
        int need_menu;

        if (cue == 0 || cue->cueState != BTL_CUE_READY) {
            break;
        }
        id = cue->id;
        if (MsBtlChrNumCheck(id) != 0) {
            c = MsGetChr(id);
            regen = MsCheckRegenBeforeAction(c);
            if (regen == 2) { /* Regen can deal damage to a zombie. */
                if (btl.commandQueue.count != 0) {
                    break;
                }
            } else if (regen == 1) {
                if (btl.damageNumbersPending != 0) {
                    break;
                }
            }
            MsCheckStatusBeforeAction(id, c);
            cue = MsGetInputCue();
            if (cue == 0 || cue->cueState != BTL_CUE_READY) {
                break;
            }
            if (c->condition.bytes.death == 0 && MsGetEndBattleStatus(0) == 0) {
                btl.commandGil = 0;
                btl.voiceStreamId = 0;
                btl.facedTargets = 0;
                btl.latestActor = id;
                btl.pendingUseItem = 0;
                if (btl.commandQueue.count == 0) {
                    MsAtelRequestCamera(0, id, CAM_INPUT, 0xFFFF, 0, 1, 0, 0);
                }
                if (c->inputActionRequested == 0) {
                    c->inputActionRequested = 1;
                    MsActionRequest(id, BTL_NO_ACTOR, BTL_EVENT_INPUT, 0, BTL_REQUEST_SCRIPT_ONLY, 0);
                    if (MsGetRamChrSummon(id) != 0) {
                        MsActionRequest(id, BTL_NO_ACTOR, BTL_EVENT_AEON_INPUT, 1, BTL_REQUEST_SCRIPT_ONLY, 0);
                    }
                }
                if (btl.cameraState != 0) {
                    break;
                }
                cue->cueState = BTL_CUE_RUNNING;
                c->inputCueIndex = 0;
                c->inputActionRequested = 0;
                need_menu = 1;
                if (MsSetDeathSentence(id, c, &ent, cue->sub) != 0) {
                    need_menu = 0;
                } else if (c->params.statusTurns[BTL_SLEEP] != 0) {
                    ent.id = id;
                    ent.actionCount = 0;
                    MsSetBtlCommand(&ent, 0, cue->sub);
                    need_menu = 0;
                } else if ((c->params.statusFlags >> BTL_ST_PROVOKE) & 1) {
                    if (MsSetProvokingCommand(id, c, &ent, cue->sub) != 0) {
                        need_menu = 0;
                    }
                } else if ((c->params.statusFlags >> BTL_ST_BERSERK) & 1) {
                    MsSetBerserkCommand(id, c, &ent, cue->sub, 0);
                    need_menu = 0;
                } else if ((c->params.statusFlags >> BTL_ST_CONFUSE) & 1) {
                    MsSetBerserkCommand(id, c, &ent, cue->sub, 1);
                    need_menu = 0;
                }
                if (need_menu != 0) {
                    if (MsCheckAutoInput(id, c) == 0 || btl.autoOff != 0) {
                        TOSetBtlActiveChr(id);
                    } else {
                        ent.id = id;
                        ent.actionCount = 0;
                        MsSetBtlCommand(&ent, 0, cue->sub);
                    }
                }
                c->params.commandInputActive = 0;
            } else {
                MsDeleteInputCue(id, 0, 0, 0);
            }
        } else {
            MsDeleteInputCue(id, 0, 0, 0);
            MsBattleError(g_MsSendMenuErrMsg);
        }
    }
}

int MsCheckAutoInput(int id, BtlChr *c) {
    s8 r = c->autoInput;
    int v;
    if (id == BTL_YOJIMBO) {
        v = MsGetYoujinbouCom() / 4;
        if ((u8)brnd(0x11) < v) {
            r = 1;
        }
    }
    return r;
}

extern char g_MsCommandCueErrMsg[];
extern int MsDefenseProcess(void);
extern int MsSetRikkuLimit(int, BtlChr *, BattleCommand *);
extern int MsCheckRikkuLimit(int, BtlChr *, BattleCommand *);
extern void MsCheckInputCuePos(int);
extern int MsCalcMagic(BattleCommand *, int);
extern int MsActionTarget(int mask, int sourceId, BattleCommand *command, int sub, int event, int mode);
extern void MsDefenseStartProcess(void);
extern int MsCheckTurnInputCue(int);
extern int MsExeInputCue(int, int);
extern int MsParseCommand(BattleCommand *);
extern int MsCountChrReady(int);
extern int MsSetTargetsMotion(int, BattleCommand *, int, int *);
extern int MsSetChrMimic(int, BtlChr *, BattleCommand *);
int MsCheckChrHold(int id, BtlChr *chr, BattleCommand *command);

/* Only the front command advances. Target recovery, defense, Mix and
 * payment can hold it across frames before MsParseCommand runs. */
int MsCommandCueProcess(void)
{
    int far_cnt;
    int ret = 0;
    int ok;

    if (btl.ending.bytes.checkPartyPosition != 0 || btl.endNumbersPending != 0 || BATTLE_STONE_BUSY || btl.messages.count != 0 || SndGetStreamState() != 0 || BATTLE_SYSTEM_MESSAGE() != 0) {
        return 0;
    }
    while (1) {
        BattleCommand *e = MsGetCommandCue();
        int id;
        BtlChr *c;
        int kind;

        if (e == 0 || e->cueState == BTL_CUE_RUNNING) {
            break;
        }
        id = e->id;
        c = MsGetChr(id);
        /* Keep the signed byte load for the sleep recovery flag. */
        if (c->hitTerminateFlag != 0 || (s8)c->sleepRecoverFlag != 0) {
            break;
        }
        kind = e->sub;
        if (MsBtlChrNumCheck(id) != 0 && (u32)kind < 2) {
            ok = 1;
            switch (e->cueState) {
                case BTL_CUE_WAIT_TARGETS:
                    if (MsCountChrReady(btl.requestedTargets) == 0) {
                        e->cueState = BTL_CUE_RUNNING;
                        c->actionState = ACTION_EXECUTING;
                    }
                    break;
                case BTL_CUE_WAIT_DEFENSE:
                    if (MsDefenseProcess() != 0) {
                        btl.defenseState = 2;
                        e->cueState = BTL_CUE_RUNNING;
                        c->targets = e->actions[e->actionIndex].targets;
                        c->actionState = ACTION_EXECUTING;
                    }
                    break;
                case BTL_CUE_WAIT_PAYMENT:
                    if (MsPaymentProcess(c) != 0) {
                        e->cueState = BTL_CUE_RUNNING;
                        c->actionState = ACTION_EXECUTING;
                        c->params.consent = 0;
                    }
                    break;
                case BTL_CUE_MIX:
                    if (c->adjustPos != 0 || c->dying != 0) {
                        break;
                    }
                    c->targets = 0;
                    c->mixMotion = 1;
                    MsSetMotion(id, MOTION_MIX_START, 1, 0, 1, 0, 0);
                    MsAtelRequestCamera(0, id, CAM_MIX, 0xFFFF, 0, 1, 0, 0);
                    e->cueState = BTL_CUE_WAIT_MIX;
                    /* fallthrough */
                case BTL_CUE_WAIT_MIX:
                    if (MsSetRikkuLimit(id, c, e) != 0) {
                        break;
                    }
                    /* fallthrough */
                default:
                    if (MsCheckRikkuLimit(id, c, e) != 0) {
                        break;
                    }
#ifndef FFX_TARGET_JP
                    if (id == BTL_LULU && MsCheckChrHold(BTL_LULU, c, e) != 0) {
                        break;
                    }
#ifdef FFX_TARGET_SEP28
                    printf(g_MsCommandActionFmt, id, kind, e->actionIndex);
#endif
                    if (btl.pendingCameraRequest != 0) {
                        MsAtelRequestCamera(0, id, CAM_COMMAND_END, 0xFFFF, 1, 1, 0, 0);
                        btl.pendingCameraRequest = 0;
                    }
#endif
                    ret = 1;
                    {
                        int sub = 0;
                        int targets = 0;
                        int mimic_fail = MsSetChrMimic(id, c, e);

                        e->cueState = BTL_CUE_RUNNING;
                        e->reflectStep = 0;
                        c->commandCueIndex = 0;
                        c->actionState = ACTION_STARTED;
                        c->commandRunning = ret;
                        c->activeCommandSub = kind;
                        btl.effects.bytes.cursorActive = ret;
                        btl.commandEndPending = ret;
                        btl.latestActor = id;
                        btl.commandActor = id;
                        btl.turnActor = id;
                        btl.effects.bytes.stoneEnabled = 0;
                        far_cnt = 0;
                        msResetHeadTarget(c);
                        MsCheckInputCuePos(id);
                        MsClearChrMotionSignalAll();
                        if (c->params.statusTurns[BTL_SLEEP] == 0) {
                            if (MsCheckSummon(id, c, kind, e) != 0) {
                                if (e->actionCount == 0) {
                                    c->scriptedCommand = ret;
                                    if (kind == 0) {
                                        MsActionRequest(id, BTL_NO_ACTOR, BTL_EVENT_CHOOSE_ACTION, 1, BTL_REQUEST_QUEUE, e);
                                    } else {
                                        MsActionRequest(id, BTL_NO_ACTOR, BTL_EVENT_REACT, 1, kind, e);
                                    }
                                } else if (e->actionIndex == 0) {
                                    c->scriptedCommand = 0;
                                }
                            }
                            sub = e->actionIndex;
                            targets = e->actions[sub].targets;
                            btl.requestedTargets = targets;
#ifdef FFX_TARGET_SEP28
                            if (targets == 0 || e->actionCount == 0) {
                                printf(g_MsActionErrorFmt, id, kind, targets, e->actionCount, sub);
                            }
#endif
                        }
                        if (e->priority == CUE_AUTO_PHOENIX && MsAutoCommandStatusCheck(c, 1, 1, 1) == 0) {
                            targets = 0;
                            e->actions[sub].targets = 0;
                        }
                        ok = 0;
                        c->actionKind = e->actionKind;
                        if (mimic_fail == 0 && e->actionCount != 0 && MsCalcMagic(e, sub) != 0) {
                            c->targets = targets;
                            MsActionTarget(targets, id, e, sub, BTL_EVENT_TARGETED, BTL_REQUEST_INSERT);
                            if (MsSetTargetsMotion(id, e, sub, &far_cnt) != 0) {
                                c->commandTargets = c->targets;
                                MsCalcCommand(e, sub);
                                {
                                    int tgt = c->targets;
                                    if (tgt == 0 || e->actions[sub].targets != 0) {
                                        c->actionState = ACTION_EXECUTING;
                                        MsPayGIL(btl.commandGil);
                                        if (MsCountChrReady(targets) != 0) {
                                            c->actionState = ACTION_WAIT_CUE;
                                            e->cueState = BTL_CUE_WAIT_TARGETS;
                                        }
                                        if (btl.defenseState != 0) {
                                            MsDefenseStartProcess();
                                            c->actionState = ACTION_WAIT_CUE;
                                            e->cueState = BTL_CUE_WAIT_DEFENSE;
                                        }
                                        ok = 1;
                                    }
                                }
                            }
                        }
                        if (ok == 0) {
#ifdef FFX_TARGET_SEP28
                            printf(g_MsActionFarFmt, far_cnt, (s8)c->scriptedCommand, MsCheckTurnInputCue(id), mimic_fail);
#endif
                            if (mimic_fail != 0) {
                                MsMessageCueRegist(BTL_MSG_COMMAND, id, MESSAGE_COPYCAT_FAILED, BTL_MSG_SKIP_BELOW, BTL_MSG_DURATION);
                            } else {
                                int retry = 0;

                                MsUseItem(id, e, 1);
                                if (far_cnt != 0 && (s8)c->scriptedCommand == 0) {
                                    retry = 1;
                                    MsMessageCueRegist(BTL_MSG_COMMAND, id, MESSAGE_OUT_OF_RANGE, BTL_MSG_SKIP_BELOW, BTL_MSG_DURATION);
                                } else if (c->params.mixResolved != 0) {
                                    retry = 0;
                                    MsMessageCueRegist(BTL_MSG_COMMAND, id, MESSAGE_MIX_FAILED, BTL_MSG_SKIP_BELOW, BTL_MSG_DURATION);
                                    MsSetMotion(id, MOTION_MIX_FAILED, 1, 1, 1, 0, 0);
                                }
                                if (retry != 0 && MsCheckTurnInputCue(id) != 0) {
                                    btl.effects.bytes.cursorActive = 0;
                                    c->actionState = ACTION_IDLE;
                                    c->params.commandInputActive = 1;
                                    MsExeInputCue(id, 0);
                                    MsDeleteCommandCue(id, c->commandCueIndex, 0);
                                }
                            }
                            c->params.useMp = 0;
                            c->params.useOverdrive = 0;
                            c->actionPending = 0;
                        }
                        if (c->params.consent != 0) {
                            MsPaymentProcessStart(c);
                            c->actionState = ACTION_WAIT_CUE;
                            e->cueState = BTL_CUE_WAIT_PAYMENT;
                        }
                    }
                    break;
            }
            if (e->cueState == BTL_CUE_RUNNING && ok != 0) {
                c->command = *e;
                MsParseCommand(e);
            }
            break;
        } else {
            MsDeleteInputCue(id, c->inputCueIndex, 0, 0);
            MsDeleteCommandCue(id, 0, 0);
            MsBattleError(g_MsCommandCueErrMsg);
        }
    }
    return ret;
}

int MsCountChrReady(int mask) {
    int i;
    int n = 0;
    for (i = 0; i < BTL_CHR_MAX; i++) {
        if ((mask >> i) & 1) {
            BtlChr *c = MsGetChr(i);
            if (c->waitForReturn != 0) {
                if (c->attackReturnFlag != 0) {
                    n++;
                }
            }
        }
    }
    return n;
}


/* Remove unreachable targets before starting their reaction motions.
 * The caller uses the range count to decide whether to reopen input. */
int MsSetTargetsMotion(int id, BattleCommand *e, int idx, int *out_far)
{
    int ret = -1;
    int mask = 0;
    int far_cnt = 0;
    int targets;
    int far;
    int allow_dead = 0;
    int resetHeadTarget;
    BattleActionData *cmd;

    targets = e->actions[idx].targets;
    cmd = MsGetCommand(id, 0, -1, &e->actions[idx], 0);

    if (cmd != 0) {
        int i;

        resetHeadTarget = (cmd->flags >> ACTION_RESET_HEAD_TARGET_BIT) & 1;
        allow_dead = (cmd->targeting >> TARGET_ALLOW_DEAD_BIT) & 1;
        far = MsGetCommandFar(id, cmd);

        for (i = 0; i < BTL_CHR_MAX; i++) {
            BtlChr *c = MsGetChr(i);

            if ((targets >> i) & 1) {
                int skip = 0;

                if (far < c->distance && id != i) {
                    skip = 1;
                    far_cnt++;
                } else if (!allow_dead && c->condition.bytes.death != 0) {
                    skip = 2;
                }
                if (skip == 0) {
                    c->actionSourceId = id;
                    mask |= 1 << i;
                    MsSetMotion(c->damageChr, 0x1C, 0, 0, 1, 0, 0);
                    if (id != i && c->condition.bytes.death == 0 && MsAutoCommandStatusCheck(c, 1, 1, 1) != 0) {
                        if (resetHeadTarget != 0) {
                            msResetHeadTarget(c);
                        } else {
                            MsSetHeadTarget(i, 1 << id);
                        }
                    }
                }
            }
        }
#ifdef FFX_BTL_EARLY
        if (cmd->hitCount != 0 || ((cmd->flags >> BTL_ACTION_STEAL) & 1)) {
#else
        if (cmd->hitCount != 0 || ((cmd->flags >> BTL_ACTION_STEAL) & 1) ||
            ((cmd->attackFlags >> BTL_ATTACK_STEAL_GIL) & 1)) {
#endif
            if (mask == 0) {
                ret = 0;
            }
        }
    }
#ifdef FFX_TARGET_SEP28
    printf(g_MsTargetsCheckFmt, targets, mask, far_cnt, ret, allow_dead);
#endif
    if (out_far != 0) {
        *out_far = far_cnt;
    }
    e->actions[idx].targets = mask;
    btl.requestedTargets = mask;
    return ret;
}

void MsSetMouseCamera(int a) {
}

s8 MsGetActiveCursorFlag(int id) {
    s8 r = btl.effects.bytes.cursorActive;
    BtlChr *c;

    if (id != BTL_NO_ACTOR) {
        c = MsGetChr(id);
        if (c->shown == 0 || c->opacity == 0.0) {
            r = 0;
        }
    }
    return r;
}

int MsCheckPartyDying(void) {
    int r = 0;
    int i = 0;
    while (i < 3) {
        u8 id = g_BtlParty[i];
        i++;
        if (id == BTL_NO_ACTOR) continue;
        if (MsGetChr(id)->dying != 0) {
            r = -1;
            break;
        }
    }
    return r;
}

#ifndef FFX_TARGET_JP
int MsCheckChrHold(int id, BtlChr *chr, BattleCommand *command) {
    return chr->weaponDetached[0] != 0;
}
#endif

void MsDebugCameraSleepInit(void) {
    g_BtlDebugCameraSleep = -1;
}

void MsDebugCameraSleep(int sleep) {
    int i;
    int j;
    if (g_BtlDebugCameraSleep != sleep) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 4; j++) {
                g_MsCameras[i].slot[j].suspended = sleep & 1;
            }
        }
        g_BtlDebugCameraSleep = sleep;
    }
}

int MsGetYoujinbouCom(void);
int MsGetSummonEnergy(int id);
int MsCheckStartEffect(int a, int b);
int SndIsReadStatus(void);
int SndGetStreamState(void);
int SndSqsIopSoundSystemStatus(void);
int SndSqsIopSoundErrorStatus(void);

void TODapsString(char *s); /* r4.h */

#ifndef FFX_TARGET_JP
void MsBattleProcess_DebugStatus(void)
{
    char buf[0x40];
    int line = 0;

    sprintf(buf, g_MsDebugStatusPhaseFmt, btl.battlePhase, MsBtlReadCueLevel(), GetCD()->sync(1), MsSEPtransCheckWave(), TkSndReportStatus(), MsGetEndBattleStatus(0));
    TODapsSetPos(0xBC, line * 13 + 8);
    TODapsString(buf);
    TODapsSetPos(0x188, line++ * 13 + 8);
    TODapsString(btl.encounterName);
    sprintf(buf, g_MsDebugStatusSoundFmt, SndSqsIopSoundSystemStatus(), SndSqsIopSoundErrorStatus(), btl.sep3dBusy);
    TODapsSetPos(0xEC, line++ * 13 + 8);
    TODapsString(buf);
#ifndef FFX_BTL_LEGACY
    sprintf(buf, g_MsDebugStatusVsFmt, btl.streamStandbyId, btl.lastMessage);
    TODapsSetPos(0x140, line++ * 13 + 8);
    TODapsString(buf);
#endif
    if (btl.summonExchanged != 0) {
        sprintf(buf, g_MsDebugStatusYoujinbouFmt, MsGetYoujinbouCom(), MsGetSummonEnergy(BTL_CINDY),
                MsGetSummonEnergy(BTL_SANDY), MsGetSummonEnergy(BTL_MINDY));
        TODapsSetPos(0x110, line++ * 13 + 8);
        TODapsString(buf);
    }
    if (btl.parsedCommandId != SLOT_EMPTY) {
        u8 c = btl.commandActor;
        sprintf(buf, g_MsDebugStatusMotionFmt, c, btl.parsedCommandId, MsGetMotionNum(c));
        TODapsSetPos(0xC8, line * 13 + 8);
        TODapsString(buf);
    }
    sprintf(buf, g_MsDebugStatusEventFmt, btl.cameraState, btl.systemRequestIsVoice, btl.effects.bytes.actorId, btl.effects.bytes.effectId);
    TODapsSetPos(0x164, line++ * 13 + 8);
    TODapsString(buf);
    if (btl.readEffectId >= 0) {
        BtlChr *c = MsGetChr(btl.commandActor);
        int y;

        sprintf(buf, g_MsDebugStatusEffectStateFmt, c->effectState, btl.readEffectId);
        y = line++ * 13 + 8;
        TODapsSetPos(0x104, y);
        TODapsString(buf);
        sprintf(buf, g_MsDebugStatusChrFlagsFmt, MsCheckChrMotionAll(0), c->adjustPos, c->dying, c->motionPlaying, c->moveFlag);
        TODapsSetPos(0x158, y);
        TODapsString(buf);
        sprintf(buf, g_MsDebugStatusReadFmt, c->readPending, MsCheckStartEffect(c->id, c->targets), btl.effectWait, SndIsReadStatus(), SndGetStreamState());
        TODapsSetPos(0x110, line++ * 13 + 8);
        TODapsString(buf);
    }
    if (btl.debugFrameCounter >= 0) {
        btl.debugFrameCounter++;
        sprintf(buf, g_MsDebugStatusCounterFmt, btl.debugFrameCounter);
        TODapsSetPos(0x1C4, line * 13 + 8);
        TODapsString(buf);
    }
}
#endif

int MsSetBerserkCommand(int id, BtlChr *c, BattleCommand *e, int sub, int sameSide) {
    int r = 0;
    int forced;
    int cmd;
    int targets;
    if (e != 0) {
        forced = c->params.forcedCommand;
        targets = MsGetCommandTarget(id, forced, sameSide, 1);
        if (forced != 0 && targets > 0) {
            cmd = forced;
            r = -1;
        } else {
            r = -2;
            cmd = SLOT_EMPTY;
            targets = 0;
        }
        e->id = id;
        e->actionCount = 1;
        e->actions[0].commandIds[0] = cmd;
        e->actions[0].commandIds[1] = SLOT_EMPTY;
        e->actions[0].targets = targets;
        MsSetBtlCommand(e, 0, sub);
    }
    return r;
}

int MsSetProvokingCommand(int id, BtlChr *c, BattleCommand *e, int sub) {
    int r = 0;

    if (e != 0) {
        int prov_id = c->params.provokerId;
        int forced = c->params.forcedCommand;
        int cmd;
        BtlChr *prov = MsGetChr(prov_id);
        if (prov->participation.bytes.active == 0 || (prov->condition.packed & BATTLE_DEATH_OR_STONE_MASK) != 0) {
            c->params.statusFlags &= ~(1 << BTL_ST_PROVOKE);
            return 0;
        }
        if (c->params.provokeCommandFlag != 0) {
            return 0;
        }
        {
            BattleActionData *t;
            int mask = BTL_SELECT_MONSTERS;
            if (MsGetRamChrMonster(prov_id) == 0) {
                mask = BTL_SELECT_PARTY;
            }
            t = MsGetComData(forced, 0);
#ifdef FFX_BTL_LEGACY
            mask = MsGetCursorTarget(id, mask, t, 1);
#else
            mask = MsGetCursorTarget(id, mask, t, forced, 1);
#endif
            if ((mask >> prov_id) & 1) {
                switch ((t->targeting >> 2) & 3) {
                case TARGET_SINGLE:
                case TARGET_SELF:
                    mask = 1 << prov_id;
                    break;
                case TARGET_GROUP:
                    {
                        int i;
                        int grp = MsGetChrGroup(prov_id);
                        for (i = 0; i < BTL_CHR_MAX; i++) {
                            if ((mask >> i) & 1) {
                                if (MsGetChrGroup(i) != grp) {
                                    mask &= ~(1 << i);
                                }
                            }
                        }
                    }
                    break;
                case TARGET_ALL:
                    break;
                default:
                    mask = 0;
                    break;
                }
            } else {
                mask = 0;
            }
            if (forced != 0 && mask > 0) {
                cmd = forced;
                r = -1;
            } else {
                r = -2;
                cmd = SLOT_EMPTY;
                mask = 0;
            }
            e->id = id;
            e->actions[0].targets = mask;
            e->actionCount = 1;
            e->actions[0].commandIds[0] = cmd;
            e->actions[0].commandIds[1] = SLOT_EMPTY;
            MsSetBtlCommand(e, 0, sub);
        }
    }
    return r;
}

int MsGetCommandTarget(int id, int commandId, int mode, int cursorArg) {
    BattleActionData *t = MsGetComData(commandId, 0);
    int r;
    int out;

    if (mode < 0) {
        mode = ((t->targeting >> 1) & 1) ^ 1;
    }
    if (MsGetRamChrMonster(id) == 0) {
        r = (u8)mode ? BTL_SELECT_PARTY : BTL_SELECT_MONSTERS;
    } else {
        r = (u8)mode ? BTL_SELECT_MONSTERS : BTL_SELECT_PARTY;
    }
#ifdef FFX_BTL_LEGACY
    r = MsGetCursorTarget(id, r, t, cursorArg);
#else
    r = MsGetCursorTarget(id, r, t, commandId, cursorArg);
#endif
    switch ((t->targeting >> 2) & 3) {
    case TARGET_SINGLE:
        if (r != 0) {
            MsActTargetSearch(id, r, BTL_STAT_ANY, 0, 4, 0, 1, &out);
            r = 1 << out;
        }
        break;
    case TARGET_GROUP:
        r = MsGetRandomGroupTarget(r);
        break;
    case TARGET_ALL:
        break;
    case TARGET_SELF:
        r = 1 << id;
        break;
    }
    return r;
}

#ifdef FFX_BTL_LEGACY
int MsGetCursorTarget(int id, int kind, BattleActionData *t, int unused) {
#else
int MsGetCursorTarget(int id, int kind, BattleActionData *t, int commandId, int unused) {
#endif
    int mask;
    int i;
    int fail;
    int far;

    mask = MsGetChrBit(id, kind, 0, 1);
    for (i = 0; i < BTL_CHR_MAX; i++) {
        if ((mask >> i) & 1) {
            fail = 0;
            if (MsGetChrCursorFlag(i) == 0) {
                fail = 1;
            }
#ifdef FFX_BTL_LEGACY
            if (MsGetChrEventFlag(i)) {
                if (!((t->targeting >> TARGET_EVENT_ACTOR_BIT) & 1)) {
                    fail = 1;
                }
            } else if (!((t->targeting >> TARGET_NORMAL_ACTOR_BIT) & 1)) {
                fail = 1;
            }
#else
            switch (MsGetChrEventFlag(i, commandId)) {
            case 1:
                if (!((t->targeting >> TARGET_EVENT_ACTOR_BIT) & 1)) {
                    fail = 1;
                }
                break;
            case 0:
                if (!((t->targeting >> TARGET_NORMAL_ACTOR_BIT) & 1)) {
                    fail = 1;
                }
                break;
            case 2:
                fail = 1;
                break;
            }
#endif
            far = MsGetCommandFar(id, t);
            if (far < MsGetChrDist(i)) {
                if (id != i) {
                    fail = 1;
                }
            }
            if (MsGetChrStatDeath(i) != 0) {
                if (!((t->targeting >> TARGET_ALLOW_DEAD_BIT) & 1)) {
                    fail = 1;
                }
            }
            if (fail != 0) {
                mask &= ~(1 << i);
            }
        }
    }
    return mask;
}

int MsSetDeathSentence(int id, BtlChr *c, BattleCommand *e, int sub) {
    int r = 0;
    if ((c->params.statusFlags2 >> BTL_ST2_DOOM) & 1) {
        if (c->params.commandInputActive == 0 && e != 0) {
            if (c->params.doomCount == 0 || --c->params.doomCount == 0) {
                r = 1;
                e->actions[0].commandIds[0] = BTL_CMD_DEATH;
                e->actions[0].commandIds[1] = SLOT_EMPTY;
                e->actions[0].targets = 1 << id;
                e->id = id;
                e->actionCount = 1;
                MsSetBtlCommand(e, 0, sub);
            }
        }
    }
    return r;
}

int MsCheckTargetsGone(int mask, BattleActionData *command);
int MsCheckSameSide(int id, int mask);

/* Copycat reuses the saved action list. Retarget missing actors on
 * the original side and cap a copied payment at the current gil. */
int MsSetChrMimic(int id, BtlChr *c, BattleCommand *ent) {
    int cmd_id;
    int ret = 0;
    int flag = 0;
    int idx = ent->actionIndex;
    int i;

    if (ent->sub == 0 && idx == 0 && id < BTL_VALEFOR) {
        for (i = 0; i < 2; i++) {
            cmd_id = ent->actions[idx].commandIds[i];
            if (cmd_id == BTL_CMD_COPYCAT) {
#ifdef FFX_TARGET_SEP28
                printf(g_MsMimicFmt);
#endif
                flag = -1;
                break;
            }
            if (cmd_id != SLOT_EMPTY) {
                BattleActionData *cd = MsGetComData(cmd_id, 0);
                flag |= (cd->flags >> ACTION_COPYABLE_BIT) & 1;
#ifdef FFX_TARGET_SEP28
                printf(g_MsMimicFlagFmt, id, flag, cmd_id, (cd->flags >> ACTION_COPYABLE_BIT) & 1);
#endif
            }
        }
    }
    if (flag < 0) {
        *ent = btl.mimicCommand;
        ent->id = id;
        if (ent->actionCount == 0) {
            ret = 1;
        }
        if (MsUseItem(id, ent, -1) != 0) {
            ret = 1;
        }
        if (ret == 0) {
            for (i = 0; i < ent->actionCount; i++) {
                BattleAction *sub = &ent->actions[i];
                u32 targets = sub->targets;
                BattleActionData *cmd = MsGetCommand(id, 0, -1, sub, &cmd_id);
                if (((cmd->targeting >> 2) & 3) == TARGET_SELF) {
                    targets = 1 << id;
                }
                if (MsCheckTargetsGone(targets, cmd) != 0) {
#ifdef FFX_TARGET_SEP28
                    printf(g_MsMimicCheckFmt, i, cmd_id, targets);
#endif
                    targets = MsGetCommandTarget(id, cmd_id, MsCheckSameSide(id, targets), 1);
#ifdef FFX_TARGET_SEP28
                    printf(g_MsMimicTargetsFmt, targets);
#endif
                }
                sub->targets = targets;
            }
            c->params.mimicPending = 1;
            {
                int cost = btl.mimicGil;
                int available = MsGetGIL();
                if (available < cost) {
                    cost = available;
                }
                btl.commandGil = cost;
            }
        }
    }
    if (flag != 0) {
        btl.mimicCommand = *ent;
        btl.mimicGil = btl.commandGil;
    }
    return ret;
}

int MsCheckTargetsGone(int mask, BattleActionData *command)
{
    int result;
    int valid = 0;
    int selected = 0;
    int i = 0;
    int allow_dead = (command->targeting >> TARGET_ALLOW_DEAD_BIT) & 1;

    result = 1;
    for (; i < BTL_CHR_MAX; i++) {
        if ((mask >> i) & 1) {
            BtlChr *c;

            selected++;
            c = MsGetChr(i);
            if (c->participation.bytes.active && c->cursorOn) {
                if (!MsGetChrStatDeath(i) || allow_dead) {
                    valid++;
                }
            }
        }
    }
    if (selected > 0 && valid >= selected) {
        result = 0;
    }
    return result;
}

int MsCheckSameSide(int id, int mask) {
    int r = 1;
    int i;
    for (i = 0; i < BTL_CHR_MAX; i++) {
        if ((mask >> i) & 1) {
            if (MsGetRamChrMonster(id) != MsGetRamChrMonster(i)) {
                r = 0;
            }
            break;
        }
    }
    return r;
}

void MsInitMimic(void) {
    MsStructClear(&g_BtlMimic, sizeof(g_BtlMimic));
}

int MsGetCommandFar(int id, BattleActionData *command) {
    int range = (command->targeting >> 7) & 3;
    if ((command->targeting >> 9) & 1) {
        if (id == BTL_WAKKA || id == BTL_VALEFOR || id == BTL_ANIMA) {
            range = 3;
        }
    }
    return range;
}

/* Pick uniformly among non-empty groups, then include every candidate
 * in the chosen group regardless of the number of actors in it. */
s32 MsGetRandomGroupTarget(s32 r) {
    u8 sp[8];
    u8 *p;
    s32 i;
    s32 cnt;
    s32 rnd;
    s32 acc;
    s32 ret;

    p = &sp[7];
    for (i = 7; i >= 0; i--) {
        *p = 0;
        p--;
    }
    for (i = 0; i < BTL_CHR_MAX; i++) {
        if ((r >> i) & 1) {
            sp[MsGetChrGroup(i)]++;
        }
    }
    cnt = 0;
    for (i = 0; i < 8; i++) {
        if (sp[i] != 0) {
            cnt++;
        }
    }
    ret = 0;
    if (cnt != 0) {
        rnd = brnd(5) % cnt;
        acc = 0;
        cnt = rnd;
        for (i = 0; i < 8; i++) {
            if (sp[i] != 0) {
                acc++;
                if (acc > rnd) {
                    cnt = i;
                    break;
                }
            }
        }
        for (i = 0; i < BTL_CHR_MAX; i++) {
            if (((r >> i) & 1) && (MsGetChrGroup(i) == cnt)) {
                ret |= 1 << i;
            }
        }
    }
    return ret;
}

s32 MsGetCommandTarget2(s32 id, s32 commandId, s32 mode, s32 cursorArg) {
    BattleActionData *t = MsGetComData(commandId, 0);
    s32 r;

    if (mode >= 0 && (mode & TARGET_EXPLICIT_ID)) {
        r = (u8)mode;
    } else {
        if (mode < 0) {
            mode = ((t->targeting >> 1) & 1) ^ 1;
        }
        if (MsGetRamChrMonster(id) == 0) {
            r = (u8)mode ? BTL_SELECT_PARTY : BTL_SELECT_MONSTERS;
        } else {
            r = (u8)mode ? BTL_SELECT_MONSTERS : BTL_SELECT_PARTY;
        }
    }
#ifdef FFX_BTL_LEGACY
    r = MsGetCursorTarget(id, r, t, cursorArg);
#else
    r = MsGetCursorTarget(id, r, t, commandId, cursorArg);
#endif
    if (mode >= 0 && (mode & TARGET_EXCLUDE_SELF)) {
        r &= ~(1 << id);
    }
    return r;
}

int MsGetSameTarget(int id, int candidates, int mask, int commandId) {
    BattleActionData *t = MsGetComData(commandId, 0);
    int r;
    int v;
    int i;

    switch ((t->targeting >> 2) & 3) {
    case TARGET_SINGLE:
        break;
    case TARGET_ALL:
        mask = candidates;
        break;
    case TARGET_GROUP:
        r = mask;
        v = -1;
        for (i = 0; i < BTL_CHR_MAX; i++) {
            if ((mask >> i) & 1) {
                v = MsGetChrGroup(i);
                break;
            }
        }
        for (i = 0; i < BTL_CHR_MAX; i++) {
            if ((candidates >> i) & 1) {
                if (v == MsGetChrGroup(i)) {
                    r |= 1 << i;
                }
            }
        }
        mask = r;
        break;
    case TARGET_SELF:
        mask = 1 << id;
        break;
    }
    return mask;
}

void MsStructClear(void *p, int size) {
    s8 *dst = p;

    if (size > 0) {
        do {
            *dst++ = 0;
        } while (--size != 0);
    }
}

void MsStructFill(u16 *p, int size, int value) {
    int i;
    for (i = 0; i < size / 2; i++) {
        *p++ = value;
    }
}

#if defined(FFX_TARGET_OPM) || defined(FFX_TARGET_SEP28)
extern char g_MsBattleErrorFmt[];
#endif

void MsBattleError(char *name) {
#if defined(FFX_TARGET_OPM) || defined(FFX_TARGET_SEP28)
    printf(g_MsBattleErrorFmt, name);
#endif
    while (1) {
    }
}
