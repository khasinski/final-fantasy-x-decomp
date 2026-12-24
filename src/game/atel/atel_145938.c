/* tu_078 0x145938-0x148660: low; ~Atel (config/tu_map.tsv) */
/* Moves the Atel event script world into a battle and back. Before a battle it stores the state of the actors,
 * lights, guide map and field particles and switches the music. The battle end callback starts the battle end entries
 * of the script and queues steps: first a movie or an effect if one was set, then restoring music, sound effects, map
 * and characters. It also initializes the Atel system at start and does the soft reset and the game over reset. */
#include "common.h"
#include "ffx/atel_expansion.h"
#include "ffx/atel_movie.h"
#include "ffx/atel_actor_table.h"
#include "ffx/atel_rumble.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/chr_motion_names.h"

Chr *Ch_WorkSwap(Chr *pool);

void AtelInitBattleEndStatus(void) {
    g_AtelBattleEndStatus = ATEL_END_DEFAULT;
}

typedef struct Str5 {
    char b[5];
} Str5;
extern Str5 g_AtelInitNameFromLang1Src;
extern Str5 g_AtelInitNameToLang1Src;
extern char g_AtelHexZeroString[];
extern void TkInitMessageSpeed(void);
extern void Atel_PlayTimeUpdate(void);
extern AtelOperation g_AtelNativeTableId1[];
extern AtelOperation g_AtelNativeTableId0[];
extern AtelOperation g_AtelNativeTableId12[];
extern AtelOperation g_AtelNativeTableId6[];
extern AtelOperation g_AtelNativeTableId9[];
extern AtelOperation g_AtelNativeTableId5[];
extern AtelOperation g_AtelNativeTableId4[];
extern AtelOperation g_AtelNativeTableId11[];
extern AtelOperation g_AtelNativeTableId7[];
extern AtelOperation g_AtelNativeTableId8[];
extern AtelOperation g_AtelNativeDebugOpTable[];

void AtelInitTotal(void)
{
    u8 buf[0x400];
    int i;

    TkInitMessageSpeed();
    if (g_FFXPcFlag != 0) {
        Str5 s1 = g_AtelInitNameFromLang1Src;
        Str5 s2 = g_AtelInitNameToLang1Src;
        Atel_NameFromLang1(s1.b, buf);
        Atel_NameToLang1((u8 *)s2.b, buf);
    }
    TkMenuClearLoadFilePosAll();
    AtelSetShopRatio(100);
    AtelSetMCFPInWater(-1, -1, -1, -1);
    AtelClearPauseFlag();
    AtelSetEventMode(0xFF);
    AtelSetMenuExecStatus(0);
    AtelClearCallbackQueAll();
    AtelClearBasicWorkCache();
    AtelClearShape_thunk();
    AtelClearPreBgPage();
    AtelClearMenuOtakaraFlag();
    AtelRegistAlbhedDic(0, 0);
    AtelSetForceBattleMapId(-1);
    AtelAllClearBindMask();
    AtelClearSepQueue();
    AtelSetHalfTurnAngle(179.0f);
    Vibrate_ResetAll();
    AtelRegistExpandFTCAdrs(0);
    AtelRegistMusicNumber(-1);
    Atel_InitMovieState();
    AtelInitTotalMenuHookStub();
    AtelSetOverlayStatus(0);
    g_AtelErrorCount = 0;
    g_AtelPlayTimeFrames = 0;
    TkSetThreadFunc(2, Atel_PlayTimeUpdate);
    g_AtelBattleEndStatus = ATEL_END_DEFAULT;
    AtelSetEffectState(0);
    AtelRegistEventHooks(0, 0);
    for (i = 0; i < 16; i++) {
        AtelSetNativeTable(i, 0);
    }
    AtelSetNativeTable(1, g_AtelNativeTableId1);
    AtelSetNativeTable(0, g_AtelNativeTableId0);
    AtelSetNativeTable(12, g_AtelNativeTableId12);
    AtelSetNativeTable(6, g_AtelNativeTableId6);
    AtelSetNativeTable(9, g_AtelNativeTableId9);
    AtelSetNativeTable(5, g_AtelNativeTableId5);
    AtelSetNativeTable(4, g_AtelNativeTableId4);
    AtelSetNativeTable(11, g_AtelNativeTableId11);
    AtelSetNativeTable(7, g_AtelNativeTableId7);
    AtelSetNativeTable(8, g_AtelNativeTableId8);
    AtelSetNativeTable(13, g_AtelNativeDebugOpTable);
    for (i = 0; i < 7; i++) {
        AtelRemoveCtrlWork(i);
        AtelChangeCurrentCtrl(i);
    }
    AtelChangeCurrentCtrl(0);
    AtelSetGameSpeed(1.0f);
    AtelInitActorBuffer();
    AtelInitCalcSound();
    Atel_ParseHex(g_AtelHexZeroString);
}

void AtelInitSaveWork(void)
{
    SaveData *r = TkGetSaveEventAddress();
    u8 *p = &r->eventVars.bytes[ATEL_SAVE_VAR_BYTES - 1];
    int i;

    for (i = ATEL_SAVE_VAR_BYTES - 1; i >= 0; i--) {
        *p-- = 0;
    }
    AtelClearSepLoadCount();
    AtelClearSepGroupMask();
    AbmapGetBuildDateStr();
}

int AtelGetElemId(int a, int b)
{
    int r;

    switch (b) {
    case 1:
        r = MsGetSaveChrArmorModel(a);
        break;
    case 0:
    default:
        r = MsGetSaveChrWeaponModel(a);
        break;
    }
    return r;
}

void AtelDisposeFPForBattle(Actor *a)
{
    int i;
    int v;

    for (i = 0; i < ATEL_PARTICLE_SLOTS; i++) {
        v = a->particles[i].idAndFlags & ~ATEL_PARTICLE_HAS_POSITION;
        if (v) {
            pppFpResetStick(v);
        }
    }
}

void AtelRecoverFPFromBattle(Actor *a)
{
    int i;
    int v;
    float vec[4];

    for (i = 0; i < ATEL_PARTICLE_SLOTS; i++) {
        v = a->particles[i].idAndFlags & ~ATEL_PARTICLE_HAS_POSITION;
        if (v) {
            switch (a->bindingType) {
            case ATEL_BIND_CHARACTER:
                if (a->character) {
                    pppFpSetStickChr(v, a->character, a->particles[i].target);
                }
                break;
            case ATEL_BIND_DOBJ:
                pppFpSetStickMapDObj(v, a->particles[i].target);
                break;
            case ATEL_BIND_GROUP:
                pppFpSetStickMap(v, a->particles[i].target);
                break;
            default:
                return;
            }
            if (a->particles[i].idAndFlags & ATEL_PARTICLE_HAS_POSITION) {
                vec[0] = a->particles[i].position.x;
                vec[1] = a->particles[i].position.y;
                vec[2] = a->particles[i].position.z;
                vec[3] = 1.0f;
                pppFpSetStickPos(v, vec);
            }
        }
    }
}

