/* tu_211 0x1e2360-0x1e4c30: medium; ~Ms (config/tu_map.tsv) */
/* Overdrive rules. It fills the gauge by a character's Overdrive mode (damage, healing, statuses, deaths, turns,
 * escape, victory), counts down the events that unlock new modes and teaches Tidus new Overdrives by number of uses.
 * It turns the input windows of Tidus, Auron and Lulu (to_btl_hud.c) and Wakka's reels (effects 09609 and 09688) into
 * damage, and the two items of Rikku's mix into a command. The rest chooses whom a character's head looks at. */
#include "common.h"
#include "ffx/battle_ids.h"
#include "ffx/effect_overlay.h"
#include "ffx/battle_menu_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"
#include "ffx/battle_ui_ext.h"


int MsCountChrActing(void) {
    int i;
    int n = 0;
    for (i = 0; i < BTL_CHR_MAX; i++) {
        if (MsGetChr(i)->actionState != 0) {
            n++;
        }
    }
    return n;
}

void MsLimitTypeProcess(void) {
    int i;
    int k;
    int found;
    int command;

    if (btl.cameraState == 0 && btl.mainPhaseStarted == 1 && btl.pendingOverdriveUnlocks != 0 && MsCountChrActing() == 0) {
        found = 0;
        for (i = 0; i < BTL_MAIN_PARTY; i++) {
            int id = btl.activeParty[i];
            if (id != 0xFF) {
                PartySlot *slot;
                int mask;
                MsGetChr(id);
                slot = &g_SavePartySlots[id];
                mask = slot->learnedModeMask;
                for (k = 0; k < BTL_MODE_SLOTS; k++) {
                    if (!((mask >> k) & 1) && slot->modeUsesRemaining[k] == 0) {
                        found = 1;
                        if (MsMessageCueRegist(BTL_MSG_LEARN_MODE, id, k, 0x1E, 0x32) != 0) {
                            mask |= 1 << k;
                        }
                    }
                }
                slot->learnedModeMask = mask;
            }
        }
        command = btl.limitCommand;
        if (command != 0) {
            found = 1;
            if (MsMessageCueRegist(BTL_MSG_LEARN_COMMAND, BTL_TIDUS, command, 0x1E, 0x32) != 0) {
                MsSetSaveCommand(BTL_TIDUS, command, 1);
                btl.limitCommand = 0;
            }
        }
        if (found == 0) {
            btl.pendingOverdriveUnlocks = 0;
        }
    }
}

extern u16 g_TidusLimits[];
extern s32 g_TidusLimitNeeds[];

int MsLimitTidusLearn(int id) {
    int r = 0;
    int i;

    if (id == BTL_TIDUS && btl.battleType != 2) {
        MsGetChr(BTL_TIDUS);
        g_SaveData.party.tidusOverdriveUses++;
        for (i = 0; i < 4; i++) {
            u16 cmd = g_TidusLimits[i];
            if (MsGetSaveCommand(id, cmd) == 0 && g_SaveData.party.tidusOverdriveUses >= g_TidusLimitNeeds[i]) {
                r = 1;
                btl.limitCommand = cmd;
                btl.pendingOverdriveUnlocks = 1;
            }
        }
    }
    return r;
}

