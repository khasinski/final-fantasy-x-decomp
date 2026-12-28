/* tu_196 0x1ccc10-0x1ce8e0: low; ~Ms (config/tu_map.tsv) */
/* Loads and runs the magic effect overlays in battle. A command loads the effect file to the fixed overlay address;
 * MsEffectStart, called every frame by MsBattleProcess, then starts the motion, the camera and the overlay, and
 * handles Reflect. The effect reports its end, and MsEffectFree releases it. MsEffectProcess calls its two frame
 * callbacks from the main loop. A second state machine runs effects for event scripts and the game over scene. */
#include "common.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"
#include "ffx/battle_fx_ext.h"
#include "ffx/battle_core_ext.h"

#ifdef FFX_TARGET_SEP28
extern char g_MsEffectReadDoneFmt[], g_MsEffectReadFmt[], g_MsEffectBufferErrorFmt[];
extern char g_MsEffectMotionReadFmt[], g_MsEffectOverlayInitFmt[], g_MsEffectStartFmt[];
extern char g_MsEffectCamFmt[], g_MsEffectReadyFmt[], g_MsEffectTermIdFmt[];
extern char g_MsEffectTerminateFmt[], g_MsEventEffectTerminateFmt[], g_MsDeathEffectTerminateFmt[];
extern char g_MsCountEffectTerminateFmt[], g_MsHitEffectTerminateFmt[], g_MsReflectEffectTerminateFmt[];
extern char g_MsEncountEffectTerminateFmt[], g_MsOtherEffectTerminateFmt[], g_MsEffectCameraOffFmt[];
extern char g_MsEffectSetMotionFmt[], g_MsEffectEndMotionFmt[], g_MsEventEffectReadDoneFmt[];
extern char g_MsEventEffectReadFmt[], g_MsEventEffectCloseFmt[], g_MsEventEffectInitFmt[];
extern char g_MsEventEffectStartFmt[];
#endif

u32 MsGetEffID(int serial, int kind, int actorId) {
    BattleEffectKey effect;
    u32 value;
    effect.actorId = actorId;
    effect.kind = kind;
    effect.serial = serial & 0xFFF;
    __builtin_memcpy(&value, &effect, sizeof(value));
    return value;
}

void MsEffectEnvInit(void) {
    g_MsDebugEffectScript = 0;
}

void MsEffectEnvFree(void) {
    if (g_MsDebugEffectScript != 0) {
        user_free(g_MsDebugEffectScript, 5);
        g_MsDebugEffectScript = 0;
    }
}

void MsEffectWeaponInit(struct Oef2Hdr *a, int b) {
    MsGetChr(b)->weaponEffectOn = 1;
    op_et_weapon_init(a, b);
}

void MsEffectWeaponFree(int id) {
    BtlChr *c = MsGetChr(id);
    if (c->effectResource != 0) {
        if (c->weaponEffectOn != 0) {
            op_et_weapon_free(c->effectResource);
            c->effectResource = 0;
            c->weaponEffectOn = 0;
        }
    }
}

void MsEffectReadDone(CdReadRequest *req) {
    int id = req->user.character.id;
    MsGetChr(id)->readPending = 0;
    g_BtlEffectOverlayBusy = 0;
#ifdef FFX_TARGET_SEP28
    printf(g_MsEffectReadDoneFmt, id);
#endif
}

s32 MsEffectFileNumber(s32 a, s32 b) {
    s32 result = -1;

    if (a < 0x400) {
        u16 *entry;
        u16 start;
        b++;
        entry = (u16 *)((u32)a * sizeof(*entry) + (uptr)g_BtlEffectFiles);
        start = entry[0];
        if (b < entry[1] - start) {
            result = start + b;
        }
    }
    return result;
}

static inline BattleEffectOverlay *effectOverlayOf(BtlChr *chr)
{
    return (BattleEffectOverlay *)chr->effectOverlay;
}

void op_ovl_effect_init(void);
extern char g_MsEffectReadErrMsg[];
extern char g_MsEffectNotReadyErrMsg[];
int MsStoneEffectCheck(void);
void *func_204E8D0(int a);

