/* tu_205 0x1dc7a0-0x1dd7b8: low; ~Ms (config/tu_map.tsv) */
/* Rewards of a battle and contents of treasure boxes, both collected in btlgetdata. For a defeated enemy it adds AP,
 * gil and item drops, or the bribe item, and rolls a new weapon or armor with random owner, slots and abilities. For
 * the field it reads the treasure table from disc and turns an entry into gil, an item, a key item or a piece of
 * equipment. */
#include "common.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/menu_aeon.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"
#include "ffx/battle_fx_ext.h"

#ifdef FFX_TARGET_SEP28
extern char g_MsRewardApFmt[];
extern char g_MsRewardGilFmt[];
extern char g_MsRewardOwnerFmt[];
extern char g_MsRewardGearFmt[];
extern char g_MsRewardFixedAbilityFmt[];
extern char g_MsRewardAbilityFmt[];
extern char g_MsRewardOverkillFmt[];
extern char g_MsRewardValueFmt[];
extern char g_MsRewardItemRateFmt[];
extern char g_MsRewardItemFmt[];
extern char g_MsRewardNoItemFmt[];
extern char g_MsRewardEquipRateFmt[];
#endif

#ifndef NULL
#define NULL ((void *)0)
#endif

int MsEffectSetMotionAlias(int id, int b)
{
    return MsEffectSetMotion(id, b);
}

int MsTestCheckMotion(int v)
{
    return MsEffectCheckMotion(v);
}

void MsBtlGetInit(void) {
    MsBtlGetClear(&btlgetdata, 7);
}

void MsBtlGetClear(BattleRewards *b, int n)
{
    int i;

    MsStructClear(b, sizeof(*b));
    for (i = 0; i < 8; i++) {
        b->equipmentIds[i] = (n << 12) + i;
    }
}

void MsBtlStartAP(void)
{
    int i;

    for (i = 0; i < 18; i++) {
        btlgetdata.currentAP[i] = btlgetdata.nextAP[i];
    }
}

void MsBtlGetTerm(void) {
    int i;
    for (i = 0; i < 18; i++) {
        BtlChr *c = MsGetChr(i);
        if (btlgetdata.participated[i] == 0 || c->condition.bytes.death != 0 || c->condition.bytes.stone != 0) {
            btlgetdata.nextAP[i] = btlgetdata.currentAP[i];
        }
        if (btlgetdata.present[i] != 0) {
            MsSaveAddInfoData(i, 0);
#ifdef FFX_TARGET_SEP28
            printf(g_MsRewardApFmt, i, btlgetdata.nextAP[i]);
#endif
        }
    }
#ifdef FFX_TARGET_SEP28
    printf(g_MsRewardGilFmt, btlgetdata.gil);
#endif
    for (i = 0; i < 8; i++) {
    }
    btlgetdata.valueC8 = 0;
}

void BattleRewards_AddItem(int id, int n, BattleRewards *s) {
    if (id != 0 && n > 0) {
        int cnt = s->itemCount;
        int i;
        for (i = 0; i < cnt; i++) {
            if (id == s->itemIds[i]) {
                s->quantities[i] = MsCheckRange(s->quantities[i] + n, 0, 99);
                return;
            }
        }
        if (cnt < 8) {
            s->itemIds[cnt] = id;
            s->quantities[cnt] = MsCheckRange(n, 0, 99);
            s->itemCount++;
        }
    }
}

int BattleRewards_NewGear(BattleRewards *rewards) {
    int n = rewards->equipmentCount;
    if (n < 8) {
        MsStructClear(&rewards->equipment[n], sizeof(SaveEquipment));
        rewards->equipmentCount++;
        return n;
    }
    return -1;
}

int MsGetAbilityGroup(int id)
{
    if (id != 0) {
        BattleAutoAbility *e = MsGetExcelData(id & 0xFFF, g_MsRomAbilityTable, 0);

        return e->group;
    }
    return -1;
}