/* Credit each mode once until the actor's creditedModeMask is reset. */
int MsLimitTypeExpGet(int id, int mode, int force) {
    GameState *g = &btl;
    int r = 0;
    BtlChr *chr;
    s32 bits;
    PartySlot *p;
    s32 m;

    if (g->battleType == 0 && id >= 0 && id < BTL_MAIN_PARTY && (u32)mode < BTL_LEARNABLE_MODES) {
        chr = MsGetChr(id);
        if ((chr->condition.bytes.death == 0 && chr->condition.bytes.stone == 0) || force) {
            bits = chr->params.creditedModeMask;
            if (!((bits >> mode) & 1)) {
                p = &g_SavePartySlots[id];
                if (p->modeUsesRemaining[mode] != 0xFFFF) {
                    chr->params.creditedModeMask = bits | (1 << mode);
                    m = p->learnedModeMask;
                    if (p->modeUsesRemaining[mode] == 0 || --p->modeUsesRemaining[mode] == 0) {
                        if (!((m >> mode) & 1)) {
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
#ifdef FFX_TARGET_SEP28
extern char g_MsLimitToApFmt[];
#endif

int MsLimitUp(int id, BtlChr *c, int amount) {
    u8 old;
    int val;
#ifdef FFX_BTL_EARLY
    int gain = 0;
#endif

    if (g_BtlLimitFrozen == 0 && !((c->params.statusFlags2 >> BTL_ST2_CURSE) & 1) && c->condition.bytes.death == 0 && c->condition.bytes.stone == 0) {
        if ((c->params.abilityFlags[1] >> BTL_AB1_TRIPLE_OVERDRIVE) & 1) {
            amount *= 3;
        } else if (c->params.abilityFlags[1] & (1 << BTL_AB1_DOUBLE_OVERDRIVE)) {
            amount *= 2;
        } else if ((c->params.abilityFlags[1] >> BTL_AB1_SOS_OVERDRIVE) & 1) {
#ifdef FFX_BTL_EARLY
            if (MsCalcWeakLevel(c->params.currentHp, c->params.maxHp) >= 2) {
                amount *= 2;
            }
#else
            amount <<= MsCalcWeakLevel(c->params.currentHp, c->params.maxHp) > 0;
#endif
        }
        if ((c->params.specialBuffs >> 5) & 1) {
            amount = (amount * 3) / 2;
        }
        amount <<= (c->params.specialBuffs >> 6) & 1;
        if ((c->params.statusFlags2 >> BTL_ST2_SHIELD) & 1) {
            amount = 0;
        }
        amount <<= (c->params.statusFlags2 >> BTL_ST2_BOOST) & 1;
        if ((c->params.abilityFlags[1] >> BTL_AB1_OVERDRIVE_TO_AP) & 1) {
#ifdef FFX_BTL_EARLY
            gain = MsGetNextAP(id) * amount / c->params.maxOverdrive;
            MsApUp(id, c, gain, 0);
#ifdef FFX_TARGET_SEP28
            printf(g_MsLimitToApFmt, gain, MsGetNextAP(id), amount, c->params.maxOverdrive);
#endif
            amount = 0;
#else
            MsApUp(id, c, (int)((MsGetNextAP(id) * amount / c->params.maxOverdrive) * c->params.apMultiplier), 0);
            amount = 0;
            c->params.apMultiplier *= 0.9;
#endif
        }
        old = c->params.overdrive;
        val = MsCheckRange(old + amount, 0, c->params.maxOverdrive);
        c->params.overdrive = val;
        if (old < val && val == c->params.maxOverdrive) {
            MsSaveAddInfoData(id, 3);
        }
    }
    return amount;
}

int MsLimitTypeDamageCheck(int src_id, BtlChr *src, int dst_id, BtlChr *dst, int dmg, int baseDamage, int raisesOverdrive) {
    int count = 0;
    int src_mon = MsGetRamChrMonster(src_id);
    int dst_mon = MsGetRamChrMonster(dst_id);
    int i;

    if (dst->params.overdriveMode == BTL_MODE_AEONS && dmg >= 0 && src_mon == 1 && dst_mon == 0) {
        MsLimitUp(dst_id, dst, (u32)(baseDamage * 18) / dst->params.maxHp + 1);
    }
    if (dmg > 0) {
        if (src_mon == 1 && dst_mon == 0) {
            count++;
            MsLimitTypeExpGet(dst_id, BTL_MODE_STOIC, 0);
            if (dst->params.overdriveMode == BTL_MODE_STOIC) {
                MsLimitUp(dst_id, dst, (u32)(dmg * 30) / dst->params.maxHp + 1);
            }
            for (i = 0; i < BTL_MAIN_PARTY; i++) {
                BtlChr *c = MsGetChr(i);
                if (c->participation.bytes.active != 0 && i != dst_id) {
                    count++;
                    MsLimitTypeExpGet(i, BTL_MODE_COMRADE, 0);
                    if (c->params.overdriveMode == BTL_MODE_COMRADE) {
                        MsLimitUp(i, c, (u32)(dmg * 20) / dst->params.maxHp + 1);
                    }
                }
            }
        } else if (src_mon == 0 && dst_mon == 1) {
            count++;
            if (raisesOverdrive != 0) {
                MsLimitTypeExpGet(src_id, BTL_MODE_WARRIOR, 0);
                if (src->params.overdriveMode == BTL_MODE_WARRIOR) {
                    int v = (dmg * 10) / src->params.expectedDamage;
#ifndef FFX_TARGET_JP
                    v++;
#endif
                    if (v > 16) {
                        v = 16;
                    }
                    MsLimitUp(src_id, src, v);
                }
                if (src->params.overdriveMode == BTL_MODE_AEONS) {
                    MsLimitUp(src_id, src, ((dmg * 16) / src->params.expectedDamage) / 10 + 1);
                }
            }
        }
    } else if (dmg < 0) {
        if (src_mon == 0 && dst_mon == 0 && src_id != dst_id) {
            count++;
            MsLimitTypeExpGet(src_id, BTL_MODE_HEALER, 0);
            if (src->params.overdriveMode == BTL_MODE_HEALER) {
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

int MsLimitTypeStatusCheck(int source_id, BtlChr *source, int target_id, BtlChr *target, int applied, int hitMode) {
    int count = 0;
    int source_kind = MsGetRamChrMonster(source_id);
    int target_kind = MsGetRamChrMonster(target_id);

    if (source_kind == 1 && target_kind == 0) {
        if (applied > 0) {
            count++;
            MsLimitTypeExpGet(target_id, BTL_MODE_VICTIM, 1);
            if (target->params.overdriveMode == BTL_MODE_VICTIM) {
                MsLimitUp(target_id, target, 0x10);
            }
        }
        if (hitMode & 1) {
            count++;
            MsLimitTypeExpGet(target_id, BTL_MODE_DANCER, 1);
            if (target->params.overdriveMode == BTL_MODE_DANCER) {
                MsLimitUp(target_id, target, 0x10);
            }
        }
        if (hitMode & 2) {
            count++;
            MsLimitTypeExpGet(target_id, BTL_MODE_ROOK, 1);
            if (target->params.overdriveMode == BTL_MODE_ROOK) {
                MsLimitUp(target_id, target, 10);
            }
        }
    } else if (source_kind == 0 && target_kind == 1) {
        if (applied > 0) {
            count++;
            MsLimitTypeExpGet(source_id, BTL_MODE_TACTICIAN, 0);
            if (source->params.overdriveMode == BTL_MODE_TACTICIAN) {
                MsLimitUp(source_id, source, 0x10);
            }
        }
    }
    return count;
}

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
                MsLimitTypeExpGet(id, BTL_MODE_AVENGER, 0);
                if (chr->params.overdriveMode == BTL_MODE_AVENGER)
                {
                    MsLimitUp(id, chr, 0x1E);
                }
            }
            id += 1;
        } while (id < BTL_MAIN_PARTY);
    }
    else if ((source_kind == 0) && (target_kind == 1))
    {
        MsLimitTypeExpGet(source_id, BTL_MODE_SLAYER, 0);
        if (source->params.overdriveMode == BTL_MODE_SLAYER)
        {
            MsLimitUp(source_id, source, 0x14);
        }
        value = target->params.maxHp;
        if (((source->params.expectedDamage * 0x14) < value) || (value >= 0x2710))
        {
            MsLimitTypeExpGet(source_id, BTL_MODE_HERO, 0);
        }
        if (source->params.overdriveMode == BTL_MODE_HERO)
        {
            u32 maxHp = target->params.maxHp;

            if (source->params.expectedDamage * 3U < maxHp)
            {
                MsLimitUp(source_id, source, 0x14);
            }
        }
    }
    return count;
}

int MsLimitTypeTurnCheck(int id, BtlChr *c) {
#ifdef FFX_BTL_EARLY
    enum { turnGain = 4, weakLevel = 2, weakGain = 16 };
#else
    enum { turnGain = 3, weakLevel = 1, weakGain = 5 };
#endif
    int count = 0;
    int n;
    int i;
    BtlChr *t;

    if (id >= 0 && id < BTL_MAIN_PARTY) {
        count = 1;
        MsLimitTypeExpGet(id, BTL_MODE_ALLY, 0);
        if (c->params.overdriveMode == BTL_MODE_ALLY) {
            MsLimitUp(id, c, turnGain);
        }
        if (MsCalcWeakLevel(c->params.currentHp, c->params.maxHp) >= weakLevel) {
            count = 2;
            MsLimitTypeExpGet(id, BTL_MODE_DAREDEVIL, 0);
            if (c->params.overdriveMode == BTL_MODE_DAREDEVIL) {
                MsLimitUp(id, c, weakGain);
            }
        }
        n = 0;
        for (i = 0; i < BTL_PLAYER_SLOTS; i++) {
            if (i != id) {
                t = MsGetChr(i);
                if (t->participation.bytes.active != 0 && t->actionOn != 0 && t->condition.bytes.death == 0 && t->condition.bytes.stone == 0) {
                    n++;
                }
            }
        }
        if (n == 0) {
            count++;
            MsLimitTypeExpGet(id, BTL_MODE_LONER, 0);
            if (c->params.overdriveMode == BTL_MODE_LONER) {
                MsLimitUp(id, c, 0x10);
            }
        }
        if (((c->params.statusFlags >> BTL_ST_ZOMBIE) & 1) || ((c->params.statusFlags >> BTL_ST_POISON) & 1) || ((c->params.statusFlags >> BTL_ST_CONFUSE) & 1) ||
            c->params.statusTurns[BTL_SLEEP] != 0 || c->params.statusTurns[BTL_SILENCE] != 0 || c->params.statusTurns[BTL_DARKNESS] != 0 || c->params.statusTurns[BTL_SLOW] != 0 || ((c->params.statusFlags2 >> BTL_ST2_DOOM) & 1)) {
            count++;
            MsLimitTypeExpGet(id, BTL_MODE_SUFFERER, 0);
            if (c->params.overdriveMode == BTL_MODE_SUFFERER) {
                MsLimitUp(id, c, 0x10);
            }
        }
    }
    return count;
}

int MsLimitTypeEscapeCheck(int id, BtlChr *c)
{
    MsLimitTypeExpGet(id, BTL_MODE_COWARD, 0);
    if (c->params.overdriveMode == BTL_MODE_COWARD) {
        MsLimitUp(id, c, 0xA);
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
            MsLimitTypeExpGet(i, BTL_MODE_VICTOR, 0);
            if (chr->params.overdriveMode == BTL_MODE_VICTOR)
            {
                MsLimitUp(i, chr, 0x14);
            }
        }
        i += 1;
    } while (i < BTL_MAIN_PARTY);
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
                if (cmd == BTL_CMD_GRAND_SUMMON) {
                    flag = 1;
                }
            }
        }
    }
    if (chr->params.useOverdriveAll != 0) {
        chr->params.useOverdriveAll = 0;
        chr->params.useOverdrive = chr->params.maxOverdrive;
    }
    btl.summonLimit = flag;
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

int MsEffectLimitStart(int character, int unused) {
    u8 id = character;
    BtlChr *c = MsGetChr(id);
    BattleActionData *t;
    int k;

    c->limitSetPending = 1;
    c->f9E5 = 0;
    k = c->currentCommandId;
    t = MsGetCommand(id, 0, -1, 0, &k);
    switch (id) {
    case BTL_TIDUS:
        TOBtlInitTidusLimitWindow();
        TOBtlOpenTidusLimitWindow(t->overdriveKind);
        break;
    case BTL_AURON:
        TOBtlInitAuronLimitWindow();
        TOBtlOpenAuronLimitWindow(t->overdriveKind);
        break;
    case BTL_LULU:
        TOBtlInitLuluLimitWindow();
        TOBtlOpenLuluLimitWindow(k);
        break;
    }
    MsAtelRequestMagicCamera(0, id, 0, 0x87, 0xFFFF, 0, 1, 0, 0);
    return 0;
}

int MsEffectLimitSync(int character)
{
    u8 id = character;
    int r = -1;

    if (MsGetChr(id)->limitSetPending == 0) {
        r = 0;
    }
    return r;
}

int MsEffectLimitCheck(int character, BtlChr *c) {
    u8 id = character;
    int r = EFFECT_STATE_START;
    int sel = 0;
    int k = c->currentCommandId;
    BattleActionData *t = MsGetCommand(id, 0, -1, 0, &k);
    switch (t->overdriveKind) {
    case BTL_OD_SPIRAL_CUT:
    case BTL_OD_SLICE_AND_DICE:
    case BTL_OD_ENERGY_RAIN:
        sel = t->overdriveKind;
        r = EFFECT_STATE_WAIT_LIMIT;
        break;
    case BTL_OD_FURY:
        r = EFFECT_STATE_WAIT_LIMIT;
        sel = BTL_OD_FURY;
        break;
    }
    if (sel != 0) {
        g_BtlLimitFade = 0;
        MsEffectLimitStart(id, 0);
    }
    return r;
}

int MsMenuLimitSet(int id, BtlChr *chr, int flag, int unused);

s32 MsMenuLimitSetRequest(s32 character, s32 result, float bonus, float base) {
    s32 id = character & 0xFF;
    BtlChr *c = MsGetChr(id);
    s32 r = 0;

    if (c->limitSetPending != 0) {
        c->limitBonusBase = base;
        c->limitSetPending = 0;
        c->limitInputResult = result;
        r = 1;
        c->limitBonusValue = bonus;
        MsMenuLimitSet(id, c, result, bonus);
        MsAtelRequestMagicCamera(0, id, 0, 0x88, 0xFFFF, 0, 1, 0, 0);
    }
    return r;
}

extern u8 *MsGetTargetRandomList(int, int *, int);

/* Rebuild the pending hits after the input window closes. Fury supplies
 * a cast count. Tidus and Auron supply a success flag. */
int MsMenuLimitSet(int id, BtlChr *chr, int flag, int unused)
{
    s8 hits[BTL_CHR_MAX];
    int damage[3];
    BtlDamageSlot *recs[BTL_CHR_MAX];
    int cmd;
    int sub_cmd_id;
    int out1;
    int out2;
    int total;
    int i;
    int j;
    int n = 0;
    int sub;
    int kind;
    int diff;
    int mask;
    u8 *list;
    BattleCommand *command;
    BattleActionData *t;
    BattleActionData *u;
    BtlDamageSlot *special;
    BtlDamageSlot *slot;
    BtlChr *c;

    command = MsGetChrCommand(id);
    sub = command->actionIndex;
    special = 0;
    cmd = chr->currentCommandId;
    t = MsGetCommand(id, 0, -1, 0, &cmd);
    kind = t->overdriveKind;
    for (i = 0; i < BTL_CHR_MAX; i++) {
        c = MsGetChr(i);
        hits[i] = 0;
        recs[i] = 0;
        for (j = 0; j < 2; j++) {
            slot = &c->damage[j];
            if (slot->id == id && slot->sub == sub) {
                recs[i] = slot;
                n++;
                if (!(slot->flags & 4)) {
                    hits[i] = slot->count - slot->first;
                } else {
                    special = slot;
                    slot->count = 0;
                }
                break;
            }
        }
    }
    if (id == BTL_TIDUS || id == BTL_AURON) {
        chr->limitBonusOn = 1;
    }
    diff = 0;
    u = 0;
    switch (kind) {
    case BTL_OD_SLICE_AND_DICE:
        if (flag == 0) {
            sub_cmd_id = BTL_CMD_SLICE_AND_DICE_FAILED;
            u = MsGetCommand(id, 0, -1, 0, &sub_cmd_id);
            diff = t->hitCount - u->hitCount;
        }
        break;
#if !defined(FFX_BTL_LEGACY)
    case BTL_OD_TORNADO:
        if (flag == 0) {
            sub_cmd_id = BTL_CMD_TORNADO_FAILED;
            u = MsGetCommand(id, 0, -1, 0, &sub_cmd_id);
            diff = t->hitCount - u->hitCount;
        }
        break;
#endif
    case BTL_OD_FURY:
        u = t;
        if (flag <= 0) {
            flag = 1;
        }
        diff = u->hitCount - flag;
        if (diff < 0) {
            diff = 0;
        }
        break;
    }
    if (diff != 0) {
        if (u != 0 && !((u->flags >> 15) & 1)) {
            for (j = 0; j < BTL_CHR_MAX; j++) {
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
                int max = 0;

                for (j = 0; j < BTL_CHR_MAX; j++) {
                    if (max < hits[j]) {
                        max = (u8)hits[j];
                    }
                }
                if (max != 0) {
                    int k;
                    int num = 0;
                    /* Comparing directly with max shortens this loop by 8 bytes on PAL. */
                    s64 most = max;

                    for (j = 0; j < BTL_CHR_MAX; j++) {
                        if (hits[j] == most) {
                            num++;
                        }
                    }
                    k = brnd(16) % num;
                    num = 0;
                    for (j = 0; j < BTL_CHR_MAX; j++) {
                        if (hits[j] == max) {
                            num++;
                            if (num > k) {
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
    t = 0;
    for (i = 0; i < BTL_CHR_MAX; i++) {
        slot = recs[i];
        if (slot != 0 && hits[i] > 0) {
            int mode;

            mask |= 1 << i;
            c = MsGetChr(i);
            sub_cmd_id = 0;
            mode = 0;
            switch (kind) {
            case BTL_OD_SPIRAL_CUT:
                if (flag != 0) {
                    sub_cmd_id = BTL_CMD_SPIRAL_CUT;
                    mode = 1;
                } else {
                    sub_cmd_id = BTL_CMD_SPIRAL_CUT_FAILED;
                }
                break;
            case BTL_OD_SLICE_AND_DICE:
                if (flag != 0) {
                    sub_cmd_id = BTL_CMD_SLICE_AND_DICE;
                    mode = 1;
                } else {
                    sub_cmd_id = BTL_CMD_SLICE_AND_DICE_FAILED;
                }
                break;
            case BTL_OD_ENERGY_RAIN:
                if (flag != 0) {
                    sub_cmd_id = BTL_CMD_ENERGY_RAIN;
                    mode = 1;
                } else {
                    sub_cmd_id = BTL_CMD_ENERGY_RAIN_FAILED;
                }
                break;
            case BTL_OD_BLITZ_ACE:
                if (flag != 0) {
                    sub_cmd_id = BTL_CMD_BLITZ_ACE_FINISH;
                    mode = 1;
                } else {
                    hits[i] = 0;
                    slot->count = slot->first;
                }
                break;
            case BTL_OD_SHOOTING_STAR:
                if (flag != 0) {
                    if (slot->statusChanges != 0) {
                        sub_cmd_id = BTL_CMD_SHOOTING_STAR;
                        mode = 1;
                    } else {
                        sub_cmd_id = BTL_CMD_SHOOTING_STAR_ALT;
                        mode = 2;
                    }
                } else {
                    sub_cmd_id = BTL_CMD_SHOOTING_STAR_FAILED;
                }
                break;
            case BTL_OD_DRAGON_FANG:
                if (flag != 0) {
                    if (slot->statusChanges != 0) {
                        sub_cmd_id = BTL_CMD_DRAGON_FANG;
                        mode = 1;
                    } else {
                        sub_cmd_id = BTL_CMD_DRAGON_FANG_ALT;
                        mode = 2;
                    }
                } else {
                    sub_cmd_id = BTL_CMD_DRAGON_FANG_FAILED;
                }
                break;
            case BTL_OD_BANISHING_BLADE:
                if (flag != 0) {
                    if (slot->statusChanges != 0) {
                        sub_cmd_id = BTL_CMD_BANISHING_BLADE;
                        mode = 1;
                    } else {
                        sub_cmd_id = BTL_CMD_BANISHING_BLADE_ALT;
                        mode = 2;
                    }
                } else {
                    sub_cmd_id = BTL_CMD_BANISHING_BLADE_FAILED;
                }
                break;
            case BTL_OD_TORNADO:
                if (flag != 0) {
                    if (slot->statusChanges != 0) {
                        sub_cmd_id = BTL_CMD_TORNADO;
                        mode = 1;
                    } else {
                        sub_cmd_id = BTL_CMD_TORNADO_ALT;
                        mode = 2;
                    }
                } else {
                    sub_cmd_id = BTL_CMD_TORNADO_FAILED;
                }
                break;
            case BTL_OD_FURY:
                sub_cmd_id = cmd;
                break;
            }
            slot->limitMode = mode;
            if (sub_cmd_id != 0) {
                slot->first = 0;
                t = MsGetCommand(id, 0, -1, 0, &sub_cmd_id);
                MsCalcDamage(id, chr, i, c, t, sub_cmd_id, slot, 0, &out1, &out2, hits[i]);
            }
        }
    }
    chr->targets = mask;
    if (sub < command->actionCount) {
        command->actions[sub].targets = mask;
    }
    chr->limitBonusOn = 0;
    if (special != 0 && t != 0) {
        for (i = 0; i < BTL_CHR_MAX; i++) {
            hits[i] = 0;
        }
        list = MsGetTargetRandomList(id, &total, 1);
        btl.effects.bytes.randomTargetCount = total;
        for (i = 0; i < total; i++) {
            int k = list[i];

            slot = recs[k];
            for (j = 0; j < 3; j++) {
                damage[j] = -slot->ent[hits[k]].value[j];
            }
            MsCalcDrainResult(id, chr, t, special, damage, 0);
            hits[k]++;
        }
    }
    return n;
}

#ifdef FFX_TARGET_SEP28
extern char g_MsRikkuPrepareReadFmt[], g_MsRikkuPrepareReadEnd[];
#endif

/* Group 13 file 32 is loaded on demand into a fixed EE buffer. */
enum {
    MIX_TABLE_GROUP = 13,
    MIX_TABLE_FILE = 32,
    MIX_TABLE_ADDR = 0x01ef0000
};

void MsRikkuLimitReadDone(CdReadRequest *req)
{
    MsGetChr(req->user.character.id)->readPending = 0;
#ifdef FFX_TARGET_SEP28
    printf(g_MsRikkuPrepareReadEnd);
#endif
}

int MsCheckRikkuLimit(int id, BtlChr *c, BattleCommand *e) {
    CdReadArgs arg;
    int tmp;
    int r = 0;
    MsGetCommand(id, 0, -1, &e->actions[e->actionIndex], &tmp);
    if (tmp == BTL_CMD_MIX) {
#ifdef FFX_TARGET_SEP28
        int size;
#endif
        r = 1;
        msSetEndDir(c);
        arg.key = id;
        e->cueState = BTL_CUE_MIX;
        c->readPending = 1;
        c->params.usingOverdrive = 1;
        GetCD()->selectGroup(MIX_TABLE_GROUP);
#ifdef FFX_TARGET_SEP28
        size = GetCD()->fileSize(MIX_TABLE_FILE);
#else
        GetCD()->fileSize(MIX_TABLE_FILE);
#endif
        GetCD()->readFile(MIX_TABLE_FILE, (void *)MIX_TABLE_ADDR, MsRikkuLimitReadDone, &arg);
#ifdef FFX_TARGET_SEP28
        printf(g_MsRikkuPrepareReadFmt, size);
#endif
    }
    return r;
}

int MsSetRikkuLimit(int id, BtlChr *c, BattleCommand *e)
{
    BattleAction *act;
    int items[2];
    int n;
    int i;
    int j;
    int cmd;
    int targets;
    int ret;
    int item;

    if (c->readPending != 0) {
        ret = 1;
    } else if (c->params.mixResolved != 0) {
        ret = c->mixMotion != 0;
    } else {
        items[0] = 0xFF;
        items[1] = 0xFF;
        n = 0;
        for (i = 0; i < e->actionCount; i++) {
            act = &e->actions[i];
            for (j = 0; j < 2; j++) {
                item = act->commandIds[j];

                if (item != SLOT_EMPTY && item != BTL_CMD_MIX && item != BTL_CMD_ITEM && n < 2) {
                    items[n++] = item;
                }
            }
        }
        if (n < 2) {
            MsSaveItemUse(items[0], -1);
            cmd = items[0];
        } else {
            MsSaveItemUse(items[0], -1);
            MsSaveItemUse(items[1], -1);
            items[0] &= TABLE_ROW_MASK;
            if (items[0] < 0) {
                items[0] = 0;
            }
            items[1] &= TABLE_ROW_MASK;
            if (items[1] < 0) {
                items[1] = 0;
            }
            if (items[0] > items[1]) {
                item = items[0];
                i = items[1];
                items[0] = i;
                items[1] = item;
            }
            /* The larger item selects a row, the smaller selects its column. */
            cmd = ((MixCommandRow *)MsGetExcelData(items[1], (ExcelTable *)MIX_TABLE_ADDR, 0))->commandIds[items[0]];
        }
        act = e->actions;
        e->actionCount = 1;
        act->commandIds[0] = cmd;
        act->commandIds[1] = 0xFF;
        targets = MsGetCommandTarget(id, cmd, -1, 1);
        act->targets = targets;
        MsSetTargetDir(id, targets);
        if (targets != 0 && n >= 2) {
            MsSetSaveCommand(id, cmd, 1);
        }
        c->params.mixResolved = 1;
        ret = targets == 0;
    }
    return ret;
}

void MsCheckLimitUp(int unused, BtlChr *c)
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
    for (i = 0; i < BTL_MAIN_PARTY; i++) {
        u8 k = g_BtlParty[i];
        if (k != 0xFF && k != id) {
            BtlChr *t = MsGetChr(k);
            t->targets = c->targets;
            t->magicLevel = c->magicLevel;
            t->params.usingOverdrive = c->params.usingOverdrive;
            t->params.useMp = c->params.useMp;
            t->params.useOverdrive = c->params.useOverdrive;
            t->params.ctb = MsGetNextCTB(t, c->commandCtbCost, t->params.statusTurns[BTL_HASTE], t->params.statusTurns[BTL_SLOW]);
        }
    }
}

extern u16 g_ReelCommands[];
#if defined(FFX_TARGET_OPM) || defined(FFX_TARGET_SEP28)
extern char g_MsReelResultFmt[];
#endif
int MsGetReelResultKind(u8 *symbols, s32 *out_value);
void *MsGetReelEntry(u32 i);

void MsSetReelResult(int id, u8 *reels, float bonus, float base)
{
    u8 *hit_list;
    u8 ids[0x20];
    BtlDamageSlot *ptrs[0x20];
    s32 cnt;
    s32 cmd_id;
    s32 out1;
    s32 out2;
    int res;
    int n = 0;
    int i;
    int j;
    int hit_idx;
    u8 *symbols;
    BtlChr *chr;
    u8 cmd_idx;
    BtlDamageSlot *slot;
    BattleActionData *cmd;
    BattleReelEntry *rec;

    id = (u8)id;
    chr = MsGetChr(id);
#ifndef FFX_BTL_LEGACY
    if (id == BTL_WAKKA) {
        chr->limitBonusValue = bonus;
        chr->limitBonusOn = 1;
        chr->limitBonusBase = base;
    }
#endif
    cmd_idx = MsGetChrCommand(id)->actionIndex;
    for (i = 0; i < BTL_CHR_MAX; i++) {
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
        rec = MsGetReelEntry(i);
        symbols = reels + i * 3;
        res = MsGetReelResultKind(symbols, &cnt);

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
        rec->result = res;
        rec->hitCount = cnt;
        rec->commandId = cmd_id;
#if defined(FFX_TARGET_OPM) || defined(FFX_TARGET_SEP28)
        printf(g_MsReelResultFmt, i, symbols[0], symbols[1], symbols[2], res, cnt, cmd_id);
#endif
    }
    for (j = 0; j < n; j++) {
        slot = ptrs[j];
        slot->first = 0;
    }
#ifndef FFX_BTL_LEGACY
    chr->limitBonusOn = 0;
#endif
}

int MsRestartMagicCamera(int character)
{
    u8 id = character;
    return MsAtelRequestMagicCamera(0, id, 0, 0x88, 0xFFFF, 0, 1, 0, 0);
}

u8 *MsGetTargetListWakka(int character, int *hitCount, int reel, int *result) {
    u8 id = character;
    u8 *r = 0;
    BtlChr *c;
    u8 *src;
    BattleReelEntry *e;
    int off;
    int i;

    if (MsBtlChrNumCheck(id)) {
        c = MsGetChr(id);
        off = i = 0;
        src = c->hitTargets;
        r = c->targetList;
        for (; i < reel; i++) {
            e = MsGetReelEntry(i);
            off += e->hitCount;
        }
        e = MsGetReelEntry(i);
        if (hitCount != 0) {
            *hitCount = e->hitCount;
        }
        if (result != 0) {
            *result = e->result;
        }
        for (i = 0; i < e->hitCount; i++) {
            r[i] = src[off + i];
        }
        for (; i < BTL_CHR_MAX; i++) {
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

int MsCountSlotsOf(u8 *p, int value)
{
    int n = 0;
    int i;

    for (i = 0; i < 3; i++) {
        if (p[i] == value) {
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

int MsGetChrReelKind(int character)
{
    u8 id = character;
    int r = 0;

    if (MsBtlChrNumCheck(id)) {
        switch (MsGetChr(id)->currentCommandId) {
        case BTL_CMD_ELEMENT_REELS:
            r = 0;
            break;
        case BTL_CMD_ATTACK_REELS:
            r = 1;
            break;
        case BTL_CMD_STATUS_REELS:
            r = 2;
            break;
        case BTL_CMD_AUROCHS_REELS:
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
            for (i = 0; i < BTL_CHR_MAX; i++) {
                if (((mask >> i) & 1) && id != i) {
                    t = i;
                    r++;
                }
            }
            if (r == 1) {
                c->headTargetId = t;
                c->headTargetDelay = 5;
            } else {
                c->headTargetId = 0xFF;
                c->headTargetDelay = 5;
            }
        }
    }
    return r;
}

s32 msResetHeadTarget(BtlChr *c) {
    s32 r = 0;

    if (c->headTargetId != 0xFF) {
        r = 1;
        c->headTargetId = 0xFF;
        if (c->condition.bytes.stone != 0) {
            Chr *chr = c->chr;

            c->headTargetDelay = 0;
            if (chr != 0) {
                Ch_NeckSetRot(chr, 0, 0);
                Ch_NeckSetEnable(chr, 0);
            }
        } else {
            c->headTargetDelay = 1;
        }
    }
    return r;
}

#ifndef FFX_PARTIAL_EE
/* MsLimitTidusLearn compares the use counter against the threshold
 * at the same index as the overdrive command. */
u16 g_TidusLimits[4] PAL_DATA("btl_tidus_limits") = {
    BTL_CMD_SPIRAL_CUT, BTL_CMD_SLICE_AND_DICE, BTL_CMD_ENERGY_RAIN, BTL_CMD_BLITZ_ACE,
};
s32 g_TidusLimitNeeds[4] PAL_DATA("btl_tidus_limit_needs") = { 0, 10, 30, 80 };

/* MsSetReelResult uses the one-based result of MsGetReelResultKind.
 * The first seven pairs correspond to two or three matching symbols. */
u16 g_ReelCommands[17] PAL_DATA("btl_reel_commands") = {
    0x30ef, 0x30f0, 0x30f1, 0x30f2, 0x30f3, 0x30f4, 0x30f5, 0x30f6,
    0x30f7, 0x30f8, 0x30f9, 0x30fa, 0x30fb, 0x30fc, 0x30fd, 0x30fe,
    0x312e,
};
#endif