int MsEffectRead(int chr_id, int eff_id)
{
    BtlChr *chr;
    int err;
    int idx;
    int sz;
    CdReadArgs req;

    chr_id = (u8)chr_id;
    err = 0;
    chr = MsGetChr(chr_id);
    if (g_MsEventEffectState == 0 && chr->effectState == 0) {
        btl.readEffectId = eff_id;
        btl.lastMagic2 = eff_id;
        if (MsStoneEffectCheck() != 0) {
            chr->effectState = 0xE;
        } else {
            if (btl.forceEffectZero != 0) {
                eff_id = 0;
            }
            MsAtelCamInit();
            chr->magicCameraState = 0;
            chr->reflectDone = 0;
            g_MsDebugEffectScript = 0;
            if (btl.debugEffectScript != 0 && g_FFXPcFlag == 1 && FFXIsDebug() != 0) {
                g_MsDebugEffectScript = func_204E8D0(eff_id);
            }
            GetCD()->f10(0x11);
            chr->effectState = 1;
            idx = MsEffectFileNumber(eff_id, -1);
            sz = GetCD()->f14(idx);
#ifdef FFX_TARGET_SEP28
            printf(g_MsEffectReadFmt, GetCD()->fileName.pc(idx), eff_id, idx, GetCD()->f04(idx), sz);
#endif
            if (btl.noEffectLoad != 0 || sz <= 0) {
                chr->readPending = 0;
                chr->effectOverlay = 0;
            } else {
                btl.effectOverlayBusy = 1;
                chr->readPending = 1;
                chr->effectOverlay = 0x01B00000;
                req.key = chr_id;
                op_ovl_effect_init();
                GetCD()->readFile(idx, (void *)0x01B00000, MsEffectReadDone, &req);
            }
        }
    } else {
        err = -1;
    }
    if (err != 0) {
#ifdef FFX_TARGET_SEP28
        if (g_BtlDebugTrace != 0) {
            printf(g_MsEffectBufferErrorFmt, g_MsEventEffectState, chr->effectState);
        }
#endif
        MsBattleError(g_MsEffectReadErrMsg);
    }
    return err;
}

void MsExchangeParty(void);
void MsSetLimitParty(int id, BtlChr *c);
BtlChr *MsGetWeaponSpecial(int id, int a);
int MsCheckStartEffect(int id, int mask);
int SndIsReadStatus(void);
int SndGetStreamState(void);
int MsSystemMessageCheck(void);
int MsEffectLimitCheck(int id, BtlChr *c);
int MsMagicEffectEnd(int id);
void Sg_FilterSub(int a, int b, int c, int d);
int Sg_FilterReset(void);
void MsWeaponRead(int id, int a, int b);
void MsSetChrMoveFlagAll(int flag);
int MsEffectMotionDone(int unused, BtlChr *c);
void MsEffectBackToIdle(int a, BtlChr *c);
void MsEffectCamRegist(BtlChr *o);
void MsEffectReflect(int id, BtlChr *c);
void MsEffectEnd(BtlChr *c, s32 target, s32 mode, s32 flag);

#ifdef FFX_TARGET_JP
extern void func_20B8E0(int effectId);
#endif

