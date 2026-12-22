/* tu_211 0x1e2360-0x1e4c30: medium; ~Ms (config/tu_map.tsv) */
#define msResetHeadTarget _hdr_msResetHeadTarget
#define MsLimitTidusLearn _hdr_MsLimitTidusLearn
#define MsLimitUp _hdr_MsLimitUp
#include "common.h"
#include "ffx/battle_menu_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"
#include "ffx/battle_ui_ext.h"
#undef msResetHeadTarget
#undef MsLimitTidusLearn
#undef MsLimitUp

int MsSetSaveCommand(int a, int b, int c);

int MsCountChrActing(void) {
    int i;
    int n = 0;
    for (i = 0; i < 0x1F; i++) {
        if (MsGetChr(i)->fAB0 != 0) {
            n++;
        }
    }
    return n;
}

void MsLimitTypeProcess(void) {
    register GameState *g __asm__("s0") = &D_003172F0; /* DEBT(REG): retain the game state in s0 across the party scan. */
    int flag;
    int i;
    int j;
    u8 id;
    PartySlot *p;
    s32 m;
    u16 *h;
    u16 cmd;

    if (g->f14 == 0 && g->f1752 == 1 && g->pendingOverdriveUnlocks != 0 && MsCountChrActing() == 0) {
        flag = 0;
        for (i = 0; i < 7; i++) {
            id = g_BtlParty[i];
            if (id != 0xFF) {
                p = &g_SavePartySlots[id];
                MsGetChr(id);
                m = p->learnedModeMask;
                h = p->modeUsesRemaining;
                for (j = 0; j < 20; j++, h++) {
                    if (!((m >> j) & 1) && *h == 0) {
                        flag = 1;
                        if (MsMessageCueRegist(BTL_MSG_LEARN_MODE, id, j, 0x1E, 0x32) != 0) {
                            m |= 1 << j;
                        }
                    }
                }
                p->learnedModeMask = m;
            }
        }
        cmd = D_003172F0.limitCommand;
        if (cmd != 0) {
            flag = 1;
            if (MsMessageCueRegist(BTL_MSG_LEARN_COMMAND, 0, cmd, 0x1E, 0x32) != 0) {
                MsSetSaveCommand(0, cmd, 1);
                D_003172F0.limitCommand = 0;
            }
        }
        if (flag == 0) {
            D_003172F0.pendingOverdriveUnlocks = 0;
        }
    }
}

extern u16 g_TidusLimits[];
extern s32 g_TidusLimitNeeds[];

int MsLimitTidusLearn(int id) {
    int r = 0;
    int i;

    if (id == 0 && D_003172F0.f2115 != 2) {
        MsGetChr(0);
        g_SaveData.party.tidusOverdriveUses++;
        for (i = 0; i < 4; i++) {
            u16 cmd = g_TidusLimits[i];
            if (MsGetSaveCommand(id, cmd) == 0 && g_SaveData.party.tidusOverdriveUses >= g_TidusLimitNeeds[i]) {
                r = 1;
                D_003172F0.limitCommand = cmd;
                D_003172F0.pendingOverdriveUnlocks = 1;
            }
        }
    }
    return r;
}

int MsLimitTypeExpGet(int i, int k, int force) {
    GameState *g = &D_003172F0;
    int r = 0;
    BtlChr *c;
    s32 bits;
    PartySlot *p;
    s32 m;

    if (g->f2115 == 0 && i >= 0 && i < 7 && (u32)k < 17) {
        c = MsGetChr(i);
        if ((c->condition.bytes.death == 0 && c->condition.bytes.stone == 0) || force) {
            bits = c->params.creditedModeMask;
            if (!((bits >> k) & 1)) {
                p = &g_SavePartySlots[i];
                if (p->modeUsesRemaining[k] != 0xFFFF) {
                    c->params.creditedModeMask = bits | (1 << k);
                    m = p->learnedModeMask;
                    if (p->modeUsesRemaining[k] == 0 || --p->modeUsesRemaining[k] == 0) {
                        if (!((m >> k) & 1)) {
                            g->pendingOverdriveUnlocks = 1;
                            r = 1;
                        }
                    }
                }
            }
        }
    }
    return r;
}

extern s8 g_BtlLimitFrozen;

