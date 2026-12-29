/* tu_188 0x1ba7d0-0x1bb380: low; ~Ms (config/tu_map.tsv) */
/* Computes the battle values of a party member or aeon: saved stats plus bonuses, then the elements, status attacks,
 * resistances and automatic states of the abilities on the weapon and armor. It also predicts the next 32 turns from
 * the CTB counters, Haste and Slow and the command being chosen, for the turn order window in to_btl_ctb.c. The rest
 * are getters for name, HP, MP, stats and type (aeon, monster). */
#include "common.h"
#include "ffx/battle_misc_ext.h"
#include "ffx/yi_snd_req.h"
#include "ffx/battle_core_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"

enum {
    UNARMED_ATTACK_POWER = 16,
    EQUIPMENT_STATUS_CAP = 0xFE, /* Leave 0xFF for unconditional status effects. */
    AUTO_ABILITY_INDEX_MASK = 0xFFF,
    AUTO_ABILITY_CONDITIONAL = 1
};

/* The weapon supplies the formula. Both pieces contribute passive abilities. */
void MsSetRamChrParam(int chr_id)
{
    SaveEquipment *equipment[2];
    BtlChr *chr = MsGetChr(chr_id);
    BattleChrParams *params = &chr->params;
    PartySlot *saved = &g_SavePartySlots[chr_id];
    int i, j, k;

    params->maxHp = saved->maxHp;
    params->maxMp = saved->maxMp;
    params->baseMaxHp = saved->maxHp;
    params->baseMaxMp = saved->maxMp;
    params->strength = MsCheckRange(saved->stats[0] + params->statBonuses[0], 1, 0xFF);
    params->defense = MsCheckRange(saved->stats[1] + params->statBonuses[1], 1, 0xFF);
    params->magic = MsCheckRange(saved->stats[2] + params->statBonuses[2], 1, 0xFF);
    params->magicDefense = MsCheckRange(saved->stats[3] + params->statBonuses[3], 1, 0xFF);
    params->agility = MsCheckRange(saved->stats[4] + params->statBonuses[4], 1, 0xFF);
    params->luck = MsCheckRange(saved->stats[5] + params->statBonuses[5], 1, 0xFF);
    params->evasion = MsCheckRange(saved->stats[6] + params->statBonuses[6], 0, 0xFF);
    params->accuracy = MsCheckRange(saved->stats[7] + params->statBonuses[7], 1, 0xFF);
    params->equipmentIds[0] = saved->weapon;
    params->equipmentIds[1] = saved->armor;

    for (i = 0; i < 2; i++) {
        equipment[i] = MsGetSaveWeapon(chr->params.equipmentIds[i], 0);
    }

    params->damageFormula = BTL_FORMULA_PHYSICAL;
    params->attackPower = UNARMED_ATTACK_POWER;
    params->critBonus = 0;
    params->attackElements = 0;
    params->elementAbsorb = 0;
    params->elementNull = 0;
    params->elementResist = 0;
    params->elementWeak = 0;
    for (i = 0; i < BTL_STATUS_RATE_COUNT; i++) {
        params->attackStatus.rate[i] = 0;
    }
    for (i = 0; i < BTL_TIMED_COUNT; i++) {
        params->attackStatus.turns[i] = 0;
    }
    params->attackStatusFlags = 0;
    params->hasConditionalAuto = 0;
    params->autoStatus.flags = 0;
    params->autoStatus.timed = 0;
    params->autoStatus.flags2 = 0;
    params->baseAutoStatus.flags = 0;
    params->baseAutoStatus.timed = 0;
    params->baseAutoStatus.flags2 = 0;
    params->extraAutoStatus.flags = 0;
    params->extraAutoStatus.timed = 0;
    params->extraAutoStatus.flags2 = 0;
    for (i = 0; i < BTL_STATUS_RATE_COUNT; i++) {
        params->statusResist[i] = 0;
    }
    params->extraStatusResist = 0;
    for (i = 0; i < 3; i++) {
        params->abilityFlags[i] = 0;
    }

    for (i = 0; i < 2; i++) {
        if (equipment[i] != 0) {
            if (i == 0) {
                params->damageFormula = equipment[0]->damageFormula;
                params->attackPower = equipment[0]->attackPower;
            }
            params->critBonus += equipment[i]->critBonus;
            for (j = 0; j < 4; j++) {
                u16 abilityId = equipment[i]->abilities[j];
                if (abilityId != 0 && abilityId != 0xFF) {
                    BattleAutoAbility *ability = MsGetExcelData(abilityId & AUTO_ABILITY_INDEX_MASK, btl.autoAbilityTable, 0);
                    params->attackElements |= ability->attackElements;
                    params->elementAbsorb |= ability->elements[0];
                    params->elementNull |= ability->elements[1];
                    params->elementResist |= ability->elements[2];
                    params->elementWeak |= ability->elements[3];
                    for (k = 0; k < BTL_STATUS_RATE_COUNT; k++) {
                        params->attackStatus.rate[k] = MsCheckRange(
                            params->attackStatus.rate[k] + ability->attackStatus.rate[k], 0, EQUIPMENT_STATUS_CAP);
                    }
                    for (k = 0; k < BTL_TIMED_COUNT; k++) {
                        params->attackStatus.turns[k] = MsCheckRange(
                            params->attackStatus.turns[k] + ability->attackStatus.turns[k], 0, EQUIPMENT_STATUS_CAP);
                    }
                    params->attackStatusFlags |= ability->attackStatusFlags;
                    if (ability->flags & AUTO_ABILITY_CONDITIONAL) {
                        params->hasConditionalAuto = 1;
                        params->extraAutoStatus.flags |= ability->autoStatus.flags;
                        params->extraAutoStatus.timed |= ability->autoStatus.timed;
                        params->extraAutoStatus.flags2 |= ability->autoStatus.flags2;
                    } else {
                        params->baseAutoStatus.flags |= ability->autoStatus.flags;
                        params->baseAutoStatus.timed |= ability->autoStatus.timed;
                        params->baseAutoStatus.flags2 |= ability->autoStatus.flags2;
                    }
                    for (k = 0; k < BTL_STATUS_RATE_COUNT; k++) {
                        params->statusResist[k] = MsCheckRange(params->statusResist[k] + ability->statusResist[k], 0, 0xFF);
                    }
                    params->extraStatusResist |= ability->resistFlags;
                    for (k = 0; k < 3; k++) {
                        params->abilityFlags[k] |= ability->abilityFlags[k];
                    }
                }
            }
        }
    }

    MsLimitStatusProcess(chr_id, chr, -1);
    params->currentHp = MsCheckRange(params->currentHp, 0, params->maxHp);
    params->currentMp = MsCheckRange(params->currentMp, 0, params->maxMp);
}