void AtelReadSavedSystemMotionGroups(Actor *a)
{
    if (a->flags34.b.savedMotionGroups & ATEL_SAVED_MGRP_2) {
        ChN_ReadSystemMGRP(a->bindingId, 2);
    }
    if (a->flags34.b.savedMotionGroups & ATEL_SAVED_MGRP_0) {
        ChN_ReadSystemMGRP(a->bindingId, 0);
    }
}

void Atel_SetElemsHideEventShadowOff(Actor *a, int v)
{
    int i;

    for (i = 0; i < 2; i++) {
        if ((a->attachmentMask >> i) & 1) {
            if (a->attachments.modelIds[i] != 0xFF) {
                if (a->attachments.bindings.parts.characters[i]) {
                    Ch_SetHideEvent(a->attachments.bindings.parts.characters[i], v);
                    Ch_SetShadowMode(a->attachments.bindings.parts.characters[i], 0);
                }
            }
        }
    }
}

void Atel_RestoreActorModel(Actor *actor, s32 arg1, s32 arg2)
{
    Chr *chr;
    Chr *chrForMask;
    s32 slot;
    u8 flags;

    if (actor->character != 0)
    {
        AtelReadSavedSystemMotionGroups(actor);
        Ch_WorkRestore(actor->character, actor->savedCharacter);
        chr = actor->character;
        flags = actor->eventLinkFlags;
        if (chr != 0 && (flags & ATEL_LINK_RESTORE_HIDE))
        {
            Ch_SetHideEvent(chr, 1);
            Atel_SetElemsHideEventShadowOff(actor, 1);
            Ch_SetShadowMode(actor->character, 0);
            chr = actor->character;
            flags = actor->eventLinkFlags;
        }
        actor->eventLinkFlags = flags & ~ATEL_LINK_RESTORE_HIDE;
        if (actor->character != 0)
        {
            if (actor->flags38.raw & 0x1000)
            {
                printf(g_AtelForceDisableHideFmt, actor->id);
                Ch_SetHideEvent(actor->character, 0);
                Atel_SetElemsHideEventShadowOff(actor, 0);
            }
        }
        actor->flags38.raw &= ~0x1000;
        if (arg2 != 0)
        {
            chrForMask = actor->character;
            slot = actor->boundPcId;
            if ((chrForMask != 0) && (slot < 8))
            {
                if (((s32) g_AtelPartyMask >> slot) & 1)
                {
                    Ch_SetHideEvent(chrForMask, 0);
                    Atel_SetElemsHideEventShadowOff(actor, 0);
                }
                else
                {
                    Ch_SetHideEvent(chrForMask, 1);
                    Atel_SetElemsHideEventShadowOff(actor, 1);
                }
            }
        }
        if (arg1 == 0)
        {
            Ch_ResetMotion(actor->character);
        }
    }
}

void Atel_SetRunInBattle(void)
{
    int i;
    int n;
    EvGameState *saved;

    if (AtelGetCtrlWorkStatus(0)) {
        i = 0;
        saved = AtelChangeCurrentCtrl(0);
        n = AtelGetCtrlworkActorTotal(AtelGetCurCtrlWork());
        for (; i < n; i++) {
            AtelGetBasicWork(i)->flags34.w |= 4;
        }
        AtelSetCurrentCtrl(saved);
    }
}

int Atel_BattleMusicStep(s32 *st)
{
    int ret = 0;
    int s = *st;

    for (;;) {
        switch (s) {
        case 0:
            *st = 1;
            break;
        case 1:
            {
                SysVt *cd = GetCD();
                if (SndIsReadStatus_thunk() != 0) {
                    break;
                }
                if (cd->f8(1) != 0) {
                    break;
                }
                *st = 2;
            }
            break;
        case 2:
            AtelLoadEventSepsAllGroups(g_AtelCurCtrlWork->script, 0);
            *st = 3;
            break;
        case 3:
            Atel_TranslateBGSeps(0xF, 0x3F, 1);
            if (g_AtelBattleMusicSetUpFlag == 0) {
                ret = 1;
            } else {
                *st = 4;
            }
            break;
        case 4:
            if (SndGetNowPlayMusic() != 0x8A) {
                SndMusicStop(0x8A);
                SndMusicClear(0x8A);
            }
            if (AtelGetMusicNumber() >= 0 && !(g_AtelBattleEndStatus & 0x400) && AtelGetMusicNumber() != 0x10) {
                SndMusicReplayPointSet();
                SndMusicStop(AtelGetMusicNumber());
                SndMusicClear(AtelGetMusicNumber());
            }
            *st = 5;
            break;
        case 5:
            {
                SysVt *cd = GetCD();
                if (SndIsReadStatus_thunk() != 0) {
                    break;
                }
                if (cd->f8(1) != 0) {
                    break;
                }
                s = 6;
                continue;
            }
            break;
        case 6:
            {
                SqsMusicHeader *a = TkGetBattleMusicBuffer();
                int b = TkGetBattleMusicSize();
                SndMusicStandby(a, b);
                *st = 7;
            }
            break;
        case 7:
            if (SndSyncMusicStandby(0) == 0) {
                *st = 8;
            }
            break;
        case 8:
            if (SndGetNowPlayMusic() == 0x10) {
                SndMusicStop(0x10);
                SndMusicReplayPointClear(0x10);
            }
            SndMusicStart(0x10);
            *st = 9;
            break;
        case 9:
            ret = 1;
            break;
        }
        return ret;
    }
}

void AtelEventSetUpForBattleMusic(void)
{
    if (!(g_AtelBattleEndStatus & 0x400)) {
        g_AtelBattleMusicSetUpFlag = 1;
    } else {
        g_AtelBattleMusicSetUpFlag = 0;
    }
    AtelRegistCallbackQue2(0, Atel_BattleMusicStep, g_AtelBattleMusicQueName);
}