int MsLimitUp(int a, BtlChr *c, int b) {
    u8 old;
    int val;

    if (g_BtlLimitFrozen == 0 && !((c->params.statusFlags2 >> BTL_ST2_CURSE) & 1) && c->condition.bytes.death == 0 && c->condition.bytes.stone == 0) {
        if ((c->params.abilityFlags[1] >> BTL_AB1_TRIPLE_OVERDRIVE) & 1) {
            b *= 3;
        } else if (c->params.abilityFlags[1] & 1) {
            b *= 2;
        } else if ((c->params.abilityFlags[1] >> BTL_AB1_SOS_OVERDRIVE) & 1) {
            b <<= MsCalcWeakLevel(c->params.currentHp, c->params.maxHp) > 0;
        }
        if ((c->params.specialBuffs >> 5) & 1) {
            b = (b * 3) / 2;
        }
        b <<= (c->params.specialBuffs >> 6) & 1;
        if ((c->params.statusFlags2 >> BTL_ST2_SHIELD) & 1) {
            b = 0;
        }
        b <<= (c->params.statusFlags2 >> BTL_ST2_BOOST) & 1;
        if ((c->params.abilityFlags[1] >> BTL_AB1_OVERDRIVE_TO_AP) & 1) {
            double v;
            double k;
            MsApUp(a, c, (int)((MsGetNextAP(a) * b / c->params.maxOverdrive) * c->params.apMultiplier), 0);
            b = 0;
            v = c->params.apMultiplier;
            __asm__(".set noat\n\tlui $1, %%hi(D_0056F8D8)\n\tld %0, %%lo(D_0056F8D8)($1)\n\t.set at" : "=r"(k) : : "$1");
            c->params.apMultiplier = v * k;
        }
        old = c->params.overdrive;
        val = MsCheckRange(old + b, 0, c->params.maxOverdrive);
        c->params.overdrive = val;
        if (old < val && val == c->params.maxOverdrive) {
            MsSaveAddInfoData(a, 3);
        }
    }
    return b;
}

int MsLimitTypeDamageCheck(int src_id, BtlChr *src, int dst_id, BtlChr *dst, int dmg, int dmg2, int flag) {
    int count = 0;
    int src_mon = MsGetRamChrMonster(src_id);
    int dst_mon = MsGetRamChrMonster(dst_id);
    int i;

    if (dst->params.overdriveMode == 0x13 && dmg >= 0 && src_mon == 1 && dst_mon == 0) {
        MsLimitUp(dst_id, dst, (u32)(dmg2 * 18) / dst->params.maxHp + 1);
    }
    if (dmg > 0) {
        if (src_mon == 1 && dst_mon == 0) {
            count++;
            MsLimitTypeExpGet(dst_id, 2, 0);
            if (dst->params.overdriveMode == 2) {
                MsLimitUp(dst_id, dst, (u32)(dmg * 30) / dst->params.maxHp + 1);
            }
            for (i = 0; i < 7; i++) {
                BtlChr *c = MsGetChr(i);
                if (c->participation.bytes.active != 0 && i != dst_id) {
                    count++;
                    MsLimitTypeExpGet(i, 1, 0);
                    if (c->params.overdriveMode == 1) {
                        MsLimitUp(i, c, (u32)(dmg * 20) / dst->params.maxHp + 1);
                    }
                }
            }
        } else if (src_mon == 0 && dst_mon == 1) {
            count++;
            if (flag != 0) {
                MsLimitTypeExpGet(src_id, 0, 0);
                if (src->params.overdriveMode == 0) {
                    int v = (dmg * 10) / src->params.expectedDamage + 1;
                    if (v > 16) {
                        v = 16;
                    }
                    MsLimitUp(src_id, src, v);
                }
                if (src->params.overdriveMode == 0x13) {
                    MsLimitUp(src_id, src, ((dmg * 16) / src->params.expectedDamage) / 10 + 1);
                }
            }
        }
    } else if (dmg < 0) {
        if (src_mon == 0 && dst_mon == 0 && src_id != dst_id) {
            count++;
            MsLimitTypeExpGet(src_id, 3, 0);
            if (src->params.overdriveMode == 3) {
                dmg = -dmg;
                if (dmg > dst->params.maxHp - dst->params.currentHp) {
                    dmg = dst->params.maxHp - dst->params.currentHp;
                }
                MsLimitUp(src_id, src, (u32)(dmg * 16) / dst->params.maxHp + 1);
            }
        }
    }
    return count;
}

int MsLimitTypeStatusCheck(int source_id, BtlChr *source, int target_id, BtlChr *target, int a, int b) {
    int count = 0;
    int source_kind = MsGetRamChrMonster(source_id);
    int target_kind = MsGetRamChrMonster(target_id);

    if (source_kind == 1 && target_kind == 0) {
        if (a > 0) {
            count++;
            MsLimitTypeExpGet(target_id, 5, 1);
            if (target->params.overdriveMode == 5) {
                MsLimitUp(target_id, target, 0x10);
            }
        }
        if (b & 1) {
            count++;
            MsLimitTypeExpGet(target_id, 6, 1);
            if (target->params.overdriveMode == 6) {
                MsLimitUp(target_id, target, 0x10);
            }
        }
        if (b & 2) {
            count++;
            MsLimitTypeExpGet(target_id, 10, 1);
            if (target->params.overdriveMode == 10) {
                MsLimitUp(target_id, target, 10);
            }
        }
    } else if (source_kind == 0 && target_kind == 1) {
        if (a > 0) {
            count++;
            MsLimitTypeExpGet(source_id, 4, 0);
            if (source->params.overdriveMode == 4) {
                MsLimitUp(source_id, source, 0x10);
            }
        }
    }
    return count;
}

