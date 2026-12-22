/* tu_190 0x1bc440-0x1bf978: low; ~Ms (config/tu_map.tsv) */
#define MsExchangeSaveParty _hdr_MsExchangeSaveParty
#define MsGetSavePlyFix _hdr_MsGetSavePlyFix
#define MsGetMon _hdr_MsGetMon
#include "common.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"
#include "ffx/battle_fx_ext.h"
#undef MsGetMon
#undef MsGetSavePlyFix
#undef MsExchangeSaveParty

BtlChr *MsGetMon(int id);
int MsGetSavePlyFix(int id);
u8 *MsGetSaveInParty(int *n);

extern u8 g_MsSaveInitConfMemLabel[];
extern u8 g_MsSaveInitPartyMemLabel[];
extern u8 g_MsSaveInitWeaponMemLabel[];
extern u8 g_MsSaveInitPlyMemLabel[];
extern u8 g_MsSaveInitMenuPanelMemLabel[];
extern void MsRandMize(s32);
extern void MsInitSaveWeaponEquipFlag(void);
extern void TkInitSaveWork(void);
extern void AbmapBuildInitialSave(void *);

void MsSetSaveStartGame(void)
{
    void *buf;
    int sz;
    int i, j;
    u8 *str_tbl;

    MsStructClear(&g_SaveData, sizeof(SaveData));
    GetCD()->f10(0xD);

    sz = GetCD()->f14(3);
    Sg_MemSetAlign(0x40);
    buf = user_malloc(sz, 5, g_MsSaveInitConfMemLabel, -1);
    GetCD()->readFile(3, buf, 0, 0);
    GetCD()->f8(0);
    g_SaveData.menu = *(SaveMenu *)MsGetExcelData(0, buf, 0);
    user_free(buf, 5);

    sz = GetCD()->f14(4);
    Sg_MemSetAlign(0x40);
    buf = user_malloc(sz, 5, g_MsSaveInitPartyMemLabel, -1);
    GetCD()->readFile(4, buf, 0, 0);
    GetCD()->f8(0);
    g_SaveData.party = *(SaveParty *)MsGetExcelData(0, buf, 0);
    user_free(buf, 5);

    sz = GetCD()->f14(5);
    Sg_MemSetAlign(0x40);
    buf = user_malloc(sz, 5, g_MsSaveInitWeaponMemLabel, -1);
    GetCD()->readFile(5, buf, 0, 0);
    GetCD()->f8(0);
    {
        void *first = 0;
        for (i = 0; i < 0xC8; i++) {
            SaveEquipment *dst = &g_SaveEquipment[i];
            SaveEquipment *p = MsGetExcelData(i, buf, &str_tbl);
            if (first == 0) {
                first = p;
            } else if (first == p) {
                break;
            }
            if (i >= 0x23 && D_003172F0.loadExtraEquipment == 0) {
                break;
            }
            *dst = *p;
            if (dst->owner < 7) {
                dst->nameId = MsWeaponNameNum(p);
                MsWeaponName(dst->nameId, dst->owner, 0, &dst->model);
            }
        }
    }
    user_free(buf, 5);

    sz = GetCD()->f14(1);
    Sg_MemSetAlign(0x40);
    buf = user_malloc(sz, 5, g_MsSaveInitPlyMemLabel, -1);
    GetCD()->readFile(1, buf, 0, 0);
    GetCD()->f8(0);
    for (i = 0; i < 0x12; i++) {
        PartySlot *p = MsGetExcelData(i, buf, &str_tbl);
        u8 *name_dst;
        u8 *name_src;
        g_SaveData.slot[i] = *p;
        name_dst = (u8 *)g_SaveData.names[i];
        name_src = str_tbl + p->nameOffset;
        /* PAL copies the full field even for names near the end of the string table. */
        for (j = 0; j < 0x14; j++) {
            *name_dst++ = name_src[j];
        }
    }
    user_free(buf, 5);

    sz = GetCD()->f14(0x1F);
    Sg_MemSetAlign(0x40);
    buf = user_malloc(sz, 5, g_MsSaveInitMenuPanelMemLabel, -1);
    GetCD()->readFile(0x1F, buf, 0, 0);
    GetCD()->f8(0);
    g_SaveData.commandPanel = *(SaveCommandPanel *)MsGetExcelData(0, buf, 0);
    user_free(buf, 5);

    MsRandMize(g_SaveData.party.seedOffset + (s32)TkGetTotalSyncVCounter());

    j = 0;
    for (i = 0; i < 8; i++) {
        if (g_SaveData.party.startingItems[i] != 0xFFFF && g_SaveData.party.startingCounts[i] != 0) {
            g_SaveData.itemIds[j] = g_SaveData.party.startingItems[i];
            g_SaveData.itemCounts[j] = g_SaveData.party.startingCounts[i];
            j++;
            MsSetItemCheck(g_SaveData.party.startingItems[i], MsGetItemCheck());
        }
    }
    for (; j < 0x100; j++) {
        g_SaveData.itemIds[j] = 0xFF;
        g_SaveData.itemCounts[j] = 0;
    }

    MsSetSaveConfigEnglish(0);
    MsInitSaveWeaponEquipFlag();
    TkInitSaveWork();
    AbmapBuildInitialSave(g_SaveAbilityMap);
}

void MsDebugFullMember(void) {
    int i;
    for (i = 0; i < 18; i++) {
        MsSetSavePlyJoin(i, 1);
    }
    MsSaveEncountCheck();
}

void MsDebugFullStats(void) {
    int i;
    for (i = 0; i < 18; i++) {
        PartySlot *s = &g_SavePartySlots[i];
        s->baseHp = 99999;
        s->hp = 99999;
        s->baseMp = 9999;
        s->mp = 9999;
        s->baseStats[0] = 0xFF;
        s->baseStats[1] = 0xFF;
        s->baseStats[2] = 0xFF;
        s->baseStats[3] = 0xFF;
        s->baseStats[4] = 0xFF;
        s->baseStats[5] = 0xFF;
        s->baseStats[6] = 0xFF;
        s->baseStats[7] = 0xFF;
    }
}

