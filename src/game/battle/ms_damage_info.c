/* tu_189 0x1bb380-0x1bc440: low; ~Ms (config/tu_map.tsv) */
/* Three groups of battle helpers. The first reads the calculated results of the current action for one target (HP, MP
 * and CTB damage, status changes, hit result); effect overlays use it, for example to see which targets will die. The
 * second applies the automatic states of a character and restores the earlier ones. The third finds records of the
 * data tables by id: commands, monster commands, items, abilities and the CTB table. */
#include "common.h"
#include "ffx/battle_core_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"

int MsGetDamageInfo(int attacker, int target, int *outA, int *outB, int *outC);

int MsGetDamagePoint(int attacker, int target) {
    int v[3];
    int m;
    MsGetDamageInfo(attacker, target, &v[0], &v[1], &v[2]);
    m = v[0];
    if (ABS(v[0]) < ABS(v[1])) {
        m = v[1];
    }
    if (ABS(m) < ABS(v[2])) {
        m = v[2];
    }
    return m;
}

int MsGetDamageInfo(int attacker, int target, int *outA, int *outB, int *outC) {
    u8 id = attacker;
    int n = 0;
    int z = 0;
    int y = 0;
    int x = 0;

    if (MsBtlChrNumCheck(id)) {
        int sub = MsGetChrCommand(id)->actionIndex;
        BtlChr *o = MsGetChr(target);
        int i;
        for (i = 0; i < 2; i++) {
            BtlDamageSlot *s = &o->damage[i];
            int k;
            if (s->id != id || s->sub != sub) {
                continue;
            }
            n += s->count - s->first;
            for (k = s->first; k < s->count; k++) {
                x += s->ent[k].value[0];
                y += s->ent[k].value[1];
                z += s->ent[k].value[2];
            }
        }
    }
    if (outA) {
        *outA = x;
    }
    if (outB) {
        *outB = y;
    }
    if (outC) {
        *outC = z;
    }
    return n;
}

int MsMergeDamage(int attacker, int target) {
    u8 id = attacker;
    int n = 0;
    int sub;
    BtlChr *o;
    BtlDamageSlot *s;
    BtlDamageEntry acc;
    BtlDamageEntry *e;
    int i;
    int k;
    int f;

    if (MsBtlChrNumCheck(id)) {
        sub = MsGetChrCommand(id)->actionIndex;
        o = MsGetChr(target);
        for (i = 0; i < 2; i++) {
            s = &o->damage[i];
            if (s->id != id || s->sub != sub) {
                continue;
            }
            acc = s->ent[s->count - 1];
            acc.effectFlags = 0;
            acc.appliedFlag80 = 0;
            acc.hitFlags = 0;
            acc.originalHitFlags = 0;
            acc.baseDamage = 0;
            acc.value[0] = 0;
            acc.value[1] = 0;
            acc.value[2] = 0;
            f = 1;
            for (k = s->first; k < s->count; k++) {
                e = &s->ent[k];
                acc.effectFlags |= e->effectFlags;
                acc.appliedFlag80 |= e->appliedFlag80;
                acc.baseDamage += e->baseDamage;
                acc.hitFlags |= e->hitFlags;
                acc.value[0] += e->value[0];
                acc.originalHitFlags |= e->originalHitFlags;
                acc.value[1] += e->value[1];
                acc.value[2] += e->value[2];
                n++;
                if (e->hitKind == 0 && f == 1) {
                    f = 0;
                }
                if (e->hitKind == 2) {
                    f = 2;
                }
            }
            acc.hitKind = f;
            s->ent[s->first] = acc;
            s->count = s->first + 1;
        }
    }
    return n;
}