/* DEBT(CAST): the final threshold comparison uses unsigned 32-bit values. */
s32 MsLimitTypeDeathCheck(s32 source_id, BtlChr *source, s32 target_id, BtlChr *target)
{
    BtlChr *chr;
    s32 source_kind;
    s32 target_kind;
    s32 value;
    s32 id;
    s32 count;

    count = 0;
    source_kind = MsGetRamChrMonster(source_id);
    target_kind = MsGetRamChrMonster(target_id);
    if ((source_kind == 1) && (target_kind == 0))
    {
        id = 0;
        do
        {
            chr = MsGetChr(id);
            if ((chr->participation.bytes.active != 0) && (id != target_id))
            {
                count += 1;
                MsLimitTypeExpGet(id, 7, 0);
                if (chr->params.overdriveMode == 7)
                {
                    MsLimitUp(id, chr, 0x1E);
                }
            }
            id += 1;
        } while (id < 7);
    }
    else if ((source_kind == 0) && (target_kind == 1))
    {
        MsLimitTypeExpGet(source_id, 8, 0);
        if (source->params.overdriveMode == 8)
        {
            MsLimitUp(source_id, source, 0x14);
        }
        value = target->params.maxHp;
        if (((source->params.expectedDamage * 0x14) < value) || (value >= 0x2710))
        {
            MsLimitTypeExpGet(source_id, 9, 0);
        }
        if (source->params.overdriveMode == 9)
        {
            if ((u32) (source->params.expectedDamage * 3) < (u32) target->params.maxHp)
            {
                MsLimitUp(source_id, source, 0x14);
            }
        }
    }
    return count;
}

int MsLimitTypeTurnCheck(int id, BtlChr *c) {
    int count = 0;
    int n;
    int i;
    BtlChr *t;

    if (id >= 0 && id < 7) {
        count = 1;
        MsLimitTypeExpGet(id, 0xD, 0);
        if (c->params.overdriveMode == 0xD) {
            MsLimitUp(id, c, 3);
        }
        if (MsCalcWeakLevel(c->params.currentHp, c->params.maxHp) > 0) {
            count = 2;
            MsLimitTypeExpGet(id, 0xF, 0);
            if (c->params.overdriveMode == 0xF) {
                MsLimitUp(id, c, 5);
            }
        }
        n = 0;
        for (i = 0; i < 18; i++) {
            if (i != id) {
                t = MsGetChr(i);
                if (t->participation.bytes.active != 0 && t->actionOn != 0 && t->condition.bytes.death == 0 && t->condition.bytes.stone == 0) {
                    n++;
                }
            }
        }
        if (n == 0) {
            count++;
            MsLimitTypeExpGet(id, 0x10, 0);
            if (c->params.overdriveMode == 0x10) {
                MsLimitUp(id, c, 0x10);
            }
        }
        if (((c->params.statusFlags >> BTL_ST_ZOMBIE) & 1) || ((c->params.statusFlags >> BTL_ST_POISON) & 1) || ((c->params.statusFlags >> BTL_ST_CONFUSE) & 1) ||
            c->params.statusTurns[BTL_SLEEP] != 0 || c->params.statusTurns[BTL_SILENCE] != 0 || c->params.statusTurns[BTL_DARKNESS] != 0 || c->params.statusTurns[BTL_SLOW] != 0 || ((c->params.statusFlags2 >> BTL_ST2_DOOM) & 1)) {
            count++;
            MsLimitTypeExpGet(id, 0xE, 0);
            if (c->params.overdriveMode == 0xE) {
                MsLimitUp(id, c, 0x10);
            }
        }
    }
    return count;
}

int MsLimitTypeEscapeCheck(int a, BtlChr *c)
{
    MsLimitTypeExpGet(a, 0xC, 0);
    if (c->params.overdriveMode == 0xC) {
        MsLimitUp(a, c, 0xA);
    }
    return 0;
}

s32 MsLimitTypeWinCheck(void)
{
    BtlChr *chr;
    s32 i;
    s32 count;

    count = 0;
    i = 0;
    do
    {
        chr = MsGetChr(i);
        if (chr->participation.bytes.active != 0)
        {
            count += 1;
            MsLimitTypeExpGet(i, 0xB, 0);
            if (chr->params.overdriveMode == 0xB)
            {
                MsLimitUp(i, chr, 0x14);
            }
        }
        i += 1;
    } while (i < 7);
    return count;
}