void AtelEventSetUpForBattle(int unused)
{
    EvGameState *saved;
    int n;
    int i;

    TkSndSetStandbyVoice(0);
    if (MsBattleIsStartedByScript() == 0) {
        SaveData *p = TkGetSaveEventAddress();
        g_AtelBattleEndStatus &= ~ATEL_END_NO_WINDOW_FADE;
        g_AtelBattleEndStatus |= p->battleEnd;
    }
    AtelEventSetUpForBattleMusic();
    TkSetVibrateMaskBit(1, 0);
    TkSetVibrateMaskBit(2, 0);
    TkSetVibrateMaskBit(3, 0);
    SndPushFootStatus();
    SndClearFootStatus();
    AtelSetOverlayStatus(0);
    yiPushRenderState();
    saved = AtelChangeCurrentCtrl(0);
    n = AtelGetCtrlworkActorTotal(AtelGetCurCtrlWork());
    for (i = 0; i < n; i++) {
        Actor *a = AtelGetBasicWork(i);
        a->flags34.w &= ~4;
        if (a->character != 0) {
            a->config.bytes.savedFieldMode = Ch_GetFieldMode(a->character);
            a->savedGravityMode = Ch_GetGravMode(a->character);
            a->savedCharacter = Ch_WorkSwap(a->character);
            if (a->flags38.raw & 8) {
                a->eventLinkFlags |= 0x80;
            }
        }
    }
    for (i = 0; i < n; i++) {
        Actor *a = AtelGetBasicWork(i);
        if (a->character != 0 && a->bindingId == 0x5001) {
            int j;
            AtelParticleBinding *ep = a->particles;
            for (j = 0; j < ATEL_PARTICLE_SLOTS; j++, ep++) {
                u32 id = ep->idAndFlags & ~ATEL_PARTICLE_HAS_POSITION;
                if (id != 0) {
                    pppFpIDdispOff(id);
                }
            }
        }
    }
    g_AtelCurCtrlWork->flags.w |= 0x80000000;
    AtelSetCurrentCtrl(saved);
    Atel_UcRestore();
    AtelEventRemoveGuideMap();
}

extern void Atel_SaveLights(void);
extern int Yn_GuideMapGetMapNo(void);

void AtelEventRemoveForBattle(int v)
{
    int dispose;
    EvGameState *save;
    int total;
    int i;

    SndSepLock(0);
    dispose = MsBattleGetChrDisposeFlag();
    Yn_BattleBegin();
    Yn_GuideMapSetDispProg(0);
    g_AtelBattleDrawMask = yiGetDrawMask();
    memset(&g_AtelBattleFieldParticles, 0, sizeof(g_AtelBattleFieldParticles));
    pppFpSaveStat(&g_AtelBattleFieldParticles);
    Atel_SaveLights();
    g_AtelBattleGuideMapNo = Yn_GuideMapGetMapNo();
    if (AtelGetCtrlWorkStatus(0) == 0) {
        return;
    }
    save = AtelChangeCurrentCtrl(0);
    total = AtelGetCtrlworkActorTotal(AtelGetCurCtrlWork());
    SndStopStream();
    for (i = 0; i < total; i++) {
        Actor *w = AtelGetBasicWork(i);
        w->flags34.w &= ~4;
        if (w->bindingType != ATEL_BIND_CHARACTER) {
            continue;
        }
        if (w->character != 0 && !(w->flags34.w & 0x400000)) {
            Ch_SetSp(w->character, 0.0f);
        }
        w->eventLinkFlags &= ~ATEL_LINK_RELOAD_CHARACTER;
        w->flags34.b.savedMotionGroups = 0;
        w->recoveryFlags &= ~1;
        w->savedHideEvent = 0;
        if (w->character == 0) {
            continue;
        }
        if (ChN_ExistSystemMGRP(w->bindingId, 0) != 0) {
            w->flags34.b.savedMotionGroups |= ATEL_SAVED_MGRP_0;
        }
        if (ChN_ExistSystemMGRP(w->bindingId, 2) != 0) {
            w->flags34.b.savedMotionGroups |= ATEL_SAVED_MGRP_2;
        }
        w->savedHideEvent = Ch_GetHideEvent(w->character);
        if (w->flags38.raw & 0x1000) {
            w->savedHideEvent = 0;
        }
        if (!(w->flags38.raw & 0x800)) {
            Ch_SetResHide(w->character, 0);
        }
        w->flags38.raw &= ~0x800;
        AtelDisposeFPForBattle(w);
        if (w->character == 0) {
            continue;
        }
        if (w->eventLinkFlags & ATEL_RELEASE_MOTION_GROUPS) {
            if (!(w->flags34.w & 0x400000)) {
                if (ChN_ExistSystemMGRP(w->bindingId, 0) != 0) {
                    ChN_DisposeSystemMGRP(w->bindingId, 0);
                }
                if (ChN_ExistSystemMGRP(w->bindingId, 2) != 0) {
                    ChN_DisposeSystemMGRP(w->bindingId, 2);
                }
            }
            w->eventLinkFlags &= ~ATEL_RELEASE_MOTION_GROUPS;
        }
        if (w->character == 0) {
            continue;
        }
        if (w->eventLinkFlags & ATEL_RELEASE_ATTACHMENT_0) {
            if (!(w->flags34.w & 0x400000)) {
                if (w->attachments.bindings.parts.characters[0] != 0) {
                    TkCh_Dispose(w->attachments.bindings.parts.characters[0]);
                    if (dispose != 0) {
                        ChN_DataDispose(w->attachments.modelIds[0], 0);
                    }
                    w->attachments.bindings.parts.characters[0] = 0;
                }
            }
            w->eventLinkFlags &= ~ATEL_RELEASE_ATTACHMENT_0;
        }
        if (w->character == 0) {
            continue;
        }
        if (w->eventLinkFlags & ATEL_RELEASE_ATTACHMENT_1) {
            if (!(w->flags34.w & 0x400000)) {
                if (w->attachments.bindings.parts.characters[1] != 0) {
                    TkCh_Dispose(w->attachments.bindings.parts.characters[1]);
                    if (dispose != 0) {
                        ChN_DataDispose(w->attachments.modelIds[1], 0);
                    }
                    w->attachments.bindings.parts.characters[1] = 0;
                }
            }
            w->eventLinkFlags &= ~ATEL_RELEASE_ATTACHMENT_1;
        }
        if (w->character == 0) {
            continue;
        }
        if ((w->eventLinkFlags & ATEL_RELEASE_CHARACTER) && !(w->flags34.w & 0x400000)) {
            int j;
            w->eventLinkFlags &= ~ATEL_RELEASE_CHARACTER;
            for (j = 0; j < 2; j++) {
                if (w->attachments.bindings.parts.characters[j] != 0) {
                    TkCh_Dispose(w->attachments.bindings.parts.characters[j]);
                    if (dispose != 0) {
                        ChN_DataDispose(w->attachments.modelIds[j], 0);
                    }
                    w->attachments.bindings.parts.characters[j] = 0;
                }
            }
            TkCh_Dispose(w->character);
            if (dispose != 0) {
                ChN_DataDispose(w->bindingId, 0);
            }
            w->character = 0;
        }
    }
    AtelSetCurrentCtrl(save);
}

