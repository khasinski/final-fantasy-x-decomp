/* tu_191 0x1bf978-0x1c0720: low; ~Ms (config/tu_map.tsv) */
/* Items and equipment in the save data. The item part adds and removes items, counts them and builds the item lists
 * of the battle menu; the equipment part finds, lists, adds, removes, swaps and equips the 200 weapon and armor
 * slots. It is used by battle, menus and event scripts. Two small groups at the start mark which commands a character
 * has used and keep the affection values that change when Tidus heals, hurts or guards a party member. */
#include "common.h"
#include "ffx/battle_ids.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"
#include "ffx/battle_fx_ext.h"

/* Linker alias for btl.inventory.equipment returned by MsGetSaveWeaponList. */
extern u16 g_BtlWeaponList[];

int MsSetSaveCommandUse(int id, int cmd, int on) {
    if ((cmd >> 12) == BTL_TABLE_COMMAND && id < BTL_PLAYER_SLOTS) {
        int i;
        SaveCommandUse *p;
        int inv;
        int m;
        cmd &= BTL_ROW_MASK;
        i = cmd / 16;
        p = &g_SaveCommandUse[id];
        cmd &= 15;
        inv = (1 << cmd) ^ 0xFFFF;
        m = 1 << cmd;
        if (!on) {
            m = 0;
        }
        p->bits[i] = (p->bits[i] & inv) | m;
    }
    return 0;
}

int MsGetSaveCommandUse(int id, int cmd) {
    int r = 0;

    if ((cmd >> 12) == BTL_TABLE_COMMAND && id < BTL_PLAYER_SLOTS) {
        int i;
        SaveCommandUse *p;
        int m;
        cmd &= BTL_ROW_MASK;
        i = cmd / 16;
        p = &g_SaveCommandUse[id];
        cmd &= 15;
        m = 1 << cmd;
        if (p->bits[i] & m) {
            r = 1;
        }
    }
    return r;
}

int MsAddLoveParam(int i, int add) {
    u32 v = 0;

    if ((u32)(i - 1) < 7) {
        v = g_SaveData.loveParams[i];
        v += add;
        if (v < 0xFFFFFFF) {
            g_SaveData.loveParams[i] = v;
        }
    }
    return v;
}

u16 *MsSaveItemTypeBuffer(int *n) {
    if (n != 0) {
        *n = BTL_ITEM_SLOTS;
    }
    return g_SaveItemIds;
}

void MsSetItemCheck(int n, u16 *bits) {
    int mask;
    n &= BTL_ROW_MASK;
    mask = 1 << (n & 15);
    bits[n / 16] |= mask;
}

u8 *MsSaveItemNumBuffer(int *n) {
    if (n != 0) {
        *n = BTL_ITEM_SLOTS;
    }
    return g_SaveItemCounts;
}

void MsSetItemWindow(void);

int MsSaveItemUse(int item, int delta) {
    int empty = -1;
    int i;

    if ((item >> 12) != BTL_TABLE_ITEM || delta == 0) {
        return -1;
    }
    for (i = 0; i < BTL_ITEM_SLOTS; i++) {
        if (item == g_SaveData.itemIds[i] && g_SaveData.itemCounts[i] != 0) {
            if (delta >= 0 || g_SaveData.itemCounts[i] + delta >= 0) {
                int cur = g_SaveData.itemCounts[i];
                int next = MsCheckRange(cur + delta, 0, BTL_ITEM_STACK_MAX);
                g_SaveData.itemCounts[i] = next;
                if (next != cur) {
                    if (delta > 0) {
                        MsSetItemCheck(item, MsGetItemCheck());
                    } else if (delta < 0) {
                        MsSetItemCheck(item, MsGetSaveItemUse());
                    }
                }
                if (next == 0) {
                    g_SaveData.itemIds[i] = BTL_EMPTY_SLOT;
                }
                MsSetItemWindow();
                return 0;
            }
        }
        if ((g_SaveData.itemIds[i] == 0 || g_SaveData.itemCounts[i] == 0) && empty < 0) {
            empty = i;
        }
    }
    if (empty >= 0 && delta > 0) {
        g_SaveData.itemIds[empty] = item;
        g_SaveData.itemCounts[empty] = MsCheckRange(delta, 0, BTL_ITEM_STACK_MAX);
        MsSetItemWindow();
        return 0;
    }
    return -1;
}

/* Bit 1 enables battle use. Bit 10 routes an item to Use instead of Item. */
void MsSetItemWindow(void) {
    int n;
    u16 *list = MsSaveItemTypeBuffer(&n);
    int useCount = 0;
    int itemCount = 0;
    int i;
    int k;
    u32 f;

    for (i = 0; i < n; i++) {
        k = list[i];
        if (k == BTL_EMPTY_SLOT) {
            continue;
        }
        f = MsGetRomItem(k, 0)->action.flags;
        if ((f >> 1) & 1) {
            if ((f >> 10) & 1) {
                btl.inventory.useItems[useCount++] = k;
            } else {
                btl.inventory.items[itemCount++] = k;
            }
        }
    }
    for (; useCount < BTL_ITEM_SLOTS; useCount++) {
        btl.inventory.useItems[useCount] = BTL_EMPTY_SLOT;
    }
    for (; itemCount < BTL_ITEM_SLOTS; itemCount++) {
        btl.inventory.items[itemCount] = BTL_EMPTY_SLOT;
    }
}

