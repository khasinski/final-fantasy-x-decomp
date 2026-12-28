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

void MsSetRamChrParam(int chr_id)
{
    SaveEquipment *wpn[2];
    BtlChr *chr = MsGetChr(chr_id);
    BattleChrParams *sub = &chr->params;
    PartySlot *p = &g_SavePartySlots[chr_id];
    int i, j, k;

    sub->maxHp = p->maxHp;
    sub->maxMp = p->maxMp;
    sub->baseMaxHp = p->maxHp;
    sub->baseMaxMp = p->maxMp;
    sub->strength = MsCheckRange(p->stats[0] + sub->statBonuses[0], 1, 0xFF);
    sub->defense = MsCheckRange(p->stats[1] + sub->statBonuses[1], 1, 0xFF);
    sub->magic = MsCheckRange(p->stats[2] + sub->statBonuses[2], 1, 0xFF);
    sub->magicDefense = MsCheckRange(p->stats[3] + sub->statBonuses[3], 1, 0xFF);
    sub->agility = MsCheckRange(p->stats[4] + sub->statBonuses[4], 1, 0xFF);
    sub->luck = MsCheckRange(p->stats[5] + sub->statBonuses[5], 1, 0xFF);
    sub->evasion = MsCheckRange(p->stats[6] + sub->statBonuses[6], 0, 0xFF);
    sub->accuracy = MsCheckRange(p->stats[7] + sub->statBonuses[7], 1, 0xFF);
    sub->equipmentIds[0] = p->weapon;
    sub->equipmentIds[1] = p->armor;

    for (i = 0; i < 2; i++) {
        wpn[i] = MsGetSaveWeapon(chr->params.equipmentIds[i], 0);
    }

    sub->damageFormula = 1;
    sub->attackPower = 0x10;
    sub->critBonus = 0;
    sub->attackElements = 0;
    sub->elementAbsorb = 0;
    sub->elementNull = 0;
    sub->elementResist = 0;
    sub->elementWeak = 0;
    for (i = 0; i < 0x19; i++) {
        sub->attackStatus.rate[i] = 0;
    }
    for (i = 0; i < BTL_TIMED_COUNT; i++) {
        sub->attackStatus.turns[i] = 0;
    }
    sub->attackStatusFlags = 0;
    sub->hasConditionalAuto = 0;
    sub->autoStatus.flags = 0;
    sub->autoStatus.timed = 0;
    sub->autoStatus.flags2 = 0;
    sub->baseAutoStatus.flags = 0;
    sub->baseAutoStatus.timed = 0;
    sub->baseAutoStatus.flags2 = 0;
    sub->extraAutoStatus.flags = 0;
    sub->extraAutoStatus.timed = 0;
    sub->extraAutoStatus.flags2 = 0;
    for (i = 0; i < 0x19; i++) {
        sub->statusResist[i] = 0;
    }
    sub->extraStatusResist = 0;
    for (i = 0; i < 3; i++) {
        sub->abilityFlags[i] = 0;
    }

    for (i = 0; i < 2; i++) {
        if (wpn[i] != 0) {
            if (i == 0) {
                sub->damageFormula = wpn[0]->damageFormula;
                sub->attackPower = wpn[0]->attackPower;
            }
            sub->critBonus += wpn[i]->critBonus;
            for (j = 0; j < 4; j++) {
                u16 ab = wpn[i]->abilities[j];
                if (ab != 0 && ab != 0xFF) {
                    BattleAutoAbility *a = MsGetExcelData(ab & 0xFFF, btl.autoAbilityTable, 0);
                    sub->attackElements |= a->attackElements;
                    sub->elementAbsorb |= a->elements[0];
                    sub->elementNull |= a->elements[1];
                    sub->elementResist |= a->elements[2];
                    sub->elementWeak |= a->elements[3];
                    for (k = 0; k < 0x19; k++) {
                        sub->attackStatus.rate[k] = MsCheckRange(sub->attackStatus.rate[k] + a->attackStatus.rate[k], 0, 0xFE);
                    }
                    for (k = 0; k < BTL_TIMED_COUNT; k++) {
                        sub->attackStatus.turns[k] = MsCheckRange(sub->attackStatus.turns[k] + a->attackStatus.turns[k], 0, 0xFE);
                    }
                    sub->attackStatusFlags |= a->attackStatusFlags;
                    if (a->flags & 1) {
                        sub->hasConditionalAuto = 1;
                        sub->extraAutoStatus.flags |= a->autoStatus.flags;
                        sub->extraAutoStatus.timed |= a->autoStatus.timed;
                        sub->extraAutoStatus.flags2 |= a->autoStatus.flags2;
                    } else {
                        sub->baseAutoStatus.flags |= a->autoStatus.flags;
                        sub->baseAutoStatus.timed |= a->autoStatus.timed;
                        sub->baseAutoStatus.flags2 |= a->autoStatus.flags2;
                    }
                    for (k = 0; k < 0x19; k++) {
                        sub->statusResist[k] = MsCheckRange(sub->statusResist[k] + a->statusResist[k], 0, 0xFF);
                    }
                    sub->extraStatusResist |= a->resistFlags;
                    for (k = 0; k < 3; k++) {
                        sub->abilityFlags[k] |= a->abilityFlags[k];
                    }
                }
            }
        }
    }

    MsLimitStatusProcess(chr_id, chr, -1);
    sub->currentHp = MsCheckRange(sub->currentHp, 0, sub->maxHp);
    sub->currentMp = MsCheckRange(sub->currentMp, 0, sub->maxMp);
}