int MsLimitCommandProcess(int id, BtlChr *chr, BattleCommand *ent, int idx) {
    s8 flag = 0;
    int i;
    for (i = 0; i < 2; i++) {
        int cmd = ent->actions[idx].commandIds[i];
        BattleActionData *t = MsGetCommand(id, 0, -1, 0, &cmd);
        if (t != 0) {
            u8 v = t->overdriveCost;
            if (v != 0) {
                chr->params.useOverdrive = v;
                if (cmd == 0x3118) {
                    flag = 1;
                }
            }
        }
    }
    if (chr->params.useOverdriveAll != 0) {
        chr->params.useOverdriveAll = 0;
        chr->params.useOverdrive = chr->params.maxOverdrive;
    }
    D_003172F0.f2133 = flag;
    return 0;
}

void MsSummonLimitSave(BtlChr *c)
{
    if (g_BtlSummonLimit != 0) {
        c->params.savedOverdrive = c->params.overdrive;
        c->params.overdrive = c->params.maxOverdrive;
        c->params.summonOverdriveSaved = 1;
    }
}

void MsSummonLimitLoad(BtlChr *c)
{
    if (c->params.summonOverdriveSaved != 0) {
        c->params.overdrive = c->params.savedOverdrive;
        c->params.summonOverdriveSaved = 0;
    }
}

int MsEffectLimitStart(int a, int b) { /* b: unused; callers pass 0 */
    u8 id = a;
    BtlChr *c = MsGetChr(id);
    BattleActionData *t;
    int k;

    c->f9E4 = 1;
    c->f9E5 = 0;
    k = c->currentCommandId;
    t = MsGetCommand(id, 0, -1, 0, &k);
    switch (id) {
    case 0:
        TOBtlInitTidusLimitWindow();
        TOBtlOpenTidusLimitWindow(t->overdriveKind);
        break;
    case 2:
        TOBtlInitAuronLimitWindow();
        TOBtlOpenAuronLimitWindow(t->overdriveKind);
        break;
    case 5:
        TOBtlInitLuluLimitWindow();
        TOBtlOpenLuluLimitWindow(k);
        break;
    }
    MsAtelRequestMagicCamera(0, id, 0, 0x87, 0xFFFF, 0, 1, 0, 0);
    return 0;
}

int MsEffectLimitSync(u8 id)
{
    int r = -1;

    if (MsGetChr(id)->f9E4 == 0) {
        r = 0;
    }
    return r;
}

int MsEffectLimitCheck(int arg, BtlChr *c) {
    u8 id = arg;
    int r = 0xB;
    int sel = 0;
    int k = c->currentCommandId;
    BattleActionData *t = MsGetCommand(id, 0, -1, 0, &k);
    switch (t->overdriveKind) {
    case 0x20:
    case 0x30:
    case 0x40:
        sel = t->overdriveKind;
        r = 0xC;
        break;
    case 0x25:
        r = 0xC;
        sel = 0x25;
        break;
    }
    if (sel != 0) {
        g_BtlLimitFade = 0;
        MsEffectLimitStart(id, 0);
    }
    return r;
}

int MsMenuLimitSet(int id, BtlChr *chr, int flag, int unused);

s32 MsMenuLimitSetRequest(s32 a, s32 b, float x, float y) {
    s32 id = a & 0xFF;
    BtlChr *c = MsGetChr(id);
    s32 r = 0;

    if (c->f9E4 != 0) {
        c->f9F0 = y;
        c->f9E4 = 0;
        c->f9E8 = b;
        r = 1;
        c->f9EC = x;
        MsMenuLimitSet(id, c, b, x);
        MsAtelRequestMagicCamera(0, id, 0, 0x88, 0xFFFF, 0, 1, 0, 0);
    }
    return r;
}

extern u8 *MsGetTargetRandomList(int, int *, int);