void MsSetCTBlistEntry(int slot, int id, const s32 *ctb) {
    btl.turnOrder[slot].id = id;
    btl.turnOrder[slot].value = (u16)ctb[id];
}

/* Only finite Haste and Slow durations tick down in the preview. */
void MsAdvanceCTBlistChr(int id, int rank, s32 *ctb, u8 *hasteTurns, u8 *slowTurns) {
    BtlChr *c = MsGetChr(id);
    ctb[id] += MsGetNextCTB(c, rank, hasteTurns[id], slowTurns[id]);
    if ((u8)(hasteTurns[id] - 1) < BTL_STATUS_TURNS_MAX) {
        hasteTurns[id]--;
    }
    if ((u8)(slowTurns[id] - 1) < BTL_STATUS_TURNS_MAX) {
        slowTurns[id]--;
    }
}

extern u8 *MsOrderCalc(s32 *);
extern BattleCommand g_MsBtlPreviewCommand; /* btl.previewCommand */
extern CtbListEntry g_BtlCtbList[BTL_CTB_LIST_SIZE]; /* btl.turnOrder */

/* Preview the selected action first, then resolve each group of tied actors together. */
CtbListEntry *MsGetCTBlist(s32 *out_cnt)
{
    s32 ctb[BTL_CTB_LIST_SIZE];
    u8 hasteTurns[BTL_CTB_LIST_SIZE];
    u8 slowTurns[BTL_CTB_LIST_SIZE];
    s32 order_cnt;
    int act_id = -1;
    int ord_idx;
    int cost = BTL_CTB_DEFAULT_RANK;
    u8 *ord_list;
    int slot;
    GameState *gs = &btl;

    if (gs->hasPreviewCommand != 0) {
        act_id = gs->previewCommand.id;
        cost = MsCalcCostCTB(&gs->previewCommand);
    }

    for (slot = 0; slot < BTL_CHR_MAX; slot++) {
        BtlChr *c = MsGetChr(slot);
        hasteTurns[slot] = c->params.statusTurns[BTL_HASTE];
        slowTurns[slot] = c->params.statusTurns[BTL_SLOW];
        if (c->participation.bytes.active != 0 && c->ctbListOn != 0 && c->condition.bytes.death == 0 && !((c->params.statusFlags >> BTL_ST_STONE) & 1)) {
            ctb[slot] = c->params.ctb;
        } else {
            ctb[slot] = -1;
        }
    }

    order_cnt = 0;
    ord_list = 0;
    ord_idx = 0;
    slot = 0;
    if (act_id >= 0 && ctb[act_id] >= 0) {
        MsSetCTBlistEntry(0, act_id, ctb);
        slot = 1;
        MsCalcDamageCTB(&g_MsBtlPreviewCommand, ctb, cost, hasteTurns, slowTurns);
        MsAdvanceCTBlistChr(act_id, cost, ctb, hasteTurns, slowTurns);
    }

    while (slot < BTL_CTB_LIST_SIZE) {
        if (order_cnt <= 0) {
            int min_val = -2;
            MsOrderInit();
            for (ord_idx = 0; ord_idx < BTL_CHR_MAX; ord_idx++) {
                if (ctb[ord_idx] >= 0) {
                    if (ctb[ord_idx] < min_val || min_val < 0) {
                        min_val = ctb[ord_idx];
                    }
                }
            }
            for (ord_idx = 0; ord_idx < BTL_CHR_MAX; ord_idx++) {
                if (ctb[ord_idx] == min_val) {
                    MsOrderRegist(ord_idx);
                }
            }
            ord_list = MsOrderCalc(&order_cnt);
            if (order_cnt <= 0) {
                break;
            }
            ord_idx = 0;
        }
        MsSetCTBlistEntry(slot, ord_list[ord_idx], ctb);
        slot++;
        MsAdvanceCTBlistChr(ord_list[ord_idx], BTL_CTB_DEFAULT_RANK, ctb, hasteTurns, slowTurns);
        ord_idx++;
        order_cnt--;
    }

    for (; slot < BTL_CTB_LIST_SIZE; slot++) {
        btl.turnOrder[slot].id = -1;
        btl.turnOrder[slot].value = 0;
    }
    if (out_cnt != 0) {
        *out_cnt = BTL_CTB_LIST_SIZE;
    }
    return g_BtlCtbList;
}