void MsDebugFullSummon(void) {
    int i;
    for (i = 8; i < 18; i++) {
        MsSetSavePlyJoin(i, 1);
    }
}


void MsDebugFullCommand(void) {
    int i, j;
    int sz;
    void *buf;

    GetCD()->f10(0xD);
    sz = GetCD()->f14(1);
    Sg_MemSetAlign(0x40);
    buf = user_malloc(sz, 5, g_MsSaveInitPlyMemLabel, -1);
    GetCD()->readFile(1, buf, 0, 0);
    GetCD()->f8(0);
    for (i = 0; i < 0x12; i++) {
        PartySlot *p = &g_SavePartySlots[i];
        PartySlot *defaults = MsGetExcelData((i <= 7) ? 0x12 : 0x13, buf, 0);
        u16 *src = defaults->commandBits;
        u16 *dst = p->commandBits;
        for (j = 0; j < 6; j++) {
            *dst |= *src++;
            dst++;
        }
    }
    user_free(buf, 5);
    for (i = 0; i < 0x83; i++) {
        g_SaveData.party.sharedCommandBits[i / 16] |= (1 << (i & 15));
    }
}

void MsDebugFullItem(void) {
    int i, j;
    for (i = 0; i < 0x70; i++) {
        int empty = -1;
        for (j = 0; j < 0x70; j++) {
            if (g_SaveData.itemIds[j] == 0x2000 + i) {
                g_SaveData.itemCounts[j] = 99;
                break;
            }
            if (g_SaveData.itemIds[j] == 0xFF && empty < 0) {
                empty = j;
            }
        }
        empty = i;
        if (empty >= 0) {
            g_SaveData.itemIds[empty] = 0x2000 + i;
            g_SaveData.itemCounts[empty] = 99;
        }
    }
}

void MsDebugAllItemsOne(void) {
    int i;
    for (i = 0; i < 0x70; i++) {
        g_SaveData.itemIds[i] = 0x2000 + i;
        g_SaveData.itemCounts[i] = 1;
    }
}

void MsDebugClearItems(void) {
    int i;
    for (i = 0; i < 0x70; i++) {
        g_SaveData.itemIds[i] = 0xFF;
        g_SaveData.itemCounts[i] = 0;
    }
}

void MsDebugAddItem(int d) {
    SaveData *s = &g_SaveData;
    int i;
    for (i = 0; i < 0x70; i++) {
        s->itemIds[i] = 0x2000 + i;
        s->itemCounts[i] = MsCheckRange(s->itemCounts[i] + d, 0, 99);
    }
}

void MsDebugSetAllSP(void) {
    int i;
    for (i = 0; i < 18; i++) {
        g_SaveData.slot[i].sphereLevels = 0x62;
    }
}

void MsDebugFullGill(void) {
    g_SaveGil = 999999899;
}

void MsDebugWeakAll(void) {
    int i;
    if (MsGetChrTop() != 0) {
        for (i = 0; i < 0x1F; i++) {
            MsGetChr(i)->params.currentHp = 1;
            MsSetChrWeak(i, -1);
        }
    }
}

void MsDebugWeakParty(int flag) {
    int i;
    if (MsGetChrTop() != 0) {
        for (i = 0; i < 0x12; i++) {
            BtlChr *c = MsGetChr(i);
            if (flag != 0) {
                c->params.currentHp = 1;
            } else {
                c->params.currentHp = c->params.maxHp;
            }
            MsSetChrWeak(i, -1);
        }
    }
}

void MsDebugWeakMonsters(int flag) {
    int i;
    if (MsGetChrTop() != 0) {
        for (i = 0x14; i < 0x1C; i++) {
            BtlChr *c = MsGetChr(i);
            if (flag != 0) {
                c->params.currentHp = 1;
            } else {
                c->params.currentHp = c->params.maxHp;
            }
            MsSetChrWeak(i, -1);
        }
    }
}

void MsDebugAbilityOne(void) {
    int i;
    int j;
    PartySlot *s;
    for (i = 0; i < 7; i++) {
        s = &g_SavePartySlots[i];
        for (j = 0; j < 20; j++) {
            if (s->modeUsesRemaining[j] != 0) {
                s->modeUsesRemaining[j] = 1;
            }
        }
    }
}

int MsGetSaveConfigStereo(void) {
    return g_SaveMenu.options.flags & 1;
}

void MsSetSaveConfigStereo(int on) {
    g_SaveMenu.options.flags = (g_SaveMenu.options.flags & ~1U) | (on & 1);
}

int MsGetSaveConfigCursorSave(void) {
    return (g_SaveMenu.options.flags >> 1) & 1;
}

void MsSetSaveConfigCursorSave(int on) {
    g_SaveMenu.options.flags = (g_SaveMenu.options.flags & ~2U) | ((on & 1) << 1);
}

int MsGetSaveConfigController(void) {
    return (g_SaveMenu.options.flags >> 2) & 1;
}

void MsSetSaveConfigController(int on) {
    g_SaveMenu.options.flags = (g_SaveMenu.options.flags & ~4U) | ((on & 1) << 2);
}

int MsGetSaveConfigHiragana(void) {
    return (g_SaveMenu.options.flags >> 3) & 1;
}

void MsSetSaveConfigHiragana(int on) {
    g_SaveMenu.options.flags = (g_SaveMenu.options.flags & ~8U) | ((on & 1) << 3);
}

int MsGetCheckEnglish(void) {
    return (FFXGetLang() == 1) ? 0 : -1;
}

void MsChangeBattleMessageFlag(void) {
    D_003172F0.f2147 = (D_003172F0.f2147 + 1) & 1;
}

int MsGetBattleMessageFlag(void) {
    int r = 0;
    if (MsGetCheckEnglish() != 0) {
        r = -1;
        if (g_BtlMessageOff != 0) {
            r = 0;
        }
    }
    return r;
}

int MsGetSaveConfigEnglish(void) {
    int a = FFXGetLang();
    s16 v;
    if (MsGetCheckEnglish() != 0 && a != 6) {
        v = g_SaveMenuOptionsHigh;
        return v & 1;
    }
    return 0;
}

