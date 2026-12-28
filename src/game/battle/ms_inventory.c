/* tu_191 0x1bf978-0x1c0720: low; ~Ms (config/tu_map.tsv) */
/* Items and equipment in the save data. The item part adds and removes items, counts them and builds the item lists
 * of the battle menu; the equipment part finds, lists, adds, removes, swaps and equips the 200 weapon and armor
 * slots. It is used by battle, menus and event scripts. Two small groups at the start mark which commands a character
 * has used and keep the affection values that change when Tidus heals, hurts or guards a party member. */
#include "common.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"
#include "ffx/battle_fx_ext.h"

/* Linker alias for btl.inventory.equipment returned by MsGetSaveWeaponList. */
extern u16 g_BtlWeaponList[];

int MsSetSaveCommandUse(int id, int cmd, int on) {
    if ((cmd >> 12) == 3 && id < 18) {
        int i;
        SaveCommandUse *p;
        int inv;
        int m;
        cmd &= 0xFFF;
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

    if ((cmd >> 12) == 3 && id < 18) {
        int i;
        SaveCommandUse *p;
        int m;
        cmd &= 0xFFF;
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
        *n = 0x70;
    }
    return g_SaveItemIds;
}

void MsSetItemCheck(int n, u16 *bits) {
    int mask;
    n &= 0xFFF;
    mask = 1 << (n & 15);
    bits[n / 16] |= mask;
}

u8 *MsSaveItemNumBuffer(int *n) {
    if (n != 0) {
        *n = 0x70;
    }
    return g_SaveItemCounts;
}

void MsSetItemWindow(void);

int MsSaveItemUse(int item, int delta) {
    int empty = -1;
    int i;

    if ((item >> 12) != 2 || delta == 0) {
        return -1;
    }
    for (i = 0; i < 0x70; i++) {
        if (item == g_SaveData.itemIds[i] && g_SaveData.itemCounts[i] != 0) {
            if (delta >= 0 || g_SaveData.itemCounts[i] + delta >= 0) {
                int cur = g_SaveData.itemCounts[i];
                int next = MsCheckRange(cur + delta, 0, 99);
                g_SaveData.itemCounts[i] = next;
                if (next != cur) {
                    if (delta > 0) {
                        MsSetItemCheck(item, MsGetItemCheck());
                    } else if (delta < 0) {
                        MsSetItemCheck(item, MsGetSaveItemUse());
                    }
                }
                if (next == 0) {
                    g_SaveData.itemIds[i] = 0xFF;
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
        g_SaveData.itemCounts[empty] = MsCheckRange(delta, 0, 99);
        MsSetItemWindow();
        return 0;
    }
    return -1;
}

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
        if (k == 0xFF) {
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
    for (; useCount < 0x70; useCount++) {
        btl.inventory.useItems[useCount] = 0xFF;
    }
    for (; itemCount < 0x70; itemCount++) {
        btl.inventory.items[itemCount] = 0xFF;
    }
}

int MsGetSaveItemNum(int id) {
    int r = 0;
    int i;
    for (i = 0; i < 0x70; i++) {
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

void MsSetUseItem(int vArg) {
    s16 v = vArg;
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
    id &= 0xFFF;
    switch (raw >> 12) {
    case 7:
        if ((u32)id >= 8) {
            id = 0;
        }
        p = &g_BtlGetDataEquipment[id];
        break;
    case 0xB:
        if ((u32)id >= 8) {
            id = 0;
        }
        p = &g_BtlGetDataMesEquipment[id];
        break;
    default:
        if ((u32)id >= 200) {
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

void MsEquipSaveWeapon(int arg, int which, int id) {
    u8 slot = arg;
    PartySlot *p = &g_SavePartySlots[slot];
    u8 old;
    id &= 0xFFF;
    if (which == 0) old = p->weapon; else old = p->armor;
    if (old != 0xFF) MsGetSaveWeapon(old, 0)->equippedBy = 0xFF;
    if (id != 0xFF) MsGetSaveWeapon(id, 0)->equippedBy = slot;
    if (which == 0) p->weapon = id; else p->armor = id;
}

u8 *MsGetSaveWeaponName(int a) {
    int k = MsGetSaveConfigHiragana();
    SaveEquipment *p = MsGetSaveWeapon(a, 0);
    if (p != 0) {
        return MsWeaponName(p->nameId, p->owner, k, 0);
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

int MsGetSaveWeaponAmount(int *out) {
    SaveData *s = &g_SaveData;
    u8 *p = &s->equipment[0].flags;
    int used = 0;
    int n = 0;
    int i;
    for (i = 0; i < 200; i++, p += sizeof(SaveEquipment)) {
        if (p[-1] != 0) {
            used++;
            if (((p[0] >> 1) & 1) == 0) {
                n++;
            }
        }
    }
    if (out != 0) {
        *out = 200 - used;
    }
    return n;
}

void MsInitSaveWeaponEquipFlag(void) {
    int i;
    for (i = 0; i < 200; i++) {
        g_SaveData.equipment[i].equippedBy = 0xFF;
    }
    for (i = 0; i < 18; i++) {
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
    for (i = 0; i < 200; i++, p++) {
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
            btl.inventory.equipment[n++] = 0x5000 + i;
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
            if ((id >> 12) != 7) {
                int i;
                id &= 0xFFF;
                for (i = 0; i < 18; i++) {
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
        if ((id1 >> 12) != 7) {
            id1 &= 0xFFF;
        } else {
            ok = 0;
        }
        if ((id2 >> 12) != 7) {
            id2 &= 0xFFF;
        } else {
            ok = 0;
        }
        for (i = 0; i < 18; i++) {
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
    for (i = 0; i < 200; i++, p++) {
        if (p->occupied == 0) {
            *p = *src;
            p->occupied = 1;
            p->equippedBy = 0xFF;
            return 0x5000 + i;
        }
    }
    return 0;
}

int MsCalcLevelFromAP(int a, int b) {
    int i = 0;
    while (MsCalcLevelAP(a, i + 1) <= b) {
        i++;
    }
    return i;
}

int MsCalcLevelAP(int a, int x) {
    BattlePlayerData *e = MsGetExcelData(a, g_MsPlayerDataTable, 0);
    int sq = x * x;
    return (x * e->apCubic + e->apQuadratic) * sq - e->apLinear;
}

int func_001C06D0(int a) {
    MsGetExcelData(a, g_MsPlayerDataTable, 0);
    return 100;
}

int func_001C06F8(int a) {
    MsGetExcelData(a, g_MsPlayerDataTable, 0);
    return 100;
}
