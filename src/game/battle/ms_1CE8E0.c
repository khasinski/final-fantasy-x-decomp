/* tu_197 0x1ce8e0-0x1d00d8: low; ~Ms (config/tu_map.tsv) */
/* Common battle effects, those that need no overlay of their own. It loads the resident effect data file and starts
 * effects from it: status effects, Reflect, critical hit, steal, casting, guard, death, and the elements of a weapon.
 * MsStatusEffectCheck compares the statuses of a character with the running effects, switches effects on or off, and
 * sets the status color of the model. A small first part serves the overlays with target flags and cameras. */
#include "common.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"
#include "ffx/battle_fx_ext.h"
#include "ffx/battle_core_ext.h"

#ifdef FFX_TARGET_SEP28
extern char g_MsEtEffectSizeFmt[], g_MsStatusEffectReflectFmt[], g_MsEternalEffectFmt[];
extern char g_MsMagicEffectStartFmt[], g_MsMagicEffectEndFmt[];
#endif

s32 MsEffectGetLastMagicNum(void) {
    return g_BtlLastMagic2;
}

int MsEffectGetLastMagicNum2(int id) {
    int r = -1;
    if (((u8 *)&id)[offsetof(BattleEffectKey, kind)] == 2) {
        r = g_BtlLastMagic2;
    }
    return r;
}

s8 MsEffectGetTargetFlag(u8 id) {
    return MsGetChr(id)->effectTargetFlag;
}

int MsGetSummonerNum(int id) {
    return MsGetChr((u8)id)->params.summonerId;
}

s8 MsGetAnimaChainOff(void) {
    return g_BtlAnimaChainOff;
}

void MsEffectCameraClearHandles(void) {
    int i;
    for (i = 7; i >= 0; i--) {
        btl.effectCameras[i] = 0;
    }
}

void MsEffectCameraEnd(int flag) {
    int i;
    for (i = 0; i < 8; i++) {
        if (btl.effectCameras[i] != 0) {
            MsCameraFree(btl.effectCameras[i]);
            btl.effectCameras[i] = 0;
        }
    }
    if (flag == 0) {
        if (btl.battlePhase != 0) {
            if (btl.commandEndPending != 0) {
                btl.commandEndPending = 0;
                MsAtelRequestCamera(0, 0, 0x1C, 0xFFFF, 1, 1, 0, 0);
            }
        }
    }
}

int MsEffectCameraGet(int a, u32 idx, int c) {
    int r = 0;
    if (idx < 8) {
        GameState *g = &btl;
        r = g->effectCameras[idx];
        if (r == 0) {
            r = MsCameraGet(a, idx, c);
            g->effectCameras[idx] = r;
        }
    }
    return r;
}

void MsEffectSepClearAll(void) {
    op_oef2_sep_free_all(0xFFFF);
}