void MsSetCTBlistEntry(int slot, int id, const s32 *ctb) {
    btl.turnOrder[slot].id = id;
    btl.turnOrder[slot].value = (u16)ctb[id];
}

void MsAdvanceCTBlistChr(int id, int a1, s32 *a2, u8 *a3, u8 *a4) {
    BtlChr *c = MsGetChr(id);
    a2[id] += MsGetNextCTB(c, a1, a3[id], a4[id]);
    if ((u8)(a3[id] - 1) < 0xFD) {
        a3[id]--;
    }
    if ((u8)(a4[id] - 1) < 0xFD) {
        a4[id]--;
    }
}

extern u8 *MsOrderCalc(s32 *);
extern BattleCommand g_MsBtlPreviewCommand; /* btl.previewCommand */
extern CtbListEntry g_BtlCtbList[32]; /* btl.turnOrder */

CtbListEntry *MsGetCTBlist(s32 *out_cnt)
{
    s32 ctb[0x20];
    u8 spd[0x20];
    u8 slw[0x20];
    s32 order_cnt;
    int act_id = -1;
    int ord_idx;
    int cost = 3;
    u8 *ord_list;
    int i, slot;
    GameState *gs = &btl;

    if (gs->hasPreviewCommand != 0) {
        act_id = gs->previewCommand.id;
        cost = MsCalcCostCTB(&gs->previewCommand);
    }

    for (slot = 0; slot < 0x1F; slot++) {
        BtlChr *c = MsGetChr(slot);
        spd[slot] = c->params.statusTurns[BTL_HASTE];
        slw[slot] = c->params.statusTurns[BTL_SLOW];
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
        MsCalcDamageCTB(&g_MsBtlPreviewCommand, ctb, cost, spd, slw);
        MsAdvanceCTBlistChr(act_id, cost, ctb, spd, slw);
    }

    while (slot < 0x20) {
        if (order_cnt <= 0) {
            int min_val = -2;
            MsOrderInit();
            for (ord_idx = 0; ord_idx < 0x1F; ord_idx++) {
                if (ctb[ord_idx] >= 0) {
                    if (ctb[ord_idx] < min_val || min_val < 0) {
                        min_val = ctb[ord_idx];
                    }
                }
            }
            for (ord_idx = 0; ord_idx < 0x1F; ord_idx++) {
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
        MsAdvanceCTBlistChr(ord_list[ord_idx], 3, ctb, spd, slw);
        ord_idx++;
        order_cnt--;
    }

    for (; slot < 0x20; slot++) {
        btl.turnOrder[slot].id = -1;
        btl.turnOrder[slot].value = 0;
    }
    if (out_cnt != 0) {
        *out_cnt = 0x20;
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
    return MsCheckRamChrNameConvert(id) ? 40 : BTL_NAME_SIZE;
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
    return (u32)((u8)id - 0x14) < 8;
}