/* A pending command reserves one unit until it is consumed. */
int MsGetSaveItemNum(int id) {
    int r = 0;
    int i;
    for (i = 0; i < BTL_ITEM_SLOTS; i++) {
        if (id == g_SaveData.itemIds[i] && g_SaveData.itemCounts[i] != 0) {
            r = g_SaveData.itemCounts[i];
            if (id == btl.pendingUseItem) {
                r--;
            }
            if (r < 0) {
                r = 0;
            }
            break;
        }
    }
    return r;
}

void MsSetUseItem(int item) {
    s16 v = item;
    g_BtlPendingUseItem = v;
}

u16 *MsGetItemCheck(void) {
    return g_SaveItemCheck;
}

u16 *MsGetSaveItemUse(void) {
    return g_SaveItemUse;
}

SaveEquipment *MsGetSaveWeapon(int id, u8 **name_out) {
    SaveEquipment *p;
    int raw;
    if (id == 0xFF) {
        return 0;
    }
    raw = id;
    id &= BTL_ROW_MASK;
    switch (raw >> 12) {
    case BTL_TABLE_DROP_EQUIPMENT:
        if ((u32)id >= 8) {
            id = 0;
        }
        p = &g_BtlGetDataEquipment[id];
        break;
    case BTL_TABLE_MESSAGE_EQUIPMENT:
        if ((u32)id >= 8) {
            id = 0;
        }
        p = &g_BtlGetDataMesEquipment[id];
        break;
    default:
        if ((u32)id >= BTL_EQUIPMENT_SLOTS) {
            id = 0;
        }
        p = &g_SaveEquipment[id];
        break;
    }
    if (name_out != 0) {
        *name_out = MsGetSaveWeaponName(raw);
    }
    return p;
}

void MsEquipSaveWeapon(int character, int which, int id) {
    u8 slot = character;
    PartySlot *p = &g_SavePartySlots[slot];
    u8 old;
    id &= BTL_ROW_MASK;
    if (which == 0) old = p->weapon; else old = p->armor;
    if (old != 0xFF) MsGetSaveWeapon(old, 0)->equippedBy = 0xFF;
    if (id != 0xFF) MsGetSaveWeapon(id, 0)->equippedBy = slot;
    if (which == 0) p->weapon = id; else p->armor = id;
}

u8 *MsGetSaveWeaponName(int id) {
    int hiragana = MsGetSaveConfigHiragana();
    SaveEquipment *p = MsGetSaveWeapon(id, 0);
    if (p != 0) {
        return MsWeaponName(p->nameId, p->owner, hiragana, 0);
    }
    return 0;
}

int MsGetSaveChrWeaponModel(int id) {
    SaveEquipment *p = MsGetSaveWeapon(g_SavePartySlots[id].weapon, 0);
    if (p != 0) {
        return p->model;
    }
    return 0;
}

int MsGetSaveChrArmorModel(int id) {
    SaveEquipment *p = MsGetSaveWeapon(g_SavePartySlots[id].armor, 0);
    if (p != 0) {
        return p->model;
    }
    return 0;
}

int MsGetSaveWeaponModel(int id) {
    SaveEquipment *p;
    if (id != 0xFF) {
        p = MsGetSaveWeapon(id, 0);
        if (p != 0) {
            return p->model;
        }
    }
    return 0;
}

/* Bit 1 excludes a piece from the regular list but it still occupies a slot. */
int MsGetSaveWeaponAmount(int *out) {
    SaveData *s = &g_SaveData;
    /* A record cursor changes the load offsets from -1/0 to 2/3. */
    u8 *flags = &s->equipment[0].flags;
    int used = 0;
    int n = 0;
    int i;
    for (i = 0; i < BTL_EQUIPMENT_SLOTS; i++, flags += sizeof(SaveEquipment)) {
        if (flags[-1] != 0) { /* occupied */
            used++;
            if (((*flags >> 1) & 1) == 0) {
                n++;
            }
        }
    }
    if (out != 0) {
        *out = BTL_EQUIPMENT_SLOTS - used;
    }
    return n;
}

void MsInitSaveWeaponEquipFlag(void) {
    int i;
    for (i = 0; i < BTL_EQUIPMENT_SLOTS; i++) {
        g_SaveData.equipment[i].equippedBy = 0xFF;
    }
    for (i = 0; i < BTL_PLAYER_SLOTS; i++) {
        SaveData *s = &g_SaveData;
        if (s->slot[i].weapon != 0xFF) {
            s->equipment[s->slot[i].weapon].equippedBy = i;
        }
        if (s->slot[i].armor != 0xFF) {
            s->equipment[s->slot[i].armor].equippedBy = i;
        }
    }
}