void MsEffectStart(void)
{
    int i;

    for (i = 0; i < 31; i++) {
        BtlChr *c = MsGetChr(i);

        switch (c->effectState) {
        case 0:
            break;
        case 1: {
            int ok = -1;
            switch (c->actionKind) {
            case 1:
                if (MsCheckChrMotionAll(1) != 0) {
                    ok = 0;
                } else {
                    MsExchangeParty();
                }
                break;
            case 2:
            case 3:
                btl.waitPartyDying = 1;
                break;
            case 8:
                if (MsCheckChrMotionAll(1) != 0) {
                    ok = 0;
                } else {
                    MsSetLimitParty(i, c);
                }
                break;
            }
            if (ok != 0 && c->adjustPos == 0 && (*(u32 *)&c->fF4 & 0xFFFF00) == 0) {
                u8 k;
                MsActionRequest(i, 0xFF, 7, 0, 2, 0);
                MsSetVoiceCheck(i, 9, 1, 0, 0);
                MsMenuOpenTitleWindow(btl.effectTitle, 0x3C);
                c->effectState = 2;
                k = c->presentation.motion[0];
                c->nextMotion = 0xFF;
                if (c->fD3 != 0) {
                    MsSetChrWeak(i, 0);
                    if ((1 << i) != c->targets) {
                        c->weakMotionOff = 1;
                    }
                }
#ifdef FFX_TARGET_SEP28
                printf(g_MsEffectMotionReadFmt, k, 0xFF, c->weakMotionOff);
#endif
                if (c->specialWeaponMotionPending != 0) {
                    BtlChr *w;
                    c->specialWeaponMotionPending = 0;
                    w = MsGetWeaponSpecial(i, 0);
                    if (w != 0) {
                        MsSetMotion(w->id, 8, 1, 0, 1, 0, 0);
                    }
                }
                if (k == 0xFF) {
                    c->effectState = 3;
                } else {
                    MsSetMotion(i, k, 1, 0, 1, 0, 0);
                }
                if (c->effectOverlay != 0) {
                    MsAtelRequestCamera(0, i, c->presentation.camera[0], c->presentation.cameraArg[0], 0, 1, 0, 0);
                }
            }
            break;
        }
        case 3:
            if (c->readPending == 0) {
                if (MsCheckStartEffect(i, c->targets) == 0 && btl.effectWait == 0
                    && SndIsReadStatus() == 0 && SndGetStreamState() == 0
#ifndef FFX_TARGET_JP
                    && MsSystemMessageCheck() == 0
#endif
                    && btl.holdEffectStart == 0) {
                    if (btl.cameraState != 0 && btl.systemRequestIsVoice == 1) {
                        break;
                    }
                    c->effectState = MsEffectLimitCheck(i, c);
                    MsEffectCamRegist(c);
                }
            }
            if (c->effectState != 11) {
                break;
            }
        case 11:
            if (c->effectOverlay == 0) {
                MsEffectEnd(c, 0, c->fD3 != 0, 0);
                c->effectState = 6;
            } else {
                int eff_id;
                BattleEffectOverlay *fx;
                c->effectState = 4;
                btl.effectActor = i;
                btl.savedCameraSleepOn = btl.debugCameraSleepOn;
                btl.debugCameraSleepOn = 0;
                fx = effectOverlayOf(c);
                eff_id = MsGetEffID(c->magicEffectSerial, 2, i);
                c->magicEffectSerial++;
                MsSetChrMoveFlagAll(c->fD3);
                MsMagicEffectEnd(i);
#ifdef FFX_TARGET_SEP28
                printf(g_MsEffectOverlayInitFmt, eff_id, fx, fx->start, c->magicCameraState);
                func_001E4F50(eff_id);
#elif defined(FFX_TARGET_JP)
                func_20B8E0(eff_id);
#endif
                FlushCache(0);
                FlushCache(2);
                fx->start(eff_id);
#ifdef FFX_TARGET_SEP28
                printf(g_MsEffectStartFmt, eff_id);
#endif
                Sg_EffectRoutineEnable(1);
            }
            break;
        case 12:
            if (MsEffectLimitSync(i) < 0) {
                if (btl.effectFadeStep < 6) {
                    btl.effectFadeStep++;
                }
                Sg_FilterSub(0, 0, 0, 0x80 - (btl.effectFadeStep << 3));
            } else {
                c->effectState = 13;
            }
            break;
        case 13:
            if (btl.effectFadeStep > 0) {
                btl.effectFadeStep--;
                Sg_FilterSub(0, 0, 0, 0x80 - (btl.effectFadeStep << 3));
            } else {
                Sg_FilterReset();
                c->effectState = 11;
            }
            break;
        case 5:
            MsEffectReflect(i, c);
            break;
        case 14:
            c->effectState = 0;
            MsEffectRead(i, btl.readEffectId);
            break;
        case 15:
            if (MsEffectMotionDone(i, c) != 0) {
                c->effectState = 0;
                MsEffectBackToIdle(i, c);
            }
            break;
        case 7:
        case 8:
            if (MsEffectMotionDone(i, c) != 0) {
                if (c->effectState == 7) {
                    c->effectState = 0;
                    c->motionSpeedNormalStart = 1;
                } else {
                    c->effectState = 9;
                }
                MsEffectBackToIdle(i, c);
            }
            break;
        case 9:
            if (c->weaponFadeFrames != 0) {
                c->weaponFadeFrames--;
            } else if (c->motionPlaying == 0) {
                MsWeaponRead(i, c->weaponReadSlot, (u16)c->weaponReadItem);
            }
            break;
        case 10:
            if (c->readPending == 0) {
                MsEffectEnd(c, 1, 1, 0);
                c->effectState = 6;
            }
            break;
        }
    }
}

int MsEffectMotionDone(int unused, BtlChr *c) {
    int r = 1;
    int id = c->currentMotion;
    if (c->adjustPos != 0 || c->dying != 0) {
        r = 0;
    } else if (id == ms_motion_trans(c, 12) || id == ms_motion_trans(c, 13) || id == ms_motion_trans(c, 2)
        || id == ms_motion_trans(c, 3) || id == ms_motion_trans(c, 4) || id == ms_motion_trans(c, 5)) {
        r = 0;
    }
    return r;
}

void MsEffectBackToIdle(int a, BtlChr *c) {
    u8 k;
    MsActionRequest(a, 0xFF, 7, 0, 2, 0);
    MsPopBtlPos(c);
    MsMenuOpenTitleWindow(g_BtlParsedCommand, 0x3C);
    k = c->presentation.motion[0];
    c->nextMotion = 0xFF;
    MsSetMotion(a, k, 1, 1, 1, 0, 0);
    MsAtelRequestMagicCamera(0, a, c->currentCommandId, c->presentation.camera[0], c->presentation.cameraArg[0], 1, 1, 0, 0);
}