void Atel_RequestBattleEndEntries(int battleKey)
{
    ScrBlobQ *script = g_AtelCurCtrlWork->script;
    int off;

    if (script != 0 && (off = script->battleEndSignalsOffset) != 0) {
        AtelBattleEndTable *table = (AtelBattleEndTable *)((u8 *)script + off);
        u32 i;

        for (i = 0; i < table->count; i++) {
            if (table->signals[i].battleKey == battleKey || AtelGetBattleEndTagAlways() != 0) {
                u16 receiver = table->signals[i].receiver;

                AtelRegistSignal(0xFFFF, receiver, 0, 8, table->signals[i].entry);
                AtelDecodeSignal(receiver, -1);
            }
        }
    }
}

void func_00146B38(void) {
}

extern u8 g_AtelBattleEndMusicStepCount;

int Atel_BattleEndMusicStep(s32 *state)
{
    int ret = 0;

    switch (*state) {
    case 0:
        *state = 1;
        break;
    case 1:
        if (SndIsReadStatus_thunk() == 0) {
            if (AtelGetKeepPlayStatusRecover() != 0) {
                *state = 2;
            } else {
                if (SndGetNowPlayMusic() >= 0 && AtelGetKeepPlayStatusOtakara() == 0) {
                    SndMusicVolumeFadeOut(SndGetNowPlayMusic(), 0x78);
                }
                ret = 1;
            }
        } else {
            g_AtelBattleEndMusicStepCount++;
        }
        break;
    case 2:
        if (AtelGetMusicNumber() >= 0) {
            SndMusicRead(AtelGetMusicNumber());
        }
        *state = 3;
        break;
    case 3:
        if (SndSyncMusicStandby(0) == 0) {
            if (AtelGetKeepPlayStatusNoStopFanfare() == 0 && AtelGetKeepPlayStatusOtakara() == 0) {
                if (AtelGetMusicNumber() >= 0) {
                    SndMusicCrossStart(AtelGetMusicNumber(), 0x78);
                } else {
                    SndMusicVolumeFadeOut(SndGetNowPlayMusic(), 0x78);
                }
            }
            ret = 1;
        }
        break;
    }
    return ret;
}

/* Transfer the next sound group in use and wait for it (state 2), or go on when none is left (state 5). */
static inline void AtelBattleEndNextSepGroup(s32 *state)
{
    while (g_AtelBattleEndSepGroup < 7) {
        int mask = AtelGetSepGroupMask();
        int group = g_AtelBattleEndSepGroup++;

        if ((mask >> group) & 1) {
            Atel_TransSepGroup(g_AtelCurCtrlWork->script, g_AtelCurCtrlWork->sepHeader, 0, group, 1);
            *state = 2;
            return;
        }
    }
    *state = 5;
}

int Atel_BattleEndSepStep(s32 *state)
{
    int ret = 0;
    EvGameState *h = AtelChangeCurrentCtrl(0);

    switch (*state) {
    case 0:
        g_AtelBattleEndSepGroup = 0;
        *state = 1;
    case 1:
        if (EE_PROTO(int (*)(u32), op_oef2_sound_cue_check)(0xFFFFFFFF) == 0) {
            *state = 4;
        }
        break;
    case 2:
        if (SndIsReadStatus_thunk() == 0) {
            *state = 3;
        }
        break;
    case 3:
        if (SndIsReadStatus_thunk() == 0) {
            *state = 4;
        }
        break;
    case 4:
        AtelBattleEndNextSepGroup(state);
        break;
    case 5:
        if (SndIsReadStatus() == 0) {
            *state = 6;
        }
        break;
    case 6:
        {
            AtelEventKickBGSep(g_AtelCurCtrlWork->script, 0);
            ret = 1;
        }
        break;
    default:
        break;
    }
    AtelSetCurrentCtrl(h);
    return ret;
}

void AtelRegistBattleEndMusicStep(void)
{
    AtelRegistCallbackQue2(0, Atel_BattleEndMusicStep, g_AtelStrBattleEndSndClr);
}

void AtelRegistBattleEndSepStep(void)
{
    AtelRegistCallbackQue2(0, Atel_BattleEndSepStep, g_AtelStrBattleEndSndReg);
}

int Atel_BattleEndMapStep(s32 *state)
{
    int busy = 0;
    EvGameState *h = AtelChangeCurrentCtrl(0);

    switch (*state) {
    case 0:
        yiFieldTexReadNB(TkGetNowEventJumpMapNo());
        *state = 1;
        break;
    case 1:
        if (yiGetRenderStatus() & 0x40) {
            break;
        }
        FlushCache(0);
        *state = 2;
        break;
    case 2: {
        int v = TkGetNowEventJumpMapNo();
        yiFieldObjReadNB(v, TkGetNowEventJumpMapIdNo());
        *state = 3;
        break;
    }
    case 3:
        if (yiGetRenderStatus() & 0x20) {
            break;
        }
        *state = 4;
        break;
    case 4:
        yiPopRenderState();
        FlushCache(0);
        Yn_GuideMapSetMapNo(g_AtelBattleGuideMapNo);
        EE_PROTO(int (*)(const FieldParticleSnapshot *), pppFpLoadStat)(&g_AtelBattleFieldParticles); /* an int result is reserved here, the definition can only be void */
        *state = 5;
    case 5:
        busy = 1;
        AtelRecoverPreBgPage();
        yiSetDrawMask(g_AtelBattleDrawMask);
        AtelSetGuideMapFlag();
        Yn_Dummy();
        break;
    default:
        break;
    }
    AtelSetCurrentCtrl(h);
    return busy;
}

void Atel_BattleEndMapStart(int a)
{
    if (a != TkGetNowEventJumpMapNo()) {
        AtelRegistCallbackQue2(0, Atel_BattleEndMapStep, g_AtelStrBattleEndMapReg);
    } else {
        yiPopRenderState();
        AtelSetMapIdPage(TkGetNowEventJumpMapIdNo());
        Yn_GuideMapSetMapNo(g_AtelBattleGuideMapNo);
        EE_PROTO(int (*)(const FieldParticleSnapshot *), pppFpLoadStat)(&g_AtelBattleFieldParticles); /* an int result is reserved here, the definition can only be void */
        yiSetDrawMask(g_AtelBattleDrawMask);
        AtelSetGuideMapFlag();
        Yn_Dummy();
    }
}