#ifndef FFX_BTL_EARLY
#ifdef FFX_BTL_US
int MsCheckRamChrNameConvert(int id) {
    if (FFXGetLang() == 0 && MsGetSaveConfigEnglish() == 0 && MsGetRamChrMonster(id) == 0) {
#else
int MsCheckRamChrNameConvert(BtlChr *c) {
    if (FFXGetLang() == 0 && MsGetSaveConfigEnglish() == 0 && c->nameConvertOn != 0) {
#endif
        return -1;
    }
    return 0;
}

#endif

void *MsGetRamChrName(int id) {
    BtlChr *c = MsGetChr(id);
#ifndef FFX_BTL_EARLY
#ifdef FFX_BTL_US
    if (MsCheckRamChrNameConvert(id) != 0) {
#else
    if (MsCheckRamChrNameConvert(c) != 0) {
#endif
        Atel_NameFromLang1(c->params.name, c->params.displayName);
        return c->params.displayName;
    }
#endif
    return c->params.name;
}

#ifdef FFX_BTL_US
int MsGetRamChrNameSize(int id) {
    return MsCheckRamChrNameConvert(id) ? sizeof(MsGetChr(id)->params.displayName) : BTL_NAME_SIZE;
}
#else
int MsGetRamChrNameSize(void) {
    return BTL_NAME_SIZE;
}
#endif

s32 MsGetRamChrHP(int id) {
    return MsGetChr(id)->params.currentHp;
}

s32 MsGetRamChrMP(int id) {
    return MsGetChr(id)->params.currentMp;
}

u8 MsGetRamChrStr(int id) {
    return MsGetChr(id)->params.strength;
}

u8 MsGetRamChrMag(int id) {
    return MsGetChr(id)->params.magic;
}

s32 MsGetRamChrHPmax(int id) {
    return MsGetChr(id)->params.maxHp;
}

s32 MsGetRamChrMPmax(int id) {
    return MsGetChr(id)->params.maxMp;
}

u8 MsGetRamChrCTBmax(int id) {
    return MsGetChr(id)->params.baseCtb;
}

int MsGetRamChrMan(int id) {
    return MsGetChr(id)->params.flags250 & 1;
}

int MsGetRamChrFemale(int id) {
    return (MsGetChr(id)->params.flags250 >> 1) & 1;
}

int MsGetRamChrSummon(int id) {
    return (MsGetChr(id)->params.flags250 >> 2) & 1;
}

int MsGetRamChrMegas(int id) {
    return (MsGetChr(id)->params.flags250 >> 3) & 1;
}

int MsGetRamChrMonster(int id) {
    /* Actor IDs are bytes, including values passed in sign-extended form. */
    return (u32)((u8)id - BTL_MON_TOP) < BTL_MON_COUNT;
}