void MsEffectProcess(int mode) {
    int i;
    BtlChr *c;
    BattleEffectOverlay *obj;
    int called; /* DEBT(FAKE): set and never read; the original keeps a 1 in a saved register here */

    switch (mode) {
    case EFFECT_BEFORE_CAMERA:
        g_OpusCallbacks.effect.beforeCamera(0);
        break;
    case EFFECT_DRAW_PASS:
        g_OpusCallbacks.effect.drawPass(0);
        break;
    }
    if (MsGetChrTop() != 0) {
        for (i = 0; i < 0x1F; i++) {
            c = MsGetChr(i);
            if ((u8)c->effectState == 4 || (u8)c->effectState == 5) {
                called = 1;
                obj = effectOverlayOf(c);
                FlushCache(0);
                switch (mode) {
                case EFFECT_BEFORE_CAMERA:
                    obj->beforeCamera(0);
                    break;
                case EFFECT_DRAW_PASS:
                    obj->drawPass(0);
                    break;
                }
            }
        }
    }
    if ((u8)g_MsEventEffectState == 4 || (u8)g_MsEventEffectState == 5) {
        called = 1;
        obj = g_MsEventEffectOverlay;
        FlushCache(0);
        switch (mode) {
        case EFFECT_BEFORE_CAMERA:
            obj->beforeCamera(0);
            break;
        case EFFECT_DRAW_PASS:
            obj->drawPass(0);
            break;
        }
    }
}

#ifdef FFX_TARGET_SEP28
extern char g_MsEffectFreeFmt[];
#endif

void MsEffectFree(int id) {
    BtlChr *c;
    GameState *g;

    if (MsBtlChrNumCheck(id)) {
        c = MsGetChr(id);
        if (c->effectState == 6) {
            g = &btl;
            g->effectActor = 0xFF;
            g->readEffectId = -1;
            if (c->magicCameraState == 2) {
                MsAtelRequestCancel(2, 0, 0);
                MsAtelRequestCancel(2, 0, 1);
                MsAtelRequestCancel(2, 0, 2);
                c->magicCameraState = 0;
            }
            MsAtelCamFree();
            if (g_MsDebugEffectScript != 0) {
                user_free(g_MsDebugEffectScript, 5);
                g_MsDebugEffectScript = 0;
            }
            if (c->effectOverlay != 0) {
                g->debugCameraSleepOn = g->savedCameraSleepOn;
                FlushCache(0);
                {
                    BattleEffectOverlay *fx = effectOverlayOf(c);

                    fx->release(0);
                }
                FlushCache(0);
                op_ovl_effect_free();
                SndStopBattleStream();
                c->effectOverlay = 0;
            }
            c->effectState = 0;
#ifdef FFX_TARGET_SEP28
            if (g->debugTrace != 0) {
                printf(g_MsEffectFreeFmt);
            }
#endif
        }
    }
}

void MsEffectCamRegist(BtlChr *o) {
    BattleEffectOverlay *p = effectOverlayOf(o);
#ifdef FFX_TARGET_SEP28
    if (g_BtlDebugTrace != 0) {
        BattleEffectScript *script = p ? p->script : 0;
        printf(g_MsEffectCamFmt, g_MsDebugEffectScript, p, script);
    }
#endif
    if (g_MsDebugEffectScript != 0) {
        MsAtelCamRegist(g_MsDebugEffectScript);
    } else if (p != 0 && p->script != 0) {
        MsAtelCamRegist(p->script);
    }
}

void MsEffectCameraEnd2(int a, BtlChr *c) {
    if (c->effectOverlay != 0) {
        c->magicCameraState = MsAtelRequestMagicCamera(0, a, c->currentCommandId, c->presentation.camera[1], c->presentation.cameraArg[1], 1, 1, 0, 0);
    }
    MsEffectCameraCall(-1, 1);
}

int MsLimitTypeStatusCheck(int id, BtlChr *c, int tid, BtlChr *t, int a, int b);
int MsStatusEffectReflect(int tid);

#ifdef FFX_TARGET_SEP28
extern char g_MsEffectReflectFmt[];
#endif