int MsGetDamageInfoNext(int attacker, int target, int *outA, int *outB, int *outC) {
    u8 id = attacker;
    int n = 0;
    int z = 0;
    int y = 0;
    int x = 0;

    if (MsBtlChrNumCheck(id)) {
        int sub = MsGetChrCommand(id)->actionIndex;
        BtlChr *o = MsGetChr(target);
        int i;
        for (i = 0; i < 2; i++) {
            BtlDamageSlot *s = &o->damage[i];
            int k;
            if (s->id != id || s->sub != sub) {
                continue;
            }
            k = s->first;
            n += s->count - k;
            x += s->ent[k].value[0];
            y += s->ent[k].value[1];
            z += s->ent[k].value[2];
        }
    }
    if (outA) {
        *outA = x;
    }
    if (outB) {
        *outB = y;
    }
    if (outC) {
        *outC = z;
    }
    return n;
}

int MsGetDamageStatus(int attacker, int target, u32 *o0, u32 *o1, u32 *o2, u32 *o3, u32 *o4, u32 *o5) {
    u8 id = attacker;
    u32 v16 = 0;
    u32 v17 = 0;
    u32 v18 = 0;
    u32 v19 = 0;
    u32 v20 = 0;
    u32 v21 = 0;
    int dmg = 0;
    int ret = 0;

    if (MsBtlChrNumCheck(id)) {
        int sub = MsGetChrCommand(id)->actionIndex;
        BtlChr *chr = MsGetChr(target);
        int hp = chr->params.currentHp;
        u16 st1 = chr->params.statusFlags;
        u16 st2 = chr->params.statusFlags2;
        int i;

        for (i = 0; i < 2; i++) {
            BtlDamageSlot *s = &chr->damage[i];
            if (s->id == id && s->sub == sub) {
                int k;
                for (k = s->first; k < s->count; k++) {
                    BtlDamageEntry *e = &s->ent[k];
                    u16 n1 = e->statusFlags;
                    u16 n2 = e->statusFlags2;
                    int j;

                    dmg += e->value[0];
                    for (j = 0; j < 16; j++) {
                        if (((st1 >> j) & 1) != ((n1 >> j) & 1)) {
                            if ((n1 >> j) & 1) {
                                v16 = (v16 | (1 << j)) & 0xFFFF;
                            } else {
                                v19 = (v19 | (1 << j)) & 0xFFFF;
                            }
                        }
                        if (((st2 >> j) & 1) != ((n2 >> j) & 1)) {
                            if ((n2 >> j) & 1) {
                                v18 = (v18 | (1 << j)) & 0xFFFF;
                            } else {
                                v21 = (v21 | (1 << j)) & 0xFFFF;
                            }
                        }
                    }
                    for (j = 0; j < BTL_TIMED_COUNT; j++) {
                        u8 *p = chr->params.statusTurns;
                        u8 *q = e->statusTurns;
                        if (p[j] != q[j]) {
                            if (q[j] != 0) {
                                v17 |= 1 << j;
                            } else {
                                v20 |= 1 << j;
                            }
                        }
                    }
                    st1 = n1;
                    st2 = n2;
                }
            }
        }
        if (hp - dmg <= 0 || (st1 & 1)) {
            ret = 1;
        }
    }
    if (o0) {
        *o0 = v16;
    }
    if (o1) {
        *o1 = v17;
    }
    if (o2) {
        *o2 = v18;
    }
    if (o3) {
        *o3 = v19;
    }
    if (o4) {
        *o4 = v20;
    }
    if (o5) {
        *o5 = v21;
    }
    return ret;
}

int MsGetDamageResult(int attacker, int target, int *outA, int *outB, int *outC) {
    u8 id = attacker;
    int x = 0;
    int y = 0;
    int n = 0;
    int r = 0;
    int sub;
    int i;
    int k;
    BtlDamageSlot *s;
    BtlDamageEntry *e;

    if (MsBtlChrNumCheck(id)) {
        sub = MsGetChrCommand(id)->actionIndex;
        s = MsGetChr(target)->damage;
        for (i = 0; i < 2; i++, s++) {
            if (s->id != id || s->sub != sub) {
                continue;
            }
            k = s->first;
            if (k >= s->count) {
                k = s->count - 1;
            } else {
                n++;
            }
            y = s->ent[k].originalHitFlags;
            r = s->ent[k].result;
            x = s->ent[k].effectFlags;
        }
    }
    if (outA) {
        *outA = y;
    }
    if (outC) {
        *outC = n;
    }
    if (outB) {
        *outB = x;
    }
    return r;
}

