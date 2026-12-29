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

enum {
    REWARD_CHARACTERS = 18,
    GEAR_OWNERS = 7,
    REWARD_ITEMS = 8,
    REWARD_GEAR = 8,
    BATTLE_GEAR_CATEGORY = 7,
    MESSAGE_GEAR_CATEGORY = 11,
    MAX_ITEM_QUANTITY = 99,
    MAX_REWARD_AP = 999999999,
    MAX_REWARD_GIL = 999999999,
    /* A size_t bound changes the inventory loop from slti to sltiu. */
    SAVE_GEAR_COUNT = (int)(sizeof(g_SaveEquipment) / sizeof(g_SaveEquipment[0])),
    GEAR_SLOTS = 4,
    ABILITIES_PER_KIND = 8,
    ABILITIES_PER_OWNER = 2 * ABILITIES_PER_KIND,
    NOT_EQUIPPED = 0xff,
    EMPTY_ABILITY = 0xff,
    RNG_DROP = 10,
    RNG_RARITY = 11,
    RNG_GEAR = 12,
    RNG_ABILITY = 13,
    RARE_THRESHOLD = 32,
    DEATH_BY_BRIBE = 2,
    DROP_POWER_SPHERE = 0x2046,
    DROP_MANA_SPHERE = 0x2047,
    DROP_SPEED_SPHERE = 0x2048,
    DROP_ABILITY_SPHERE = 0x2049
};

enum {
    FIELD_REWARD_GROUP = 0x0d,
    FIELD_REWARD_FILE = 0x19,
    FIELD_GEAR_FILE = 0x1a,
    FIELD_TABLE_ALIGNMENT = 64,
    FIELD_ITEM = 2,
    FIELD_GEAR = 5,
    FIELD_KEY_ITEM = 10
};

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
    MsBtlGetClear(&btlgetdata, BATTLE_GEAR_CATEGORY);
}

void MsBtlGetClear(BattleRewards *b, int category)
{
    int i;

    MsStructClear(b, sizeof(*b));
    for (i = 0; i < REWARD_GEAR; i++) {
        b->equipmentIds[i] = (category << 12) + i;
    }
}

void MsBtlStartAP(void)
{
    int i;

    for (i = 0; i < REWARD_CHARACTERS; i++) {
        btlgetdata.currentAP[i] = btlgetdata.nextAP[i];
    }
}

void MsBtlGetTerm(void) {
    int i;
    for (i = 0; i < REWARD_CHARACTERS; i++) {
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
    /* The EE binary counts down from seven even though the body is empty. */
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
                s->quantities[i] = MsCheckRange(s->quantities[i] + n, 0, MAX_ITEM_QUANTITY);
                return;
            }
        }
        if (cnt < REWARD_ITEMS) {
            s->itemIds[cnt] = id;
            s->quantities[cnt] = MsCheckRange(n, 0, MAX_ITEM_QUANTITY);
            s->itemCount++;
        }
    }
}