void Atel_ReturnActorFromBattle(Actor *a, s32 arg1) {
    u32 w38 = a->flags38.raw;
    int b2 = (w38 >> 2) & 1;
    int b8 = (w38 >> 8) & 1;
    int b3 = (w38 >> 3) & 1;
    ActorState *pos;
    int i;

    a->flags38.raw &= ~4;
    a->flags38.raw &= ~8;
    a->flags38.raw &= ~0x100;
    pos = AtelGetPosWorkAdrs(a);
    if (arg1 == 0 || (u32)((g_AtelBattleEndKeepStatus & ATEL_END_MODE_MASK) - 3) >= 2 || a->boundPcId != g_AtelBattleEndStatusArg2) {
        if (b2 && a->bindingType == ATEL_BIND_CHARACTER && a->character != 0) {
            Ch_GetPos(a->character, &pos->x, &pos->y, &pos->z);
            Atel_SyncChrDir(a);
            pos->pose.rotation.yaw = pos->moveYaw;
        }
        Atel_RestoreActorModel(a, b3, b8);
        a->eventLinkFlags &= 0x7F;
        Ch_SetPos3_thunk(a->character, pos->x, pos->y - 0.1f, pos->z);
        Ch_ClothReset(a->character);
        Ch_SetDirF(a->character, pos->moveYaw);
        Ch_SetRot(a->character, pos->pose.rotation.yaw);
        Ch_SoundSetId(a->character, a->config.bytes.soundId);
        SndEventSetPcToActorFoot(a->config.bytes.soundId, a->id);
        AtelRecoverFPFromBattle(a);
        if (a->bindingId == 3 && g_AtelNotAuronPatchFlag == 0) {
            TkChPatchM160(a->character, 1);
        }
        if (a->bindingId == 7 && a->character != 0) {
            if (a->attachmentMask & 1) {
                Ch_ModelSetHide(a->character, 1, 1);
            } else {
                Ch_ModelSetHide(a->character, 1, 0);
            }
        }
        if (a->bindingId == 0x5001) {
            for (i = 0; i < ATEL_PARTICLE_SLOTS; i++) {
                int v = a->particles[i].idAndFlags & ~ATEL_PARTICLE_HAS_POSITION;
                if (v) {
                    pppFpIDdispOn(v);
                }
            }
        }
        a->recoveryFlags |= 1;
        a->flags38.raw |= 1;
    }
}

extern s32 g_AtelChrRegIndex;
extern s32 g_AtelChrRegTotal;
extern void AtelBindElemOff(Actor *, int);
extern Chr *TkCh_Allocate2(int, int);
extern Chr *TkCh_Allocate(int);
extern void TkCh_BindToElem(int, Chr *, Chr *, int, int);

/* One step of the registration of the characters and their attached models; *st is where the next call goes on. A step that
 * needs no wait continues with the next one at once. ret becomes 1 in step 0 if the control work is not active, and at the end. */
static inline int Atel_ChrRegStep(s32 *st, int step, int ret)
{
    switch (step) {
    case 0:
        g_AtelChrRegIndex = 0;
        g_AtelChrRegTotal = AtelGetCtrlworkActorTotal(AtelGetCurCtrlWork());
        if (AtelGetCtrlWorkStatus(0) == 0) {
            ret = 1;
        }
        *st = 1;
    case 1: {
        Actor *a = AtelGetBasicWork(g_AtelChrRegIndex);
        if (a->bindingType == ATEL_BIND_CHARACTER) {
            return Atel_ChrRegStep(st, 2, ret);
        }
        AtelRecoverFPFromBattle(a);
        return Atel_ChrRegStep(st, 14, ret);
    }
    case 2: {
        Actor *a = AtelGetBasicWork(g_AtelChrRegIndex);
        if (a->character != 0 && !(a->eventLinkFlags & ATEL_LINK_RELOAD_CHARACTER)) {
            return Atel_ChrRegStep(st, 4, ret);
        }
        Ch_DataRead(a->bindingId);
        *st = 3;
        return Atel_ChrRegStep(st, 3, ret);
    }
    case 3:
        if (Ch_DataReadSync(AtelGetBasicWork(g_AtelChrRegIndex)->bindingId) == 1) {
            break;
        }
        return Atel_ChrRegStep(st, 4, ret);
    case 4: {
        Actor *a = AtelGetBasicWork(g_AtelChrRegIndex);
        if (a->flags38.raw & 0x200) {
            AtelBindElemOff(a, 0);
            a->flags38.raw &= ~0x200;
        }
        if (a->attachments.bindings.parts.characters[0] != 0 || !(a->attachmentMask & 1)) {
            return Atel_ChrRegStep(st, 6, ret);
        }
        Ch_DataRead(a->attachments.modelIds[0]);
        *st = 5;
        return Atel_ChrRegStep(st, 5, ret);
    }
    case 5:
        if (Ch_DataReadSync(AtelGetBasicWork(g_AtelChrRegIndex)->attachments.modelIds[0]) == 1) {
            break;
        }
        return Atel_ChrRegStep(st, 6, ret);
    case 6: {
        Actor *a = AtelGetBasicWork(g_AtelChrRegIndex);
        if (a->flags38.raw & 0x400) {
            AtelBindElemOff(a, 1);
            a->flags38.raw &= ~0x400;
        }
        if (a->attachments.bindings.parts.characters[1] == 0 && (a->attachmentMask & 2) && a->attachments.modelIds[1] != 0) {
            Ch_DataRead(a->attachments.modelIds[1]);
            *st = 7;
            return Atel_ChrRegStep(st, 7, ret);
        }
        return Atel_ChrRegStep(st, 8, ret);
    }
    case 7:
        if (Ch_DataReadSync(AtelGetBasicWork(g_AtelChrRegIndex)->attachments.modelIds[1]) == 1) {
            break;
        }
        return Atel_ChrRegStep(st, 8, ret);
    case 8: {
        Actor *a = AtelGetBasicWork(g_AtelChrRegIndex);
        if (!(a->flags34.b.savedMotionGroups & ATEL_SAVED_MGRP_0)) {
            return Atel_ChrRegStep(st, 10, ret);
        }
        ChN_ReadSystemMGRPstart(a->bindingId, 0);
        *st = 9;
        return Atel_ChrRegStep(st, 9, ret);
    }
    case 9:
        if (ChN_ReadSystemMGRPsync(AtelGetBasicWork(g_AtelChrRegIndex)->bindingId, 0) == 1) {
            break;
        }
        return Atel_ChrRegStep(st, 10, ret);
    case 10: {
        Actor *a = AtelGetBasicWork(g_AtelChrRegIndex);
        if (!(a->flags34.b.savedMotionGroups & ATEL_SAVED_MGRP_2)) {
            return Atel_ChrRegStep(st, 12, ret);
        }
        ChN_ReadSystemMGRPstart(a->bindingId, 2);
        *st = 11;
        return Atel_ChrRegStep(st, 11, ret);
    }
    case 11:
        if (ChN_ReadSystemMGRPsync(AtelGetBasicWork(g_AtelChrRegIndex)->bindingId, 2) == 1) {
            break;
        }
        *st = 12;
        break;
    case 12: {
        Actor *a = AtelGetBasicWork(g_AtelChrRegIndex);
        int i;
        if (a->character == 0 || (a->eventLinkFlags & ATEL_LINK_RELOAD_CHARACTER)) {
            a->character = TkCh_Allocate2(a->bindingId, a->id);
            TkChSetBattleChrNum(a);
            if (a->flags38.raw & 0x10) {
                op_et_bindeff(a->character);
                op_et_bindeff_draw_on(a->character);
            }
            if (a->flags38.raw & 0x20) {
                AtelBindEff2On(a, 0);
            }
            if (a->flags38.raw & 0x40) {
                AtelBindEff2On(a, 1);
            }
            if (a->flags38.raw & 0x80) {
                AtelBindEff2On(a, 2);
            }
        }
        a->eventLinkFlags &= ~ATEL_LINK_RELOAD_CHARACTER;
        for (i = 0; i < 2; i++) {
            if (a->attachments.bindings.parts.characters[i] == 0 && ((a->attachmentMask >> i) & 1)) {
                a->attachments.modelIds[i] = AtelGetElemId(a->boundPcId, i);
                if (a->attachments.modelIds[i] != 0) {
                    a->attachments.bindings.parts.characters[i] = TkCh_Allocate(a->attachments.modelIds[i]);
                    Ch_SoundSetId(a->attachments.bindings.parts.characters[i], 0xF);
                    TkCh_BindToElem(a->bindingId, a->attachments.bindings.parts.characters[i], a->character, a->attachments.bindings.parts.elementIds[i], i);
                }
            }
            if (a->attachments.bindings.parts.characters[i] != 0) {
                Ch_EnClip(a->attachments.bindings.parts.characters[i], a->attachments.clipFlags[i].enabled);
                Ch_Vu1SetClipmode(a->attachments.bindings.parts.characters[i], a->attachments.clipFlags[i].mode);
            }
        }
        if (!(a->flags34.w & 0x400000) && a->character != 0 && !(a->recoveryFlags & 1)) {
            Atel_ReturnActorFromBattle(a, 1);
        }
        *st = 13;
        break;
    }
    case 13:
        *st = 14;
    case 14:
        g_AtelChrRegIndex++;
        if (g_AtelChrRegIndex >= g_AtelChrRegTotal) {
            *st = 15;
            return Atel_ChrRegStep(st, 15, ret);
        }
        *st = 1;
        return Atel_ChrRegStep(st, 1, ret);
    case 15: {
        int i;
        for (i = 0; i < g_AtelChrRegTotal; i++) {
            AtelGetBasicWork(i)->flags34.w |= 4;
        }
        g_AtelCurCtrlWork->b1EA = 3;
        ret = 1;
        AtelClearNotAuronPatchFlag();
        break;
    }
    }
    return ret;
}