void MsEffectReflect(int id, BtlChr *c) {
    if (c->reflectDone == 0) {
        BattleCommand *cmd = MsGetChrCommand(id);
        s32 mask = cmd->actions[cmd->actionIndex].result;
        int flag = 0;
        int i;

        if (c->motionPlaying == 0 || c->motionSignalCount != 0) {
            flag = 1;
        }
        if (flag != 0) {
            if (mask != 0) {
                switch (cmd->reflectStep) {
                case 0:
                    for (i = 0; i < 0x1F; i++) {
                        if ((mask >> i) & 1) {
                            BtlChr *t = MsGetChr(i);
                            msResetHeadTarget(t);
                            MsLimitTypeStatusCheck(id, c, i, t, 0, 2);
                            MsStatusEffectReflect(i);
                            MsRegSEplay2(i, 0x3B);
                        }
                    }
                    cmd->reflectStep = 1;
                    break;
                case 1: {
                    int count = 0;
                    for (i = 0; i < 0x1F; i++) {
                        if ((mask >> i) & 1) {
                            if (MsGetChr(i)->reflectEffectKey != 0) {
                                count++;
                            }
                        }
                    }
                    if (count == 0) {
                        cmd->reflectStep = 2;
                        c->reflectDone = 1;
                        if (c->deferEffectCamera == 0) {
                            MsEffectCameraEnd2(id, c);
#ifdef FFX_TARGET_JP
                            __asm__(""); /* DEBT(ORDER): JP shares the epilogue instead of a sibling call. */
#endif
                        }
#ifdef FFX_TARGET_SEP28
                        if (btl.debugTrace != 0) {
                            printf(g_MsEffectReflectFmt, id, c->reflectDone);
                        }
#endif
                    }
                    break;
                }
                }
            } else {
                c->reflectDone = 1;
                if (c->deferEffectCamera == 0) {
                    MsEffectCameraEnd2(id, c);
                }
            }
        }
    }
}

int MsEffectMotionLevel(int arg) {
    int r = 0;
    BattleEffectKey effect;
    u8 id;
    __builtin_memcpy(&effect, &arg, sizeof(effect));
    id = effect.actorId;

    switch (effect.kind) {
    case 0x80:
        r = 1;
        break;
    case 2:
    case 4:
    case 7:
        r = MsGetChr(id)->reflectDone;
        break;
    }
    return r;
}

void MsEffectEnd(BtlChr *c, s32 target, s32 mode, s32 flag)
{
    u8 id;
    u8 command;

    id = c->id;
    MsPopBtlPos(c);
    command = c->presentation.motion[1];
    c->motionSpeedNormalStart = (u8) flag;
    if (mode == 1)
    {
        if (command != 0xFF)
        {
            MsSetMotion((s32) id, (s32) command, 1, target, 1, 0, 0);
        }
    }
    else
    {
        MsSetMotion((s32) id, 0x33, 1, target, 1, 0, 0);
    }
    MsEffectReflect(id, c);
    if (c->fD3 == 0)
    {
        c->fD4 = 1;
    }
    if (c->deferEffectCamera != 0)
    {
        MsEffectCameraEnd2(id, c);
    }
    MsRegSEfade((s32) id, (u32) c->magicSound, 0x14);
}

void MsEffectReady(int arg, int v) {
    const u8 *bytes = (const u8 *)&arg;
    u8 id = bytes[offsetof(BattleEffectKey, actorId)];
#ifdef FFX_TARGET_SEP28
    printf(g_MsEffectReadyFmt, arg, v, bytes[offsetof(BattleEffectKey, kind)]);
#endif
    switch (bytes[offsetof(BattleEffectKey, kind)]) {
    case 2: {
        BtlChr *c = MsGetChr(id);
        if (c->effectState == 4) {
            MsEffectEnd(c, c->fD3 == 0, v, 0);
            MsEffectCameraCall(arg, 0);
            c->effectState = 5;
        }
        break;
    }
    case 4:
    case 7:
        break;
    case 0x80:
        if (g_MsEventEffectState == 4) {
            g_MsEventEffectState = 5;
        }
        break;
    }
}

void MsEffectPlayEndMotion(int arg) {
    BattleEffectKey effect;
    u8 id;
    __builtin_memcpy(&effect, &arg, sizeof(effect));
    id = effect.actorId;
    if (effect.kind == 2) {
        BtlChr *c = MsGetChr(id);
        u8 k;
        c->motionSpeedNormalStart = 0;
        k = c->presentation.motion[1];
        MsEffectResetMotionDisable(c);
        if (k != 0xFF) {
            u8 s = c->directionFixFlag;
            c->directionFixFlag = 1;
            MsSetMotion(id, k, 1, 0, 1, 0, 0);
            c->directionFixFlag = s;
        }
    }
}