int MsGetDamageLimit(int arg, int other) {
    u8 id = arg;
    int r = 0;
    if (MsBtlChrNumCheck(id) != 0) {
        u8 k = MsGetChrCommand(id)->actionIndex;
        BtlChr *c = MsGetChr(other);
        int i;
        for (i = 0; i < 2; i++) {
            BtlDamageSlot *e = &c->damage[i];
            if (e->id == id && e->sub == k) {
                r = e->limitMode;
                break;
            }
        }
    }
    return r;
}

void MsGetRamPartyMember(int *first, int *second, int *third) {
    if (first != 0) {
        *first = g_BtlParty[0];
    }
    if (second != 0) {
        *second = g_BtlParty[1];
    }
    if (third != 0) {
        *third = g_BtlParty[2];
    }
}

void *MsGetComData(int id, u8 **base) {
    void *r = &g_MsPlayerCommandData;
    int type = id >> 12;
    int full = id;

    id &= 0xFFF;
    switch (type) {
    case 0:
        if (base != 0) {
            *base = MsGetRamChrName(id);
        }
        break;
    case 2:
        r = MsGetRomItem(id, base);
        break;
    case 3:
        r = MsGetRomPlyCommand(id, base);
        break;
    case 4:
        r = MsGetRomMonCommand1(id, base);
        break;
    case 6:
        r = MsGetRomMonCommand2(id, base);
        break;
    case 5:
    case 7:
    case 11:
        if (base != 0) {
            *base = MsGetSaveWeaponName(full);
        }
        break;
    case 8:
        r = MsGetRomAbility(id, base);
        break;
    case 10:
        if (base != 0) {
            *base = MsImportantName(id);
        }
        break;
    }
    return r;
}