int Atel_ChrRegCallback(s32 *st)
{
    int ret;
    EvGameState *saved = AtelChangeCurrentCtrl(0);

    ret = Atel_ChrRegStep(st, *st, 0);
    AtelSetCurrentCtrl(saved);
    return ret;
}

void AtelRegistBattleEndChrReg(void)
{
    AtelRegistCallbackQue2(0, Atel_ChrRegCallback, g_AtelStrBattleEndChrReg);
}

void Atel_BattleEndTranslateBGSeps(void)
{
    Atel_TranslateBGSeps(0x78, 0x7F, 1);
}

int Atel_BattleEndDoneStep(int *state)
{
    EvGameState *saved = AtelChangeCurrentCtrl(0);

    g_AtelCurCtrlWork->flags.w &= ~0x03000000;
    Atel_BattleEndTranslateBGSeps();
    g_AtelCurCtrlWork->motion.previous[0] = g_AtelCurCtrlWork->motion.current[0];
    g_AtelCurCtrlWork->motion.previous[1] = g_AtelCurCtrlWork->motion.current[1];
    g_AtelCurCtrlWork->motion.previous[2] = g_AtelCurCtrlWork->motion.current[2];
    g_AtelCurCtrlWork->motion.previous[3] = g_AtelCurCtrlWork->motion.current[3];
    AtelClearMenuOtakaraFlag();
    AtelSetCurrentCtrl(saved);
    AtelRegistBattleEndMovieFadeout(-1, 0, 0);
    return 1;
}

int Atel_BattleEndDone2Step(int *state)
{
    Yn_GuideMapSetDispProg(1);
    Atel_BattleEndTranslateBGSeps();
    AtelRegistBattleEndMovieFadeout(-1, 0, 0);
    return 1;
}

void AtelRegistBattleEndDone(int a)
{
    AtelRegistCallbackQue2(0, Atel_BattleEndDoneStep, g_AtelStrBattleEndDone);
    if (a == 0) {
        AtelRegistCallbackQue2(0, Atel_BattleEndDone2Step, g_AtelStrBattleEndDone2);
    }
}

void AtelEventRequestBattleEndEntries(int a, int battleKey)
{
    EvGameState *v1;

    v1 = AtelChangeCurrentCtrl(0);
    Atel_RequestBattleEndEntries(battleKey);
    AtelSetCurrentCtrl(v1);
}

/* One step of the movie after a battle: wait for the disc and the sound, start the movie, wait for its end. ret is a parameter as in
 * Atel_ChrRegCallback, where it can change on the way; here only the last step sets it. */
static inline int Atel_BattleEndMovieNext(s32 *state, int step, int ret)
{
    switch (step) {
    case 0:
        *state = 1;
    case 1:
        if (GetCD()->f8(1) == 0 && SndIsReadStatus() == 0) {
            *state = 2;
            return Atel_BattleEndMovieNext(state, 2, ret);
        }
        break;
    case 2:
        MovieStartById(g_AtelBattleEndMovieId, g_AtelBattleEndMovieArg);
        EE_PROTO(int (*)(void), MovieReleaseStartHold)(); /* an int result is reserved here, the definition can only be void */
        *state = 3;
        break;
    case 3:
        {
            int v = MovieCheckEndAndRelease();
            int t = MovieGetFrameNoScaled();
            if (g_AtelBattleEndMovieFadeoutTime > 0 && t >= g_AtelBattleEndMovieFadeoutTime) {
                if (g_AtelBattleEndMovieFadeoutWait != 0) {
                    Sg_FadeOutW(g_AtelBattleEndMovieFadeoutFrames);
                } else {
                    Sg_FadeOut(g_AtelBattleEndMovieFadeoutFrames);
                }
                g_AtelBattleEndMovieFadeoutTime = -1;
            }
            if (v & 1) {
                MovieStopAndRelease();
                ret = 1;
            }
        }
        break;
    default:
        break;
    }
    return ret;
}