int MsSetSaveConfigEnglish(int a) {
    int mode = FFXGetLang();
    if (MsGetCheckEnglish() != 0 && mode != 6) {
        g_SaveMenu.options.flags = (g_SaveMenu.options.flags & 0xFFFEFFFF) | ((a & 1) << 16);
    } else {
        g_SaveMenu.options.flags &= 0xFFFEFFFF;
    }
}

int MsGetSaveConfigVibrate(void) {
    return (g_SaveMenu.options.flags >> 4) & 1;
}

void MsSetSaveConfigVibrate(int on) {
    g_SaveMenu.options.flags = (g_SaveMenu.options.flags & ~0x10U) | ((on & 1) << 4);
}

int MsGetSaveConfigCreditName(void) {
    return (g_SaveMenu.options.flags >> 5) & 1;
}

void MsSetSaveConfigCreditName(int on) {
    g_SaveMenu.options.flags = (g_SaveMenu.options.flags & ~0x20U) | ((on & 1) << 5);
}

int MsGetSaveConfigSubTitle(void) {
    return (g_SaveMenu.options.flags >> 9) & 1;
}

void MsSetSaveConfigSubTitle(int on) {
    g_SaveMenu.options.flags = (g_SaveMenu.options.flags & ~0x200U) | ((on & 1) << 9);
}

int MsGetSaveConfigGuideMap(void) {
    return (g_SaveMenu.options.flags >> 6) & 1;
}

void MsSetSaveConfigGuideMap(int on) {
    g_SaveMenu.options.flags = (g_SaveMenu.options.flags & ~0x40U) | ((on & 1) << 6);
}

void *MsGetSaveWindow(int id, int kind, int *out_cnt) {
    u16 *res;
    int cnt = 0x14;
    int n, k;

    id &= 0xFF;
    if (!MsBtlChrNumCheck(id)) {
        id = 0;
    }
    MsGetChr(id);
    res = btl_ply_win[id].commands;

    switch (kind) {
    case 1:
        res = btl_ply_win[id].f78;
        cnt = 0x18;
        break;
    case 2:
        res = btl_ply_win[id].f48;
        cnt = 0x18;
        break;
    case 3:
        res = btl_ply_win[id].fA8;
        cnt = 0x20;
        break;
    case 14:
        res = btl_ply_win[id].fE8;
        cnt = 0x20;
        break;
    case 4:
        res = btl_ply_win[id].f128;
        cnt = 0x18;
        break;
    case 12:
        res = btl_ply_win[id].left;
        cnt = 8;
        break;
    case 13:
        res = btl_ply_win[id].f38;
        cnt = 8;
        break;
    case 5:
        res = D_003172F0.selection.shared.summons;
        cnt = 10;
        k = -1;
        for (id = 0, n = 0; id < 0x12; id++) {
            BtlChr *c = MsGetChr(id);
            if (c->f10 != 0 && MsGetRamChrSummon(id) != 0) {
                if (MsGetRamChrMegas(id) != 0) {
                    if (k == 0) {
                        continue;
                    }
                    k = 0;
                    id = 0x30FF;
                }
                res[n++] = id;
            }
        }
        for (; n < 0x1F; n++) {
            res[n] = 0xFF;
        }
        break;
    case 8:
        res = D_003172F0.selection.shared.party.characters;
        cnt = 0x1F;
        for (id = 0, n = 0; id < 0x12; id++) {
            BtlChr *c = MsGetChr(id);
            if (c->f10 != 0) {
                res[n++] = id;
            }
        }
        for (; n < 0x1F; n++) {
            res[n] = 0xFF;
        }
        break;
    case 9:
        res = D_003172F0.selection.active;
        cnt = 0x1F;
        n = 0;
        for (id = 0; id < 7; id++) {
            BtlChr *c;
            k = D_003172F0.activeParty[id];
            c = MsGetChr(k);
            if (k != 0xFF && c->f10 != 0 && c->condition.bytes.escaped == 0 && (c->participation.packed & BATTLE_ACTIVE_OR_SCRIPT_MASK) != 0) {
                res[n++] = k;
            }
        }
        for (id = 0; id < 0x12; id++) {
            BtlChr *c = MsGetChr(id);
            if (c->f10 != 0 && c->condition.bytes.escaped == 0 && (c->participation.packed & BATTLE_ACTIVE_OR_SCRIPT_MASK) != 0) {
                int add = 1;
                for (k = 0; k < n; k++) {
                    if (res[k] == id) {
                        add = 0;
                        break;
                    }
                }
                if (add != 0) {
                    res[n++] = id;
                }
            }
        }
        for (; n < 0x1F; n++) {
            res[n] = 0xFF;
        }
        break;
    case 18:
        res = D_003172F0.selection.selectable;
        cnt = 0x1F;
        n = 0;
        for (id = 0; id < 7; id++) {
            BtlChr *c;
            k = D_003172F0.activeParty[id];
            c = MsGetChr(k);
            if (k != 0xFF && c->hpListOn != 0 && c->f10 != 0 && c->condition.bytes.escaped == 0 && (c->participation.packed & BATTLE_ACTIVE_OR_SCRIPT_MASK) != 0) {
                res[n++] = k;
            }
        }
        for (id = 0; id < 0x12; id++) {
            BtlChr *c = MsGetChr(id);
            if (c->hpListOn != 0 && c->f10 != 0 && c->condition.bytes.escaped == 0 && (c->participation.packed & BATTLE_ACTIVE_OR_SCRIPT_MASK) != 0) {
                int add = 1;
                for (k = 0; k < n; k++) {
                    if (res[k] == id) {
                        add = 0;
                        break;
                    }
                }
                if (add != 0) {
                    res[n++] = id;
                }
            }
        }
        for (; n < 0x1F; n++) {
            res[n] = 0xFF;
        }
        break;
    case 10:
        res = D_003172F0.selection.inactive;
        cnt = 0x1F;
        n = 0;
        for (id = 0; id < 0x11; id++) {
            BtlChr *c;
            k = D_003172F0.reserves[id];
            c = MsGetChr(k);
            if (k != 0xFF && c->f10 != 0 && c->participation.bytes.active == 0 && c->condition.bytes.escaped == 0) {
                res[n++] = k;
            }
        }
        for (id = 0; id < 8; id++) {
            BtlChr *c = MsGetChr(id);
            if (c->f10 != 0 && c->participation.bytes.active == 0 && c->condition.bytes.escaped == 0) {
                int add = 1;
                for (k = 0; k < n; k++) {
                    if (res[k] == id) {
                        add = 0;
                        break;
                    }
                }
                if (add != 0) {
                    res[n++] = id;
                }
            }
        }
        for (; n < 0x1F; n++) {
            res[n] = 0xFF;
        }
        break;
    case 11: {
        register u32 mask __asm__("$20"); /* DEBT(REG): keep the participation mask in s4 across monster lookups. */
        res = D_003172F0.selection.monsters;
        cnt = 8;
        id = 0;
        n = 0;
        mask = BATTLE_ACTIVE_OR_SCRIPT_MASK;
        for (; id < 8; id++) {
            BtlChr *c = MsGetMon(id);
            if (c->f10 == 0) continue;
            if (c->condition.bytes.escaped != 0) continue;
            if ((c->participation.packed & mask) == 0) continue;
            res[n++] = id + 0x14;
        }
        for (; n < 8; n++) {
            D_003172F0.selection.monsters[n] = 0xFF;
        }
        break;
    }
    case 6:
        res = D_003172F0.inventory.items;
        cnt = 0x14;
        break;
    case 17:
        res = D_003172F0.inventory.useItems;
        cnt = 0x32;
        break;
    case 20:
        res = g_SaveData.itemIds;
        cnt = 0x70;
        break;
    case 7:
        res = btl_ply_win[id].weapons;
        cnt = 0xC8;
        break;
    case 15:
        res = btl_ply_win[id].armor;
        cnt = 0xC8;
        break;
    case 21:
        res = &D_003172F0.selection.command;
        *res = 0x3121;
        cnt = 1;
        break;
    case 22:
        res = &D_003172F0.selection.command;
        *res = 0x3122;
        cnt = 1;
        break;
    }

    if (out_cnt != 0) {
        *out_cnt = cnt;
    }
    return res;
}