int MsMenuLimitSet(int id, BtlChr *chr, int flag, int unused)
{
    s8 hits[31];
    s32 drain[4];
    BtlDamageSlot *recs[31];
    s32 cmd_id;
    s32 sub_cmd_id;
    s32 out0;
    s32 out1;
    s32 rand_cnt;
    int cnt;
    int sub;
    int kind;
    BattleCommand *cc;
    BtlDamageSlot *drain_rec;
    BattleActionData *cmd;
    BattleActionData *sub_cmd;
    BtlDamageSlot *r;
    int i, j;
    int diff;
    u32 mask;

    cc = MsGetChrCommand(id);
    cnt = 0;
    sub = cc->actionIndex;
    cmd_id = chr->currentCommandId;
    drain_rec = 0;
    cmd = MsGetCommand(id, 0, -1, 0, &cmd_id);
    kind = cmd->overdriveKind;

    for (i = 0; i < 31; i++) {
        BtlChr *c = MsGetChr(i);
        hits[i] = 0;
        recs[i] = 0;
        for (j = 0; j < 2; j++) {
            r = &c->damage[j];
            if (r->id == id && r->sub == sub) {
                recs[i] = r;
                cnt++;
                if (!(r->flags & 4)) {
                    hits[i] = r->count - r->first;
                } else {
                    drain_rec = r;
                    r->count = 0;
                }
                break;
            }
        }
    }

    if (id == 0 || id == 2) {
        chr->f9E6 = 1;
    }

    diff = 0;
    sub_cmd = 0;
    switch (kind) {
    case 0x30:
        if (flag == 0) {
            sub_cmd_id = 0x30EC;
            sub_cmd = MsGetCommand(id, 0, -1, 0, &sub_cmd_id);
            diff = cmd->hitCount - sub_cmd->hitCount;
        }
        break;
    case 0x52:
        if (flag == 0) {
            sub_cmd_id = 0x310D;
            sub_cmd = MsGetCommand(id, 0, -1, 0, &sub_cmd_id);
            diff = cmd->hitCount - sub_cmd->hitCount;
        }
        break;
    case 0x25:
        sub_cmd = cmd;
        if (flag <= 0) {
            flag = 1;
        }
        diff = sub_cmd->hitCount - flag;
        if (diff < 0) {
            diff = 0;
        }
        break;
    }

    if (diff != 0) {
        if (sub_cmd != 0 && !((sub_cmd->flags >> 15) & 1)) {
            for (j = 0; j < 31; j++) {
                if (hits[j] > 0) {
                    hits[j] -= diff;
                    if (hits[j] <= 0) {
                        hits[j] = 0;
                        recs[j]->count = recs[j]->first;
                    }
                }
            }
        } else {
            for (i = 0; i < diff; i++) {
                u8 max_h = 0;
                for (j = 0; j < 31; j++) {
                    if (hits[j] > max_h) {
                        max_h = hits[j];
                    }
                }
                if (max_h != 0) {
                    int n = 0;
                    int pick;
                    int t;
                    t = max_h;
                    /* DEBT(ORDER): initialize the tie count before comparing hit totals. */
                    __asm__("" : "+r"(t) : "r"(n));
                    for (j = 0; j < 31; j++) {
                        if (hits[j] == t) {
                            n++;
                        }
                    }
                    pick = brnd(0x10) % n;
                    n = 0;
                    for (j = 0; j < 31; j++) {
                        if (hits[j] == max_h) {
                            n++;
                            if (n > pick) {
                                hits[j]--;
                                if (hits[j] <= 0) {
                                    hits[j] = 0;
                                    recs[j]->count = recs[j]->first;
                                }
                                break;
                            }
                        }
                    }
                }
            }
        }
    }

    mask = 0;
    cmd = 0;
    for (i = 0; i < 31; i++) {
        r = recs[i];
        if (r != 0 && hits[i] > 0) {
            BtlChr *tc;
            int mode;
            mask |= 1 << i;
            tc = MsGetChr(i);
            sub_cmd_id = 0;
            mode = 0;
            switch (kind) {
            case 0x20:
                if (flag != 0) {
                    mode = 1;
                    sub_cmd_id = 0x3060;
                } else {
                    sub_cmd_id = 0x30EB;
                }
                break;
            case 0x30:
                if (flag != 0) {
                    mode = 1;
                    sub_cmd_id = 0x3061;
                } else {
                    sub_cmd_id = 0x30EC;
                }
                break;
            case 0x40:
                if (flag != 0) {
                    mode = 1;
                    sub_cmd_id = 0x3062;
                } else {
                    sub_cmd_id = 0x30ED;
                }
                break;
            case 0x50:
                if (flag != 0) {
                    mode = 1;
                    sub_cmd_id = 0x3112;
                } else {
                    hits[i] = 0;
                    r->count = r->first;
                }
                break;
            case 0x22:
                if (flag != 0) {
                    if (r->b16 != 0) {
                        mode = 1;
                        sub_cmd_id = 0x3064;
                    } else {
                        mode = 2;
                        sub_cmd_id = 0x310E;
                    }
                } else {
                    sub_cmd_id = 0x310A;
                }
                break;
            case 0x32:
                if (flag != 0) {
                    if (r->b16 != 0) {
                        mode = 1;
                        sub_cmd_id = 0x3065;
                    } else {
                        mode = 2;
                        sub_cmd_id = 0x310F;
                    }
                } else {
                    sub_cmd_id = 0x310B;
                }
                break;
            case 0x42:
                if (flag != 0) {
                    if (r->b16 != 0) {
                        mode = 1;
                        sub_cmd_id = 0x3066;
                    } else {
                        mode = 2;
                        sub_cmd_id = 0x3110;
                    }
                } else {
                    sub_cmd_id = 0x310C;
                }
                break;
            case 0x52:
                if (flag != 0) {
                    if (r->b16 != 0) {
                        mode = 1;
                        sub_cmd_id = 0x3067;
                    } else {
                        mode = 2;
                        sub_cmd_id = 0x3111;
                    }
                } else {
                    sub_cmd_id = 0x310D;
                }
                break;
            case 0x25:
                sub_cmd_id = cmd_id;
                break;
            }
            r->b15 = mode;
            if (sub_cmd_id != 0) {
                r->first = 0;
                cmd = MsGetCommand(id, 0, -1, 0, &sub_cmd_id);
                MsCalcDamage(id, chr, i, tc, cmd, sub_cmd_id, r, 0, &out0, &out1, hits[i]);
            }
        }
    }

    chr->fA80 = mask;
    if (sub < cc->actionCount) {
        cc->actions[sub].targets = mask;
    }
    chr->f9E6 = 0;

    if (drain_rec != 0 && cmd != 0) {
        u8 *rlist;
        for (i = 0; i < 31; i++) {
            hits[i] = 0;
        }
        rlist = MsGetTargetRandomList(id, &rand_cnt, 1);
        D_003172F0.effects.bytes.randomTargetCount = rand_cnt;
        for (i = 0; i < rand_cnt; i++) {
            u8 tid = rlist[i];
            r = recs[tid];
            for (j = 0; j < 3; j++) {
                drain[j] = -r->ent[hits[tid]].value[j];
            }
            MsCalcDrainResult(id, chr, cmd, drain_rec, drain, 0);
            hits[tid]++;
        }
    }

    return cnt;
}

