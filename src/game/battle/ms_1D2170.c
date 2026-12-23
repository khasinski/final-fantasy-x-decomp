/* tu_199 0x1d2170-0x1d27c0: low; ~Ms (config/tu_map.tsv) */
#include "common.h"
#include "ffx/battle_core_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"

/* DEBT(CAST) */
s32 MsCheckMotionPosEnable(BtlChr *c) {
    s32 var_18;
    u8 temp_17;

    var_18 = 0;
    if (c->linkParent == 0xFF) {
        if (((c->condition.bytes.death != 2) && (c->condition.bytes.stone == 0) && (((c->participation.packed) & 0xFF0000FF) || (c->deathReturn != 0))) || (((*(s32 *)((u8 *)(c) + (0xAA4))) & 0xFFFF0000) && ((temp_17 = c->id, (MsCheckInputCueExe((s32) temp_17) != 0)) || (MsCheckCommandCueExe((s32) temp_17) != 0)))) {
            var_18 = 1;
        }
        if (var_18 != 0) {
            if (c->motionReady != 0) {
                if (c->liveMotion == 0) {
                    if (c->adjustPosFlag == 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

void MsMotionPosCheckAll(void)
{
    int i;

    for (i = 0; i < 31; i++) {
        MsMotionPosCheck(i, MsGetChr(i));
    }
}

void MsMotionPosCheck(int id, BtlChr *c)
{
    if (MsCheckMotionPosEnable(c)) {
        c->adjustPos = MsCheckBtlPos(id, c, c->gravityMode);
    } else {
        c->adjustPos = 0;
    }
}

void MsMotionProcess(void) {
    BtlChr *c;
    int i;
    int k;
    int n;

    for (i = 0; i < 31; i++) {
        c = MsGetChr(i);
        if (c->chr != 0) {
            MsCalcMotionSpeed(c);
        }
        k = c->nextMotion;
        if (c->motionPlaying != 0) {
            continue;
        }
        if (k != 0xFF) {
            c->nextMotion = 0xFF;
            MsSetMotion(i, k, 0, 0, 1, 0, 0);
            continue;
        }
        if (c->moveFlag != 0 || c->moveMode != 0) {
            continue;
        }
        n = c->idleFrames;
        if (c->adjustPos != 0) {
            if (!MsCheckChrTouch(i, c)) {
                continue;
            }
            if (n < 2) {
                if (++c->blockedIdleFrames >= 4) {
                    c->blockedIdleFrames = 0;
                    msSetChrBodyHit(c, 2, 0);
                }
            } else {
                c->blockedIdleFrames = 0;
            }
            c->idleFrames = 0;
            MsSetMotion(i, 0, 0, 0, 1, 0, 0);
        } else if (n < 2) {
            c->idleFrames = n + 1;
        }
    }
}

int MsCheckChrTouch(int id, BtlChr *c) {
    float pos1[4];
    float pos2[4];
    int r = -1;
    int check = 1;

    if (c->actionState != 0 || ((D_003172F0.touchIgnoredChrs >> id) & 1) || (D_003172F0.cameraState != 0 && D_003172F0.commandQueue.count == 0) || D_003172F0.battlePhase == 0x1B) {
        check = 0;
    }
    if (check != 0) {
        int i;
        float w1 = MsGetChrWidth(id);
        MsGetChrBtlPos(id, pos1);
        for (i = 0; i < 28; i++) {
            BtlChr *t = MsGetChr(i);
            if (t->chr != 0 && t->bodyHitFlag != 0 && id != i) {
                float w = MsGetChrWidth(i) + w1;
                MsGetChrPos(i, pos2);
                if (MsPointLen2D(pos1, pos2) < w) {
                    r = 0;
                    D_003172F0.effects.bytes.actorId = i;
                    D_003172F0.effects.bytes.effectId = 0xFC;
                    break;
                }
            }
        }
    }
    return r;
}

void MsSetBtlPosReset(int id) {
    float v[4];
    BtlChr *c = MsGetChr(id);
    MsSetChrDirF(id, c->battleDirections[(s8)c->battleDirectionIndex]);
    MsGetChrBtlPos(id, v);
    MsSetChrPosReset(id, v);
}

void MsMoveChr(void) {
    BtlChr *c;
    Chr *chr;
    Chr *d;
    int i;
    int k;

    for (i = 0; i < 31; i++) {
        c = MsGetChr(i);
        chr = c->chr;
        if (c->inUse != 0 || c->isSpecialWeapon != 0) {
            if (chr != 0 && c->linkParent != 0xFF) {
                Ch_BindToElem(chr, MsGetChr(c->linkParent)->chr, c->linkElement);
            }
            MsMoveChrOne(i);
        }
        if (c->headTargetDelay != 0) {
            if (--c->headTargetDelay == 0) {
                k = c->headTargetId;
                if (k == 0xFF) {
                    Ch_NeckSetEnable(chr, 0);
                } else {
                    d = MsGetChr(k)->chr;
                    if (chr != 0 && d != 0 && MsCheckNeckMotion(c)) {
                        Ch_NeckSetTarget(chr, d);
                    }
                }
            }
        }
    }
}

int MsCheckNeckMotion(BtlChr *c)
{
    int r = -1;
    u8 t = c->currentMotion;

    if ((t >= 0x20 && t < 0x25) || (t >= 0x48 && t < 0x4D)) {
        r = 0;
    }
    return r;
}

int MsCheckBtlPos(int id, BtlChr *c, int flag) {
    float p[3];
    float q[3];
    float d;
    MsGetChrPos(id, p);
    MsGetChrBtlPos(id, q);
    if (flag != 0) {
        d = MsPointLen2D(p, q);
    } else {
        d = MsPointLen(p, q);
    }
    if (d < c->battlePosTolerance) {
        return 0;
    }
    return 1;
}