void MsEffectTerminate(int arg) {
    const u8 *bytes = (const u8 *)&arg;
    u8 id = bytes[offsetof(BattleEffectKey, actorId)];
    BtlChr *c;

    if (MsGetChrTop() != 0) {
        c = MsGetChr(id);
    } else {
        c = 0;
    }
#ifdef FFX_TARGET_SEP28
    printf(g_MsEffectTermIdFmt, arg, id, c, bytes[offsetof(BattleEffectKey, kind)]);
#endif
    switch (bytes[offsetof(BattleEffectKey, kind)]) {
    case 2:
#ifdef FFX_TARGET_SEP28
        printf(g_MsEffectTerminateFmt, arg);
#endif
        if (c->effectState != 5) {
            MsBattleError(g_MsEffectNotReadyErrMsg);
        } else {
            c->effectState = 6;
        }
        break;
    case 0x80:
#ifdef FFX_TARGET_SEP28
        printf(g_MsEventEffectTerminateFmt, arg);
#endif
        g_MsEventEffectState = 6;
        break;
    case 4:
        if (c->deathEffectActive != 0 && c->dying != 0) {
#ifdef FFX_TARGET_SEP28
            if (btl.debugTrace != 0) {
                printf(g_MsDeathEffectTerminateFmt, arg);
            }
#endif
            c->deathEffectActive = 0;
            c->dying = 0;
        }
        break;
    case 7:
#ifdef FFX_TARGET_SEP28
        if (btl.debugTrace != 0) {
            printf(g_MsCountEffectTerminateFmt, arg, c->normalEffectCount);
        }
#endif
        if (c->normalEffectCount != 0) {
            c->normalEffectCount--;
        }
        break;
    case 8:
#ifdef FFX_TARGET_SEP28
        if (btl.debugTrace != 0) {
            printf(g_MsHitEffectTerminateFmt, arg, c->hitEffectCount);
        }
#endif
        if (c->hitEffectCount != 0) {
            c->hitEffectCount--;
        }
        break;
    case 9:
#ifdef FFX_TARGET_SEP28
        printf(g_MsReflectEffectTerminateFmt, arg, c->reflectEffectKey);
#endif
        if (arg == c->reflectEffectKey) {
            c->reflectEffectKey = 0;
        }
        break;
    case 10:
#ifdef FFX_TARGET_SEP28
        if (btl.debugTrace != 0) {
            printf(g_MsEncountEffectTerminateFmt, arg);
        }
#endif
        if (btl.encountEffectKey != 0) {
            btl.encountEffectKey = 0;
        }
        break;
    case 14:
        if (btl.nextEffectCount != 0) {
            btl.nextEffectCount--;
        }
        break;
    case 15:
        if (c->deathEffectActive != 0 && c->dying != 0) {
            if (btl.effects.bytes.stoneActive != 0) {
                btl.effects.bytes.stoneActive--;
            }
            c->deathEffectActive = 0;
            c->stoneEffectDone = 1;
            c->dying = 0;
        }
        break;
#ifdef FFX_TARGET_SEP28
    default:
        if (btl.debugTrace != 0) {
            printf(g_MsOtherEffectTerminateFmt, arg, bytes[offsetof(BattleEffectKey, kind)]);
        }
        break;
#endif
    }
    if (btl.effectCameraOn != 0 && btl.effectCameraKey == arg) {
        btl.effectCameraOn = 0;
#ifdef FFX_TARGET_SEP28
        if (btl.debugTrace != 0) {
            printf(g_MsEffectCameraOffFmt, arg);
        }
#endif
    }
}

int MsEffectCheck(void) {
    int i;
    int n = 0;
    for (i = 0; i < 0x1F; i++) {
        if (MsGetChr(i)->effectState != 0) {
            n++;
        }
    }
    return n;
}

int MsGetEff2Chr(int xArg) {
    u8 x = xArg;
    return x;
}

int MsMotBinFrame(int id, BtlChr *c, int b, int b0);
void Ch_MotionSetHokan(Chr *chr, int v);