void MsRikkuLimitReadDone(CdReadRequest *req)
{
    MsGetChr(req->user.character.id)->readPending = 0;
}

int MsCheckRikkuLimit(int id, BtlChr *c, BattleCommand *e) {
    CdReadArgs arg;
    int tmp;
    int r = 0;
    MsGetCommand(id, 0, -1, &e->actions[e->actionIndex], &tmp);
    if (tmp == 0x311E) {
        r = 1;
        msSetEndDir(c);
        arg.key = id;
        e->f4 = 4;
        c->readPending = 1;
        c->params.usingOverdrive = 1;
        GetCD()->f10(0xD);
        GetCD()->f14(0x20);
        GetCD()->readFile(0x20, (void *)0x1EF0000, MsRikkuLimitReadDone, &arg);
    }
    return r;
}

int MsSetRikkuLimit(int id, BtlChr *c, BattleCommand *e)
{
    int items[2];
    int i;
    int j;
    int cmd;
    int tgt;
    int ret;

    if (c->readPending != 0) {
        ret = 1;
    } else if (c->params.mixResolved != 0) {
        ret = (s8)c->fF5 != 0;
    } else {
        register BattleAction *sub __asm__("s0"); /* DEBT(REG): retain the first action in s0 across command lookups */
        int cnt;
        u32 n = e->actionCount;
        int ff = 0xFF;
        items[0] = ff;
        items[1] = ff;
        cnt = 0;
        for (i = 0; i != (int)n;) {
            u16 *p = &e->actions[i].commandIds[0];
            for (j = 0; j < 2; j++, p++) {
                u16 v = *p;
                if (v != 0xFF && v != 0x311E && v != 0x3001 && cnt < 2) {
                    items[cnt] = v;
                    cnt++;
                }
            }
            i++;
            if (i >= (int)n) {
                break;
            }
        }
        sub = &e->actions[0];
        if (cnt < 2) {
            MsSaveItemUse(items[0], -1);
            cmd = items[0];
        } else {
            MsSaveItemUse(items[0], -1);
            MsSaveItemUse(items[1], -1);
            items[0] &= 0xFFF;
            if (items[0] < 0) {
                items[0] = 0;
            }
            items[1] &= 0xFFF;
            if (items[1] < 0) {
                items[1] = 0;
            }
            {
                MixCommandRow *row;
                int x = items[0];
                int y = items[1];
                if (x > y) {
                    /* DEBT(REG): keep the larger item ID in v0 during the swap. */
                    register int tmp __asm__("$2") = x;
                    items[0] = y;
                    items[1] = tmp;
                    /* DEBT(ORDER): reload the row ID after writing both sorted items. */
                    y = *(volatile int *)&items[1];
                }
                row = MsGetExcelData(y, (ExcelTable *)0x1EF0000, 0);
                cmd = row->commandIds[items[0]];
            }
        }
        {
            int one = 1;
            int ff = 0xFF;
            /* DEBT(REG): hold the actor ID in a0 for MsGetCommandTarget. */
            register int a0 __asm__("$4");
            e->actions[0].commandIds[0] = cmd;
            e->actionCount = one;
            a0 = id;
            /* DEBT(ORDER): prepare the actor before clearing the second command. */
            __asm__("" : "+r"(a0));
            sub->commandIds[1] = ff;
            tgt = MsGetCommandTarget(a0, cmd, -1, 1);
        }
        sub->targets = tgt;
        MsSetTargetDir(id, tgt);
        if (tgt != 0 && cnt >= 2) {
            MsSetSaveCommand(id, cmd, 1);
        }
        ret = tgt == 0;
        c->params.mixResolved = 1;
    }
    return ret;
}