int BattleRewards_AddGear(int chr_id, BtlItemSlot *tbl, BattleRewards *rewards)
{
    int n = BattleRewards_NewGear(rewards);

    if (n >= 0) {
        int joined = 0;
        int i;
        int owner;
        int rnd;
        int cnt;
        int r1;
        int r2;
        int num_abil;
        int slots;
        u16 a;
        SaveEquipment *r = &rewards->equipment[n];
        u16 *abil_base;
        u16 *abil_tbl;
        int is_ply;

        r->occupied = 1;
        r->flags = 0;
        i = 0;
        is_ply = chr_id < 7;
        abil_base = &tbl->equipmentAbilities[0][0][0];
        for (; i < 7; i++) {
            if (MsGetSavePlyJoined(i)) {
                joined++;
            }
        }
        if (is_ply) {
#ifdef FFX_BTL_EARLY
            joined++;
#else
            joined += 3;
#endif
            owner = chr_id;
        } else {
            owner = 0;
        }
        rnd = brnd(12) % joined;
        cnt = 0;
        for (i = 0; i < 7; i++) {
            if (MsGetSavePlyJoined(i)) {
                cnt++;
                if (cnt > rnd) {
                    owner = i;
                    break;
                }
            }
        }
#ifdef FFX_TARGET_SEP28
        printf(g_MsRewardOwnerFmt, owner, chr_id, cnt, joined);
#endif
        r->owner = owner;
        r->kind = brnd(12) & 1;
        r->equippedBy = 0xFF;
        r->damageFormula = tbl->equipmentDamageFormula;
        r->attackPower = tbl->equipmentAttackPower;
        r->critBonus = tbl->equipmentCritBonus;
        r1 = (brnd(12) & 7) + 1;
        r2 = (brnd(12) & 7) + 1;
        r->slots = MsCheckRange((tbl->slotRollBase + r1 - 5) / 4, 1, 4);
        num_abil = (tbl->abilityRollBase + r2 - 5) / 8;
        abil_tbl = abil_base + ((r->owner << 4) + (r->kind << 3));
#ifdef FFX_TARGET_SEP28
        printf(g_MsRewardGearFmt, r->owner, r->kind, r->damageFormula, r->attackPower, r->critBonus,
               r->slots, tbl->slotRollBase, r1, num_abil, tbl->abilityRollBase, r2);
#endif
        slots = 0;
        a = abil_tbl[0];
        if (slots < r->slots) {
            if (a != 0) {
#ifdef FFX_TARGET_SEP28
                printf(g_MsRewardFixedAbilityFmt, slots, a, MsGetAbilityGroup(a));
#endif
                r->abilities[0] = a;
                slots = 1;
            }
        }
        for (; num_abil > 0; num_abil--) {
            int idx;

            if (slots < r->slots) {
                idx = (brnd(13) % 7) + 1;
                a = abil_tbl[idx];
                if (a != 0) {
                    int g = MsGetAbilityGroup(a);

                    for (i = 0; i < slots; i++) {
                        if (MsGetAbilityGroup(r->abilities[i]) == g) {
                            a = 0;
                            break;
                        }
                    }
                    if (a != 0) {
#ifdef FFX_TARGET_SEP28
                        printf(g_MsRewardAbilityFmt, slots, a, idx, g);
#endif
                        r->abilities[slots++] = a;
                    }
                }
            } else {
                break;
            }
        }
        for (; slots < 4; slots++) {
            r->abilities[slots] = 0xFF;
        }
        r->nameId = MsWeaponNameNum(r);
        MsWeaponName(r->nameId, r->owner, 0, &r->model);
        return 0;
    }
    return -1;
}

void MsSetWeaponName(SaveEquipment *r)
{
    r->nameId = MsWeaponNameNum(r);
    MsWeaponName(r->nameId, r->owner, 0, &r->model);
}

int MsApUp(int idx, BtlChr *c, int v, int r) {
    if (c->condition.bytes.escaped == 0) {
        int add = 0;
        if (!((c->params.abilityFlags[1] >> BTL_AB1_NO_AP) & 1)) add = v;
        if (c->participation.bytes.active != 0 && c->condition.bytes.death == 0) {
            if ((c->params.abilityFlags[1] >> BTL_AB1_GILLIONAIRE) & 1) r = 2;
            if ((c->params.abilityFlags[1] >> BTL_AB1_TRIPLE_AP) & 1) {
                add *= 3;
            } else {
                add <<= (c->params.abilityFlags[1] >> BTL_AB1_DOUBLE_AP) & 1;
            }
        }
        btlgetdata.nextAP[idx] = MsCheckRange(btlgetdata.nextAP[idx] + add, 0, 999999999);
    }
    return r;
}

float sqrtf(float x);