int MsEffectSetMotion(int id, int b) {
    int res = 0;
    BtlChr *c;
    Chr *chr;

    id &= 0xFF;
    c = MsGetChr(id);
    chr = c->chr;
    if (chr != 0 && c->motionReady != 0 && c->condition.bytes.stone == 0) {
        int flag = b & 0x8000;
        b &= 0xFFFF7FFF;
        c->weakMotion = 0;
        c->motionDisabled = 1;
        c->motionPlaying = 1;
        c->heightOn = 0;
        c->attackReturnFlag = 0;
        c->waitMotionFlag = 0;
        c->motionSignalCount = 0;
        if (c->effectMotionSpeedOn == 0) {
            MsEffectSetSpeed(id, c->motionSpeed);
        }
        Ch_ResetMotion(chr);
        Ch_SetSysMotion(chr, c->systemMotionType, b);
        if (flag != 0) {
            Ch_MotionSetNextHokan(chr, 0);
            Ch_MotionSetHokan(chr, 0);
        } else {
            if ((c->flags & 0x80) == 0) {
                Ch_MotionSetNextHokan(chr, 0);
            }
            Ch_MotionSetHokan(chr, MsMotBinFrame(id, c, b, c->currentMotion));
        }
        c->currentMotion = b;
        res = Ch_GetSeqFrame(chr);
        if (res <= 0) {
            c->fF4 = 1;
        } else {
            c->fF4 = 0;
        }
#ifdef FFX_TARGET_SEP28
        printf(g_MsEffectSetMotionFmt, id, chr, b, res);
#endif
    }
    return res;
}

int MsEffectCheckMotion(int arg) {
    u8 id = arg;
    BtlChr *c = MsGetChr(id);
    if (c->chr == 0 || c->motionSpeedNormal == 0) return -1;
    if (Ch_GetWaitMotion(c->chr) != 0) {
        btl.effects.bytes.actorId = id;
        btl.effects.bytes.effectId = c->currentMotion;
        return 0;
    }
    return -1;
}

int MsEffectCheckMotion2(int arg) {
    u8 id = arg;
    BtlChr *c = MsGetChr(id);
    if (c->chr == 0 || c->motionSpeedNormal == 0 || Ch_GetWaitMotion(c->chr) == 0 || c->fF4 != 0) return -1;
    btl.effects.bytes.actorId = id;
    btl.effects.bytes.effectId = c->currentMotion;
    return 0;
}

int MsEffectResetMotionDisable(BtlChr *c) {
    if (c->motionDisabled != 0) {
        c->nextMotion = 0xFF;
        c->motionDisabled = 0;
        c->damageFlags &= 0xFD;
        c->fAB2 = 0;
        MsTerminateMotion(c);
        return 1;
    }
    return 0;
}

void MsEffectEndMotion(int id, int a) {
    int ch = id & 0xFF;
    BtlChr *c = MsGetChr(ch);
    int run;
    int arg;

    if (MsEffectResetMotionDisable(c) != 0) {
        if (a != 3) {
            MsSetChrMoveFlag(ch, 0);
        }
        run = 0;
        arg = 0;
        switch (a) {
        case 5:
            run = 1;
            c->weakMotion = 3;
            break;
        case 4:
            if (MsGetRamChrSummon(ch) != 0) {
                c->weakMotion = 1;
            } else {
                c->weakMotion = 2;
            }
        case 0:
        case 3:
            run = 1;
            break;
        case 1:
        case 6:
            c->f109 = a;
            c->directionChangeFlag = 0;
            break;
        }
        c->weakMotionOff = 0;
        if (c->dying != 0) {
            run = 1;
            arg = 8;
        }
        MsSetChrWeak(ch, -1);
        if (run != 0) {
            MsSetMotion(ch, arg, 0, 0, 1, 0, 0);
        }
#ifdef FFX_TARGET_SEP28
        printf(g_MsEffectEndMotionFmt, ch, a, arg, c->weakMotion, c->params.weakState);
#endif
    }
}

void MsEffectSetSpeed(int id, int v) {
    BtlChr *c = MsGetChr((u8)id);
    if (v < 0) {
        c->effectMotionSpeedOn = 0;
    } else {
        c->effectMotionSpeed = v;
        c->effectMotionSpeedOn = 1;
    }
    MsCalcMotionSpeed(c);
}

void MsResetBindEffect(int id) {
    BtlChr *c = MsGetChr((u8)id);
    Chr *p = c->chr;
    if (p != 0) {
        c->bindEffectActive = 0;
        Ch_EffectSetEffectLevel(p, 0);
        op_et_bindeff_off_signal(p);
    }
}

void MsResetAfterImage(BtlChr *p) {
    if (p->afterimageId != 0) {
        op_et_weapon_afterimage_fade(p->afterimageId);
        p->afterimageId = 0;
    }
}

void MsEffectSetMotionFlag(int arg) {
    u8 id = arg;
    BtlChr *c;
    if (MsBtlChrNumCheck(id)) {
        c = MsGetChr(id);
        c->motionDisabled = 1;
        c->currentMotion = 0xFF;
    }
}

void MsSetChrMoveFlagAll(int flag) {
    int i;
    for (i = 0; i < 0x1F; i++) {
        BtlChr *c = MsGetChr(i);
        c->moveFlag = flag;
        c->effectMotionSpeedOn = 0;
        MsSetChrSpecular(i, 0.0f, 0x1E);
        if (flag != 0) {
            msSetChrBodyHit(c, 2, 0);
        }
    }
}