char *MsGetSaveChrName(int id) {
    if (MsBtlChrNumCheck(id)) {
        return g_SaveChrNames[id];
    }
    return 0;
}

int MsGetSaveChrNameSize(int v) {
    return 0x14;
}

int MsGetSavePlyJoin(int id) {
    return g_SavePartySlots[(u8)id].partyFlags & 1;
}

int MsGetSavePlyJoined(int id) {
    return (g_SavePartySlots[(u8)id].partyFlags >> 4) & 1;
}

void MsSetSavePlyBit4(u8 id, int on) {
    g_SavePartySlots[id].partyFlags = (g_SavePartySlots[id].partyFlags & ~0x10) | ((on & 1) << 4);
}

u8 *MsGetSaveOutParty(int *n);

void MsSetSavePlyJoin(int id, int join)
{
    int c;
    int i;
    u8 *p;

    id &= 0xFF;
    if (join != 0) {
        MsChangeWeaponInvisible(id, 0);
        g_SavePartySlots[id].partyFlags = (g_SavePartySlots[id].partyFlags & ~1) | (join & 1);
        g_SavePartySlots[id].partyFlags = (g_SavePartySlots[id].partyFlags & ~0x10) | ((join & 1) << 4);
        if (id < 8) {
            int not_in;
            p = MsGetSaveInParty(0);
            not_in = 1;
            {
                c = p[0];
                i = 0;
                goto chk_in; /* DEBT(GOTO): preserve ee-gcc CFG */
                do {
                    if (++i >= 0x14) {
                        goto not_found; /* DEBT(GOTO): preserve ee-gcc CFG */
                    }
                    c = p[i];
chk_in:;
                } while (c != id);
            }
            not_in = 0;
not_found:;
            if (not_in != 0) {
                int cnt;
                p = MsGetSaveOutParty(&cnt);
                for (i = 0; i < cnt; i++) {
                    c = p[i];
                    if (c == 0xFF) {
                        p[i] = id;
                        break;
                    }
                }
            }
        }
    } else {
        if (MsGetSavePlyLeft(id) == 0) {
            g_SavePartySlots[id].partyFlags &= ~1;
            p = MsGetSaveInParty(0);
            for (i = 0; i < 0x14; i++) {
                u8 *q = &p[i];
                c = *q;
                if (c == id) {
                    *q = 0xFF;
                    break;
                }
            }
        }
    }
    MsSaveEncountCheck();
}

int MsExchangeSaveParty(int a, int b) {
    int idx = -1;
    u8 *p = MsGetSaveInParty(0);
    int i;

    if (a < 0) {
        a = 0xFF;
    }
    for (i = 0; i < 17; i++) {
        if (p[i + 3] != 0xFF && p[i + 3] >= 8) {
            p[i + 3] = 0xFF;
        }
    }
    for (i = 0; i < 17; i++) {
        if (p[i + 3] == a) {
            idx = i + 3;
            break;
        }
    }
    if (idx < 0) {
        for (i = 0; i < 3; i++) {
            if (p[i] == a) {
                idx = i;
                break;
            }
        }
    }
    if (idx < 0 && MsGetSavePlyJoin(a) != 0) {
        for (i = 0; i < 17; i++) {
            if (p[i + 3] == 0xFF) {
                idx = i + 3;
                break;
            }
        }
        if (idx < 0) {
            for (i = 0; i < 3; i++) {
                if (p[i] == 0xFF) {
                    idx = i;
                    break;
                }
            }
        }
    }
    if (idx >= 0 && b >= 0) {
        u8 *dst = &p[b];
        int prev = *dst;
        if (prev >= 8) {
            prev = 0xFF;
        }
        if ((a == 0xFF || MsGetSavePlyFix(a) == 0) && (prev == 0xFF || MsGetSavePlyFix(prev) == 0)) {
            p[idx] = prev;
            *dst = a;
            return -1;
        }
    }
    return 0;
}