void MsGetItem(int a0, BtlChr *a1, BtlItemSlot *a2, int a3, int a4) {
    u16 *item_id;
    u8 *item_cnt;
    int ap;
    int gil;
    int r;
    int i;
    int roll;
    int rareRoll;

    if (a2 != 0) {
        if (a3 != 0) {
            ap = a2->ap[1];
            item_id = a2->drops[1].itemIds;
            item_cnt = a2->drops[1].quantities;
        } else {
            ap = a2->ap[0];
            item_id = a2->drops[0].itemIds;
            item_cnt = a2->drops[0].quantities;
        }
#ifdef FFX_TARGET_SEP28
        if (a3 != 0) {
            printf(g_MsRewardOverkillFmt);
        }
        printf(g_MsRewardValueFmt, a2->gil, ap);
#endif
        if (btl.multiplyAP100 != 0) {
            ap *= 100;
        }
        gil = a2->gil;
        r = 1;
        if (btl.multiplyGil100 != 0) {
            gil *= 100;
        }
        for (i = 0; i < 18; i++) {
            r = MsApUp(i, MsGetChr(i), ap, r);
        }
        if (a1->params.deathCause == 2) {
#ifdef FFX_BTL_EARLY
            int cnt = a2->bribeQuantity;
#else
            int r1 = brnd(MsGetRndChr(a0, 0));
            int r2 = brnd(MsGetRndChr(a0, 0));
            int cnt = MsCheckRange((int)((a2->bribeQuantity * sqrtf((float)a1->params.bribeThreshold) * 0.0625f * ((r1 % 11) + 20)) / 25.0f + (r2 & 1)), 1, 99);
#endif
            BattleRewards_AddItem(a2->bribeItem, cnt, &btlgetdata);
        } else {
            BattleRewards *bg = &btlgetdata;
            bg->gil = MsCheckRange(bg->gil + gil * r, 0, 999999999);
            for (i = 0; i < 2; i++) {
                roll = brnd(10) % 255;
#ifdef FFX_TARGET_SEP28
                printf(g_MsRewardItemRateFmt, i, roll, a2->dropRates[i]);
#endif
                if (roll < a2->dropRates[i] || (btl.forceHit != 0 && a2->dropRates[i] != 0)) {
                    int rare;
                    int idx;
                    u16 id;
                    int cnt;
                    rareRoll = brnd(11) & 0xFF;
                    if (rareRoll < 0x20 || btl.forceRareDrop != 0) {
                        rare = 1;
                    } else {
                        rare = 0;
                    }
                    idx = i * 2 + rare;
                    id = item_id[idx];
                    cnt = item_cnt[idx];
                    if ((a4 >> BTL_ST2_DISTILL_POWER) & 1) {
                        id = 0x2046;
                    } else if ((a4 >> BTL_ST2_DISTILL_MANA) & 1) {
                        id = 0x2047;
                    } else if ((a4 >> BTL_ST2_DISTILL_SPEED) & 1) {
                        id = 0x2048;
                    } else if ((a4 >> BTL_ST2_DISTILL_MOVE) & 1) {
                    } else if ((a4 >> BTL_ST2_DISTILL_ABILITY) & 1) {
                        id = 0x2049;
                    }
                    BattleRewards_AddItem(id, cnt, &btlgetdata);
#ifdef FFX_TARGET_SEP28
                    printf(g_MsRewardItemFmt, rareRoll, rare, id, cnt);
                } else {
                    printf(g_MsRewardNoItemFmt);
#endif
                }
            }
        }
        roll = brnd(10) % 255;
#ifdef FFX_TARGET_SEP28
        printf(g_MsRewardEquipRateFmt, roll, a2->equipmentRate);
#endif
        if (roll < a2->equipmentRate || (btl.forceHit != 0 && a2->equipmentRate != 0)) {
            BattleRewards_AddGear(a0, a2, &btlgetdata);
#ifdef FFX_TARGET_SEP28
        } else {
            printf(g_MsRewardNoItemFmt);
#endif
        }
    }
}

s32 MsDebugAddWeapon(s32 asReward, s32 owner, s32 nameId) {
    SaveEquipment *weapon;
    s32 rewardIndex;
    s32 i;

    weapon = NULL;
    if (asReward != 0) {
        rewardIndex = BattleRewards_NewGear(&btlgetdata);
        if (rewardIndex >= 0) {
            weapon = &btlgetdata.equipment[rewardIndex];
        }
    } else {
        for (i = 0; i < 0xC8; i++) {
            SaveEquipment *candidate = &g_SaveEquipment[i];
            if (candidate->occupied == 0) {
                weapon = candidate;
                break;
            }
        }
    }
    if (weapon != NULL) {
        weapon->nameId = nameId;
        weapon->occupied = 1;
        weapon->flags = 0;
        weapon->owner = owner;
        weapon->kind = 0;
        weapon->equippedBy = 0xFF;
        weapon->damageFormula = 1;
        weapon->attackPower = 1;
        weapon->critBonus = 0;
        weapon->slots = 1;
        for (i = 0; i < 4; i++) {
            weapon->abilities[i] = 0xFF;
        }
        return 0;
    }
    return -1;
}