void MsCheckLimitUp(int a, BtlChr *c)
{
    int k;

    if (c->params.gainPending != 0) {
        k = c->params.gainHit & 1;
        c->params.overdrive = MsCheckRange(c->params.overdrive + c->params.overdriveGain[k], 0, c->params.maxOverdrive);
        c->params.energy = MsCheckRange(c->params.energy + c->params.energyGain[k], 0, 0x64);
    }
}

void MsSetLimitParty(int id, BtlChr *c) {
    int i;
    c->params.ctb = 0;
    for (i = 0; i < 7; i++) {
        u8 k = g_BtlParty[i];
        if (k != 0xFF && k != id) {
            BtlChr *t = MsGetChr(k);
            t->fA80 = c->fA80;
            t->magicLevel = c->magicLevel;
            t->params.usingOverdrive = c->params.usingOverdrive;
            t->params.useMp = c->params.useMp;
            t->params.useOverdrive = c->params.useOverdrive;
            t->params.ctb = MsGetNextCTB(t, c->fAA8, t->params.statusTurns[BTL_HASTE], t->params.statusTurns[BTL_SLOW]);
        }
    }
}

extern u16 g_ReelCommands[];
int MsGetReelResultKind(u8 *symbols, s32 *out_value);
void *MsGetReelEntry(u32 i);

void MsSetReelResult(int id, u8 *reels, float f0, float f1)
{
    u8 ids[0x20];
    BtlDamageSlot *ptrs[0x20];
    s32 cnt;
    s32 cmd_id;
    s32 out1;
    s32 out2;
    int n = 0;
    int i;
    int j;
    int res;
    int hit_idx;
    BtlChr *chr;
    u8 cmd_idx;
    BtlDamageSlot *slot;
    BattleActionData *cmd;
    u8 *rec;
    u8 *hit_list;

    id = (u8)id;
    chr = MsGetChr(id);
    if (id == 4) {
        chr->f9EC = f0;
        chr->f9E6 = 1;
        chr->f9F0 = f1;
    }
    cmd_idx = MsGetChrCommand(id)->actionIndex;
    for (i = 0; i < 0x1F; i++) {
        BtlChr *c = MsGetChr(i);
        for (j = 0; j < 2; j++) {
            slot = &c->damage[j];
            if (slot->id == id && slot->sub == cmd_idx) {
                ids[n] = i;
                ptrs[n] = slot;
                n++;
                slot->first = 0;
                slot->count = 0;
                break;
            }
        }
    }
    hit_list = chr->hitTargets;
    hit_idx = 0;
    for (i = 0; i < 4; i++) {
        rec = (u8 *)MsGetReelEntry(i);
        res = MsGetReelResultKind(reels + i * 3, &cnt);

        cmd_id = 0;
        if (res != 0 && n != 0) {
            cmd_id = g_ReelCommands[res - 1];
            cmd = MsGetCommand(id, 0, -1, 0, &cmd_id);
            switch ((cmd->targeting >> 2) & 3) {
            case 0:
                for (j = 0; j < cnt; j++) {
                    int k = brnd(0x13) % n;
                    u8 tid = ids[k];
                    BtlChr *tc;

                    slot = ptrs[k];
                    tc = MsGetChr(tid);
                    hit_list[hit_idx] = tid;
                    MsCalcDamage(id, chr, tid, tc, cmd, cmd_id, slot, 0, &out1, &out2, 1);
                    hit_idx++;
                    slot->first++;
                }
                break;
            case 1:
            case 2:
                cnt = n;
                for (j = 0; j < cnt; j++) {
                    u8 tid = ids[j];
                    BtlChr *tc;

                    slot = ptrs[j];
                    tc = MsGetChr(tid);
                    hit_list[hit_idx] = tid;
                    MsCalcDamage(id, chr, tid, tc, cmd, cmd_id, slot, 0, &out1, &out2, 1);
                    hit_idx++;
                    slot->first++;
                }
                break;
            }
        } else {
            res = 0;
            cnt = 0;
        }
        rec[0] = res;
        rec[1] = cnt;
        *(u16 *)(rec + 2) = cmd_id;
    }
    for (j = 0; j < n; j++) {
        slot = ptrs[j];
        slot->first = 0;
    }
    chr->f9E6 = 0;
}

int MsRestartMagicCamera(int arg)
{
    u8 id = arg;
    return MsAtelRequestMagicCamera(0, id, 0, 0x88, 0xFFFF, 0, 1, 0, 0);
}