int Atel_BattleEndMovieStep(s32 *state)
{
    return Atel_BattleEndMovieNext(state, *state, 0);
}

void AtelRegistBattleEndMovie(s32 a, s32 b)
{
    g_AtelBattleEndMovieId = a;
    g_AtelBattleEndMovieArg = b;
    AtelRegistCallbackQue2(0, Atel_BattleEndMovieStep, g_AtelStrBattleEndMovie);
}

int Atel_EffectCallback(int *state)
{
    int r = 0;

    switch (*state) {
    case 0:
        AtelEventEffectRead(g_AtelEffectReadArg);
        if (MsEventEffectGetStat() != 1) {
            *state = 0;
        } else {
            *state = 1;
        }
        break;
    case 1:
        if (AtelCheckEventEffectStart(g_AtelEffectStartArg) & ATEL_POLL_DONE) {
            r = 1;
        }
        break;
    }
    return r;
}

void AtelRegistBattleEndEffect(s32 a, s32 b)
{
    g_AtelEffectReadArg = a;
    g_AtelEffectStartArg = b;
    AtelRegistCallbackQue2(0, Atel_EffectCallback, g_AtelStrEffect);
    AtelSetEffectState(1);
}

int Atel_EffectDoneCallback(int *st)
{
    int r = Atel_EffectEndPoll(g_AtelEffectStartArg);

    if (*st == 0) {
        *st = 1;
    }
    return r & ATEL_POLL_DONE;
}

void AtelRegistBattleEndEffectDone(void)
{
    AtelRegistCallbackQue2(0, Atel_EffectDoneCallback, g_AtelStrEffectDone);
}

s32 Atel_CameraCallback(s32 *st)
{
    s32 result;

    result = 0;
    if (*st != 0)
    {
        MsBattleCameraFree();
        result = 1;
    }
    *st += 1;
    return result;
}

void AtelRegistBattleEndCamera(void)
{
    AtelRegistCallbackQue2(0, Atel_CameraCallback, g_AtelStrBattleEndCamera);
}

void AtelSetEncountBattleEndStatus(AtelBattleEndStatus status, s32 b, s32 c)
{
    g_AtelBattleEndStatus = status;
    g_AtelBattleEndStatusArg1 = b;
    g_AtelBattleEndStatusArg2 = c;
}

int func_00147D58(void)
{
    if (g_AtelBattleEndStatus & 0x8000) {
        return 0;
    }
    return 1;
}

int AtelGetStatusWinFadeOut(void)
{
    if (g_AtelBattleEndStatus & ATEL_END_NO_WINDOW_FADE) {
        return 0;
    }
    return 1;
}

int AtelGetPlayStatusFanfare(void)
{
    if (g_AtelBattleEndStatus & ATEL_END_NO_FANFARE) {
        return 0;
    }
    return 1;
}

int AtelGetPlayStatusGameOver(void)
{
    if (g_AtelBattleEndStatus & ATEL_END_NO_GAME_OVER) {
        return 0;
    }
    return 1;
}

int AtelGetKeepPlayStatusFanfare(void)
{
    if (g_AtelBattleEndKeepStatus & ATEL_END_NO_FANFARE) {
        return 0;
    }
    return 1;
}

int AtelGetKeepPlayStatusNoStopFanfare(void)
{
    if (g_AtelBattleEndKeepStatus & 0x20000) {
        return 1;
    }
    return 0;
}

int AtelSetBattleEndKeepRecoverType(s32 v)
{
    g_AtelBattleEndKeepStatus = v & ~ATEL_END_MODE_MASK;
    NO_RESULT;
}

int AtelGetKeepPlayStatusRecover(void)
{
    if (g_AtelBattleEndKeepStatus & 0x800) {
        return 0;
    }
    return 1;
}

int AtelGetKeepPlayStatusOtakara(void) {
    return (g_AtelBattleEndKeepStatus & ATEL_END_MODE_MASK) == 0;
}

int AtelGetPlayStatusOtakara(void) {
    return (g_AtelBattleEndStatus & ATEL_END_MODE_MASK) == 0;
}

int AtelGetKeepPlayStatusFadeIn(void)
{
    if (g_AtelBattleEndKeepStatus & 0x1000) {
        return 0;
    }
    return 1;
}

int AtelGetKeepPlayStatusWhiteInOut(void)
{
    if (g_AtelBattleEndKeepStatus & 0x2000) {
        return 1;
    }
    return 0;
}

int TkCheckSoftWareReset(void)
{
    int ret = 1;
    int i;

    if (TkGetTGS() != 0) {
        return 0;
    }
    for (i = 0; i < 6; i++) {
        if (TkGetControlerHist(0, 0, -(i + 1)) != 0x90F) {
            ret = 0;
        }
    }
    return ret;
}

void AtelResetScreenFilters(void)
{
    Sg_EnFocus(0);
    Sg_Blur(0);
    Sg_FilterReset();
    yiScreff_disable();
}

void Atel_ResetTextLanguage(void)
{
    int old = TkGetSaveConfigEnglish();

    if (TkGetAsiaMode() != 0) {
        MsSetSaveConfigEnglish(1);
    } else {
        MsSetSaveConfigEnglish(0);
    }
    if (old != TkGetSaveConfigEnglish()) {
        TOSwapInternationalEnvInit(TkGetSaveConfigEnglish());
        while (TOSwapInternationalEnvExec() == 0) {
            TkSyncV(0);
            FileReadMain();
        }
    }
}