void MsEffectForceFree(int a) {
#ifdef FFX_TARGET_INTL
    if (a != 0x29F && a != 713) {
#else
    if (a != 0x29F) {
#endif
        op_ovl_effect_forced_free();
    } else {
        FlushCache(0);
        EE_PROTO(int (*)(int), FlushCache)(2);
        ((BattleEffectOverlay *)0x01B00000)->callbacks20[0].withEffectId(g_MsEventEffectId);
    }
}

int MsEffectCheckTarget(int mask) {
    int n = 0;
    int bits = 0;
    int i;
    for (i = 0; i < 31; i++) {
        if ((mask >> i) & 1) {
            n++;
            if (MsGetChr(i)->effectTargetFlag != 0) {
                bits |= 1 << i;
            }
        }
    }
    return (n <= 1) ? mask : bits;
}

int MsEtEffectNumber(BattleStatusEffect *p, int n) {
    while (p->effectId != 0 || p->alternateId != 0 || p->slot != 0) {
        if (p->effectId != 0xFF) {
            p->slot = n;
            n++;
            if (n >= 0x19) {
                MsBattleError(g_MsEtEffectIdErrMsg);
            }
        }
        p++;
    }
    return n;
}

void MsEtEffectInit(void) {
    int r = MsEtEffectNumber(g_StatusTable, 0);
    r = MsEtEffectNumber(g_BtlEffectTables.timed, r);
    MsEtEffectNumber(g_StatusTable2, r);
}

void MsEtEffectReadInit(void) {
    g_MsEtEffectBuf = 0;
}

void MsEtEffectReadTex(void) {
    int size;
    void *buf;
    GetCD()->f10(0xD);
    size = GetCD()->f14(6);
    Sg_MemSetAlign(0x40);
    buf = user_malloc(size, 5, g_MsEtEffectTexMemLabel, -1);
    GetCD()->readFile(6, buf, 0, 0);
    GetCD()->f8(0);
    op_et_battle_tex_load(buf);
    user_free(buf, 5);
}

void MsEtEffectRead(void)
{
    int size;
    GetCD()->f10(0xD);
    size = GetCD()->f14(7);
    if (size > 0x50FF0)
    {
        MsBattleError(g_MsEtEffectMemOverErrMsg);
    }
    Sg_MemSetAlign(0x40);
    g_MsEtEffectBuf = user_malloc(0x50FF0, 5, g_MsEtEffectDataMemLabel, -1);
    GetCD()->readFile(7, g_MsEtEffectBuf, 0, 0);
    GetCD()->f8(0);
    op_et_battle_init(g_MsEtEffectBuf);
#ifdef FFX_TARGET_SEP28
    printf(g_MsEtEffectSizeFmt, size, 0x50FF0);
#endif
}

void MsEtEffectSet(void) {
    op_et_battle_effect_init();
    g_BtlEffectData = g_MsEtEffectBuf;
}

void MsEtEffectStop(void) {
    if (g_MsEtEffectBuf != 0) {
        op_et_battle_effect_free();
    }
}

void MsEtEffectFree(void) {
    if (g_MsEtEffectBuf != 0) {
        op_et_battle_effect_free();
        user_free(g_MsEtEffectBuf, 5);
        g_MsEtEffectBuf = 0;
        g_BtlEffectData = 0;
    }
}

#ifdef FFX_TARGET_SEP28
extern char g_MsStatusEffectStartFmt[], g_MsStatusEffectEndFmt[];
#endif

void MsStatusEffect(int id, BtlChr *c, BattleStatusEffect *e, int on, s32 *w) {
    if (e->effectId != 0xFF) {
        u8 k = e->slot;
        u8 flags = e->flags;
        u32 eff = w[k];
        if (on != 0) {
            if (eff == 0) {
                u8 b;
#ifdef FFX_TARGET_JP
                GameState *game;
#endif
                eff = MsGetEffID(c->statusEffectSerial, 3, id);
                c->statusEffectSerial++;
                if (btl.underwater != 0) {
                    b = e->alternateId;
                } else {
                    b = e->effectId;
                }
#ifdef FFX_TARGET_SEP28
                if (btl.debugTrace != 0) {
                    printf(g_MsStatusEffectStartFmt, id, eff, b, k, e);
                }
#endif
#ifdef FFX_TARGET_JP
                game = &btl;
#endif
                if ((flags & BTL_SKIP_EFFECT) == 0) {
#ifdef FFX_TARGET_JP
                    op_et_eff(game->battleEffect, 0, b, eff);
#else
                    op_et_eff(btl.battleEffect, 0, b, eff);
#endif
                    w[k] = eff;
                }
            }
        } else {
            if (eff != 0) {
#ifdef FFX_TARGET_SEP28
                printf(g_MsStatusEffectEndFmt, id, eff, k, flags, e);
#endif
                op_et_eff_off_signal(eff);
                w[k] = 0;
            }
        }
    }
}

int MsStatusEffectReflect(int id) {
    int r = 0;
    BtlChr *c = MsGetChr(id);
    if (c->reflectEffectKey == 0) {
        r = MsGetEffID(c->reflectEffectSerial, 9, id);
#ifdef FFX_TARGET_SEP28
        printf(g_MsStatusEffectReflectFmt, id, r);
#endif
        c->reflectEffectSerial++;
        op_et_eff(g_BtlEffectData, 0, 0xF, r);
        c->reflectEffectKey = r;
    }
    return r;
}

u32 MsEtEffectEncount(int a, u32 v) {
    GameState *g = &btl;
    u32 r = 0;
    if (g->encountEffectKey == 0) {
        MsRegSEplay2(0xFF, v);
        r = MsGetEffID(g->encountEffectSerial, 10, 0);
        g->encountEffectSerial++;
        op_et_encount_effect_on(a, r);
        g->encountEffectKey = r;
    }
    return r;
}

u32 MsEtCriticalEffect(int id, int unused) {
    BtlChr *c = MsGetChr(id);
    u32 r = MsGetEffID(c->sharedEffectSerial, 0xC, id);
    c->sharedEffectSerial++;
    op_et_eff(g_BtlEffectData, 0, 0x36, r);
    return r;
}

void MsStatusEffectCheck(int id) {
    BtlChr *c = MsGetChr(id);
    u8 *b;
    Chr *chr;
    int i;
    int v;

#ifndef FFX_BTL_LEGACY
    if (c->condition.bytes.escaped == 0)
#endif
    {
        for (i = 0; i < 12; i++) {
            MsStatusEffect(id, c, &g_StatusTable[i], (c->params.statusFlags >> i) & 1, c->statusEffects);
        }
        b = c->params.statusTurns;
        for (i = 0; i < BTL_TIMED_COUNT; i++) {
            MsStatusEffect(id, c, &g_BtlEffectTables.timed[i], b[i], c->statusEffects);
        }
        for (i = 0; i < 16; i++) {
            MsStatusEffect(id, c, &g_StatusTable2[i], (c->params.statusFlags2 >> i) & 1, c->statusEffects);
        }
    }
    v = MsGetColorStatus(id);
    c->params.statusColor = v;
    chr = c->chr;
    if (v != c->params.shownStatusColor && chr != 0) {
        op_et_astatus_effect_change(chr, v);
    }
    c->params.shownStatusColor = v;
}

s32 MsSetHitFlagEffect(int unused0, s32 arg1, s32 arg2)
{
    s32 state0;

    state0 = 0;
    if (arg2 != 0)
    {
        if (arg2 & 0x20)
        {
            state0 = 1;
            MsSetChrEffectNext(arg1, 0, 0xD);
        }
        if (arg2 & 0x40)
        {
            state0 += 1;
            MsSetChrEffectNext(arg1, 0, 0xE);
        }
        if (arg2 & 8)
        {
            state0 += 1;
            MsSetChrEffectNext(arg1, 0, 0x15);
        }
        if (arg2 & 0x10)
        {
            state0 += 1;
            MsSetChrEffectNext(arg1, 0, 0x4B);
        }
        if (arg2 & 0x200)
        {
            state0 += 1;
            MsSetChrEffectNext(arg1, 0, 2);
        }
        if (arg2 & 0x400)
        {
            state0 += 1;
            MsSetChrEffectNext(arg1, 0, 3);
        }
        if (arg2 & 0x800)
        {
            state0 += 1;
            MsSetChrEffectNext(arg1, 0, 4);
        }
        if (arg2 & 0x1000)
        {
            state0 += 1;
            MsSetChrEffectNext(arg1, 0, 5);
        }
        if (arg2 & 0x2000)
        {
            state0 += 1;
            MsSetChrEffectNext(arg1, 0, 6);
        }
        if (arg2 & 0x4000)
        {
            state0 += 1;
            MsSetChrEffectNext(arg1, 0, 7);
        }
        if (arg2 & 0x8000)
        {
            state0 += 1;
            MsSetChrEffectNext(arg1, 0, 0x49);
        }
    }
    return state0;
}

int MsStatusEffectClear(int id) {
    BtlChr *c = MsGetChr(id);
    int n = 0;
    int i;
    s32 *p = c->statusEffects;
    for (i = 23; i >= 0; i--, p++) {
        if (*p != 0) {
            n++;
            op_et_eff_off_signal(*p);
            *p = 0;
        }
    }
    return n;
}

int MsSetChrEffect8(int a, int b, int c, int unused) {
    if (MsSetChrEffect(a, b, 8, c, 1) != 0) {
        MsGetChr(a)->hitEffectCount++;
        return 1;
    }
    return 0;
}

int MsSetCommonEffect7(int id, int a, int b) {
    int r = 0;
    BtlChr *c = MsGetChr(id);
    u32 v = MsGetEffID(c->sharedEffectSerial, 7, id);
    c->sharedEffectSerial = c->sharedEffectSerial + 1;
    if (op_et_eff(g_BtlEffectData, a, b, v) > 0) {
        c->normalEffectCount++;
        r = 1;
    }
    return r;
}

int MsSetCommonEffect8(int id, int a, int b) {
    int r = 0;
    BtlChr *c = MsGetChr(id);
    u32 v = MsGetEffID(c->sharedEffectSerial, 8, id);
    c->sharedEffectSerial = c->sharedEffectSerial + 1;
    if (op_et_eff(g_BtlEffectData, a, b, v) > 0) {
        c->hitEffectCount++;
        r = 1;
    }
    return r;
}

int MsSetChrEffectNext(int id, int a, int b) {
    int r = 0;
    BtlChr *c = MsGetChr(id);
    u32 v = MsGetEffID(c->nextEffectSerial, 14, id);
    c->nextEffectSerial = c->nextEffectSerial + 1;
    if (op_et_eff(btl.battleEffect, a, b, v) > 0) {
        btl.nextEffectCount++;
        r = 1;
    }
    return r;
}

int MsSetStealEffect(int a, int b) {
    return MsSetChrEffectNext(a, 0, b == 0 ? 9 : 10);
}

#if !defined(FFX_TARGET_JP) && !defined(FFX_TARGET_SEP28)
int MsSetStealGillEffect(int a, int b) {
    return MsSetChrEffectNext(a, 0, b == 0 ? 0x4C : 0x4D);
}
#endif

s32 MsSetChrEffect(s32 a, s32 b, s32 c, s32 d, s32 e) {
    BtlChr *temp_16;
    struct Oef2Hdr *var_4_2;
    u16 var_4;
    u32 temp_17;
    s32 r;

    if (a != 0xFF) {
        temp_16 = MsGetChr(a);
        if (c == 1) {
            var_4 = temp_16->chrEffectSerial;
            temp_16->chrEffectSerial = var_4 + 1;
        } else {
            var_4 = temp_16->sharedEffectSerial;
            temp_16->sharedEffectSerial = var_4 + 1;
        }
        temp_17 = MsGetEffID((s32) var_4, c, a);
        var_4_2 = 0;
#ifdef FFX_TARGET_SEP28
        if ((e == 0) || ((s8)btl.noChrEffectResource == 0)) {
#else
        if ((e == 0) || (g_BtlNoChrEffectResource == 0)) {
#endif
            var_4_2 = temp_16->effectResource;
        }
#ifdef FFX_TARGET_SEP28
        if (btl.debugTrace != 0) {
            printf(g_MsEternalEffectFmt, temp_17, var_4_2, a, b, d, temp_16->effectResource);
        }
#endif
        r = op_et_eff(var_4_2, b, d, (s32) temp_17);
        if (r > 0) {
            return (s32) temp_17;
        }
    }
    return 0;
}

int MsPauseChrEffect(int id, int on) {
    BtlChr *c = MsGetChr(id);
    Chr *chr = c->chr;

    if (c->effectResource != 0) {
        if (chr == 0) {
            return 0;
        }
        if (on) {
            op_et_bindeff_draw_on(chr);
        } else {
            op_et_bindeff_draw_off(chr);
        }
        return 1;
    }
    return 0;
}

int MsPauseChrEffectAll(int a) {
    int sum = 0;
    int i;
    for (i = 0; i < 31; i++) {
        sum += MsPauseChrEffect(i, a);
    }
    return sum;
}

void MsEtBindEff2(Chr *key) {
    op_et_bindeff2(key);
}

u8 MsCheckStat(int i) {
    return g_StatusTable[i].flags;
}

u8 MsCheckStatCount(int i) {
    return g_BtlEffectTables.timed[i].flags;
}

u8 MsCheckStat2(int i) {
    return g_StatusTable2[i].flags;
}

int MsCheckWrongStatus(BattleActionData *p) {
    BattleStatusEffect *e = g_StatusTable;
    int i;
    u8 *b1;
    int v1, v2;

    if (((p->attackFlags >> 4) & 1) == 0) {
        if ((p->damageFlags & 7) != 0) {
            return -1;
        }
        b1 = p->status.rate;
        for (i = 0; i < 12; i++, e++) {
            v1 = b1[i];
            if (v1 > 0 && (e->flags & BTL_STATUS_GROUP_80)) {
                return -1;
            }
        }
        e = g_BtlEffectTables.timed;
        b1 = p->status.rate + 12;
        for (i = 0; i < BTL_TIMED_COUNT; i++, e++) {
            v1 = b1[i];
            v2 = p->status.turns[i];
            if (v1 > 0 && v2 > 0 && (e->flags & BTL_STATUS_GROUP_80)) {
                return -1;
            }
        }
        e = g_StatusTable2;
        for (i = 0; i < 16; i++, e++) {
            if (((p->statusMask >> i) & 1) > 0 && (e->flags & BTL_STATUS_GROUP_80)) {
                return -1;
            }
        }
    }
    return 0;
}

void MsMagicEffectSet(int a, BtlChr *c) {
    int x, y;
    if (MsGetRamChrMonster(a)) {
        x = 0x37;
        y = 0x38;
    } else {
        x = 0x1E;
        y = 0x1F;
    }
    c->magicEffectGround = x;
    c->magicEffectWater = y;
}

s32 MsMagicEffectStart(s32 id, s32 v) {
    BtlChr *temp_2;
    BtlChr *var_20;
    s32 var_2;
#ifdef FFX_TARGET_SEP28
    register u32 temp_19 __asm__("$18"); /* DEBT(REG): keep the effect key in s2 across the trace. */
#else
    u32 temp_19;
#endif
    u32 var_17;
    u8 var_18;

    if (id != 0xFF) {
        temp_2 = MsGetChr(id);
        var_2 = -1;
        if (temp_2->prayerEffectId == 0) {
            var_2 = -1;
            if (temp_2->fACF != 0) {
                if (v == 0) {
                    if ((btl.underwater != 0) || (temp_2->flying != 0)) {
                        var_18 = 0x35;
                        if (temp_2->params.usingOverdrive == 0) {
                            var_18 = temp_2->magicEffectWater;
                        }
                    } else {
                        var_18 = 0x34;
                        if (temp_2->params.usingOverdrive == 0) {
                            var_18 = temp_2->magicEffectGround;
                        }
                    }
                } else {
                    if ((btl.underwater != 0) || (temp_2->flying != 0)) {
                        var_18 = 0x21;
                    } else {
                        var_18 = 0x20;
                    }
                }
                if (var_18 != 0) {
                    var_17 = 0;
                    var_20 = 0;
                    switch (var_18) {
                    case 0x34:
                        var_17 = 0x3E;
                        break;
                    case 0x35:
                        var_17 = 0x3E;
                        break;
                    case 0x20:
                    case 0x21:
                        var_17 = 0x1A;
                        var_20 = MsGetChr((s32) (&btl)->summoner);
                        break;
                    case 0x1E:
                        var_17 = 0x19;
                        break;
                    case 0x1F:
                        var_17 = 0x19;
                        break;
                    case 0x37:
                        var_17 = 0x19;
                        break;
                    case 0x38:
                        var_17 = 0x19;
                        break;
                    }
                    MsRegSEplay(id, var_17);
                    temp_19 = MsGetEffID((s32) temp_2->magicStartEffectSerial, 5, id);
                    temp_2->magicSound = (u16) var_17;
                    temp_2->magicStartEffectSerial += 1;
                    if (var_20 != 0) {
                        var_20->magicSound = (u16) var_17;
                    }
#ifdef FFX_TARGET_SEP28
                    printf(g_MsMagicEffectStartFmt, temp_19, id, var_18, btl.battleEffect, var_17);
#endif
                    op_et_eff(btl.battleEffect, 0, (s32) var_18, (s32) temp_19);
                    temp_2->prayerEffectId = (s32) temp_19;
                }
                return -1;
            }
        }
        /* Duplicate return node #24. Try simplifying control flow for better match */
        return var_2;
    }
    var_2 = 0;
    return var_2;
}

int MsMagicEffectEnd(int id) {
    BtlChr *c;
    if (id == 0xFF) {
        return 0;
    }
    c = MsGetChr(id);
    if (c->actionKind == 8) {
        MsMagicEffectEnd(0x10);
        MsMagicEffectEnd(0x11);
    }
    if (c->prayerEffectId != 0) {
#ifdef FFX_TARGET_SEP28
        printf(g_MsMagicEffectEndFmt, c->prayerEffectId);
#endif
        op_et_prayeff_send_read_through(c->prayerEffectId);
        c->prayerEffectId = 0;
        return -1;
    }
    return 0;
}

int MsSetWeaponEffectAttribute(int id, BtlChr *c) {
    int count = 0;
    int i;

#ifndef FFX_BTL_LEGACY
    if (c->condition.bytes.escaped == 0)
#endif
    {
        int attr = c->params.attackElements;
        for (i = 0; i < 4; i++) {
            int on = 0;
            int eff_type = 0;
            switch (i) {
            case 0:
                on = attr & BTL_ELEM_FIRE;
                eff_type = 0x3C;
                break;
            case 1:
                on = (attr >> 1) & 1;
                eff_type = 0x3D;
                break;
            case 2:
                on = (attr >> 2) & 1;
                eff_type = 0x3E;
                break;
            case 3:
                on = (attr >> 3) & 1;
                eff_type = 0x3F;
                break;
            }
            if (on != 0 && c->weaponEffects[i] == 0) {
                u32 eff = MsGetEffID(*(u16 *)c->padAE8, 13, id);
                (*(u16 *)c->padAE8)++;
                if (op_et_eff(btl.battleEffect, 0, eff_type, eff) > 0) {
                    c->weaponEffects[i] = eff;
                    count++;
                }
            }
        }
    }
    return count;
}

int MsResetWeaponEffectAttribute(int unused, BtlChr *c) {
    int n = 0;
    int i;
    s32 *p = c->weaponEffects;
    for (i = 3; i >= 0; i--, p++) {
        if (*p != 0) {
            n++;
            op_et_eff_off_signal(*p);
            *p = 0;
        }
    }
    return n;
}

int MsGetColorStatus(int id) {
    BtlChr *c = MsGetChr((u8)id);
    int f = (c->params.statusFlags >> BTL_ST_ZOMBIE) & 1;
    if (c->condition.bytes.stone != 0) {
        f |= 2;
    }
    if ((c->params.statusFlags >> BTL_ST_BERSERK) & 1) {
        f |= 4;
    }
    if (c->params.statusTurns[BTL_HASTE] != 0) {
        f |= 8;
    }
    if (c->params.statusTurns[BTL_SLOW] != 0) {
        f |= 0x10;
    }
    if ((c->params.statusFlags2 >> BTL_ST2_CURSE) & 1) {
        f |= 0x20;
    }
    return f;
}

void MsEffectSendSignal(int id, int b) {
    void *p = MsGetChrHandle(id);
    if (p != 0) {
        op_et_bindeff_send_common_signal(p, b);
    }
}

int MsEffectSetGuard(int id) {
    if (MsBtlChrNumCheck(id) != 0) {
        int a = -1;
        int b;
        BtlChr *c = MsGetChr(id);
        b = -1;
        if ((c->params.statusFlags2 >> BTL_ST2_SHIELD) & 1) {
            a = 0x77;
            b = 0x48;
        }
        if ((c->params.statusFlags2 >> BTL_ST2_SENTINEL) & 1) {
            a = 0x77;
            b = 0x4A;
        }
        if (a >= 0) {
            MsRegSEplay(id, a);
        }
        if (b >= 0) {
            MsSetCommonEffect8(id, 0, b);
        }
    }
    return 0;
}

int MsDeathEffectStart(int id, int kind) {
    if (id != 0xFF) {
        int eff = 0;
        int type = 4;
        BtlChr *c = MsGetChr(id);
        int se;

        if (c->params.deathCause == 3) {
            kind = 1;
        }
        se = 0;
        switch (kind) {
        case 0:
        case 1:
        case 6:
            break;
        case 2:
            eff = 0x29;
            se = 0x4C;
            break;
        case 3:
            eff = 0x2A;
            se = 0x1C;
            break;
        case 4:
            eff = 0x2B;
            se = 0x1B;
            break;
        case 5:
            eff = 0x2C;
            se = 0x49;
            break;
        case 8:
            eff = 0x2C;
            break;
        case 7:
            c->stoneEffectDone = 0;
            eff = 0x39;
            se = 0x58;
            type = 15;
            break;
        }
        if (se != 0) {
            MsRegSEplay(id, se);
        }
        if (eff != 0) {
            u32 eff_id = MsGetEffID(c->sharedEffectSerial, type, id);
            c->deathEffectActive = 1;
            c->sharedEffectSerial++;
            op_et_eff(btl.battleEffect, 0, eff, eff_id);
            return 1;
        }
    }
    return 0;
}

void MsDeathSEfadeAll(int a) {
    MsRegSEfade(0, 0x1C, a);
    MsRegSEfade(0, 0x1B, a);
}

#ifndef FFX_PARTIAL_EE
/* MsEtEffectNumber assigns slots at startup, skipping effect ID 0xff.
 * Each list ends with a zero record. The two IDs select the regular and
 * underwater effects respectively. */
BattleStatusEffect g_StatusTable[12 + 1] __attribute__((section(".data.btl_status"))) = {
    [BTL_ST_DEATH]        = { 0xff, 0xff, 0, BTL_STATUS_GROUP_80 },
    [BTL_ST_ZOMBIE]       = { 0x2d, 0x2d, 0, BTL_STATUS_GROUP_80 | BTL_STATUS_GROUP_40 },
    [BTL_ST_STONE]        = { 0xff, 0xff, 0, BTL_STATUS_GROUP_80 },
    [BTL_ST_POISON]       = { 0x17, 0x17, 0, BTL_STATUS_GROUP_80 | BTL_STATUS_GROUP_40 },
    [BTL_ST_POWER_BREAK]  = { 0xff, 0xff, 0, BTL_STATUS_GROUP_80 },
    [BTL_ST_MAGIC_BREAK]  = { 0xff, 0xff, 0, BTL_STATUS_GROUP_80 },
    [BTL_ST_ARMOR_BREAK]  = { 0xff, 0xff, 0, BTL_STATUS_GROUP_80 },
    [BTL_ST_MENTAL_BREAK] = { 0xff, 0xff, 0, BTL_STATUS_GROUP_80 },
    [BTL_ST_CONFUSE]      = { 0x1d, 0x1d, 0, BTL_STATUS_GROUP_80 | BTL_STATUS_GROUP_40 },
    [BTL_ST_BERSERK]      = { 0x1b, 0x1b, 0, BTL_STATUS_GROUP_80 },
    [BTL_ST_PROVOKE]      = { 0xff, 0xff, 0, BTL_STATUS_GROUP_80 },
    [BTL_ST_THREATEN]     = { 0xff, 0xff, 0, BTL_STATUS_GROUP_80 },
    [12]                  = { 0 },
};

BattleEffectTables g_BtlEffectTables __attribute__((section(".data.btl_effects"))) = {
    .timed = {
        [BTL_SLEEP]     = { 0x18, 0x18, 0, BTL_STATUS_GROUP_80 | BTL_STATUS_GROUP_20 |
                                          BTL_UPDATE_TURN_EFFECT | BTL_TICK_TURN },
        [BTL_SILENCE]   = { 0x19, 0x19, 0, BTL_STATUS_GROUP_80 | BTL_STATUS_GROUP_40 |
                                          BTL_UPDATE_TURN_EFFECT | BTL_TICK_TURN },
        [BTL_DARKNESS]  = { 0x1a, 0x1a, 0, BTL_STATUS_GROUP_80 | BTL_STATUS_GROUP_40 |
                                          BTL_UPDATE_TURN_EFFECT | BTL_TICK_TURN },
        [BTL_SHELL]     = { 0x0d, 0x0d, 0, BTL_SKIP_EFFECT | BTL_TICK_TURN },
        [BTL_PROTECT]   = { 0x0e, 0x0e, 0, BTL_SKIP_EFFECT | BTL_TICK_TURN },
        [BTL_REFLECT]   = { 0x0f, 0x0f, 0, BTL_SKIP_EFFECT | BTL_TICK_TURN },
        [BTL_NUL_TIDE]  = { 0x13, 0x13, 0, 0 },
        [BTL_NUL_BLAZE] = { 0x11, 0x11, 0, 0 },
        [BTL_NUL_SHOCK] = { 0x12, 0x12, 0, 0 },
        [BTL_NUL_FROST] = { 0x10, 0x10, 0, 0 },
        [BTL_REGEN]     = { 0x0c, 0x0c, 0, BTL_UPDATE_ROUND_EFFECT | BTL_TICK_ROUND },
        [BTL_HASTE]     = { 0xff, 0xff, 0, BTL_UPDATE_TURN_EFFECT | BTL_TICK_TURN },
        [BTL_SLOW]      = { 0xff, 0xff, 0, BTL_STATUS_GROUP_80 | BTL_UPDATE_TURN_EFFECT | BTL_TICK_TURN },
        [BTL_TIMED_COUNT] = { 0 },
    },
    /* Also addressed as g_StatusTable2. */
    .permanent = {
        [BTL_ST2_SCAN]            = { 0xff, 0xff, 0, 0 },
        [BTL_ST2_DISTILL_POWER]   = { 0xff, 0xff, 0, 0 },
        [BTL_ST2_DISTILL_MANA]    = { 0xff, 0xff, 0, 0 },
        [BTL_ST2_DISTILL_SPEED]   = { 0xff, 0xff, 0, 0 },
        [BTL_ST2_DISTILL_MOVE]    = { 0xff, 0xff, 0, 0 },
        [BTL_ST2_DISTILL_ABILITY] = { 0xff, 0xff, 0, 0 },
        [BTL_ST2_SHIELD]          = { 0xff, 0xff, 0, 0 },
        [BTL_ST2_BOOST]           = { 0xff, 0xff, 0, 0 },
        [BTL_ST2_EJECT]           = { 0xff, 0xff, 0, BTL_STATUS_GROUP_80 },
        [BTL_ST2_AUTO_LIFE]       = { 0x26, 0x26, 0, 0 },
        [BTL_ST2_CURSE]           = { 0xff, 0xff, 0, BTL_STATUS_GROUP_80 },
        [BTL_ST2_DEFEND]          = { 0x15, 0x15, 0, BTL_SKIP_EFFECT },
        [BTL_ST2_GUARD]           = { 0xff, 0xff, 0, 0 },
        [BTL_ST2_SENTINEL]        = { 0x16, 0x16, 0, BTL_SKIP_EFFECT },
        [BTL_ST2_DOOM]            = { 0xff, 0xff, 0, BTL_STATUS_GROUP_80 },
        [15]                      = { 0xff, 0xff, 0, 0 },
        [16]                      = { 0 },
    },
    /* Actor IDs 8..17, indexed by MsGetSummonMagicEffect. */
    .summons = {
        /* first        repeat        dismiss       death */
        { { 0x094, 1 }, { 0x253, 1 }, { 0x135, 0 }, { 0x117, 0 } },
        { { 0x130, 1 }, { 0x254, 1 }, { 0x134, 0 }, { 0x0a1, 0 } },
        { { 0x046, 1 }, { 0x255, 1 }, { 0x09f, 0 }, { 0x0a0, 0 } },
        { { 0x0a2, 1 }, { 0x256, 1 }, { 0x0a6, 0 }, { 0x0a7, 0 } },
        { { 0x0a8, 1 }, { 0x257, 1 }, { 0x143, 0 }, { 0x144, 0 } },
        { { 0x098, 1 }, { 0x259, 1 }, { 0x136, 0 }, { 0x12e, 0 } },
        { { 0x1ae, 1 }, { 0x258, 1 }, { 0x1b3, 0 }, { 0x1b4, 0 } },
        { { 0x1ff, 1 }, { 0x25a, 1 }, { 0x234, 0 }, { 0x204, 0 } },
        { { 0x1ff, 1 }, { 0x25a, 1 }, { 0x234, 0 }, { 0x204, 0 } },
        { { 0x1ff, 1 }, { 0x25a, 1 }, { 0x234, 0 }, { 0x204, 0 } },
    },
};
#endif