void MsSetAutoStatus(BtlChr *c) {
    u8 weakLevel = c->params.weakLevel;
    u8 regen = c->params.statusTurns[BTL_REGEN];
    u8 haste = c->params.statusTurns[BTL_HASTE];
    u16 m, m1, v, dst;
    int i;

    c->params.autoStatus.flags = c->params.baseAutoStatus.flags;
    c->params.autoStatus.timed = c->params.baseAutoStatus.timed;
    c->params.autoStatus.flags2 = c->params.baseAutoStatus.flags2;
#ifdef FFX_TARGET_JP
    if (weakLevel == 2) {
#else
    if ((u32)(weakLevel - 1) < 2) {
#endif
        c->params.autoStatus.flags |= c->params.extraAutoStatus.flags;
        c->params.autoStatus.timed |= c->params.extraAutoStatus.timed;
        c->params.autoStatus.flags2 |= c->params.extraAutoStatus.flags2;
    }
    c->params.appliedWeakLevel = weakLevel;
    m = c->params.autoStatus.flags;
    v = c->params.statusFlags;
    dst = c->params.savedStatusFlags;
    m1 = c->params.autoStatus.timed;
    for (i = 0; i < 12; i++) {
        if ((m >> i) & 1) {
            dst = (dst & ~(1 << i)) | (v & (1 << i));
            v |= 1 << i;
        }
    }
    c->params.statusFlags = v;
    c->params.savedStatusFlags = dst;
    for (i = 0; i < BTL_TIMED_COUNT; i++) {
        if ((m1 >> i) & 1) {
            c->params.savedStatusTurns[i] = c->params.statusTurns[i];
            c->params.statusTurns[i] = 0xFF;
        }
    }
    if (haste == 0 && c->params.statusTurns[BTL_HASTE] != 0 && c->params.statusTurns[BTL_SLOW] < 0xFF) {
        c->params.statusTurns[BTL_SLOW] = 0;
    }
    m = c->params.autoStatus.flags2;
    v = c->params.statusFlags2;
    dst = c->params.savedStatusFlags2;
    for (i = 0; i < 16; i++) {
        if ((m >> i) & 1) {
            dst = (dst & ~(1 << i)) | (v & (1 << i));
            v |= 1 << i;
        }
    }
    c->params.statusFlags2 = v;
    c->params.savedStatusFlags2 = dst;
    if (c->params.statusTurns[BTL_REGEN] != 0 && regen == 0) {
        c->params.regenCounter = 0;
    }
}

void MsResetAutoStatus(BtlChr *c) {
    u16 m1 = c->params.autoStatus.timed;
    u16 m = c->params.autoStatus.flags;
    u16 v = c->params.statusFlags;
    u16 src = c->params.savedStatusFlags;
    int i;
    for (i = 0; i < 12; i++) {
        if ((m >> i) & 1) {
            v = (v & ~(1 << i)) | (src & (1 << i));
        }
    }
    c->params.statusFlags = v;
    for (i = 0; i < BTL_TIMED_COUNT; i++) {
        if ((m1 >> i) & 1) {
            c->params.statusTurns[i] = c->params.savedStatusTurns[i];
        }
    }
    m = c->params.autoStatus.flags2;
    v = c->params.statusFlags2;
    src = c->params.savedStatusFlags2;
    for (i = 0; i < 16; i++) {
        if ((m >> i) & 1) {
            v = (v & ~(1 << i)) | (src & (1 << i));
        }
    }
    c->params.statusFlags2 = v;
}

void MsClearAutoStatus(BtlChr *p) {
    int i;
    p->params.savedStatusFlags = 0;
    for (i = 0; i < BTL_TIMED_COUNT; i++) {
        p->params.savedStatusTurns[i] = 0;
    }
    p->params.savedStatusFlags2 = 0;
}

u8 MsGetRamChrIconType(int id) {
    return MsGetChr(id)->params.iconType;
}

u8 MsGetRamChrIconNumber(int id) {
    return MsGetChr(id)->params.iconNumber;
}

int MsGetRamChrDisableZan(int arg) {
    u8 id = arg;
    return (MsGetChr(id)->params.specialFlags >> BTL_SPECIAL_NO_ZANMATO) & 1;
}

int MsGetStatusThreat(int id) {
    int r = 0;
    BtlChr *c = MsGetChr(id);
    if ((c->params.statusFlags >> BTL_ST_THREATEN) & 1) {
        r = c->params.threatTargetId == 0xFF;
    }
    return r;
}

PlayerCommandData *MsGetRomPlyCommand(int id, u8 **pos) {
    return MsGetExcelData(id & 0xFFF, g_MsRomPlyCommandTable, pos);
}

BattleActionData *MsGetRomMonCommand1(int id, u8 **pos) {
    return MsGetExcelData(id & 0xFFF, g_MsRomMonCommand1Table, pos);
}

BattleActionData *MsGetRomMonCommand2(int id, u8 **pos) {
    return MsGetExcelData(id & 0xFFF, g_KernelMonMagic2, pos);
}

BattleItemData *MsGetRomItem(int id, u8 **pos) {
    return MsGetExcelData(id & 0xFFF, g_MsRomItemTable, pos);
}

BattleAutoAbility *MsGetRomAbility(int id, u8 **pos) {
    return MsGetExcelData(id & 0xFFF, g_MsRomAbilityTable, pos);
}

u8 MsGetRomCTBcount(int agility) {
    BattleCtbEntry *e = MsGetExcelData(MsCheckRange(agility, 1, 255) - 1, g_KernelCtbBase, 0);

    return e->baseCount;
}

BattleCtbEntry *MsGetRomCTBbase(int agility) {
    return MsGetExcelData(MsCheckRange(agility, 1, 255) - 1, g_KernelCtbBase, 0);
}

BattleUpgrade *MsGetRomSummonGrow(s32 *out) {
    int v = MsGetExcelDataNum(btl.summonGrowTable, 0);
    BattleUpgrade *r = MsGetExcelData(0, btl.summonGrowTable, 0);
    if (out != 0) {
        *out = v;
    }
    return r;
}

BattleUpgrade *MsGetRomKaizou(s32 *out) {
    int v = MsGetExcelDataNum(btl.kaizouTable, 0);
    BattleUpgrade *r = MsGetExcelData(0, btl.kaizouTable, 0);
    if (out != 0) {
        *out = v;
    }
    return r;
}