void AtelResetForSoftReset(void)
{
    SysVt *cd;
    EvGameState *prev;

    cd = GetCD();
    MsBtlGetInit();
    TkStopVibrateAll();
    TkSetVibrateMaskBit(-1, 1);
    TOReset1();
    while (TkSndIsReadVoice() != 0) {
        SndSeqIopCommandSendMain();
        TkSyncV(0);
        TkSndUpdate();
    }
    if (SndIsReadStatus_thunk() != 0 || cd->f8(1) != 0) {
        TkSyncV(0);
        TkSndUpdate();
    }
    if (AtelGetMusicNumber() >= 0) {
        SndMusicReplayPointClear(AtelGetMusicNumber());
    }
    if (SndGetNowPlayMusic() >= 0) {
        SndMusicReplayPointClear(SndGetNowPlayMusic());
        SndMusicVolumeFadeOut(SndGetNowPlayMusic(), 0x78);
    }
    SndMusicStop(0x8A);
    SndMusicClear(0x8A);
    AtelRegistMusicNumber(-1);
    AtelForceMusicAllStop();
    AtelMovieReleaseBuffers(1);
    if (MovieIsActive() != 0) {
        MovieStopAndRelease();
    }
    SndSepClearAll();
    AtelStopSoundAll();
    func_002D7C28(-2);
    AtelClearSepLoadCount();
    AtelClearSepGroupMask();
    SndStopStream();
    SndSeqIopCommandSendMain();
    TkSyncV(0);
    TkSndUpdate();
    TkSyncV(0);
    TkSndUpdate();
    TkSyncV(0);
    TkSndUpdate();
    while (SndIsReadStatus_thunk() != 0) {
        TkSyncV(2);
        TkSndUpdate();
    }
    TkCdReadSync(0);
    TkSyncV(0);
    Sg_CacheClear();
    prev = AtelChangeCurrentCtrl(0);
    g_AtelCurCtrlWork->flags.w |= 0x80;
    g_AtelCurCtrlWork->f210.w |= 2;
    AtelResetScreenFilters();
    Atel_ResetTextLanguage();
    TOReset2();
    TkInitMessageSpeed();
    AtelSetEventJumpNoFade(0x17, 0);
    AtelSetCurrentCtrl(prev);
}

void AtelResetForGameOver(void) {
    EvGameState *temp_16;

    TOReset1();
    MsBtlGetInit();
    TkStopVibrateAll();
    TkSetVibrateMaskBit(-1, 1);
    if (AtelGetMusicNumber() >= 0) {
        SndMusicReplayPointClear(AtelGetMusicNumber());
    }
    if (SndGetNowPlayMusic() >= 0) {
        SndMusicReplayPointClear(SndGetNowPlayMusic());
        SndMusicVolumeFadeOut(SndGetNowPlayMusic(), 0x78);
    }
    SndMusicStop(0x8AU);
    SndMusicClear(0x8AU);
    AtelRegistMusicNumber(-1);
    SndSepClearAll();
    AtelStopSoundAll();
    func_002D7C28(-2);
    AtelClearSepLoadCount();
    AtelClearSepGroupMask();
    AtelSetMovieState(ATEL_MOVIE_RELEASE);
    temp_16 = AtelChangeCurrentCtrl(0);
    g_AtelCurCtrlWork->flags.w |= 0x80;
    g_AtelCurCtrlWork->f210.w |= 2;
    AtelResetScreenFilters();
    Atel_ResetTextLanguage();
    TOReset2();
    TkInitMessageSpeed();
    AtelSetEventJumpNoFade(0x17, 0);
    AtelSetCurrentCtrl(temp_16);
}

void Atel_SetPartyMask(void)
{
    int ids[3];
    int i;

    g_AtelPartyMask = 0;
    MsGetSavePartyMember(&ids[0], &ids[1], &ids[2]);
    for (i = 0; i < 3; i++) {
        if (ids[i] != 0xFF) {
            g_AtelPartyMask |= 1 << ids[i];
        }
    }
}

int AtelBattleEndCallback(int a, int battleKey, int c, int d)
{
    SaveData *r;
    EvGameState *saved;
    int ok;

    Atel_SetPartyMask();
    r = TkGetSaveEventAddress();
    AtelSetEffectState(0);
    Atel_RestoreLights();
    SndSepLock(0);
    SndStopStream();
    TkSndSetStandbyVoice(0);
    TkSetVibrateMaskBit(1, 1);
    TkSetVibrateMaskBit(2, 1);
    TkSetVibrateMaskBit(3, 1);
    r->xD0 = d;
    if (d == 6) {
        AtelResetForSoftReset();
    } else {
        saved = AtelChangeCurrentCtrl(0);
        g_AtelBattleEndKeepStatus = g_AtelBattleEndStatus;
        if (d == 1 && AtelGetPlayStatusGameOver()) {
            AtelResetForGameOver();
        } else {
            AtelSetMenuOtakaraFlag();
            AtelEventRequestBattleEndEntries(a, battleKey);
            Atel_SetRunInBattle();
            ok = 0;
            if (g_AtelCurCtrlWork->script != 0) {
                AtelEventRegistFootInfo(g_AtelCurCtrlWork->script);
                SndPopFootStatus();
            }
            if (a == 1) {
                g_AtelCurCtrlWork->flags.u = (g_AtelCurCtrlWork->flags.u & 0xFCFFFFFF) | 0x2000000;
                if (!(g_AtelBattleEndStatus & 0x4000)) {
                    AtelRegistBattleEndCamera();
                }
                switch (g_AtelBattleEndStatus & ATEL_END_MODE_MASK) {
                case 2:
                    AtelRegistMusicNumber(-1);
                    AtelRegistBattleEndMovie(g_AtelBattleEndStatusArg1, g_AtelBattleEndStatusArg2);
                    break;
                case 3:
                case 4:
                    AtelRegistBattleEndEffect(g_AtelBattleEndStatusArg1, g_AtelBattleEndStatusArg2);
                    break;
                case 1:
                    break;
                case 0:
                default:
                    ok = 1;
                    break;
                }
            } else {
                g_AtelCurCtrlWork->flags.u = (g_AtelCurCtrlWork->flags.u & 0xFCFFFFFF) | 0x1000000;
                ok = 1;
                g_AtelBattleEndKeepStatus = 0;
                AtelRegistBattleEndCamera();
            }
            AtelRegistBattleEndMusicStep();
            AtelRegistBattleEndSepStep();
            Atel_BattleEndMapStart(c);
            AtelRegistBattleEndChrReg();
            if (a == 1 && (g_AtelBattleEndStatus & ATEL_END_MODE_MASK) == 3) {
                AtelRegistBattleEndEffectDone();
            }
            AtelRegistBattleEndDone(ok);
            if (ok) {
                Sg_MenuSetReserve(0x40010002);
                g_AtelBattleEndKeepStatus &= ~ATEL_END_MODE_MASK;
            }
        }
        g_AtelBattleEndStatus = ATEL_END_DEFAULT;
        AtelWalkCallbackQueStub(0);
        AtelSetCurrentCtrl(saved);
    }
    return 1;
}