u8 *MsGetTargetListWakka(int a, int *out1, int n, int *out2) {
    u8 id = a;
    u8 *r = 0;
    BtlChr *c;
    u8 *src;
    u8 *e;
    int off;
    int i;

    if (MsBtlChrNumCheck(id)) {
        c = MsGetChr(id);
        off = i = 0;
        src = c->hitTargets;
        r = c->fA00;
        for (; i < n; i++) {
            e = MsGetReelEntry(i);
            off += e[1];
        }
        e = MsGetReelEntry(i);
        if (out1 != 0) {
            *out1 = e[1];
        }
        if (out2 != 0) {
            *out2 = e[0];
        }
        for (i = 0; i < e[1]; i++) {
            r[i] = src[off + i];
        }
        for (; i < 31; i++) {
            r[i] = 0xFF;
        }
    }
    return r;
}

s32 MsGetReelResultKind(u8 *symbols, s32 *out_value)
{
    s32 count2;
    s32 count8;
    s32 count5;
    s32 count1;
    s32 count7;
    s32 count0;
    s32 count6;
    s32 count3;
    s32 count9;
    s32 result;

    *out_value = 0;
    result = 0;
    if (MsCountSlotsOf(symbols, 0xFF) == 0) {
        *out_value = 1;
        if (MsCountSlotsOf(symbols, 0xA) >= 3) {
            return 0xF;
        }
        count0 = MsCountSlotsOf(symbols, 0);
        count1 = MsCountSlotsOf(symbols, 1);
        count2 = MsCountSlotsOf(symbols, 2);
        count3 = MsCountSlotsOf(symbols, 3);
        if (count0 >= 3) {
            return 2;
        }
        if (count1 >= 3) {
            return 4;
        }
        if (count2 >= 3) {
            return 6;
        }
        if (count3 >= 3) {
            return 8;
        }
        if (count0 >= 2) {
            return 1;
        }
        if (count1 >= 2) {
            return 3;
        }
        if (count2 >= 2) {
            return 5;
        }
        if (count3 >= 2) {
            return 7;
        }
        count7 = MsCountSlotsOf(symbols, 7);
        count8 = MsCountSlotsOf(symbols, 8);
        count9 = MsCountSlotsOf(symbols, 9);
        if (count7 >= 3) {
            return 0xA;
        }
        if (count8 >= 3) {
            return 0xC;
        }
        if (count9 >= 3) {
            return 0xE;
        }
        if (count7 >= 2) {
            return 9;
        }
        if (count8 >= 2) {
            return 0xB;
        }
        if (count9 >= 2) {
            return 0xD;
        }
        count5 = MsCountSlotsOf(symbols, 5);
        count6 = MsCountSlotsOf(symbols, 6);
        if (count6 >= 3) {
            *out_value = 12;
            return 17;
        }
        if (count5 >= 3) {
            *out_value = 6;
            return 17;
        }
        if (count5 > 0 || count6 > 0) {
            *out_value = count5 + count6 * 2;
            return 17;
        }
        return 16;
    }
    return result;
}

int MsCountSlotsOf(u8 *p, int v)
{
    int n = 0;
    int i;

    for (i = 0; i < 3; i++) {
        if (p[i] == v) {
            n++;
        }
    }
    return n;
}

void *MsGetReelEntry(u32 i) {
    if (i < 4) {
        return &g_BtlReelEntries[i];
    }
    return 0;
}

int MsGetChrReelKind(int arg)
{
    u8 id = arg;
    int r = 0;

    if (MsBtlChrNumCheck(id)) {
        switch (MsGetChr(id)->currentCommandId) {
        case 0x3074:
            r = 0;
            break;
        case 0x3075:
            r = 1;
            break;
        case 0x3076:
            r = 2;
            break;
        case 0x3077:
            r = 3;
            break;
        }
    }
    return r;
}

int MsSetHeadTarget(int id, int mask) {
    int r = 0;
    if (g_BtlNoHeadTarget == 0) {
        BtlChr *c = MsGetChr(id);
        if (c->chr != 0 && c->neckTargetFlag != 0) {
            int t = id;
            int i;
            for (i = 0; i < 0x1F; i++) {
                if (((mask >> i) & 1) && id != i) {
                    t = i;
                    r++;
                }
            }
            if (r == 1) {
                c->fF8 = t;
                c->fF9 = 5;
            } else {
                c->fF8 = 0xFF;
                c->fF9 = 5;
            }
        }
    }
    return r;
}

s32 msResetHeadTarget(BtlChr *c) {
    s32 r = 0;

    if (c->fF8 != 0xFF) {
        r = 1;
        c->fF8 = 0xFF;
        if (c->condition.bytes.stone != 0) {
            Chr *chr = c->chr;

            c->fF9 = 0;
            if (chr != 0) {
                Ch_NeckSetRot(chr, 0, 0);
                Ch_NeckSetEnable(chr, 0);
            }
        } else {
            c->fF9 = 1;
        }
    }
    return r;
}
