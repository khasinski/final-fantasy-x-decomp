/* tu_196 0x1ccc10-0x1ce8e0: low; ~Ms (config/tu_map.tsv) */
/* Loads and runs the magic effect overlays in battle. A command loads the effect file to the fixed overlay address;
 * MsEffectStart, called every frame by MsBattleProcess, then starts the motion, the camera and the overlay, and
 * handles Reflect. The effect reports its end, and MsEffectFree releases it. MsEffectProcess calls its two frame
 * callbacks from the main loop. A second state machine runs effects for event scripts and the game over scene. */
#include "common.h"
#include "ffx/battle_ids.h"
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
        user_free(g_MsDebugEffectScript, MEM_OWNER_MASA);
        g_MsDebugEffectScript = 0;
    }
}

void MsEffectWeaponInit(struct Oef2Hdr *resource, int id) {
    MsGetChr(id)->weaponEffectOn = 1;
    op_et_weapon_init(resource, id);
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

/* The first file of each effect is its overlay (index -1). The next
 * effect's first file bounds the remaining resource indices. */
s32 MsEffectFileNumber(s32 effectId, s32 index) {
    s32 result = -1;

    if (effectId < BATTLE_EFFECT_ID_LIMIT) {
        u16 *entry;
        u16 start;
        index++;
        /* Array indexing moves the scaled offset from a0 to a1 on EE. */
        entry = (u16 *)((u32)effectId * sizeof(*entry) + (uptr)g_BtlEffectFiles);
        start = entry[0];
        if (index < entry[1] - start) {
            result = start + index;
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
    if (g_MsEventEffectState == EFFECT_STATE_IDLE && chr->effectState == EFFECT_STATE_IDLE) {
        btl.readEffectId = eff_id;
        btl.lastMagic2 = eff_id;
        if (MsStoneEffectCheck() != 0) {
            chr->effectState = EFFECT_STATE_RETRY_READ;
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
            GetCD()->selectGroup(BATTLE_EFFECT_GROUP);
            chr->effectState = EFFECT_STATE_READING;
            idx = MsEffectFileNumber(eff_id, -1);
            sz = GetCD()->fileSize(idx);
#ifdef FFX_TARGET_SEP28
            printf(g_MsEffectReadFmt, GetCD()->fileName.pc(idx), eff_id, idx, GetCD()->fileSector(idx), sz);
#endif
            if (btl.noEffectLoad != 0 || sz <= 0) {
                chr->readPending = 0;
                chr->effectOverlay = 0;
            } else {
                btl.effectOverlayBusy = 1;
                chr->readPending = 1;
                chr->effectOverlay = BATTLE_EFFECT_OVERLAY_ADDR;
                req.key = chr_id;
                op_ovl_effect_init();
                GetCD()->readFile(idx, (void *)BATTLE_EFFECT_OVERLAY_ADDR, MsEffectReadDone, &req);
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
void MsEffectBackToIdle(int id, BtlChr *c);
void MsEffectCamRegist(BtlChr *o);
void MsEffectReflect(int id, BtlChr *c);
void MsEffectEnd(BtlChr *c, s32 target, s32 mode, s32 flag);

void MsEffectStart(void)
{
    int i;

    for (i = 0; i < BTL_CHR_MAX; i++) {
        BtlChr *c = MsGetChr(i);

        switch (c->effectState) {
        case EFFECT_STATE_IDLE:
            break;
        case EFFECT_STATE_READING: {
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
            if (ok != 0 && c->adjustPos == 0 && c->mixMotion == 0 && c->dying == 0) {
                u8 k;
                MsActionRequest(i, BTL_NO_ACTOR, BTL_EVENT_START_MOTION, 0, BTL_REQUEST_SCRIPT_ONLY, 0);
                MsSetVoiceCheck(i, 9, 1, 0, 0);
                MsMenuOpenTitleWindow(btl.effectTitle, 0x3C);
                c->effectState = EFFECT_STATE_WAIT_MOTION;
                k = c->presentation.motion[0];
                c->nextMotion = 0xFF;
                if (c->moveActors != 0) {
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
                    c->effectState = EFFECT_STATE_WAIT_READY;
                } else {
                    MsSetMotion(i, k, 1, 0, 1, 0, 0);
                }
                if (c->effectOverlay != 0) {
                    MsAtelRequestCamera(0, i, c->presentation.camera[BTL_CAMERA_FIRST],
                                        c->presentation.camera[BTL_CAMERA_FIRST_ARG], 0, 1, 0, 0);
                }
            }
            break;
        }
        case EFFECT_STATE_WAIT_READY:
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
            if (c->effectState != EFFECT_STATE_START) {
                break;
            }
            /* fallthrough */
        case EFFECT_STATE_START:
            if (c->effectOverlay == 0) {
                MsEffectEnd(c, 0, c->moveActors != 0, 0);
                c->effectState = EFFECT_STATE_RELEASE;
            } else {
                int eff_id;
                BattleEffectOverlay *fx;
                c->effectState = EFFECT_STATE_RUNNING;
                btl.effectActor = i;
                btl.savedCameraSleepOn = btl.debugCameraSleepOn;
                btl.debugCameraSleepOn = 0;
                fx = effectOverlayOf(c);
                eff_id = MsGetEffID(c->magicEffectSerial, EFFECT_KIND_MAGIC, i);
                c->magicEffectSerial++;
                MsSetChrMoveFlagAll(c->moveActors);
                MsMagicEffectEnd(i);
#ifdef FFX_TARGET_SEP28
                printf(g_MsEffectOverlayInitFmt, eff_id, fx, fx->start, c->magicCameraState);
#endif
#if defined(FFX_TARGET_SEP28) || defined(FFX_TARGET_JP)
                MsDebugPrintTargets(eff_id);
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
        case EFFECT_STATE_WAIT_LIMIT:
            if (MsEffectLimitSync(i) < 0) {
                if (btl.effectFadeStep < 6) {
                    btl.effectFadeStep++;
                }
                Sg_FilterSub(0, 0, 0, 0x80 - (btl.effectFadeStep << 3));
            } else {
                c->effectState = EFFECT_STATE_LIMIT_FADE;
            }
            break;
        case EFFECT_STATE_LIMIT_FADE:
            if (btl.effectFadeStep > 0) {
                btl.effectFadeStep--;
                Sg_FilterSub(0, 0, 0, 0x80 - (btl.effectFadeStep << 3));
            } else {
                Sg_FilterReset();
                c->effectState = EFFECT_STATE_START;
            }
            break;
        case EFFECT_STATE_READY:
            MsEffectReflect(i, c);
            break;
        case EFFECT_STATE_RETRY_READ:
            c->effectState = EFFECT_STATE_IDLE;
            MsEffectRead(i, btl.readEffectId);
            break;
        case EFFECT_STATE_ATTACK_WAIT:
            if (MsEffectMotionDone(i, c) != 0) {
                c->effectState = EFFECT_STATE_IDLE;
                MsEffectBackToIdle(i, c);
            }
            break;
        case EFFECT_STATE_MOTION_RETURN:
        case EFFECT_STATE_WEAPON_MOTION:
            if (MsEffectMotionDone(i, c) != 0) {
                if (c->effectState == EFFECT_STATE_MOTION_RETURN) {
                    c->effectState = EFFECT_STATE_IDLE;
                    c->motionSpeedNormalStart = 1;
                } else {
                    c->effectState = EFFECT_STATE_WEAPON_FADE;
                }
                MsEffectBackToIdle(i, c);
            }
            break;
        case EFFECT_STATE_WEAPON_FADE:
            if (c->weaponFadeFrames != 0) {
                c->weaponFadeFrames--;
            } else if (c->motionPlaying == 0) {
                MsWeaponRead(i, c->weaponReadSlot, (u16)c->weaponReadItem);
            }
            break;
        case EFFECT_STATE_WEAPON_READ:
            if (c->readPending == 0) {
                MsEffectEnd(c, 1, 1, 0);
                c->effectState = EFFECT_STATE_RELEASE;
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

void MsEffectBackToIdle(int id, BtlChr *c) {
    u8 motion;
    MsActionRequest(id, BTL_NO_ACTOR, BTL_EVENT_START_MOTION, 0, BTL_REQUEST_SCRIPT_ONLY, 0);
    MsPopBtlPos(c);
    MsMenuOpenTitleWindow(g_BtlParsedCommand, 0x3C);
    motion = c->presentation.motion[0];
    c->nextMotion = 0xFF;
    MsSetMotion(id, motion, 1, 1, 1, 0, 0);
    MsAtelRequestMagicCamera(0, id, c->currentCommandId, c->presentation.camera[BTL_CAMERA_FIRST],
                             c->presentation.camera[BTL_CAMERA_FIRST_ARG], 1, 1, 0, 0);
}

void MsEffectProcess(int mode) {
    int i;
    BtlChr *c;
    BattleEffectOverlay *obj;
    int called; /* DEBT(FAKE): without this write the draw pass constant moves out of the loop, adding a nop. */

    switch (mode) {
    case EFFECT_BEFORE_CAMERA:
        g_OpusCallbacks.effect.beforeCamera(0);
        break;
    case EFFECT_DRAW_PASS:
        g_OpusCallbacks.effect.drawPass(0);
        break;
    }
    if (MsGetChrTop() != 0) {
        for (i = 0; i < BTL_CHR_MAX; i++) {
            c = MsGetChr(i);
            if (c->effectState == EFFECT_STATE_RUNNING || c->effectState == EFFECT_STATE_READY) {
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
    if (g_MsEventEffectState == EFFECT_STATE_RUNNING || g_MsEventEffectState == EFFECT_STATE_READY) {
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
        if (c->effectState == EFFECT_STATE_RELEASE) {
            g = &btl;
            g->effectActor = BTL_NO_ACTOR;
            g->readEffectId = -1;
            if (c->magicCameraState == 2) {
                MsAtelRequestCancel(2, 0, 0);
                MsAtelRequestCancel(2, 0, 1);
                MsAtelRequestCancel(2, 0, 2);
                c->magicCameraState = 0;
            }
            MsAtelCamFree();
            if (g_MsDebugEffectScript != 0) {
                user_free(g_MsDebugEffectScript, MEM_OWNER_MASA);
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
            c->effectState = EFFECT_STATE_IDLE;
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
        c->magicCameraState = MsAtelRequestMagicCamera(0, a, c->currentCommandId,
            c->presentation.camera[BTL_CAMERA_SECOND], c->presentation.camera[BTL_CAMERA_SECOND_ARG], 1, 1, 0, 0);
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
                    for (i = 0; i < BTL_CHR_MAX; i++) {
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
                    for (i = 0; i < BTL_CHR_MAX; i++) {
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
                            __asm__(""); /* DEBT(ORDER): a tail call duplicates JP's shared epilogue. */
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
    case EFFECT_KIND_EVENT:
        r = 1;
        break;
    case EFFECT_KIND_MAGIC:
    case EFFECT_KIND_DEATH:
    case EFFECT_KIND_NORMAL:
        r = MsGetChr(id)->reflectDone;
        break;
    }
    return r;
}

void MsEffectEnd(BtlChr *c, s32 target, s32 useEndMotion, s32 normalSpeed) {
    u8 id = c->id;
    u8 motion;
    MsPopBtlPos(c);
    motion = c->presentation.motion[1];
    c->motionSpeedNormalStart = normalSpeed;
    if (useEndMotion == 1) {
        if (motion != 0xFF) {
            MsSetMotion(id, motion, 1, target, 1, 0, 0);
        }
    } else {
        MsSetMotion(id, 0x33, 1, target, 1, 0, 0);
    }
    MsEffectReflect(id, c);
    if (c->moveActors == 0) {
        c->clearMotionSignals = 1;
    }
    if (c->deferEffectCamera != 0) {
        MsEffectCameraEnd2(id, c);
    }
    MsRegSEfade(id, c->magicSound, 20);
}

void MsEffectReady(int arg, int v) {
    const u8 *bytes = (const u8 *)&arg;
    u8 id = bytes[offsetof(BattleEffectKey, actorId)];
#ifdef FFX_TARGET_SEP28
    printf(g_MsEffectReadyFmt, arg, v, bytes[offsetof(BattleEffectKey, kind)]);
#endif
    switch (bytes[offsetof(BattleEffectKey, kind)]) {
    case EFFECT_KIND_MAGIC: {
        BtlChr *c = MsGetChr(id);
        if (c->effectState == EFFECT_STATE_RUNNING) {
            MsEffectEnd(c, c->moveActors == 0, v, 0);
            MsEffectCameraCall(arg, 0);
            c->effectState = EFFECT_STATE_READY;
        }
        break;
    }
    case EFFECT_KIND_DEATH:
    case EFFECT_KIND_NORMAL:
        break;
    case EFFECT_KIND_EVENT:
        if (g_MsEventEffectState == EFFECT_STATE_RUNNING) {
            g_MsEventEffectState = EFFECT_STATE_READY;
        }
        break;
    }
}

void MsEffectPlayEndMotion(int arg) {
    BattleEffectKey effect;
    u8 id;
    __builtin_memcpy(&effect, &arg, sizeof(effect));
    id = effect.actorId;
    if (effect.kind == EFFECT_KIND_MAGIC) {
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
    case EFFECT_KIND_MAGIC:
#ifdef FFX_TARGET_SEP28
        printf(g_MsEffectTerminateFmt, arg);
#endif
        if (c->effectState != EFFECT_STATE_READY) {
            MsBattleError(g_MsEffectNotReadyErrMsg);
        } else {
            c->effectState = EFFECT_STATE_RELEASE;
        }
        break;
    case EFFECT_KIND_EVENT:
#ifdef FFX_TARGET_SEP28
        printf(g_MsEventEffectTerminateFmt, arg);
#endif
        g_MsEventEffectState = EFFECT_STATE_RELEASE;
        break;
    case EFFECT_KIND_DEATH:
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
    case EFFECT_KIND_NORMAL:
#ifdef FFX_TARGET_SEP28
        if (btl.debugTrace != 0) {
            printf(g_MsCountEffectTerminateFmt, arg, c->normalEffectCount);
        }
#endif
        if (c->normalEffectCount != 0) {
            c->normalEffectCount--;
        }
        break;
    case EFFECT_KIND_HIT:
#ifdef FFX_TARGET_SEP28
        if (btl.debugTrace != 0) {
            printf(g_MsHitEffectTerminateFmt, arg, c->hitEffectCount);
        }
#endif
        if (c->hitEffectCount != 0) {
            c->hitEffectCount--;
        }
        break;
    case EFFECT_KIND_REFLECT:
#ifdef FFX_TARGET_SEP28
        printf(g_MsReflectEffectTerminateFmt, arg, c->reflectEffectKey);
#endif
        if (arg == c->reflectEffectKey) {
            c->reflectEffectKey = 0;
        }
        break;
    case EFFECT_KIND_ENCOUNTER:
#ifdef FFX_TARGET_SEP28
        if (btl.debugTrace != 0) {
            printf(g_MsEncountEffectTerminateFmt, arg);
        }
#endif
        if (btl.encountEffectKey != 0) {
            btl.encountEffectKey = 0;
        }
        break;
    case EFFECT_KIND_NEXT:
        if (btl.nextEffectCount != 0) {
            btl.nextEffectCount--;
        }
        break;
    case EFFECT_KIND_STONE:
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
    for (i = 0; i < BTL_CHR_MAX; i++) {
        if (MsGetChr(i)->effectState != EFFECT_STATE_IDLE) {
            n++;
        }
    }
    return n;
}

int MsGetEff2Chr(int effectKey) {
    u8 actorId = effectKey;
    return actorId;
}

int MsMotBinFrame(int id, BtlChr *c, int b, int b0);
void Ch_MotionSetHokan(Chr *chr, int v);

int MsEffectSetMotion(int id, int motion) {
    int frames = 0;
    BtlChr *c;
    Chr *chr;

    id &= 0xFF;
    c = MsGetChr(id);
    chr = c->chr;
    if (chr != 0 && c->motionReady != 0 && c->condition.bytes.stone == 0) {
        int skipBlend = motion & 0x8000;
        motion &= ~0x8000;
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
        Ch_SetSysMotion(chr, c->systemMotionType, motion);
        if (skipBlend != 0) {
            Ch_MotionSetNextHokan(chr, 0);
            Ch_MotionSetHokan(chr, 0);
        } else {
            if ((c->flags & BTL_CHR_KEEP_NEXT_HOKAN) == 0) {
                Ch_MotionSetNextHokan(chr, 0);
            }
            Ch_MotionSetHokan(chr, MsMotBinFrame(id, c, motion, c->currentMotion));
        }
        c->currentMotion = motion;
        frames = Ch_GetSeqFrame(chr);
        if (frames <= 0) {
            c->motionNotStarted = 1;
        } else {
            c->motionNotStarted = 0;
        }
#ifdef FFX_TARGET_SEP28
        printf(g_MsEffectSetMotionFmt, id, chr, motion, frames);
#endif
    }
    return frames;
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
    if (c->chr == 0 || c->motionSpeedNormal == 0 || Ch_GetWaitMotion(c->chr) == 0 || c->motionNotStarted != 0) return -1;
    btl.effects.bytes.actorId = id;
    btl.effects.bytes.effectId = c->currentMotion;
    return 0;
}

int MsEffectResetMotionDisable(BtlChr *c) {
    if (c->motionDisabled != 0) {
        c->nextMotion = 0xFF;
        c->motionDisabled = 0;
        c->damageFlags &= 0xFD;
        c->actionPending = 0;
        MsTerminateMotion(c);
        return 1;
    }
    return 0;
}

void MsEffectEndMotion(int id, int endMode) {
    int ch = id & 0xFF;
    BtlChr *c = MsGetChr(ch);
    int startMotion;
    int motion;

    if (MsEffectResetMotionDisable(c) != 0) {
        if (endMode != 3) {
            MsSetChrMoveFlag(ch, 0);
        }
        startMotion = 0;
        motion = 0;
        switch (endMode) {
        case 5:
            startMotion = 1;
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
            startMotion = 1;
            break;
        case 1:
        case 6:
            c->effectEndMode = endMode;
            c->directionChangeFlag = 0;
            break;
        }
        c->weakMotionOff = 0;
        if (c->dying != 0) {
            startMotion = 1;
            motion = 8;
        }
        MsSetChrWeak(ch, -1);
        if (startMotion != 0) {
            MsSetMotion(ch, motion, 0, 0, 1, 0, 0);
        }
#ifdef FFX_TARGET_SEP28
        printf(g_MsEffectEndMotionFmt, ch, endMode, motion, c->weakMotion, c->params.weakState);
#endif
    }
}

void MsEffectSetSpeed(int id, int speed) {
    BtlChr *c = MsGetChr((u8)id);
    if (speed < 0) {
        c->effectMotionSpeedOn = 0;
    } else {
        c->effectMotionSpeed = speed;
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
    for (i = 0; i < BTL_CHR_MAX; i++) {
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
    g_MsEventEffectState = EFFECT_STATE_IDLE;
    g_MsEventEffectOverlay = 0;
    g_MsEventEffectId = 0;
}

void MsEventEffectReadDone(CdReadRequest *req) {
    if (g_MsEventEffectOverlay != 0 && g_MsEventEffectState == EFFECT_STATE_READING) {
        g_MsEventEffectState = EFFECT_STATE_WAIT_READY;
    }
#ifdef FFX_TARGET_SEP28
    if (g_BtlDebugTrace != 0) {
        printf(g_MsEventEffectReadDoneFmt);
    }
#endif
}

int MsEventEffectRead(int effectId) {
    if (g_MsEventEffectState == EFFECT_STATE_IDLE) {
        int idx;
        int size;
        btl.lastMagic2 = effectId;
        if (btl.forceEventEffectZero != 0) {
            effectId = 0;
        }
        GetCD()->selectGroup(BATTLE_EFFECT_GROUP);
        idx = MsEffectFileNumber(effectId, -1);
        size = GetCD()->fileSize(idx);
#ifdef FFX_TARGET_SEP28
        if (btl.debugTrace != 0) {
            printf(g_MsEventEffectReadFmt, GetCD()->fileName.pc(idx), effectId, idx, size);
        }
#endif
        if (size > 0) {
            BattleEffectOverlay *addr = (BattleEffectOverlay *)BATTLE_EFFECT_OVERLAY_ADDR;
            g_MsEventEffectState = EFFECT_STATE_READING;
            g_MsEventEffectOverlay = addr;
            op_ovl_effect_init();
            GetCD()->readFile(idx, addr, MsEventEffectReadDone, 0);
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
    if (g_MsEventEffectState == EFFECT_STATE_RELEASE) {
        if (g_MsEventEffectOverlay != 0) {
            FlushCache(0);
            g_MsEventEffectOverlay->release(0);
            FlushCache(0);
            MsEffectCameraEnd(1);
            op_ovl_effect_free();
            g_MsEventEffectState = EFFECT_STATE_IDLE;
            g_MsEventEffectOverlay = 0;
            Sg_SetKeepFps((s8)EVENT_EFFECT_KEEP_FPS);
#ifdef FFX_TARGET_SEP28
            if (btl.debugTrace != 0) {
                printf(g_MsEventEffectCloseFmt);
            }
#endif
#ifdef FFX_TARGET_JP
            __asm__(""); /* DEBT(ORDER): a tail call duplicates JP's shared epilogue. */
#endif
        }
    }
}

int MsEventEffectFree(void) {
    if (g_MsEventEffectState != EFFECT_STATE_IDLE) {
        yiAssert(1, g_MsEventEffectSyncAssertName, g_MsEventEffectIdFmt, g_MsEventEffectId);
        g_MsEventEffectState = EFFECT_STATE_RELEASE;
        MsEventEffectProcess();
        return 1;
    }
    return 0;
}

s8 MsEventEffectGetStat(void) {
    return g_MsEventEffectState;
}

int MsEventEffectStart(int actorId) {
    if (g_MsEventEffectState == EFFECT_STATE_WAIT_READY) {
        int id;
        BattleEffectOverlay *cb;
        EVENT_EFFECT_KEEP_FPS = Sg_SetKeepFps(0);
        id = MsGetEffID(g_MsEventEffectCounter, EFFECT_KIND_EVENT, actorId);
        g_MsEventEffectId = id;
        g_MsEventEffectState = EFFECT_STATE_RUNNING;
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

void MsEffectCameraCall(int effectKey, int enabled) {
    if (effectKey >= 0) {
        btl.effectCameraKey = effectKey;
    }
    btl.effectCameraOn = enabled;
}

#ifndef FFX_PARTIAL_EE
/* MsEventEffectStart increments the serial after starting an overlay. */
s32 g_MsEventEffectCounter PAL_DATA("ms_event_effect_counter") = 0;
#endif