int MsGetSavePlyLeft(u8 id) {
    return (g_SavePartySlots[id].partyFlags >> 1) & 1;
}

void MsSetSavePlyLeft(u8 id, int on) {
    g_SavePartySlots[id].partyFlags = (g_SavePartySlots[id].partyFlags & ~2) | ((on & 1) << 1);
}

int MsGetSavePlyFix(int id) {
    return (g_SavePartySlots[(u8)id].partyFlags >> 2) & 1;
}

void MsSetSavePlyFix(u8 id, int on) {
    g_SavePartySlots[id].partyFlags = (g_SavePartySlots[id].partyFlags & ~4) | ((on & 1) << 2);
}

void MsGetSavePartyMember(int *a, int *b, int *c) {
    if (a != 0) {
        *a = g_SaveInParty[0];
    }
    if (b != 0) {
        *b = g_SaveInParty[1];
    }
    if (c != 0) {
        *c = g_SaveInParty[2];
    }
}

void MsSetSavePartyMember(int a, int b, int c) {
    MsExchangeSaveParty(a, 0);
    MsExchangeSaveParty(b, 1);
    MsExchangeSaveParty(c, 2);
}

SaveData *MsGetSaveEventAddress(void) {
    return &g_SaveData;
}

void MsSetSaveParty(void) {
    int i;
    for (i = 0; i < 3; i++) {
        g_SaveInParty[i] = g_BtlParty[i];
    }
}

void MsSetSaveOutParty(void) {
    SaveData *s = &g_SaveData;
    u8 *d = s->party.reserve;
    int i;

    for (i = 0; i < 17; i++) {
        *d++ = g_MsPartyReserveList[i];
    }
}

typedef struct {
    u8 pad0[0x52];
    u8 item52[2];
    u8 pad54[0x7B - 0x54];
    u8 f7B;
    u8 f7C;
    u8 f7D;
    u8 pad7E[0x90 - 0x7E];
    s32 f90;
    s32 f94;
    u8 pad98[0x198 - 0x98];
    u8 f198;
} BtlChrSub200;

void MsSetSaveData(void) {
    int i;
    PartySlot *s;

    MsReturnParty();
    MsSetSaveParty();
    MsSetSaveOutParty();
    s = g_SavePartySlots;
    for (i = 0; i < 18; i++, s++) {
        BtlChrSub200 *c = (BtlChrSub200 *)((u8 *)MsGetChr(i) + 0x200);
        int cnt;
        s->weapon = c->item52[0];
        s->armor = c->item52[1];
        cnt = c->f198;
        if (c->f90 > 0 || cnt != 0) {
            s->hp = c->f90;
        } else {
            s->hp = 1;
        }
        s->mp = c->f94;
        if (cnt != 0) {
            if (--cnt <= 0) {
                cnt = 0;
                s->hp = s->maxHp;
                s->mp = s->maxMp;
            }
        }
        s->recoveryBattles = cnt;
        s->hp = MsCheckRange(s->hp, 0, s->maxHp);
        s->mp = MsCheckRange(s->mp, 0, s->maxMp);
        s->overdriveMode = c->f7B;
        s->overdrive = c->f7C;
        s->overdriveMax = c->f7D;
    }
    for (i = 8; i < 18; i++) {
        MsSetSaveParam(i);
    }
}

s32 MsGetSaveBattleCount(void) {
    return g_SaveBattleCount;
}

void *MsGetSaveAbilityMap(void) {
    return g_SaveAbilityMap;
}

void *MsGetSaveWalkMap(void) {
    return g_SaveWalkMap;
}

s32 MsGetGIL(void) {
    return g_SaveGil;
}

void MsSetGIL(s32 gil) {
    if (gil < 0) {
        gil = 0;
    }
    if (gil > 999999999) {
        gil = 999999999;
    }
    g_SaveGil = gil;
}

int MsPayGIL(int cost) {
    int r = -1;
    int left = g_SaveData.party.gil - cost;
    if (left >= 0) {
        g_SaveData.party.gil = left;
        r = 0;
    }
    MsSetGIL(g_SaveData.party.gil);
    return r;
}

s32 func_001BE5A0(u8 id) {
    return g_SaveData.slot[id].ap;
}

s32 func_001BE5C0(int id) {
    return g_SaveData.slot[(u8)id].nextAp;
}

int MsGetNextAP(int a0) {
    BattlePlayerData *player = MsGetExcelData(a0, g_MsPlayerDataTable, 0);
    int lvl = g_SaveData.slot[a0].sphereLevels + g_SaveData.slot[a0].sphereLevelsUsed;
    if (lvl < 0x65) {
        int lvl2 = lvl * lvl;
        return ((lvl * player->apCubic * lvl2) / 100) + ((lvl2 * player->apQuadratic) / 10) + ((lvl + 1) * player->apLinear);
    }
    return player->apAfterLevel100;
}

u32 MsSaveAddAP(int a, int b) {
    u8 i = a;
    int add = MsCheckRange(b, 0, 999999999);
    u32 next;
    g_SaveData.slot[i].ap = MsCheckRange(g_SaveData.slot[i].ap + add, 0, 999999999);
    g_SaveData.slot[i].nextAp = MsCheckRange(g_SaveData.slot[i].nextAp + add, 0, 999999999);
    while (1) {
        next = MsGetNextAP(i);
        if ((u32)g_SaveData.slot[i].nextAp >= next && (s32)next > 0 && g_SaveData.slot[i].sphereLevels < 99) {
            g_SaveData.slot[i].nextAp -= next;
            g_SaveData.slot[i].sphereLevels = MsCheckRange(g_SaveData.slot[i].sphereLevels + 1, 0, 99);
            continue;
        }
        break;
    }
    return next;
}

int func_001BE7B8(int id) {
    return g_SaveData.slot[(u8)id].sphereLevels;
}