void MsFieldItemRead(void) {
    GetCD()->f10(0xD);
    g_MsFieldItemTable0Size = GetCD()->f14(0x19);
    Sg_MemSetAlign(0x40);
    g_MsFieldItemTable0 = user_malloc(g_MsFieldItemTable0Size, 5, g_MsFieldItemMemLabel, -1);
    MsMemCheckRegist(g_MsFieldItemTable0, g_MsFieldItemTable0Size);
    GetCD()->readFile(0x19, g_MsFieldItemTable0, 0, 0);
#ifdef FFX_BTL_EARLY
    GetCD()->f8(0);
#endif
    g_MsFieldItemTable1Size = GetCD()->f14(0x1A);
    Sg_MemSetAlign(0x40);
    g_MsFieldItemTable1 = user_malloc(g_MsFieldItemTable1Size, 5, g_MsFieldItemWeaponMemLabel, -1);
    MsMemCheckRegist(g_MsFieldItemTable1, g_MsFieldItemTable1Size);
    GetCD()->readFile(0x1A, g_MsFieldItemTable1, 0, 0);
#ifdef FFX_BTL_EARLY
    GetCD()->f8(0);
#endif
}

void MsFieldItemFree(void) {
    if (g_MsFieldItemTable0 != 0) {
        user_free(g_MsFieldItemTable0, 5);
        g_MsFieldItemTable0 = 0;
    }
    if (g_MsFieldItemTable1 != 0) {
        user_free(g_MsFieldItemTable1, 5);
        g_MsFieldItemTable1 = 0;
    }
}

BattleRewards *MsFieldItemGet(int a)
{
    MsFieldItemGetRewards(a, &btlgetdata);
    return &btlgetdata;
}

BattleRewards *MsFieldItemGetMes(int a)
{
    MsBtlGetClear(&btlgetdata_mes, 0xB);
    MsFieldItemGetRewards(a, &btlgetdata_mes);
    return &btlgetdata_mes;
}

void MsFieldItemGetRewards(int idx, BattleRewards *buf)
{
    FieldReward *ent;
    int slot;

    ent = MsGetExcelData(idx, g_MsFieldItemTable0, 0);
    switch (ent->kind) {
    case 2:
        BattleRewards_AddItem(ent->id, ent->quantity, buf);
        break;
    case 10:
        buf->hasKeyItem = 1;
        buf->keyItemId = ent->id;
        break;
    case 5:
        slot = BattleRewards_NewGear(buf);
        if (slot >= 0) {
            FieldEquipment *wrom = MsGetExcelData(ent->id, g_MsFieldItemTable1, 0);
            SaveEquipment *w = &buf->equipment[slot];
            int slots;
            int n;
            int i;

            w->occupied = 1;
            w->flags = wrom->flags;
            w->owner = wrom->owner;
            w->kind = wrom->kind;
            w->equippedBy = 0xFF;
            w->damageFormula = wrom->damageFormula;
            w->attackPower = wrom->attackPower;
            w->critBonus = wrom->critBonus;
            slots = wrom->slots;
            n = 0;
            for (i = 0; i < 4; i++) {
                int ab = wrom->abilities[i];
                if (ab == 0) {
                    ab = 0xFF;
                }
                w->abilities[i] = ab;
                if (ab != 0xFF) {
                    n++;
                }
            }
            if (slots < n) {
                slots = n;
            }
            w->slots = slots;
            w->nameId = MsWeaponNameNum(w);
            MsWeaponName(w->nameId, w->owner, 0, &w->model);
        }
        break;
    default:
        buf->gil += ent->quantity * 100;
        break;
    }
}

#ifndef FFX_PARTIAL_EE
/* MsBtlGetClear resets the complete record before filling equipment IDs.
 * Battle drops use category 7 and field messages use category 11. */
BattleRewards btlgetdata PAL_DATA("ms_rewards") = { 0 };
BattleRewards btlgetdata_mes PAL_DATA("ms_message_rewards") = { 0 };
#endif