void MsEffectWaitFlag(int flag) {
    g_BtlEffectWaitFlag = flag & 1;
}

void MsEventEffectInit(void) {
    g_MsEventEffectState = 0;
    g_MsEventEffectOverlay = 0;
    g_MsEventEffectId = 0;
}

void MsEventEffectReadDone(CdReadRequest *req) {
    if (g_MsEventEffectOverlay != 0 && g_MsEventEffectState == 1) {
        g_MsEventEffectState = 3;
    }
#ifdef FFX_TARGET_SEP28
    if (g_BtlDebugTrace != 0) {
        printf(g_MsEventEffectReadDoneFmt);
    }
#endif
}

int MsEventEffectRead(int a) {
    if (g_MsEventEffectState == 0) {
        int idx;
        int size;
        btl.lastMagic2 = a;
        if (btl.forceEventEffectZero != 0) {
            a = 0;
        }
        GetCD()->f10(0x11);
        idx = MsEffectFileNumber(a, -1);
        size = GetCD()->f14(idx);
#ifdef FFX_TARGET_SEP28
        if (btl.debugTrace != 0) {
            printf(g_MsEventEffectReadFmt, GetCD()->fileName.pc(idx), a, idx, size);
        }
#endif
        if (size > 0) {
            BattleEffectOverlay *addr = (BattleEffectOverlay *)0x01B00000;
            g_MsEventEffectState = 1;
            g_MsEventEffectOverlay = addr;
            op_ovl_effect_init();
            GetCD()->readFile(idx, (void *)0x1B00000, MsEventEffectReadDone, 0);
        }
    } else {
        MsBattleError(g_MsEffectReadErrMsg);
    }
    return g_MsEventEffectState;
}

#ifdef FFX_TARGET_SEP28
#define EVENT_EFFECT_KEEP_FPS btl.keepFps
#else
#define EVENT_EFFECT_KEEP_FPS g_BtlKeepFps
#endif

void MsEventEffectProcess(void)
{
    if (g_MsEventEffectState == 6) {
        if (g_MsEventEffectOverlay != 0) {
            FlushCache(0);
            g_MsEventEffectOverlay->release(0);
            FlushCache(0);
            MsEffectCameraEnd(1);
            op_ovl_effect_free();
            g_MsEventEffectState = 0;
            g_MsEventEffectOverlay = 0;
            Sg_SetKeepFps((s8)EVENT_EFFECT_KEEP_FPS);
#ifdef FFX_TARGET_SEP28
            if (btl.debugTrace != 0) {
                printf(g_MsEventEffectCloseFmt);
            }
#endif
#ifdef FFX_TARGET_JP
            __asm__(""); /* DEBT(ORDER): JP shares the epilogue instead of a sibling call. */
#endif
        }
    }
}

int MsEventEffectFree(void) {
    if (g_MsEventEffectState != 0) {
        yiAssert(1, g_MsEventEffectSyncAssertName, g_MsEventEffectIdFmt, g_MsEventEffectId);
        g_MsEventEffectState = 6;
        MsEventEffectProcess();
        return 1;
    }
    return 0;
}

s8 MsEventEffectGetStat(void) {
    return g_MsEventEffectState;
}

int MsEventEffectStart(int a) {
    if (g_MsEventEffectState == 3) {
        int id;
        BattleEffectOverlay *cb;
        EVENT_EFFECT_KEEP_FPS = Sg_SetKeepFps(0);
        id = MsGetEffID(g_MsEventEffectCounter, 0x80, a);
        g_MsEventEffectId = id;
        g_MsEventEffectState = 4;
        cb = g_MsEventEffectOverlay;
#ifdef FFX_TARGET_SEP28
        if (btl.debugTrace != 0) {
            printf(g_MsEventEffectInitFmt, id, cb, cb->start);
        }
#endif
        FlushCache(0);
        FlushCache(2);
        cb->start(id);
#ifdef FFX_TARGET_SEP28
        if (btl.debugTrace != 0) {
            printf(g_MsEventEffectStartFmt, id);
        }
#endif
        g_MsEventEffectCounter++;
    }
    return g_MsEventEffectState;
}

void MsEffectCameraCall(int v, int b) {
    if (v >= 0) {
        btl.effectCameraKey = v;
    }
    btl.effectCameraOn = b;
}

#ifndef FFX_PARTIAL_EE
/* MsEventEffectStart increments the serial after starting an overlay. */
s32 g_MsEventEffectCounter PAL_DATA("ms_event_effect_counter") = 0;
#endif
