/* tu_195 0x1c8c80-0x1ccc10: low; ~Ms (config/tu_map.tsv) */
#include "common.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_number_event.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_fx_ext.h"

void MsBattleProcess_Status(void);
void MsBattleProcess_ChrDamage(void);
void MsBattleProcess_InputCue(void);
void MsDebugCameraSleep(int v);
void MsBattleProcess_DebugStatus(void);

int MsInsertInputCue(int id, int a, int b, int c, int d, int e);
int MsInsertCommandCue(int id, BattleCommand *e, int n, int a, int b, int c, int d);
int MsGetChrCursorFlag(int id);
int MsGetChrDist(int id);

extern const s8 _d_00576479 __asm__("g_FFXPcFlag");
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

void MsBattleProcess(void)
{
    int pad;
    int dbg;

    MsBtlReadManage();
    dbg = _d_00576479;
    if (dbg == 1) {
        MsDebugCameraSleep((s8)D_003172F0.debugCameraSleepOn);
    }
    if (MsBattleGetStatus() != 0) {
        if (TODebugGetPadPrintFlag() != 0) {
            MsBattleProcess_DebugStatus();
        }
        pad = TkGetControlerHist(0, 0, 0);
        D_003172F0.padButtons = pad;
        D_003172F0.sep3dBusy = MsSEP3Dprocess();
        D_003172F0.framesSinceAction++;
        D_003172F0.hasPreviewCommand = 0;
        D_003172F0.lastChrSound = 0;
        D_003172F0.lastRegSound = 0;
        if (D_003172F0.pauseCount != 0) {
            D_003172F0.pauseCount--;
        }
        if (D_003172F0.titleWindowFrames > 0) {
            D_003172F0.titleWindowFrames--;
            if (D_003172F0.titleWindowFrames <= 0) {
                MsMenuCloseTitleWindow(0);
            }
        }
        if (D_003172F0.ending.bytes.checkPartyPosition != 0) {
            D_003172F0.ending.bytes.partyMoving = MsCheckPlyBtlPosAll();
            if (D_003172F0.ending.bytes.partyMoving == 0) {
                D_003172F0.ending.bytes.checkPartyPosition = 0;
                MsResetNormalCalc();
            }
        }
        MsSEPtransProcess();
        if (MsBattleCanProgress() != 0 && D_003172F0.battlePhase == 1) {
            MsBattleProcess_Order();
        }
        MsBattleProcess_ChrDamage();
        MsSetDeathAll();
        MsStoneEffectProcess();
        D_003172F0.hitMotionActive = MsCheckChrHitMotionAll();
        if (D_003172F0.phaseDelay != 0) {
            D_003172F0.phaseDelay--;
        }
        if (D_003172F0.endDelay != 0) {
            D_003172F0.endDelay--;
        }
        if (MsBattleCanProgress() != 0) {
            if (D_003172F0.phaseDelay == 0) {
                MsBattleProcess_Status();
            }
            if (D_003172F0.battlePhase == 1) {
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
            D_003172F0.battleResult = 6;
        }
        if (_d_00576479 == 1) {
            if ((pad & 0x800) && MsCheckSoftResetOk() != 0) {
                D_003172F0.battlePhase = 1;
                D_003172F0.battleResult = 5;
            }
            if (D_003172F0.battlePhase == 1 && (pad & 0x4F) == 0x4F) {
                opd_exit_from_ovl();
                MsNowMusicStop();
                MsCameraInit();
                if (pad & 0x20) {
                    MsBattleAllFree();
                    MsEtEffectFree();
                    MsBattleMemInit();
                    MsEnvInit();
                    MsBattleInit();
                    MsEffectInit();
                }
                MsBattleExe(0, (s16)D_003172F0.fieldIndex, D_003172F0.groupIndex, D_003172F0.memberIndex);
                return;
            }
        }
        if (D_003172F0.battlePhase == 0x21 || D_003172F0.battleResult == 5 || D_003172F0.battleResult == 6) {
            MsAtelResetMoveCameraID(2);
            SndSetReverbPlaySwitch(0);
            Sg_SetKeepFps(D_003172F0.savedKeepFps);
            TOAllClearMessageWindow();
            AtelGetNowEventJumpMapNo();
            MsBtlGetTerm();
            if (D_003172F0.noSaveUpdate == 0) {
                MsSetSaveData();
            }
            MsBattleFree();
            AtelBattleEndCallback(D_003172F0.startedByScript, ((D_003172F0.currentField->id) << 16) | D_003172F0.currentMember->sceneId, D_003172F0.battleMapNo, D_003172F0.battleResult);
            D_003172F0.startedByScript = 0;
        }
        D_003172F0.previousPadButtons = D_003172F0.padButtons;
    } else {
        if (dbg == 1 && FFXIsDebug() != 0 && (TkGetControlerHist(0, 0, 0) & 0x4F) == 0x4F) {
            TOAllClearMessageWindow();
            MsBattleLabelExe(func_204B198(), 0, 0);
        }
        if (D_003172F0.encountRequest != 0) {
            MsBattleExe(0, (s16)D_003172F0.fieldIndex, D_003172F0.groupIndex, D_003172F0.memberIndex);
        }
    }
    MsEventEffectProcess();
}

s32 MsBattleCanProgress(void) {
    if ((D_003172F0.pauseCount != 0) || (D_003172F0.hitMotionActive != 0) || (D_003172F0.turnEndActor >= 0) || (D_003172F0.messages.count != 0) || (D_003172F0.cameraState != 0)) {
        return 0;
    }
    if (D_003172F0.pendingOverdriveUnlocks != 0) {
        return 0;
    }
    return (D_003172F0.effects.packed & BATTLE_STONE_BUSY_MASK) ? 0 : -1;
}

int MsCheckSoftResetOk(void) {
    int r = 0;
    if (MsBtlReadCueLevel() == 0 && MsSEPtransAmount() == 0 && msVoiceCheckStanby(1) == 0 && D_003172F0.battlePhase == 1 && MsEffectCheck() == 0 && D_003172F0.encountEffectKey == 0 && D_003172F0.effectWait == 0) {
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
        for (i = 0; i < 18; i++) {
            if (MsGetChr(i)->adjustPos == 0) {
                continue;
            }
            D_003172F0.touchIgnoredChrs |= 1 << i;
            r = 1;
            break;
        }
    }
    return r;
}

int MsCheckChrBtlPosAll(void) {
    int r = 0;
    int i = 0;
    while (i < 0x1F) {
        if (MsGetChr(i)->adjustPos != 0) {
            D_003172F0.effects.bytes.actorId = i;
            r = 1;
            D_003172F0.effects.bytes.effectId = 0xFE;
            break;
        }
        i++;
    }
    return r;
}

int MsCheckChrMotionAll(int mode) {
    int r = 0;
    int i;
    for (i = 0; i < 18; i++) {
        BtlChr *c = MsGetChr(i);
        if (c->motionPlaying == 0 && (c->dying == 0 || mode != 2)) {
            continue;
        }
        if (mode != 0) {
            D_003172F0.touchIgnoredChrs |= 1 << i;
        }
        r = 1;
        break;
    }
    return r;
}

void MsSetBtlTarget(int a, int b) {
    GameState *g = &D_003172F0;
    g->requestedTargets = b;
    if (g->facedTargets != b) {
        if (g->commandQueue.count == 0 || g->retargetDuringCommand != 0) {
            MsSetTargetDir(a, b);
            MsSetHeadTarget(a, b);
            MsAtelRequestCamera(0, a, 0x19, 0xFFFF, 1, 1, 0, 0);
            g->facedTargets = g->requestedTargets;
        }
    }
}

void MsResetBtlTarget(int a) {
    if (D_003172F0.commandQueue.count == 0) {
        MsSetHeadTarget(a, 0);
        MsAtelRequestCamera(0, a, 0x84, 0xFFFF, 0, 1, 0, 0);
    }
    *(u32 *)&D_003172F0.facedTargets = 0xFFFFFFFF;
}

void MsSetMenuCommand(BattleCommand *e) {
    D_003172F0.hasPreviewCommand = 1;
    D_003172F0.previewCommand = *e;
}

int MsSetBtlCommand(BattleCommand *p, int a, int b) {
    int r = -1;
    D_003172F0.ending.bytes.f2127 = 0;
    if (p != 0) {
        int id = p->id;
        BtlChr *c = MsGetChr(id);
        D_003172F0.commandGil = a;
        if (MsBtlChrNumCheck(id) != 0 && (u32)b < 2) {
            if (MsRegistCommandCue(id, p, 0, 0, b) != 0) {
                return 0;
            }
            MsDeleteInputCue(id, c->inputCueIndex, 0, 0);
        }
    }
    return r;
}

int MsInsertBtlCommand(BattleCommand *e, int a, int b, int c) {
    if (e != 0) {
        int id = e->id;
        BtlChr *chr = MsGetChr(id);
        if (MsBtlChrNumCheck(id) != 0 && (u32)b < 2) {
            if (MsInsertInputCue(id, a, 0, b, c, 1) != 0) {
                if (MsInsertCommandCue(id, e, 0, a, b, 0, c) != 0) {
                    return 0;
                }
                MsDeleteInputCue(id, chr->inputCueIndex, 0, 0);
            }
        }
    }
    return -1;
}


int MsGetEndBattleStatus(int unused) {
    int status = 0;
    int alive = 0;
    int active = 0;
    int i;

    for (i = 0; i < 7; i++) {
        u8 id = g_BtlParty[i];
        if (id != 0xFF) {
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
        status = 1;
    } else if (active == 0) {
        status = 3;
    } else {
        int allDead = 1;
        for (i = 0; i < 8; i++) {
            BtlChr *m = MsGetMon(i);
            if (m->participation.bytes.active != 0 && m->existFlag != 0 && (m->condition.packed & BATTLE_DEATH_OR_STONE_MASK) == 0) {
                allDead = 0;
            }
        }
        if (allDead != 0) {
            status = (D_003172F0.defeatedMonsters != 0) ? 2 : 4;
        }
    }
    if ((u8)D_003172F0.ending.bytes.result != 0) {
        status = (u8)D_003172F0.ending.bytes.result;
    }
    return status;
}

void MsSetEndDirAll(void) {
    int i;
    for (i = 0; i < 31; i++) {
        msSetEndDir(MsGetChr(i));
    }
}

void msSetEndDir(BtlChr *c) {
    c->targetDirection = c->battleDirections[(s8)c->battleDirectionIndex] + 3.1415927f;
}

extern void MsSetPartyRelifeTime(void);
extern int MsDeathYoujinbou(int);
extern int MsInsertChrCommand(int, int, int);
extern void MsReturnSummon(int);
extern void MsCommandReturnChrStatusAll(int);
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

void MsBattleProcess_Status(void)
{
    register BtlChr *r_16_1 __asm__("$16");
    int st = D_003172F0.battlePhase;
    switch (st) {
    case 1:
        if (MsGetEndBattleStatus(0) != 0) {
            D_003172F0.battlePhase = 2;
        }
        break;
    case 2:
        if (D_003172F0.commandQueue.count == 0 && D_003172F0.numberCount == 0) {
            int st2 = MsGetEndBattleStatus(0);
            int f2118 = D_003172F0.summoner;
            if (f2118 != 0 && D_003172F0.noSummonReturn == 0 && (st2 == 1 || st2 == 3)) {
                BtlChr *c;
                st = MsCheckMegas(f2118);
                c = MsGetChr(st);
                MsSetPartyRelifeTime();
                MsDeathYoujinbou(st);
                {
                    if (c->params.deathMode == 1) {
                        MsInsertChrCommand(st, c->deathSourceId, 2);
                    } else {
                        MsReturnSummon(0);
                        MsCommandReturnChrStatusAll(0);
                    }
                }
                D_003172F0.battlePhase = 1;
            } else if (st2 != 0) {
                D_003172F0.battlePhase = 0x17;
            } else {
                D_003172F0.battlePhase = 1;
            }
        }
        if (D_003172F0.battlePhase != 0x17) {
            break;
        }
    case 0x17:
        if (SndIsReadStatus() != 0 || SndGetStreamState() != 0 || SndIsReadShoutVoiceStatus() != 0 || MsSystemMessageCheck() != 0) {
            break;
        }
        {
            int end_st = MsGetEndBattleStatus(0);
            D_003172F0.battlePhase = 0x18;
            D_003172F0.ending.bytes.result = end_st;
        }
        MsAtelRequestSystemCheckExe(4, 1, 0, 0);
    case 0x18: {
        GameState *g = &D_003172F0;
        if (g->cameraState != 0 || SndIsReadStatus() != 0 || SndGetStreamState() != 0 || SndIsReadShoutVoiceStatus() != 0 || MsSystemMessageCheck() != 0) {
            break;
        }
        TOAllCloseMessageWindow();
        {
            int wait = 0;
            int fade;
            int bgm;
            st = 0x1B;
            switch (g->ending.bytes.result) {
            case 2: {
                int ff = AtelGetPlayStatusFanfare();
                if (ff == 1) {
                    fade = 0xC;
                    bgm = 0x8A;
                    __asm__(""); /* DEBT(ORDER): load both fanfare constants before setting the flag. */
                    g->ending.bytes.fanfare = ff;
                    wait = 0xA;
                    goto set_bgm; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                break;
            }
            case 1:
                if (AtelGetPlayStatusGameOver() != 0) {
                    fade = 0x14;
                    bgm = 0x8C;
                    __asm__("" : "+r"(fade), "+r"(bgm)); /* DEBT(ORDER): load both game over constants before setting the flag. */
                    g->ending.bytes.gameOver = 1;
                    wait = 0x1E;
                set_bgm:
                    g->endMusic = bgm;
                    g->musicFadeFrames = fade;
                    st = 0x19;
                }
                break;
            case 4:
                wait = 0x1E;
                break;
            }
            D_003172F0.battlePhase = st;
            D_003172F0.phaseDelay = wait;
        }
        break;
    }
    case 0x19:
        D_003172F0.battlePhase = 0x1A;
        D_003172F0.phaseDelay = D_003172F0.musicFadeFrames;
        SndMusicVolumeFadeOut(SndGetNowPlayMusic(), D_003172F0.musicFadeFrames);
        return;
    case 0x1A: {
        int _z = 0;
        if (_z) {
            ((void (*)(int, int, int, int, int, int, int, int, int))0)(0, 0, 0, 0, 0, 0, 0, 0, 0);
        }
        D_003172F0.phaseDelay = 0xA;
        MsMusicReadStart(D_003172F0.endMusic);
        D_003172F0.battlePhase = 0x1B;
        break;
    }
    case 0x1C:
        if (MsMusicSync(D_003172F0.endMusic) != 0) {
            D_003172F0.battlePhase = 0x1D;
        }
        break;
    case 0x1B: {
        int busy = 0;
        int i;
        for (i = 0; i < 31; i++) {
            BtlChr *c = MsGetChr(i);
            if (MsCheckRestMotion(i, c) != 0) {
                MsSetMotion(i, 0, 0, 0, 1, 0, 0);
            }
            if (c->condition.bytes.stone == 0 && c->shown != 0) {
                if (c->adjustPos != 0 || c->directionFramesLeft != 0 || c->moveMode != 0 || (c->directionChangeFlag != 0 && c->directionChangeEffect != 0)) {
                    D_003172F0.effects.bytes.actorId = i;
                    busy = 1;
                    D_003172F0.effects.bytes.effectId = 0xFD;
                    break;
                }
            }
        }
        if (busy != 0) {
            break;
        }
        if ((D_003172F0.ending.packed & BATTLE_END_MUSIC_MASK) != 0) {
            D_003172F0.battlePhase = 0x1C;
            break;
        }
        D_003172F0.battlePhase = 0x1D;
    }
    case 0x1D: {
        int sys = -1;
        int cam = -1;
        int wait1 = 0;
        int wait2 = 0xA;
        D_003172F0.battlePhase = 0x1E;
        D_003172F0.battleResult = D_003172F0.ending.bytes.result;
        MsSetEndDirAll();
        MsEffectSepClearAll();
        switch ((s8)(D_003172F0.battleResult - 1)) {
        case 0:
            wait2 = 0x2D;
            wait1 = 0x3C;
            sys = 1;
            cam = 0x43;
            break;
        case 1:
            sys = 0;
            wait1 = 0x58;
            cam = 0x42;
            break;
        case 2:
        case 4:
            sys = 2;
            cam = 0x44;
            break;
        case 3:
            sys = 3;
            cam = 0x45;
            break;
        }
        if (sys >= 0) {
            MsAtelRequestSystemCheckExe(sys, 1, 0, 0);
        }
        if (AtelGetStatusWinFadeOut() == 0 && D_003172F0.ending.bytes.gameOver == 0) {
            D_003172F0.ending.bytes.waitForEffects = 1;
            if (D_003172F0.battleResult != 2 || D_003172F0.ending.bytes.fanfare == 0) {
                wait1 = 0;
            }
        } else {
            if (cam >= 0) {
                MsAtelRequestCamera(0, 0xFF, cam, 0xFFFF, 1, 1, 0, 0);
            }
        }
        D_003172F0.endDelay = wait1;
        D_003172F0.ending.bytes.fadeFrames = wait2;
        D_003172F0.phaseDelay = 0;
        MsLimitTypeWinCheck();
        {
            int f24 = D_003172F0.ending.bytes.gameOver;
            if (f24 != 0 && D_003172F0.noEffectLoad == 0) {
                D_003172F0.gameOverPhase = 1;
                *(s32 *)&D_003172F0.previousPadButtons = -1;
            }
        }
    }
    case 0x1E:
        if (D_003172F0.ending.bytes.waitForEffects != 0) {
            int i;
            for (i = 0; i < 31; i++) {
                r_16_1 = MsGetChr(i);
                __asm__("" : "+r"(r_16_1)); /* DEBT(ORDER): move the returned character before testing effect flags. */
                if (r_16_1->motionPlaying != 0 || r_16_1->dying != 0) {
                    break;
                }
            }
            if (i >= 31 && op_et_battle_genko_counter_get() == 0) {
                D_003172F0.ending.bytes.waitForEffects = 0;
            }
        }
        if (D_003172F0.battleResult == 2 && D_003172F0.ending.bytes.fanfare != 0) {
            int i;
            for (i = 0; i < 18; i++) {
                r_16_1 = MsGetChr(i);
                __asm__("" : "+r"(r_16_1)); /* DEBT(ORDER): move the returned character before testing motion flags. */
                if (r_16_1->participation.bytes.active != 0 && r_16_1->existFlag != 0 && r_16_1->winPose != 0 && r_16_1->victoryMotionStarted == 0 && r_16_1->condition.bytes.stone == 0 && r_16_1->params.statusTurns[BTL_SLEEP] == 0 && r_16_1->condition.bytes.death == 0) {
                    r_16_1->victoryMotionStarted = 1;
                    MsSetMotion(i, 0x2D, 0, 0, 1, 0, 0);
                }
            }
        }
        if (D_003172F0.endDelay == 0) {
            D_003172F0.sep3dOff = 1;
            MsSEP3DfadeOutAll(0xA);
        }
        if (D_003172F0.gameOverPhase != 0) {
            switch (MsEventEffectGetStat()) {
            case 0:
                if (D_003172F0.cameraState == 0 && SndGetStreamState() == 0 && MsStoneEffectCheck() == 0 && MsSystemMessageCheck() == 0) {
                    int id = D_003172F0.gameOverEffect;
                    if (D_003172F0.forceEffectZero != 0) {
                        id = 0;
                    }
                    MsEventEffectRead(id);
                }
                break;
            case 3: {
                int v;
                MsEventEffectStart(0);
                v = 0x3C;
                D_003172F0.endDelay = v;
                break;
            }
            case 5: {
                int pad = D_003172F0.padButtons;
                if (D_003172F0.endDelay != 0) {
                    return;
                }
                if (D_003172F0.previousPadButtons == 0 && (pad & 0xF0) != 0) {
                    D_003172F0.gameOverPhase = -1;
                }
                break;
            }
            }
        }
        if (D_003172F0.endDelay != 0 || D_003172F0.gameOverPhase > 0 || D_003172F0.ending.bytes.waitForEffects != 0 || D_003172F0.cameraState != 0 || D_003172F0.pendingOverdriveUnlocks != 0 ||
            SndGetStreamState() != 0 || MsSystemMessageCheck() != 0 || MsStoneEffectCheck() != 0) {
            break;
        }
        if (AtelGetStatusWinFadeOut() != 0 || D_003172F0.ending.bytes.gameOver != 0) {
            D_003172F0.battlePhase = 0x1F;
            D_003172F0.endDelay = D_003172F0.ending.bytes.fadeFrames;
            Sg_FadeOut(D_003172F0.ending.bytes.fadeFrames);
            if (D_003172F0.ending.bytes.gameOver != 0) {
                AtelBGSepFade(D_003172F0.ending.bytes.fadeFrames, 0);
                SndMusicVolumeFadeOut(SndGetNowPlayMusic(), D_003172F0.ending.bytes.fadeFrames);
            }
        } else {
            D_003172F0.battlePhase = 0x1F;
        }
    case 0x1F:
        if (D_003172F0.endDelay != 0 || D_003172F0.sep3dBusy != 0 || SndGetStreamState() != 0 || MsSystemMessageCheck() != 0) {
            break;
        }
        if (D_003172F0.gameOverPhase != 0) {
            MsEffectForceFree(D_003172F0.gameOverEffect);
            D_003172F0.battlePhase = 0x20;
        } else {
            D_003172F0.battlePhase = 0x21;
        }
        break;
    case 0x20:
        if (MsEventEffectGetStat() == 0) {
            D_003172F0.battlePhase = 0x21;
        }
        break;
    }
}

u8 *MsOrderCalc(int *n);
int MsRegistInputCue(int id, int a, int b, int c);
int MsLimitTypeTurnCheck(int id, BtlChr *c);

int MsBattleProcess_Order(void) {
    int count;
    u8 *order;
    int i;

    if ((s8)D_003172F0.pad11[0] != 0 || D_003172F0.commandQueue.inputCount != 0) {
        return 0;
    }
    MsOrderInit();
    for (i = 0; i < 31; i++) {
        register BtlChr *c __asm__("$4") = MsGetChr(i);
        __asm__("" : "+r"(c));
        if (c->inputCueCount == 0 && c->participation.bytes.active != 0 && c->condition.bytes.death == 0 && !((c->params.statusFlags >> BTL_ST_STONE) & 1) && c->params.ctb == 0 && c->actionOn != 0) {
            MsOrderRegist(i);
        }
    }
    order = MsOrderCalc(&count);
    if (count > 0) {
        if (MsRegistInputCue(*order, 0, 1, 0) != 0) {
            BtlChr *c = MsGetChr(*order);
            MsLimitTypeTurnCheck(*order, c);
        }
    } else {
        D_003172F0.commandQueue.ctbTicks++;
        if ((s8)D_003172F0.commandQueue.ctbTicks >= (s8)D_003172F0.commandQueue.ctbInterval) {
            D_003172F0.commandQueue.ctbTicks = 0;
            for (i = 0; i < 31; i++) {
                BtlChr *c = MsGetChr(i);
                if (c->inputCueCount == 0 && c->participation.bytes.active != 0 && c->condition.bytes.death == 0 && !((c->params.statusFlags >> BTL_ST_STONE) & 1)) {
                    int next_ctb;
                    if (c->params.regenCounter < 0xFF) {
                        c->params.regenCounter++;
                    }
                    next_ctb = c->params.ctb;
                    next_ctb = next_ctb - 1;
                    if (next_ctb <= 0) {
                        next_ctb = 0;
                        c->commandCtbCost = 3;
                        if (c->actionOn == 0) {
                            next_ctb = c->params.baseCtb;
                        }
                    } else if (D_003172F0.forceCtbOne != 0) {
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
    if (D_003172F0.f2103 == 0 && c->hitEffectCount == 0 && D_003172F0.nextEffectCount == 0) {
        v = 1;
        r = 1;
    } else {
        v = 5;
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
    for (i = 0; i < 31; i++) {
        BtlChr *c = MsGetChr(i);
        int done;
        int ret_sum;
        BattleCommand *cmd;

        if (c->actionState == 0 || c->actionState == 4) {
            continue;
        }
        if (c->actionState == 5) {
            MsCheckChrDamageEnd(c);
        } else if ((s8)c->fAB2 == 0) {
            if (c->effectState == 0 || c->effectState == 6) {
                if (D_003172F0.titleWindowFrames > 0 && D_003172F0.titleWindowDuration - 0x14 < D_003172F0.titleWindowFrames) {
                    continue;
                }
                if (D_003172F0.waitPartyDying != 0) {
                    if (MsCheckPartyDying() != 0) {
                        continue;
                    }
                    D_003172F0.waitPartyDying = 0;
                }
                if (i == D_003172F0.turnEndActor && ((c->targets >> i) & 1) && D_003172F0.f2103 != 0) {
                    continue;
                }
                while (MsSetDamage(i, -5, 0x400) != 0) {
                }
                cmd = MsGetChrCommand2(i);
                if (cmd->actionIndex + 1 >= cmd->actionCount) {
                    MsPoisonProcess(i, c);
                }
                MsCheckChrDamageEnd(c);
            }
        }
        if (c->actionState != 1) {
            continue;
        }
        done = 1;
        ret_sum = 0;
        MsEffectFree(i);
        MsMenuCloseTitleWindow(0);
        MsStructClear(&c->command, sizeof(c->command));
        cmd = MsGetChrCommand2(i);
        if (cmd != 0) {
            cmd->actionIndex++;
            if (cmd->actionIndex < cmd->actionCount) {
                done = 0;
                c->actionState = 4;
                cmd->cueState = 0;
            }
        }
        MsEffectCameraCall(-1, 0);
        MsEffectCameraEnd(1);
        if (D_003172F0.keepScreenFocus == 0) {
            MsScreenFocusResetAll();
        }
        switch ((s8)(c->actionKind - 1)) {
        case 0:
            D_003172F0.chrMotionOutStarted = 0;
            MsSetChrPosAfterSummon(D_003172F0.exchangedForSummonId, D_003172F0.summoner, 1);
            MsSetVoiceCheck(D_003172F0.summoner, 0xC, 1, 0, 0);
            break;
        case 1:
            ret_sum = 1;
            MsReturnSummon(0);
            break;
        case 2:
            MsReturnSummon(1);
            break;
        case 3:
            MsSetEscapeFlag(i, c, 1);
            break;
        case 4:
            MsSetEscapeFlagAll(1);
            break;
        case 5:
            MsBtlChrFree(i, 0xC);
            break;
        case 6:
            D_003172F0.ending.bytes.checkPartyPosition = 1;
            break;
        }
        if (D_003172F0.musicLowered != 0) {
            D_003172F0.musicLowered = 0;
            MsMusicVolume(0x7F, 0x1E);
        }
        D_003172F0.parsedCommandId = 0xFF;
        D_003172F0.touchIgnoredChrs = 0;
        D_003172F0.effects.bytes.cursorActive = 0;
        D_003172F0.reflected = 0;
        D_003172F0.retargetDuringCommand = 0;
        D_003172F0.suppressInputCue = 0;
        D_003172F0.effects.bytes.stoneEnabled = 1;
        D_003172F0.streamStandbyId = 0;
        D_003172F0.lastMessage = 0;
        MsMagicEffectEnd(i);
        MsCommandReturnChrStatusAll(-1);
        MsBattleSpecialCameraFree();
        MsResetAfterImage(c);
        c->fACF = 1;
        c->soundHitCount = -1;
        c->actionKind = 0;
        c->damageFlags = 0;
        c->fAA9 = 0;
        if (c->flags & 0x10000) {
            MsSetBtlChrWeight(i, 1);
        }
        if (done != 0) {
            c->actionState = 0;
            c->params.doublecast = 0;
            D_003172F0.doublecastActions = 0;
            c->weakMotionOff = 0;
            MsDeleteCommandCue(i, c->commandCueIndex, 0);
            MsSetChrWeak(i, -1);
        }
        if (MsCheckRestMotion(i, c) != 0) {
            MsSetMotion(i, 0, 0, 0, 1, 0, 0);
        }
        EE_PROTO(int (*)(int), Sg_Blur)(0);
        {
            int f1753 = D_003172F0.commandEndPending;
            if (f1753 != 0 && (MsGetEndBattleStatus(0) == 0 || D_003172F0.commandQueue.inputCount != 0 || ret_sum != 0 || D_003172F0.forceActionEndCamera != 0)) {
                D_003172F0.framesSinceAction = 0;
                D_003172F0.commandEndPending = 0;
                if (D_003172F0.commandQueue.count == 0 || D_003172F0.forceActionEndCamera != 0) {
                    MsAtelRequestCamera(0, i, 0x1C, 0xFFFF, 1, 1, 0, 0);
                } else {
                    D_003172F0.pendingCameraRequest = 1;
                }
            }
        }
        D_003172F0.forceActionEndCamera = 0;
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
    for (i = 0; i < 31; i++) {
        MsSetDeath(i, 1);
    }
}

extern char g_MsSendMenuErrMsg[];
extern int MsCheckRegenBeforeAction(BtlChr *);
extern int MsCheckStatusBeforeAction(int, BtlChr *);
extern void TOSetBtlActiveChr(int);


void MsBattleProcess_InputCue(void)
{
    BattleCommand ent;

    if (D_003172F0.suppressInputCue != 0) {
        return;
    }
    while (1) {
        GsEnt8 *cue = MsGetInputCue();
        int id;
        BtlChr *c;
        int st;
        int need_menu;

        if (cue == 0 || cue->f3 != 0) {
            break;
        }
        id = cue->id;
        if (MsBtlChrNumCheck(id) != 0) {
            c = MsGetChr(id);
            st = MsCheckRegenBeforeAction(c);
            if (st == 2) {
                if (D_003172F0.commandQueue.count != 0) {
                    break;
                }
            } else if (st == 1) {
                if (D_003172F0.f2103 != 0) {
                    break;
                }
            }
            MsCheckStatusBeforeAction(id, c);
            cue = MsGetInputCue();
            if (cue == 0 || cue->f3 != 0) {
                break;
            }
            if (c->condition.bytes.death == 0 && MsGetEndBattleStatus(0) == 0) {
                D_003172F0.commandGil = 0;
                D_003172F0.voiceStreamId = 0;
                D_003172F0.facedTargets = 0;
                D_003172F0.latestActor = id;
                D_003172F0.pendingUseItem = 0;
                if (D_003172F0.commandQueue.count == 0) {
                    MsAtelRequestCamera(0, id, 0x3E, 0xFFFF, 0, 1, 0, 0);
                }
                if (c->inputActionRequested == 0) {
                    c->inputActionRequested = 1;
                    MsActionRequest(id, 0xFF, 1, 0, 2, 0);
                    if (MsGetRamChrSummon(id) != 0) {
                        MsActionRequest(id, 0xFF, 0xC, 1, 2, 0);
                    }
                }
                if (D_003172F0.cameraState != 0) {
                    break;
                }
                cue->f3 = 1;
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
                    if (MsCheckAutoInput(id, c) == 0 || D_003172F0.autoOff != 0) {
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

int MsCheckAutoInput(int kind, BtlChr *c) {
    s8 r = c->autoInput;
    int v;
    if (kind == 0xE) {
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
extern int MsActionTarget(int mask, int v, BattleCommand *command, int unused3, int w, int mode);
extern void MsDefenseStartProcess(void);
extern int MsCheckTurnInputCue(int);
extern int MsExeInputCue(int, int);
extern int MsParseCommand(BattleCommand *);
extern int MsCountChrReady(int);
extern int MsSetTargetsMotion(int, BattleCommand *, int, int *);
extern int MsSetChrMimic(int, BtlChr *, BattleCommand *);
int MsCheckChrHold(int id, BtlChr *chr, BattleCommand *command);

int MsCommandCueProcess(void)
{
    int far_cnt;
    int ret = 0;
    int ok;

    if (D_003172F0.ending.bytes.checkPartyPosition != 0 || D_003172F0.f2104 != 0 || (D_003172F0.effects.packed & BATTLE_STONE_BUSY_MASK) || D_003172F0.messages.count != 0 || SndGetStreamState() != 0 || MsSystemMessageCheck() != 0) {
        return 0;
    }
    while (1) {
        BattleCommand *e = MsGetCommandCue();
        int id;
        BtlChr *c;
        int kind;

        if (e == 0 || e->cueState == 1) {
            break;
        }
        id = e->id;
        c = MsGetChr(id);
        if (c->hitTerminateFlag != 0 || (s8)c->sleepRecoverFlag != 0) {
            break;
        }
        kind = e->sub;
        if (MsBtlChrNumCheck(id) != 0 && (u32)kind < 2) {
            ok = 1;
            switch (e->cueState) {
            case 2:
                if (MsCountChrReady(D_003172F0.requestedTargets) == 0) {
                    e->cueState = 1;
                    c->actionState = 3;
                }
                break;
            case 3:
                if (MsDefenseProcess() != 0) {
                    D_003172F0.defenseState = 2;
                    e->cueState = 1;
                    c->targets = e->actions[e->actionIndex].targets;
                    c->actionState = 3;
                }
                break;
                case 6:
                    if (MsPaymentProcess(c) != 0) {
                        e->cueState = 1;
                        c->actionState = 3;
                        c->params.consent = 0;
                    }
                    break;
                case 4:
                    if (c->adjustPos != 0 || c->dying != 0) {
                        break;
                    }
                    c->targets = 0;
                    c->fF5 = 1;
                    MsSetMotion(id, 0x1D, 1, 0, 1, 0, 0);
                    MsAtelRequestCamera(0, id, 0x46, 0xFFFF, 0, 1, 0, 0);
                    e->cueState = 5;
                    /* fallthrough */
                case 5:
                    if (MsSetRikkuLimit(id, c, e) != 0) {
                        break;
                    }
                    /* fallthrough */
                default:
                    if (MsCheckRikkuLimit(id, c, e) != 0) {
                        break;
                    }
                    if (id == 5 && MsCheckChrHold(5, c, e) != 0) {
                        break;
                    }
                    if (D_003172F0.pendingCameraRequest != 0) {
                        MsAtelRequestCamera(0, id, 0x1C, 0xFFFF, 1, 1, 0, 0);
                        D_003172F0.pendingCameraRequest = 0;
                    }
                    ret = 1;
                    {
                        int sub = 0;
                        int targets = 0;
                        int mimic_fail = MsSetChrMimic(id, c, e);

                        e->cueState = ret;
                        e->reflectStep = 0;
                        c->commandCueIndex = 0;
                        c->actionState = 2;
                        c->fAA9 = ret;
                        c->activeCommandSub = kind;
                        D_003172F0.effects.bytes.cursorActive = ret;
                        D_003172F0.commandEndPending = ret;
                        D_003172F0.latestActor = id;
                        D_003172F0.commandActor = id;
                        D_003172F0.turnActor = id;
                        D_003172F0.effects.bytes.stoneEnabled = 0;
                        far_cnt = 0;
                        msResetHeadTarget(c);
                        MsCheckInputCuePos(id);
                        MsClearChrMotionSignalAll();
                        if (c->params.statusTurns[BTL_SLEEP] == 0) {
                            if (MsCheckSummon(id, c, kind, e) != 0) {
                                if (e->actionCount == 0) {
                                    c->fAB4 = ret;
                                    if (kind == 0) {
                                        MsActionRequest(id, 0xFF, 0, 1, 0, e);
                                    } else {
                                        MsActionRequest(id, 0xFF, 3, 1, kind, e);
                                    }
                                } else if (e->actionIndex == 0) {
                                    c->fAB4 = 0;
                                }
                            }
                            sub = e->actionIndex;
                            targets = e->actions[sub].targets;
                            D_003172F0.requestedTargets = targets;
                        }
                        if (e->f7 == 0x30 && MsAutoCommandStatusCheck(c, 1, 1, 1) == 0) {
                            targets = 0;
                            e->actions[sub].targets = 0;
                        }
                        ok = 0;
                        c->actionKind = e->actionKind;
                        if (mimic_fail == 0 && e->actionCount != 0 && MsCalcMagic(e, sub) != 0) {
                            c->targets = targets;
                            MsActionTarget(targets, id, e, sub, 2, 1);
                            if (MsSetTargetsMotion(id, e, sub, &far_cnt) != 0) {
                                c->commandTargets = c->targets;
                                MsCalcCommand(e, sub);
                                {
                                    int tgt = c->targets;
                                    if (tgt == 0 || e->actions[sub].targets != 0) {
                                        c->actionState = 3;
                                        MsPayGIL(D_003172F0.commandGil);
                                        if (MsCountChrReady(targets) != 0) {
                                            c->actionState = 4;
                                            e->cueState = 2;
                                        }
                                        if (D_003172F0.defenseState != 0) {
                                            MsDefenseStartProcess();
                                            c->actionState = 4;
                                            e->cueState = 3;
                                        }
                                        ok = 1;
                                    }
                                }
                            }
                        }
                        if (ok == 0) {
                            if (mimic_fail != 0) {
                                MsMessageCueRegist(BTL_MSG_COMMAND, id, 0x3016, 0x1B, 0x23);
                            } else {
                                int retry = 0;

                                MsUseItem(id, e, 1);
                                if (far_cnt != 0 && (s8)c->fAB4 == 0) {
                                    retry = 1;
                                    MsMessageCueRegist(BTL_MSG_COMMAND, id, 0x300E, 0x1B, 0x23);
                                } else if (c->params.mixResolved != 0) {
                                    retry = 0;
                                    MsMessageCueRegist(BTL_MSG_COMMAND, id, 0x3017, 0x1B, 0x23);
                                    MsSetMotion(id, 0x22, 1, 1, 1, 0, 0);
                                }
                                if (retry != 0 && MsCheckTurnInputCue(id) != 0) {
                                    D_003172F0.effects.bytes.cursorActive = 0;
                                    c->actionState = 0;
                                    c->params.commandInputActive = 1;
                                    MsExeInputCue(id, 0);
                                    MsDeleteCommandCue(id, c->commandCueIndex, 0);
                                }
                            }
                            c->params.useMp = 0;
                            c->params.useOverdrive = 0;
                            c->fAB2 = 0;
                        }
                        if (c->params.consent != 0) {
                            MsPaymentProcessStart(c);
                            c->actionState = 4;
                            e->cueState = 6;
                        }
                    }
                    break;
                }
                if (e->cueState == 1 && ok != 0) {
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
    for (i = 0; i < 0x1F; i++) {
        if ((mask >> i) & 1) {
            BtlChr *c = MsGetChr(i);
            if (c->fCB != 0) {
                if (c->attackReturnFlag != 0) {
                    n++;
                }
            }
        }
    }
    return n;
}


int MsSetTargetsMotion(int id, BattleCommand *e, int idx, int *out_far)
{
    int ret = -1;
    int mask = 0;
    int far_cnt = 0;
    int targets;
    int allow_dead;
    int bit27;
    BattleActionData *cmd;

    targets = e->actions[idx].targets;
    cmd = MsGetCommand(id, 0, -1, &e->actions[idx], 0);

    if (cmd != 0) {
        int far;
        int i;

        bit27 = (cmd->flags >> 27) & 1;
        allow_dead = (cmd->targeting >> 6) & 1;
        far = MsGetCommandFar(id, cmd);

        for (i = 0; i < 31; i++) {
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
                        if (bit27 != 0) {
                            msResetHeadTarget(c);
                        } else {
                            MsSetHeadTarget(i, 1 << id);
                        }
                    }
                }
            }
        }
        if (cmd->hitCount != 0 || ((cmd->flags >> 9) & 1) || ((cmd->attackFlags >> 8) & 1)) {
            if (mask == 0) {
                ret = 0;
            }
        }
    }
    if (out_far != 0) {
        *out_far = far_cnt;
    }
    e->actions[idx].targets = mask;
    D_003172F0.requestedTargets = mask;
    return ret;
}

void MsSetMouseCamera(int a) {
}

s8 MsGetActiveCursorFlag(int id) {
    s8 r = D_003172F0.effects.bytes.cursorActive;
    BtlChr *c;

    if (id != 0xFF) {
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
        if (id == 0xFF) continue;
        if (MsGetChr(id)->dying != 0) {
            r = -1;
            break;
        }
    }
    return r;
}

int MsCheckChrHold(int id, BtlChr *chr, BattleCommand *command) {
    return chr->weaponDetached[0] != 0;
}

void MsDebugCameraSleepInit(void) {
    g_BtlDebugCameraSleep = -1;
}

void MsDebugCameraSleep(int v) {
    int i;
    int j;
    if (g_BtlDebugCameraSleep != v) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 4; j++) {
                g_MsCameras[i].slot[j].b5 = v & 1;
            }
        }
        g_BtlDebugCameraSleep = v;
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

void MsBattleProcess_DebugStatus(void)
{
    char buf[0x40];
    int line = 0;

    func_002F0008(buf, g_MsDebugStatusPhaseFmt, D_003172F0.battlePhase, MsBtlReadCueLevel(), GetCD()->f8(1), MsSEPtransCheckWave(), TkSndReportStatus(), MsGetEndBattleStatus(0));
    TODapsSetPos(0xBC, line * 13 + 8);
    TODapsString(buf);
    TODapsSetPos(0x188, line++ * 13 + 8);
    TODapsString(D_003172F0.encounterName);
    func_002F0008(buf, g_MsDebugStatusSoundFmt, SndSqsIopSoundSystemStatus(), SndSqsIopSoundErrorStatus(), D_003172F0.sep3dBusy);
    TODapsSetPos(0xEC, line++ * 13 + 8);
    TODapsString(buf);
    func_002F0008(buf, g_MsDebugStatusVsFmt, D_003172F0.streamStandbyId, D_003172F0.lastMessage);
    TODapsSetPos(0x140, line++ * 13 + 8);
    TODapsString(buf);
    if (D_003172F0.summonExchanged != 0) {
        func_002F0008(buf, g_MsDebugStatusYoujinbouFmt, MsGetYoujinbouCom(), MsGetSummonEnergy(0xF), MsGetSummonEnergy(0x10), MsGetSummonEnergy(0x11));
        TODapsSetPos(0x110, line++ * 13 + 8);
        TODapsString(buf);
    }
    if (D_003172F0.parsedCommandId != 0xFF) {
        u8 c = D_003172F0.commandActor;
        func_002F0008(buf, g_MsDebugStatusMotionFmt, c, D_003172F0.parsedCommandId, MsGetMotionNum(c));
        TODapsSetPos(0xC8, line * 13 + 8);
        TODapsString(buf);
    }
    func_002F0008(buf, g_MsDebugStatusEventFmt, D_003172F0.cameraState, D_003172F0.systemRequestIsVoice, D_003172F0.effects.bytes.actorId, D_003172F0.effects.bytes.effectId);
    TODapsSetPos(0x164, line++ * 13 + 8);
    TODapsString(buf);
    if (D_003172F0.readEffectId >= 0) {
        BtlChr *c = MsGetChr(D_003172F0.commandActor);
        int y;

        func_002F0008(buf, g_MsDebugStatusEffectStateFmt, c->effectState, D_003172F0.readEffectId);
        y = line++ * 13 + 8;
        TODapsSetPos(0x104, y);
        TODapsString(buf);
        func_002F0008(buf, g_MsDebugStatusChrFlagsFmt, MsCheckChrMotionAll(0), c->adjustPos, c->dying, c->motionPlaying, c->moveFlag);
        TODapsSetPos(0x158, y);
        TODapsString(buf);
        func_002F0008(buf, g_MsDebugStatusReadFmt, c->readPending, MsCheckStartEffect(c->id, c->targets), D_003172F0.effectWait, SndIsReadStatus(), SndGetStreamState());
        TODapsSetPos(0x110, line++ * 13 + 8);
        TODapsString(buf);
    }
    if (D_003172F0.debugFrameCounter >= 0) {
        D_003172F0.debugFrameCounter++;
        func_002F0008(buf, g_MsDebugStatusCounterFmt, D_003172F0.debugFrameCounter);
        TODapsSetPos(0x1C4, line * 13 + 8);
        TODapsString(buf);
    }
}

int MsSetBerserkCommand(int id, BtlChr *c, BattleCommand *e, int arg, int mode) {
    int r = 0;
    int k;
    int cmd;
    int t;
    if (e != 0) {
        k = c->params.forcedCommand;
        t = MsGetCommandTarget(id, k, mode, 1);
        if (k != 0 && t > 0) {
            cmd = k;
            r = -1;
        } else {
            r = -2;
            cmd = 0xFF;
            t = 0;
        }
        e->id = id;
        e->actionCount = 1;
        e->actions[0].commandIds[0] = cmd;
        e->actions[0].commandIds[1] = 0xFF;
        e->actions[0].targets = t;
        MsSetBtlCommand(e, 0, arg);
    }
    return r;
}

int MsSetProvokingCommand(int id, BtlChr *c, BattleCommand *e, int arg) {
    int r = 0;

    if (e != 0) {
        int prov_id = c->params.provokerId;
        int k = c->params.forcedCommand;
        int cmd;
        BtlChr *prov = MsGetChr(prov_id);
        if (prov->participation.bytes.active == 0 || (prov->condition.packed & BATTLE_DEATH_OR_STONE_MASK) != 0) {
            c->params.statusFlags &= 0xFBFF;
            return 0;
        }
        if (c->params.provokeCommandFlag != 0) {
            return 0;
        }
        {
            BattleActionData *t;
            int mask = -15;
            if (MsGetRamChrMonster(prov_id) == 0) {
                mask = -14;
            }
            t = MsGetComData(k, 0);
            mask = MsGetCursorTarget(id, mask, t, k, 1);
            if ((mask >> prov_id) & 1) {
                switch ((t->targeting >> 2) & 3) {
                case 0:
                case 3:
                    mask = 1 << prov_id;
                    break;
                case 1:
                    {
                        int i;
                        int grp = MsGetChrGroup(prov_id);
                        for (i = 0; i < 31; i++) {
                            if ((mask >> i) & 1) {
                                if (MsGetChrGroup(i) != grp) {
                                    mask &= ~(1 << i);
                                }
                            }
                        }
                    }
                    break;
                case 2:
                    break;
                default:
                    mask = 0;
                    break;
                }
            } else {
                mask = 0;
            }
            if (k != 0 && mask > 0) {
                cmd = k;
                r = -1;
            } else {
                r = -2;
                cmd = 0xFF;
                mask = 0;
            }
            e->id = id;
            e->actions[0].targets = mask;
            e->actionCount = 1;
            e->actions[0].commandIds[0] = cmd;
            e->actions[0].commandIds[1] = 0xFF;
            MsSetBtlCommand(e, 0, arg);
        }
    }
    return r;
}

int MsGetCommandTarget(int id, int k, int mode, int arg) {
    BattleActionData *t = MsGetComData(k, 0);
    int r;
    int out;

    if (mode < 0) {
        mode = ((t->targeting >> 1) & 1) ^ 1;
    }
    if (MsGetRamChrMonster(id) == 0) {
        r = (u8)mode ? -14 : -15;
    } else {
        r = (u8)mode ? -15 : -14;
    }
    r = MsGetCursorTarget(id, r, t, k, arg);
    switch ((t->targeting >> 2) & 3) {
    case 0:
        if (r != 0) {
            MsActTargetSearch(id, r, 0x5C, 0, 4, 0, 1, &out);
            r = 1 << out;
        }
        break;
    case 1:
        r = MsGetRandomGroupTarget(r);
        break;
    case 2:
        break;
    case 3:
        r = 1 << id;
        break;
    }
    return r;
}

int MsGetCursorTarget(int id, int kind, BattleActionData *t, int k, int arg) {
    int mask;
    int i;
    int fail;
    int far;

    mask = MsGetChrBit(id, kind, 0, 1);
    for (i = 0; i < 31; i++) {
        if ((mask >> i) & 1) {
            fail = 0;
            if (MsGetChrCursorFlag(i) == 0) {
                fail = 1;
            }
            switch (MsGetChrEventFlag(i, k)) {
            case 1:
                if (!((t->targeting >> 11) & 1)) {
                    fail = 1;
                }
                break;
            case 0:
                if (!((t->targeting >> 10) & 1)) {
                    fail = 1;
                }
                break;
            case 2:
                fail = 1;
                break;
            }
            far = MsGetCommandFar(id, t);
            if (far < MsGetChrDist(i)) {
                if (id != i) {
                    fail = 1;
                }
            }
            if (MsGetChrStatDeath(i) != 0) {
                if (!((t->targeting >> 6) & 1)) {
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

int MsSetDeathSentence(int id, BtlChr *c, BattleCommand *e, int arg) {
    int r = 0;
    if ((c->params.statusFlags2 >> BTL_ST2_DOOM) & 1) {
        if (c->params.commandInputActive == 0 && e != 0) {
            if (c->params.doomCount == 0 || --c->params.doomCount == 0) {
                r = 1;
                e->actions[0].commandIds[0] = 0x3120;
                e->actions[0].commandIds[1] = 0xFF;
                e->actions[0].targets = 1 << id;
                e->id = id;
                e->actionCount = 1;
                MsSetBtlCommand(e, 0, arg);
            }
        }
    }
    return r;
}

int MsCheckTargetsGone(int mask, BattleActionData *command);
int MsCheckSameSide(int a, int mask);

int MsSetChrMimic(int id, BtlChr *c, BattleCommand *ent) {
    int cmd_id;
    int ret = 0;
    int flag = 0;
    int idx = ent->actionIndex;
    int i;

    if (ent->sub == 0 && idx == 0 && id < 8) {
        for (i = 0; i < 2; i++) {
            cmd_id = ent->actions[idx].commandIds[i];
            if (cmd_id == 0x3028) {
                flag = -1;
                break;
            }
            if (cmd_id != 0xFF) {
                BattleActionData *cd = MsGetComData(cmd_id, 0);
                flag |= (cd->flags >> 28) & 1;
            }
        }
    }
    if (flag < 0) {
        *ent = D_003172F0.mimicCommand;
        {
            register int one __asm__("$16") = 1; /* DEBT(REG): keep the failure code in s0 across MsUseItem */
            int a0_id;
            BattleCommand *a1_ent;
            int a2_m1;
            int actionCount;
            __asm__("" : "+r"(one) : "m"(*ent)); /* DEBT(ORDER): finish copying the command before setting the failure code */
            ret = one;
            __asm__ volatile("" : "+r"(ret) :  : "memory"); /* DEBT(ORDER): initialize the return value before reading the copied count */
            actionCount = ent->actionCount;
            a0_id = id;
            ent->id = id;
            a1_ent = ent;
            if (actionCount != 0) {
                ret = 0;
            }
            a2_m1 = -1;
            if (MsUseItem(a0_id, a1_ent, a2_m1) != 0) {
                ret = one;
            }
        }
        if (ret == 0) {
            for (i = 0; i < ent->actionCount; i++) {
                BattleAction *sub = &ent->actions[i];
                u32 targets = sub->targets;
                BattleActionData *cmd = MsGetCommand(id, 0, -1, sub, &cmd_id);
                if (((cmd->targeting >> 2) & 3) == 3) {
                    targets = 1 << id;
                }
                if (MsCheckTargetsGone(targets, cmd) != 0) {
                    targets = MsGetCommandTarget(id, cmd_id, MsCheckSameSide(id, targets), 1);
                }
                sub->targets = targets;
            }
            c->params.mimicPending = 1;
            {
                int w = D_003172F0.mimicGil;
                int g = MsGetGIL();
                if (g < w) {
                    w = g;
                }
                D_003172F0.commandGil = w;
            }
        }
    }
    if (flag != 0) {
        D_003172F0.mimicCommand = *ent;
        D_003172F0.mimicGil = D_003172F0.commandGil;
    }
    return ret;
}

int MsCheckTargetsGone(int mask, BattleActionData *command)
{
    int result;
    int valid = 0;
    int selected = 0;
    int i = 0;
    int allow_dead = (command->targeting >> 6) & 1;

    result = 1;
    for (; i < 31; i++) {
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

int MsCheckSameSide(int a, int mask) {
    int r = 1;
    int i;
    for (i = 0; i < 31; i++) {
        if ((mask >> i) & 1) {
            if (MsGetRamChrMonster(a) != MsGetRamChrMonster(i)) {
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

int MsGetCommandFar(int a, BattleActionData *p) {
    int m = (p->targeting >> 7) & 3;
    if ((p->targeting >> 9) & 1) {
        if (a == 4 || a == 8 || a == 13) {
            m = 3;
        }
    }
    return m;
}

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
    for (i = 0; i < 31; i++) {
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
        for (i = 0; i < 31; i++) {
            if (((r >> i) & 1) && (MsGetChrGroup(i) == cnt)) {
                ret |= 1 << i;
            }
        }
    }
    return ret;
}

s32 MsGetCommandTarget2(s32 id, s32 k, s32 mode, s32 arg) {
    BattleActionData *t = MsGetComData(k, 0);
    s32 r;

    if (mode >= 0 && (mode & 0x200)) {
        r = (u8)mode;
    } else {
        if (mode < 0) {
            mode = ((t->targeting >> 1) & 1) ^ 1;
        }
        if (MsGetRamChrMonster(id) == 0) {
            r = (u8)mode ? -14 : -15;
        } else {
            r = (u8)mode ? -15 : -14;
        }
    }
    r = MsGetCursorTarget(id, r, t, k, arg);
    if (mode >= 0 && (mode & 0x100)) {
        r &= ~(1 << id);
    }
    return r;
}

int MsGetSameTarget(int a, int b, int mask, int k) {
    BattleActionData *t = MsGetComData(k, 0);
    int r;
    int v;
    int i;

    switch ((t->targeting >> 2) & 3) {
    case 0:
        break;
    case 2:
        mask = b;
        break;
    case 1:
        r = mask;
        v = -1;
        for (i = 0; i < 31; i++) {
            if ((mask >> i) & 1) {
                v = MsGetChrGroup(i);
                break;
            }
        }
        for (i = 0; i < 31; i++) {
            if ((b >> i) & 1) {
                if (v == MsGetChrGroup(i)) {
                    r |= 1 << i;
                }
            }
        }
        mask = r;
        break;
    case 3:
        mask = 1 << a;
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

void MsStructFill(u16 *p, int n, int v) {
    int i;
    for (i = 0; i < n / 2; i++) {
        *p++ = v;
    }
}

void MsBattleError(char *name) {
    while (1) {
    }
}