int MsPaySaveSP(int a, int n) {
    u8 i = a;
    int v = g_SaveData.slot[i].sphereLevels - n;

    if (v >= 0) {
        g_SaveData.slot[i].sphereLevels = v;
        g_SaveData.slot[i].sphereLevelsUsed = MsCheckRange(g_SaveData.slot[i].sphereLevelsUsed + n, 0, 101);
        return 0;
    }
    return -1;
}

PartySlot *MsGetSavePlayerPtr(int id) {
    if ((u8)id < 0x12) {
        return &g_SavePartySlots[(u8)id];
    }
    return 0;
}

void MsSetSaveParamAll(void) {
    int i;
    g_BtlEncountOn = 1;
    for (i = 0; i < 18; i++) {
        MsSetSaveParam(i);
    }
}

SphereGridBonuses *MsGetChrAbilityMap(int i, PartyStatBlock *out);

void MsSetSaveParam(int id)
{
    PartyStatBlock a;
    PartyStatBlock pct;
    PartyStatBlock st;
    PartySlot *p = &g_SavePartySlots[id];
    int i = 0, j = 0, k = 0; /* DEBT(FAKE): preserve the spill order of the three stat blocks. */
    int max;

    for (i = 0; i < 14; i++) {
        a.values[i] = 0;
        pct.values[i] = 0;
    }
    if (id >= 8) {
        BattlePlayerData *e = MsGetExcelData(id, D_003172F0.playerTable, 0);
        int sum;
        int n;

        MsGetChrAbilityMap(1, &st);
        st.fields.maxHp = MsCheckRange(st.fields.maxHp, 0, 9999);
        st.fields.maxMp = MsCheckRange(st.fields.maxMp, 0, 999);
        st.fields.stats[0] = MsCheckRange(st.fields.stats[0], 1, 255);
        st.fields.stats[1] = MsCheckRange(st.fields.stats[1], 1, 255);
        st.fields.stats[2] = MsCheckRange(st.fields.stats[2], 1, 255);
        st.fields.stats[3] = MsCheckRange(st.fields.stats[3], 1, 255);
        st.fields.stats[4] = MsCheckRange(st.fields.stats[4], 1, 255);
        st.fields.stats[5] = MsCheckRange(st.fields.stats[5], 1, 255);
        st.fields.stats[6] = MsCheckRange(st.fields.stats[6], 0, 255);
        st.fields.stats[7] = MsCheckRange(st.fields.stats[7], 1, 255);
        sum = st.fields.stats[0] + st.fields.stats[1] + st.fields.stats[2] + st.fields.stats[3] + st.fields.stats[4] + st.fields.stats[6] + st.fields.stats[7] + st.fields.maxHp / 100 + st.fields.maxMp / 10;
        a.fields.maxHp = sum * e->hpMultiplier + st.fields.maxHp * e->summonerHpPercent / 100;
        a.fields.maxMp = sum * e->mpMultiplierTenths / 10 + st.fields.maxMp * e->summonerMpPercent / 100;
        a.fields.stats[0] = sum / e->growth[0].divisor + st.fields.stats[0] * e->growth[0].summonerTenths / 10;
        a.fields.stats[1] = sum / e->growth[1].divisor + st.fields.stats[1] * e->growth[1].summonerTenths / 10;
        a.fields.stats[2] = sum / e->growth[2].divisor + st.fields.stats[2] * e->growth[2].summonerTenths / 10;
        a.fields.stats[3] = sum / e->growth[3].divisor + st.fields.stats[3] * e->growth[3].summonerTenths / 10;
        a.fields.stats[4] = sum / e->growth[4].divisor + st.fields.stats[4] * e->growth[4].summonerTenths / 10;
        a.fields.stats[5] = st.fields.stats[5];
        a.fields.stats[6] = sum / e->growth[5].divisor + st.fields.stats[6] * e->growth[5].summonerTenths / 10;
        a.fields.stats[7] = sum / e->growth[6].divisor + st.fields.stats[7] * e->growth[6].summonerTenths / 10;
        n = (u32)g_SaveMenu.battleCount / 30;
        if (n > 0) {
            AeonStatMinimum *q;

            if (n > 20) {
                n = 20;
            }
            q = MsGetExcelData((n - 1) * 10 + id - 8, D_003172F0.aeonMinimumTable, 0);
            if (a.fields.maxHp < q->hp) a.fields.maxHp = q->hp;
            if (a.fields.maxMp < q->mp) a.fields.maxMp = q->mp;
            if (a.fields.stats[0] < q->strength) a.fields.stats[0] = q->strength;
            if (a.fields.stats[1] < q->defense) a.fields.stats[1] = q->defense;
            if (a.fields.stats[2] < q->magic) a.fields.stats[2] = q->magic;
            if (a.fields.stats[3] < q->magicDefense) a.fields.stats[3] = q->magicDefense;
            if (a.fields.stats[7] < q->accuracy) a.fields.stats[7] = q->accuracy;
            if (a.fields.stats[6] < q->evasion) a.fields.stats[6] = q->evasion;
            if (a.fields.stats[4] < q->agility) a.fields.stats[4] = q->agility;
        }
        a.fields.maxHp += p->baseHp;
        a.fields.maxMp += p->baseMp;
        a.fields.stats[0] += p->baseStats[0];
        a.fields.stats[1] += p->baseStats[1];
        a.fields.stats[2] += p->baseStats[2];
        a.fields.stats[3] += p->baseStats[3];
        a.fields.stats[4] += p->baseStats[4];
        a.fields.stats[5] += p->baseStats[5];
        a.fields.stats[6] += p->baseStats[6];
        a.fields.stats[7] += p->baseStats[7];
    } else {
        SphereGridBonuses *w = MsGetChrAbilityMap(id, &a);

        if (w != 0) {
            for (i = 0; i < 6; i++) {
                p->commandBits[i] |= w->commandBits[i];
            }
        }
    }
    if (id == 5) {
        for (i = 0x3041; i < 0x3054; i++) {
            if (MsGetSaveCommand(id, i) != 0) {
                MsSetSaveCommand(id, i + 0x37, 1);
            }
        }
    }
    {
        u16 *d = p->abilityFlags;

        for (k = 2; k >= 0; k--) {
            d[k] = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        SaveEquipment *w = MsGetSaveWeapon(i == 0 ? p->weapon : p->armor, 0);

        if (w != 0) {
            for (j = 0; j < 4; j++) {
                int ab = w->abilities[j];

                if (ab != 0 && ab != 0xFF) {
                    BattleAutoAbility *g = MsGetExcelData(ab & 0xFFF, D_003172F0.autoAbilityTable, 0);
                    int bits, v;

                    {
                        u16 *d = p->abilityFlags;

                        for (k = 0; k < 3; k++) {
                            d[k] |= g->abilityFlags[k];
                        }
                    }
                    bits = g->statMask;
                    v = g->statPercent;
                    for (k = 0; k < 14; k++) {
                        if ((bits >> k) & 1) {
                            pct.values[k] += v;
                        }
                    }
                }
            }
        }
    }
    for (k = 0; k < 14; k++) {
        if (pct.values[k] != 0) {
            a.values[k] += a.values[k] * pct.values[k] / 100;
        }
    }
    {
        BattleDamagePercent *mod = &g_MsDamagePercentMods[id];
        mod->physicalBoost = pct.fields.physicalBoost;
        mod->magicBoost = pct.fields.magicBoost;
        mod->physicalReduction = pct.fields.physicalReduction;
        mod->magicReduction = pct.fields.magicReduction;
    }
    max = 9999;
    if ((p->abilityFlags[1] >> BTL_AB1_BREAK_HP_LIMIT) & 1) {
        max = 99999;
    }
    p->maxHp = MsCheckRange(a.fields.maxHp, 0, max);
    max = 999;
    if ((p->abilityFlags[1] >> BTL_AB1_BREAK_MP_LIMIT) & 1) {
        max = 9999;
    }
    p->maxMp = MsCheckRange(a.fields.maxMp, 0, max);
    p->stats[0] = MsCheckRange(a.fields.stats[0], 1, 255);
    p->stats[1] = MsCheckRange(a.fields.stats[1], 1, 255);
    p->stats[2] = MsCheckRange(a.fields.stats[2], 1, 255);
    p->stats[3] = MsCheckRange(a.fields.stats[3], 1, 255);
    p->stats[4] = MsCheckRange(a.fields.stats[4], 1, 255);
    p->stats[5] = MsCheckRange(a.fields.stats[5], 1, 255);
    p->stats[6] = MsCheckRange(a.fields.stats[6], 0, 255);
    p->stats[7] = MsCheckRange(a.fields.stats[7], 1, 255);
    p->hp = MsCheckRange(p->hp, 0, p->maxHp);
    p->mp = MsCheckRange(p->mp, 0, p->maxMp);
    if (MsGetSavePlyJoin(id) != 0 && ((p->abilityFlags[2] >> BTL_AB2_NO_ENCOUNTERS) & 1)) {
        g_BtlEncountOn = 0;
    }
}


SphereGridBonuses *MsGetChrAbilityMap(int i, PartyStatBlock *out) {
    PartySlot *p = &g_SavePartySlots[i];
    SphereGridBonuses *e = MsGetAbilityMap(i);
    s32 w20 = p->baseHp;
    s32 w24;
    u8 b0, b1, b2, b3, b4, b5, b6, b7;

    out->fields.maxHp = w20;
    w24 = p->baseMp;
    out->fields.maxMp = w24;
    b0 = p->baseStats[0];
    out->fields.stats[0] = b0;
    b1 = p->baseStats[1];
    out->fields.stats[1] = b1;
    b2 = p->baseStats[2];
    out->fields.stats[2] = b2;
    b3 = p->baseStats[3];
    out->fields.stats[3] = b3;
    b4 = p->baseStats[4];
    out->fields.stats[4] = b4;
    b5 = p->baseStats[5];
    out->fields.stats[5] = b5;
    b6 = p->baseStats[6];
    out->fields.stats[6] = b6;
    b7 = p->baseStats[7];
    out->fields.stats[7] = b7;
    if (e != 0) {
        out->fields.maxHp = e->hpUnits * 50 + w20;
        out->fields.maxMp = w24 + e->mpUnits * 5;
        out->fields.stats[0] = b0 + e->stats[0];
        out->fields.stats[1] = b1 + e->stats[1];
        out->fields.stats[2] = b2 + e->stats[2];
        out->fields.stats[3] = b3 + e->stats[3];
        out->fields.stats[4] = b4 + e->stats[4];
        out->fields.stats[5] = b5 + e->stats[5];
        out->fields.stats[6] = b6 + e->stats[6];
        out->fields.stats[7] = b7 + e->stats[7];
    }
    return e;
}

u8 MsSaveEncountCheck(void) {
    int i;
    D_003172F0.f107 = 1;
    for (i = 0; i < 0x12; i++) {
        if (MsGetSavePlyJoin(i) != 0 && ((g_SavePartySlots[i].abilityFlags[2] >> BTL_AB2_NO_ENCOUNTERS) & 1)) {
            D_003172F0.f107 = 0;
        }
    }
    return D_003172F0.f107;
}

void MsInitParamData(void) {
    MsStructClear(g_MsDamagePercentMods, sizeof(g_MsDamagePercentMods));
}

int MsGetSaveChrMan(int a) {
    BattlePlayerData *e = MsGetExcelData(a, g_MsPlayerDataTable, 0);

    return e->flags & 1;
}

int MsGetSaveChrFemale(int a) {
    BattlePlayerData *e = MsGetExcelData(a, g_MsPlayerDataTable, 0);

    return (e->flags >> 1) & 1;
}

int MsGetSaveChrSummon(int a) {
    BattlePlayerData *e = MsGetExcelData(a, g_MsPlayerDataTable, 0);

    return (e->flags >> 2) & 1;
}

SaveMenu *MsGetSaveMenu(void) {
    return &g_SaveMenu;
}

SaveCommandPanel *MsGetSaveMenuPanel(void) {
    return &g_SaveMenuPanel;
}

void *MsGetSaveEventFlag(void) {
    return g_SaveEventFlags;
}

void *func_001BF420(void) {
    return D_0031D31C;
}

u8 *MsGetSaveInParty(int *n) {
    if (n != 0) {
        *n = 3;
    }
    return g_SaveInParty;
}

u8 *MsGetSaveOutParty(int *n) {
    if (n != 0) {
        *n = 0x11;
    }
    return g_SaveOutParty;
}

void MsSaveAddHP(int id, int add) {
    PartySlot *p = MsGetSavePlayerPtr(id);
    p->hp += add;
    p->hp = MsCheckRange(p->hp, 0, p->maxHp);
}

void MsSaveAddMP(int id, int add) {
    PartySlot *p = MsGetSavePlayerPtr(id);
    p->mp += add;
    p->mp = MsCheckRange(p->mp, 0, p->maxMp);
}

int MsSetSaveCommand(int id, int cmd, int on) {
    if ((cmd >> 12) == 3) {
        int i;
        int inv;
        int m;
        if (cmd < 0x3060) {
            PartySlot *p;
            cmd &= 0xFFF;
            p = &g_SavePartySlots[id];
            i = cmd / 16;
            cmd &= 15;
            inv = (1 << cmd) ^ 0xFFFF;
            m = 1 << cmd;
            if (!on) {
                m = 0;
            }
            p->commandBits[i] = (p->commandBits[i] & inv) | m;
        } else {
            SaveData *p;
            cmd -= 0x3060;
            cmd &= 0xFFF;
            p = &g_SaveData;
            i = cmd / 16;
            cmd &= 15;
            inv = (1 << cmd) ^ 0xFFFF;
            m = 1 << cmd;
            if (!on) {
                m = 0;
            }
            p->party.sharedCommandBits[i] = (p->party.sharedCommandBits[i] & inv) | m;
        }
        if (MsGetChrTop() != 0) {
            MsSetRamChrAbility(id, MsGetChr(id));
        }
        return 1;
    }
    return 0;
}

int MsGetSaveCommand(int id, int cmd) {
    int r = 0;
    if ((cmd >> 12) == 3) {
        int i;
        int m;
        if (cmd < 0x3060) {
            PartySlot *p;
            cmd &= 0xFFF;
            p = &g_SavePartySlots[id];
            i = cmd / 16;
            cmd &= 15;
            m = 1 << cmd;
            if (p->commandBits[i] & m) {
                r = 1;
            }
        } else {
            SaveData *p;
            cmd -= 0x3060;
            cmd &= 0xFFF;
            p = &g_SaveData;
            i = cmd / 16;
            cmd &= 15;
            m = 1 << cmd;
            if (p->party.sharedCommandBits[i] & m) {
                r = 1;
            }
        }
    }
    return r;
}

typedef struct {
    u8 pad0[0x50];
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    u8 pad60[0x34];
} PartySlotInfo;

typedef struct {
    u8 pad0[0x55CC];
    PartySlotInfo slot[18];
} SaveDataInfoView;

extern SaveDataInfoView _sd_info_view __asm__("g_SaveData");

int MsSaveAddInfoData(int id, int kind) {
    register int ret __asm__("$4") = 0;

    if (id < 0x12 && (u8)g_BtlBattleType != 2) {
        switch (kind) {
        case 0:
            ret = MsCheckRange(_sd_info_view.slot[id].f50 + 1, 0, 999999999);
            _sd_info_view.slot[id].f50 = ret;
            break;
        case 1:
            ret = MsCheckRange(_sd_info_view.slot[id].f54 + 1, 0, 999999999);
            _sd_info_view.slot[id].f54 = ret;
            break;
        case 2:
            ret = MsCheckRange(_sd_info_view.slot[id].f58 + 1, 0, 999999999);
            _sd_info_view.slot[id].f58 = ret;
            break;
        case 3:
            ret = MsCheckRange(_sd_info_view.slot[id].f5C + 1, 0, 999999999);
            _sd_info_view.slot[id].f5C = ret;
            break;
        }
    }
    return ret;
}

int MsGetSaveCommandMenuPanel(int cmd) {
    int r = 0;
    if ((cmd >> 12) == 3) {
        SaveCommandPanel *p = MsGetSaveMenuPanel();
        int i;
        int m;
        if (cmd < 0x3060) {
            cmd &= 0xFFF;
            i = cmd / 16;
            cmd &= 15;
            m = 1 << cmd;
            if (p->characterBits[i] & m) {
                r = 1;
            }
        } else {
            cmd -= 0x3060;
            cmd &= 0xFFF;
            i = cmd / 16;
            cmd &= 15;
            m = 1 << cmd;
            if (i < 10) {
                if (p->sharedBits[i] & m) {
                    r = 1;
                }
            }
        }
    }
    return r;
}

int MsSetSaveCommandMenuPanel(int cmd, int enabled)
{
    int result = 0;
    if ((cmd >> 12) == 3) {
        SaveCommandPanel *p = MsGetSaveMenuPanel();
        int i, clear;
        int mask;
        if (cmd < 0x3060) {
            cmd &= 0xfff;
            i = cmd / 16;
            cmd &= 15;
            mask = 1 << cmd;
            clear = mask ^ 0xffff;
            result = 0;
            if (enabled) result = mask;
            p->characterBits[i] = (p->characterBits[i] & clear) | result;
        } else {
            register int m2 __asm__("$4"); /* DEBT(REG): keep the shared command mask in a0 while result may be cleared. */
            cmd -= 0x3060;
            cmd &= 0xfff;
            i = cmd / 16;
            cmd &= 15;
            m2 = 1 << cmd;
            result = m2;
            /* DEBT(FAKE): empty asm barrier prevents folding the conditional zero into movn. */
            __asm__("" : "+r"(result));
            if (!enabled) result = 0;
            clear = m2 ^ 0xffff;
            if (i < 10) p->sharedBits[i] = (p->sharedBits[i] & clear) | result;
        }
    }
    return result;
}