int BattleRewards_NewGear(BattleRewards *rewards) {
    int n = rewards->equipmentCount;
    if (n < REWARD_GEAR) {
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
        u16 *abilities;
        u16 *abil_tbl;
        int is_ply;

        r->occupied = 1;
        r->flags = 0;
        i = 0;
        is_ply = chr_id < GEAR_OWNERS;
        abilities = &tbl->equipmentAbilities[0][0][0];
        for (; i < GEAR_OWNERS; i++) {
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
        /* Extra rolls beyond the joined party leave the killer as owner. */
        rnd = brnd(RNG_GEAR) % joined;
        cnt = 0;
        for (i = 0; i < GEAR_OWNERS; i++) {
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
        r->kind = brnd(RNG_GEAR) & 1;
        r->equippedBy = NOT_EQUIPPED;
        r->damageFormula = tbl->equipmentDamageFormula;
        r->attackPower = tbl->equipmentAttackPower;
        r->critBonus = tbl->equipmentCritBonus;
        r1 = (brnd(RNG_GEAR) & 7) + 1;
        r2 = (brnd(RNG_GEAR) & 7) + 1;
        r->slots = MsCheckRange((tbl->slotRollBase + r1 - 5) / 4, 1, GEAR_SLOTS);
        num_abil = (tbl->abilityRollBase + r2 - 5) / 8;
        /* Indexing [owner][kind] directly moves the table base load and
         * changes the order of the two index calculations on EE. */
        abil_tbl = abilities + (r->owner * ABILITIES_PER_OWNER + r->kind * ABILITIES_PER_KIND);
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
                /* Entry zero was tried above as the fixed ability. */
                idx = (brnd(RNG_ABILITY) % 7) + 1;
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
        for (; slots < GEAR_SLOTS; slots++) {
            r->abilities[slots] = EMPTY_ABILITY;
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

int MsApUp(int idx, BtlChr *c, int ap, int gilMultiplier) {
    if (c->condition.bytes.escaped == 0) {
        int add = 0;
        if (!((c->params.abilityFlags[1] >> BTL_AB1_NO_AP) & 1)) add = ap;
        if (c->participation.bytes.active != 0 && c->condition.bytes.death == 0) {
            if ((c->params.abilityFlags[1] >> BTL_AB1_GILLIONAIRE) & 1) gilMultiplier = 2;
            if ((c->params.abilityFlags[1] >> BTL_AB1_TRIPLE_AP) & 1) {
                add *= 3;
            } else {
                add <<= (c->params.abilityFlags[1] >> BTL_AB1_DOUBLE_AP) & 1;
            }
        }
        btlgetdata.nextAP[idx] = MsCheckRange(btlgetdata.nextAP[idx] + add, 0, MAX_REWARD_AP);
    }
    return gilMultiplier;
}

float sqrtf(float x);

void MsGetItem(int attacker, BtlChr *target, BtlItemSlot *items, int overkill, int savedFlags2) {
    u16 *item_id;
    u8 *item_cnt;
    int ap;
    int gil;
    int gilMultiplier;
    int i;
    int roll;
    int rareRoll;

    if (items != 0) {
        if (overkill != 0) {
            ap = items->ap[1];
            item_id = items->drops[1].itemIds;
            item_cnt = items->drops[1].quantities;
        } else {
            ap = items->ap[0];
            item_id = items->drops[0].itemIds;
            item_cnt = items->drops[0].quantities;
        }
#ifdef FFX_TARGET_SEP28
        if (overkill != 0) {
            printf(g_MsRewardOverkillFmt);
        }
        printf(g_MsRewardValueFmt, items->gil, ap);
#endif
        if (btl.multiplyAP100 != 0) {
            ap *= 100;
        }
        gil = items->gil;
        gilMultiplier = 1;
        if (btl.multiplyGil100 != 0) {
            gil *= 100;
        }
        for (i = 0; i < REWARD_CHARACTERS; i++) {
            gilMultiplier = MsApUp(i, MsGetChr(i), ap, gilMultiplier);
        }
        if (target->params.deathCause == DEATH_BY_BRIBE) {
#ifdef FFX_BTL_EARLY
            int cnt = items->bribeQuantity;
#else
            int r1 = brnd(MsGetRndChr(attacker, 0));
            int r2 = brnd(MsGetRndChr(attacker, 0));
            int cnt = MsCheckRange((int)((items->bribeQuantity * sqrtf((float)target->params.bribeThreshold)
                                          * 0.0625f * ((r1 % 11) + 20)) / 25.0f + (r2 & 1)),
                                   1, MAX_ITEM_QUANTITY);
#endif
            BattleRewards_AddItem(items->bribeItem, cnt, &btlgetdata);
        } else {
            BattleRewards *bg = &btlgetdata;
            bg->gil = MsCheckRange(bg->gil + gil * gilMultiplier, 0, MAX_REWARD_GIL);
            for (i = 0; i < 2; i++) {
                roll = brnd(RNG_DROP) % 255;
#ifdef FFX_TARGET_SEP28
                printf(g_MsRewardItemRateFmt, i, roll, items->dropRates[i]);
#endif
                if (roll < items->dropRates[i] || (btl.forceHit != 0 && items->dropRates[i] != 0)) {
                    int rare;
                    int idx;
                    u16 id;
                    int cnt;
                    rareRoll = brnd(RNG_RARITY) & 0xFF;
                    if (rareRoll < RARE_THRESHOLD || btl.forceRareDrop != 0) {
                        rare = 1;
                    } else {
                        rare = 0;
                    }
                    idx = i * 2 + rare;
                    id = item_id[idx];
                    cnt = item_cnt[idx];
                    if ((savedFlags2 >> BTL_ST2_DISTILL_POWER) & 1) {
                        id = DROP_POWER_SPHERE;
                    } else if ((savedFlags2 >> BTL_ST2_DISTILL_MANA) & 1) {
                        id = DROP_MANA_SPHERE;
                    } else if ((savedFlags2 >> BTL_ST2_DISTILL_SPEED) & 1) {
                        id = DROP_SPEED_SPHERE;
                    } else if ((savedFlags2 >> BTL_ST2_DISTILL_MOVE) & 1) {
                        /* Keep the original drop and skip the Ability test. */
                    } else if ((savedFlags2 >> BTL_ST2_DISTILL_ABILITY) & 1) {
                        id = DROP_ABILITY_SPHERE;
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
        roll = brnd(RNG_DROP) % 255;
#ifdef FFX_TARGET_SEP28
        printf(g_MsRewardEquipRateFmt, roll, items->equipmentRate);
#endif
        if (roll < items->equipmentRate || (btl.forceHit != 0 && items->equipmentRate != 0)) {
            BattleRewards_AddGear(attacker, items, &btlgetdata);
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
        for (i = 0; i < SAVE_GEAR_COUNT; i++) {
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
        weapon->equippedBy = NOT_EQUIPPED;
        weapon->damageFormula = 1;
        weapon->attackPower = 1;
        weapon->critBonus = 0;
        weapon->slots = 1;
        for (i = 0; i < GEAR_SLOTS; i++) {
            weapon->abilities[i] = EMPTY_ABILITY;
        }
        return 0;
    }
    return -1;
}

void MsFieldItemRead(void) {
    GetCD()->selectGroup(FIELD_REWARD_GROUP);
    g_MsFieldItemTable0Size = GetCD()->fileSize(FIELD_REWARD_FILE);
    Sg_MemSetAlign(FIELD_TABLE_ALIGNMENT);
    g_MsFieldItemTable0 = user_malloc(g_MsFieldItemTable0Size, MEM_OWNER_MASA, g_MsFieldItemMemLabel, -1);
    MsMemCheckRegist(g_MsFieldItemTable0, g_MsFieldItemTable0Size);
    GetCD()->readFile(FIELD_REWARD_FILE, g_MsFieldItemTable0, 0, 0);
#ifdef FFX_BTL_EARLY
    GetCD()->sync(0);
#endif
    g_MsFieldItemTable1Size = GetCD()->fileSize(FIELD_GEAR_FILE);
    Sg_MemSetAlign(FIELD_TABLE_ALIGNMENT);
    g_MsFieldItemTable1 = user_malloc(g_MsFieldItemTable1Size, MEM_OWNER_MASA, g_MsFieldItemWeaponMemLabel, -1);
    MsMemCheckRegist(g_MsFieldItemTable1, g_MsFieldItemTable1Size);
    GetCD()->readFile(FIELD_GEAR_FILE, g_MsFieldItemTable1, 0, 0);
#ifdef FFX_BTL_EARLY
    GetCD()->sync(0);
#endif
}

void MsFieldItemFree(void) {
    if (g_MsFieldItemTable0 != 0) {
        user_free(g_MsFieldItemTable0, MEM_OWNER_MASA);
        g_MsFieldItemTable0 = 0;
    }
    if (g_MsFieldItemTable1 != 0) {
        user_free(g_MsFieldItemTable1, MEM_OWNER_MASA);
        g_MsFieldItemTable1 = 0;
    }
}

BattleRewards *MsFieldItemGet(int index)
{
    MsFieldItemGetRewards(index, &btlgetdata);
    return &btlgetdata;
}

BattleRewards *MsFieldItemGetMes(int index)
{
    MsBtlGetClear(&btlgetdata_mes, MESSAGE_GEAR_CATEGORY);
    MsFieldItemGetRewards(index, &btlgetdata_mes);
    return &btlgetdata_mes;
}

void MsFieldItemGetRewards(int idx, BattleRewards *buf)
{
    FieldReward *ent;
    int slot;

    ent = MsGetExcelData(idx, g_MsFieldItemTable0, 0);
    switch (ent->kind) {
    case FIELD_ITEM:
        BattleRewards_AddItem(ent->id, ent->quantity, buf);
        break;
    case FIELD_KEY_ITEM:
        buf->hasKeyItem = 1;
        buf->keyItemId = ent->id;
        break;
    case FIELD_GEAR:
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
            w->equippedBy = NOT_EQUIPPED;
            w->damageFormula = wrom->damageFormula;
            w->attackPower = wrom->attackPower;
            w->critBonus = wrom->critBonus;
            slots = wrom->slots;
            n = 0;
            for (i = 0; i < GEAR_SLOTS; i++) {
                int ab = wrom->abilities[i];
                if (ab == 0) {
                    ab = EMPTY_ABILITY;
                }
                w->abilities[i] = ab;
                if (ab != EMPTY_ABILITY) {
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
