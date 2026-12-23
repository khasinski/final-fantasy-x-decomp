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
    if (c->fFF == 0xFF) {
        if (((c->condition.bytes.death != 2) && (c->condition.bytes.stone == 0) && (((c->participation.packed) & 0xFF0000FF) || (c->deathReturn != 0))) || (((*(s32 *)((u8 *)(c) + (0xAA4))) & 0xFFFF0000) && ((temp_17 = c->f0C, (MsCheckInputCueExe((s32) temp_17) != 0)) || (MsCheckCommandCueExe((s32) temp_17) != 0)))) {
            var_18 = 1;
        }
        if (var_18 != 0) {
            if (c->f38 != 0) {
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
        c->adjustPos = MsCheckBtlPos(id, c, c->f34);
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
        k = c->fB2;
        if (c->fF2 != 0) {
            continue;
        }
        if (k != 0xFF) {
            c->fB2 = 0xFF;
            MsSetMotion(i, k, 0, 0, 1, 0, 0);
            continue;
        }
        if (c->moveFlag != 0 || c->fD5 != 0) {
            continue;
        }
        n = c->fE8;
        if (c->adjustPos != 0) {
            if (!MsCheckChrTouch(i, c)) {
                continue;
            }
            if (n < 2) {
                if (++c->fE7 >= 4) {
                    c->fE7 = 0;
                    msSetChrBodyHit(c, 2, 0);
                }
            } else {
                c->fE7 = 0;
            }
            c->fE8 = 0;
            MsSetMotion(i, 0, 0, 0, 1, 0, 0);
        } else if (n < 2) {
            c->fE8 = n + 1;
        }
    }
}

int MsCheckChrTouch(int id, BtlChr *c) {
    float pos1[4];
    float pos2[4];
    int r = -1;
    int check = 1;

    if (c->fAB0 != 0 || ((D_003172F0.f2004 >> id) & 1) || (D_003172F0.cameraState != 0 && D_003172F0.commandQueue.count == 0) || D_003172F0.battlePhase == 0x1B) {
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
    MsSetChrDirF(id, c->f1D4[(s8)c->f1D1]);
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
        if (c->f10 != 0 || c->f12 != 0) {
            if (chr != 0 && c->fFF != 0xFF) {
                Ch_BindToElem(chr, MsGetChr(c->fFF)->chr, c->f101);
            }
            MsMoveChrOne(i);
        }
        if (c->fF9 != 0) {
            if (--c->fF9 == 0) {
                k = c->fF8;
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
    u8 t = c->fB0;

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
    if (d < c->f1B0) {
        return 0;
    }
    return 1;
}