u16 *MsGetSaveWeaponList(int chr, int kind, int unequipped, int *out) {
    SaveEquipment *p = g_SaveEquipment;
    int n = 0;
    int i;
    for (i = 0; i < BTL_EQUIPMENT_SLOTS; i++, p++) {
        int ok = 1;
        if (p->occupied != 0) {
            if (((p->flags >> 1) & 1) && chr < 8) {
                continue;
            }
            if (p->owner != chr && chr >= 0) {
                ok = 0;
            }
            if (unequipped != 0 && p->equippedBy != 0xFF) {
                ok = 0;
            }
            if (kind == 0 && p->kind != 0) {
                ok = 0;
            }
            if (kind == 1 && p->kind != 1) {
                ok = 0;
            }
        }
        if (ok != 0) {
            btl.inventory.equipment[n++] = BTL_EQUIPMENT_BASE + i;
        }
    }
    if (out != 0) {
        *out = n;
    }
    return g_BtlWeaponList;
}

int MsRemoveSaveWeapon(int id) {
    SaveEquipment *e;
    if (id != 0xFF) {
        e = MsGetSaveWeapon(id, 0);
        if (e->occupied != 0) {
            e->occupied = 0;
            if ((id >> 12) != BTL_TABLE_DROP_EQUIPMENT) {
                int i;
                id &= BTL_ROW_MASK;
                for (i = 0; i < BTL_PLAYER_SLOTS; i++) {
                    if (g_SaveData.slot[i].weapon == id) g_SaveData.slot[i].weapon = 0xFF;
                    if (g_SaveData.slot[i].armor == id) g_SaveData.slot[i].armor = 0xFF;
                }
            }
            return 0;
        }
    }
    return -1;
}

int SwapSaveGear(int id1, int id2)
{
    SaveEquipment tmp;
    SaveEquipment *w1;
    SaveEquipment *w2;
    int ok;
    int i;

    if (id1 != 0xFF && id2 != 0xFF) {
        w1 = MsGetSaveWeapon(id1, 0);
        w2 = MsGetSaveWeapon(id2, 0);
        ok = 1;
        tmp = *w1;
        *w1 = *w2;
        *w2 = tmp;
        if ((id1 >> 12) != BTL_TABLE_DROP_EQUIPMENT) {
            id1 &= BTL_ROW_MASK;
        } else {
            ok = 0;
        }
        if ((id2 >> 12) != BTL_TABLE_DROP_EQUIPMENT) {
            id2 &= BTL_ROW_MASK;
        } else {
            ok = 0;
        }
        for (i = 0; i < BTL_PLAYER_SLOTS; i++) {
            if (g_SaveData.slot[i].weapon == id1) {
                if (ok != 0) {
                    w2->equippedBy = i;
                    g_SaveData.slot[i].weapon = id2;
                } else {
                    w2->equippedBy = 0xFF;
                    g_SaveData.slot[i].weapon = 0xFF;
                }
            } else if (g_SaveData.slot[i].weapon == id2) {
                if (ok != 0) {
                    w1->equippedBy = i;
                    g_SaveData.slot[i].weapon = id1;
                } else {
                    w1->equippedBy = 0xFF;
                    g_SaveData.slot[i].weapon = 0xFF;
                }
            }
            if (g_SaveData.slot[i].armor == id1) {
                if (ok != 0) {
                    w2->equippedBy = i;
                    g_SaveData.slot[i].armor = id2;
                } else {
                    w2->equippedBy = 0xFF;
                    g_SaveData.slot[i].armor = 0xFF;
                }
            } else if (g_SaveData.slot[i].armor == id2) {
                if (ok != 0) {
                    w1->equippedBy = i;
                    g_SaveData.slot[i].armor = id1;
                } else {
                    w1->equippedBy = 0xFF;
                    g_SaveData.slot[i].armor = 0xFF;
                }
            }
        }
        return 0;
    }
    return -1;
}

int MsAddEquipment(SaveEquipment *src) {
    SaveEquipment *p = g_SaveEquipment;
    int i;
    for (i = 0; i < BTL_EQUIPMENT_SLOTS; i++, p++) {
        if (p->occupied == 0) {
            *p = *src;
            p->occupied = 1;
            p->equippedBy = 0xFF;
            return BTL_EQUIPMENT_BASE + i;
        }
    }
    return 0;
}

int MsCalcLevelFromAP(int player, int ap) {
    int level = 0;
    while (MsCalcLevelAP(player, level + 1) <= ap) {
        level++;
    }
    return level;
}

int MsCalcLevelAP(int player, int level) {
    BattlePlayerData *e = MsGetExcelData(player, g_MsPlayerDataTable, 0);
    int sq = level * level;
    return (level * e->apCubic + e->apQuadratic) * sq - e->apLinear;
}

/* Both stubs fetch the player row but ignore it. No callers distinguish them. */
int func_001C06D0(int player) {
    MsGetExcelData(player, g_MsPlayerDataTable, 0);
    return 100;
}

int func_001C06F8(int player) {
    MsGetExcelData(player, g_MsPlayerDataTable, 0);
    return 100;
}
