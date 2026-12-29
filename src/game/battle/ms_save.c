/* tu_190 0x1bc440-0x1bf978: low; ~Ms (config/tu_map.tsv) */
/* Access to the party part of the save data, used by battle, menus and event scripts: who is in the party, gil, AP
 * and sphere levels, learned commands, options and names. It fills the save for a new game from the start tables on
 * disc, computes the final stats of characters and aeons from base values, Sphere Grid and equipment, and writes the
 * party back to the save when a battle ends. The first part also has debug functions (all items, full stats). */
#include "common.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"
#include "ffx/battle_fx_ext.h"
#include "ffx/battle_ids.h"
#include "ffx/menu_caption.h"
#include "ffx/btl_menu_window.h"

/* Initial save tables in the kernel file group. */
enum SaveInitFile {
    INIT_PLAYERS = 1,
    INIT_OPTIONS = 3,
    INIT_PARTY = 4,
    INIT_EQUIPMENT = 5,
    INIT_COMMAND_PANEL = 31
};

enum {
    INIT_FILE_GROUP = 0xD,
    INIT_BUFFER_ALIGN = 64,
    INIT_EQUIPMENT_LIMIT = 35,
    DEBUG_PLAYER_COMMAND_ROW = 18,
    DEBUG_AEON_COMMAND_ROW = 19,
    SAVE_ITEM_CAPACITY = (int)(sizeof(g_SaveData.itemIds) / sizeof(u16)),
    SAVE_FRONT_SLOTS = 3,
    SAVE_MEMBER_SLOTS = (int)sizeof(g_SaveData.party.members),
    SAVE_RESERVE_SLOTS = SAVE_MEMBER_SLOTS - SAVE_FRONT_SLOTS,
    AEON_SLOTS = BTL_PLAYER_SLOTS - BTL_VALEFOR,
    GIL_COMMAND = 0x3121,
    GIL_COMMAND_ALT = 0x3122,
    SAVE_COUNTER_MAX = 999999999,
    SPHERE_LEVEL_MAX = 99,
    CONSTANT_AP_LEVEL = 101,
    FIRST_SHARED_COMMAND = BTL_CMD_SPIRAL_CUT,
    PLAYER_COMMAND_WORDS = (FIRST_SHARED_COMMAND - BTL_CMD_ATTACK) / 16,
    DEBUG_SHARED_COMMANDS = BTL_CMD_ZANMATO - FIRST_SHARED_COMMAND + 1
};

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
    GetCD()->selectGroup(INIT_FILE_GROUP);

    sz = GetCD()->fileSize(INIT_OPTIONS);
    Sg_MemSetAlign(INIT_BUFFER_ALIGN);
    buf = user_malloc(sz, MEM_OWNER_MASA, g_MsSaveInitConfMemLabel, -1);
    GetCD()->readFile(INIT_OPTIONS, buf, 0, 0);
    GetCD()->sync(0);
    g_SaveData.menu = *(SaveMenu *)MsGetExcelData(0, buf, 0);
    user_free(buf, MEM_OWNER_MASA);

    sz = GetCD()->fileSize(INIT_PARTY);
    Sg_MemSetAlign(INIT_BUFFER_ALIGN);
    buf = user_malloc(sz, MEM_OWNER_MASA, g_MsSaveInitPartyMemLabel, -1);
    GetCD()->readFile(INIT_PARTY, buf, 0, 0);
    GetCD()->sync(0);
    g_SaveData.party = *(SaveParty *)MsGetExcelData(0, buf, 0);
    user_free(buf, MEM_OWNER_MASA);

    sz = GetCD()->fileSize(INIT_EQUIPMENT);
    Sg_MemSetAlign(INIT_BUFFER_ALIGN);
    buf = user_malloc(sz, MEM_OWNER_MASA, g_MsSaveInitWeaponMemLabel, -1);
    GetCD()->readFile(INIT_EQUIPMENT, buf, 0, 0);
    GetCD()->sync(0);
    {
        void *first = 0;
        for (i = 0; i < EQUIPMENT_SLOTS; i++) {
            SaveEquipment *dst = &g_SaveEquipment[i];
            SaveEquipment *p = MsGetExcelData(i, buf, &str_tbl);
            if (first == 0) {
                first = p;
            } else if (first == p) {
                break;
            }
            if (i >= INIT_EQUIPMENT_LIMIT && btl.loadExtraEquipment == 0) {
                break;
            }
            *dst = *p;
            if (dst->owner < BTL_MAIN_PARTY) {
                dst->nameId = MsWeaponNameNum(p);
                MsWeaponName(dst->nameId, dst->owner, 0, &dst->model);
            }
        }
    }
    user_free(buf, MEM_OWNER_MASA);

    sz = GetCD()->fileSize(INIT_PLAYERS);
    Sg_MemSetAlign(INIT_BUFFER_ALIGN);
    buf = user_malloc(sz, MEM_OWNER_MASA, g_MsSaveInitPlyMemLabel, -1);
    GetCD()->readFile(INIT_PLAYERS, buf, 0, 0);
    GetCD()->sync(0);
    for (i = 0; i < BTL_PLAYER_SLOTS; i++) {
        PartySlot *p = MsGetExcelData(i, buf, &str_tbl);
        u8 *name_dst;
        u8 *name_src;
        g_SaveData.slot[i] = *p;
        name_dst = (u8 *)g_SaveData.names[i];
        name_src = str_tbl + p->nameOffset;
        /* PAL copies the full field even for names near the end of the string table. */
        for (j = 0; j < (int)sizeof(SaveCharacterName); j++) {
            *name_dst++ = name_src[j];
        }
    }
    user_free(buf, MEM_OWNER_MASA);

    sz = GetCD()->fileSize(INIT_COMMAND_PANEL);
    Sg_MemSetAlign(INIT_BUFFER_ALIGN);
    buf = user_malloc(sz, MEM_OWNER_MASA, g_MsSaveInitMenuPanelMemLabel, -1);
    GetCD()->readFile(INIT_COMMAND_PANEL, buf, 0, 0);
    GetCD()->sync(0);
    g_SaveData.commandPanel = *(SaveCommandPanel *)MsGetExcelData(0, buf, 0);
    user_free(buf, MEM_OWNER_MASA);

    MsRandMize(g_SaveData.party.seedOffset + (s32)TkGetTotalSyncVCounter());

    j = 0;
    for (i = 0; i < (int)sizeof(g_SaveData.party.startingCounts); i++) {
        if (g_SaveData.party.startingItems[i] != 0xFFFF && g_SaveData.party.startingCounts[i] != 0) {
            g_SaveData.itemIds[j] = g_SaveData.party.startingItems[i];
            g_SaveData.itemCounts[j] = g_SaveData.party.startingCounts[i];
            j++;
            MsSetItemCheck(g_SaveData.party.startingItems[i], MsGetItemCheck());
        }
    }
    /* A fresh save clears all 256 entries. The combat inventory uses 112. */
    for (; j < SAVE_ITEM_CAPACITY; j++) {
        g_SaveData.itemIds[j] = SLOT_EMPTY;
        g_SaveData.itemCounts[j] = 0;
    }

#if !defined(FFX_BTL_EARLY) && !defined(FFX_TARGET_OCT26)
    MsSetSaveConfigEnglish(0);
#endif
    MsInitSaveWeaponEquipFlag();
    TkInitSaveWork();
    AbmapBuildInitialSave(g_SaveAbilityMap);
}

void MsDebugFullMember(void) {
    int i;
    for (i = 0; i < BTL_PLAYER_SLOTS; i++) {
        MsSetSavePlyJoin(i, 1);
    }
    MsSaveEncountCheck();
}

#ifndef FFX_BTL_LEGACY
void MsDebugFullStats(void) {
    int i;
    for (i = 0; i < BTL_PLAYER_SLOTS; i++) {
        PartySlot *s = &g_SavePartySlots[i];
        s->baseHp = BTL_HP_BREAK_CAP;
        s->hp = BTL_HP_BREAK_CAP;
        s->baseMp = BTL_MP_BREAK_CAP;
        s->mp = BTL_MP_BREAK_CAP;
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
#endif

void MsDebugFullSummon(void) {
    int i;
    for (i = BTL_VALEFOR; i < BTL_PLAYER_SLOTS; i++) {
        MsSetSavePlyJoin(i, 1);
    }
}


void MsDebugFullCommand(void) {
    int i, j;
    int sz;
    void *buf;

    GetCD()->selectGroup(INIT_FILE_GROUP);
    sz = GetCD()->fileSize(INIT_PLAYERS);
    Sg_MemSetAlign(INIT_BUFFER_ALIGN);
    buf = user_malloc(sz, MEM_OWNER_MASA, g_MsSaveInitPlyMemLabel, -1);
    GetCD()->readFile(INIT_PLAYERS, buf, 0, 0);
    GetCD()->sync(0);
    for (i = 0; i < BTL_PLAYER_SLOTS; i++) {
        PartySlot *p = &g_SavePartySlots[i];
        PartySlot *defaults = MsGetExcelData(i < BTL_VALEFOR ? DEBUG_PLAYER_COMMAND_ROW : DEBUG_AEON_COMMAND_ROW, buf, 0);
        u16 *src = defaults->commandBits;
        u16 *dst = p->commandBits;
        for (j = 0; j < PLAYER_COMMAND_WORDS; j++) {
            *dst |= *src++;
            dst++;
        }
    }
    user_free(buf, MEM_OWNER_MASA);
    for (i = 0; i < DEBUG_SHARED_COMMANDS; i++) {
        g_SaveData.party.sharedCommandBits[i / 16] |= (1 << (i & 15));
    }
}

void MsDebugFullItem(void) {
    int i, j;
    for (i = 0; i < ITEM_SLOTS; i++) {
        int empty = -1;
        for (j = 0; j < ITEM_SLOTS; j++) {
            if (g_SaveData.itemIds[j] == ITEM_POTION + i) {
                g_SaveData.itemCounts[j] = ITEM_STACK_MAX;
                break;
            }
            if (g_SaveData.itemIds[j] == SLOT_EMPTY && empty < 0) {
                empty = j;
            }
        }
        /* The debug command overwrites the slot chosen by the search. */
        empty = i;
        if (empty >= 0) {
            g_SaveData.itemIds[empty] = ITEM_POTION + i;
            g_SaveData.itemCounts[empty] = ITEM_STACK_MAX;
        }
    }
}

void MsDebugAllItemsOne(void) {
    int i;
    for (i = 0; i < ITEM_SLOTS; i++) {
        g_SaveData.itemIds[i] = ITEM_POTION + i;
        g_SaveData.itemCounts[i] = 1;
    }
}

void MsDebugClearItems(void) {
    int i;
    for (i = 0; i < ITEM_SLOTS; i++) {
        g_SaveData.itemIds[i] = SLOT_EMPTY;
        g_SaveData.itemCounts[i] = 0;
    }
}

void MsDebugAddItem(int delta) {
    SaveData *s = &g_SaveData;
    int i;
    for (i = 0; i < ITEM_SLOTS; i++) {
        s->itemIds[i] = ITEM_POTION + i;
        s->itemCounts[i] = MsCheckRange(s->itemCounts[i] + delta, 0, ITEM_STACK_MAX);
    }
}

void MsDebugSetAllSP(void) {
    int i;
    for (i = 0; i < BTL_PLAYER_SLOTS; i++) {
        g_SaveData.slot[i].sphereLevels = SPHERE_LEVEL_MAX - 1;
    }
}

void MsDebugFullGill(void) {
    g_SaveGil = SAVE_COUNTER_MAX - 100;
}

void MsDebugWeakAll(void) {
    int i;
    if (MsGetChrTop() != 0) {
        for (i = 0; i < BTL_CHR_MAX; i++) {
            MsGetChr(i)->params.currentHp = 1;
            MsSetChrWeak(i, -1);
        }
    }
}

void MsDebugWeakParty(int flag) {
    int i;
    if (MsGetChrTop() != 0) {
        for (i = 0; i < BTL_PLAYER_SLOTS; i++) {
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
        for (i = BTL_MON_TOP; i < BTL_MON_TOP + BTL_MON_COUNT; i++) {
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
    for (i = 0; i < BTL_MAIN_PARTY; i++) {
        s = &g_SavePartySlots[i];
        for (j = 0; j < BTL_MODE_SLOTS; j++) {
            if (s->modeUsesRemaining[j] != 0) {
                s->modeUsesRemaining[j] = 1;
            }
        }
    }
}

/* SaveOptionBit stores bit indices. Limit the script argument to one bit
 * before merging it with the other settings. */
#define GET_OPTION(bit) ((g_SaveMenu.options.flags >> (bit)) & 1)
#define SET_OPTION(bit, on) \
    (g_SaveMenu.options.flags = (g_SaveMenu.options.flags & ~(1U << (bit))) | (((on) & 1) << (bit)))

int MsGetSaveConfigStereo(void) {
    return GET_OPTION(SAVE_OPTION_STEREO);
}

void MsSetSaveConfigStereo(int on) {
    SET_OPTION(SAVE_OPTION_STEREO, on);
}

int MsGetSaveConfigCursorSave(void) {
    return GET_OPTION(SAVE_OPTION_CURSOR_SAVE);
}

void MsSetSaveConfigCursorSave(int on) {
    SET_OPTION(SAVE_OPTION_CURSOR_SAVE, on);
}

int MsGetSaveConfigController(void) {
    return GET_OPTION(SAVE_OPTION_CONTROLLER);
}

void MsSetSaveConfigController(int on) {
    SET_OPTION(SAVE_OPTION_CONTROLLER, on);
}

int MsGetSaveConfigHiragana(void) {
    return GET_OPTION(SAVE_OPTION_HIRAGANA);
}

void MsSetSaveConfigHiragana(int on) {
    SET_OPTION(SAVE_OPTION_HIRAGANA, on);
}

#ifndef FFX_BTL_EARLY
#ifndef FFX_BTL_US
int MsGetCheckEnglish(void) {
    return (FFXGetLang() == 1) ? 0 : -1;
}

void MsChangeBattleMessageFlag(void) {
    btl.messageOff = (btl.messageOff + 1) & 1;
}
#endif

int MsGetBattleMessageFlag(void) {
#ifdef FFX_BTL_US
    int r = -1;
    int lang = TOGetFFXLang();
    if (lang == 1 || lang == 6) {
        r = 0;
    }
#else
    int r = 0;
    if (MsGetCheckEnglish() != 0) {
        r = -1;
        if (g_BtlMessageOff != 0) {
            r = 0;
        }
    }
#endif
    return r;
}

int MsGetSaveConfigEnglish(void) {
    int lang = FFXGetLang();
    s16 highFlags;
#ifdef FFX_BTL_US
    if (lang == 0) {
#else
    if (MsGetCheckEnglish() != 0 && lang != 6) {
#endif
        highFlags = g_SaveMenuOptionsHigh;
        return (highFlags >> (SAVE_OPTION_ENGLISH - 16)) & 1;
    }
    return 0;
}

void MsSetSaveConfigEnglish(int on) {
    int lang = FFXGetLang();
#ifdef FFX_BTL_US
    if (lang == 0) {
#else
    if (MsGetCheckEnglish() != 0 && lang != 6) {
#endif
        SET_OPTION(SAVE_OPTION_ENGLISH, on);
#ifndef FFX_TARGET_OCT26
    } else {
        g_SaveMenu.options.flags &= ~(1U << SAVE_OPTION_ENGLISH);
#endif
    }
}
#endif

int MsGetSaveConfigVibrate(void) {
    return GET_OPTION(SAVE_OPTION_VIBRATE);
}

void MsSetSaveConfigVibrate(int on) {
    SET_OPTION(SAVE_OPTION_VIBRATE, on);
}

int MsGetSaveConfigCreditName(void) {
    return GET_OPTION(SAVE_OPTION_CREDIT_NAME);
}

void MsSetSaveConfigCreditName(int on) {
    SET_OPTION(SAVE_OPTION_CREDIT_NAME, on);
}

int MsGetSaveConfigSubTitle(void) {
    return GET_OPTION(SAVE_OPTION_SUBTITLE);
}

void MsSetSaveConfigSubTitle(int on) {
    SET_OPTION(SAVE_OPTION_SUBTITLE, on);
}

int MsGetSaveConfigGuideMap(void) {
    return GET_OPTION(SAVE_OPTION_GUIDE_MAP);
}

void MsSetSaveConfigGuideMap(int on) {
    SET_OPTION(SAVE_OPTION_GUIDE_MAP, on);
}

#undef GET_OPTION
#undef SET_OPTION

/* The window reports its capacity even when only some rows are filled.
 * The summon window exposes ten rows but clears the shared list of 31. */
#define WINDOW_ROWS(field) ((int)(sizeof(btl_ply_win[0].field) / sizeof(u16)))
#define PARTICIPATES(c) ((c)->inUse != 0 && (c)->condition.bytes.escaped == 0 && \
                         ((c)->participation.packed & BATTLE_ACTIVE_OR_SCRIPT_MASK) != 0)

void *MsGetSaveWindow(int id, int kind, int *out_cnt) {
    u16 *res;
    int cnt = WINDOW_ROWS(commands);
    int n, k;

    id &= 0xFF;
    if (!MsBtlChrNumCheck(id)) {
        id = 0;
    }
    MsGetChr(id);
    res = btl_ply_win[id].commands;

    switch (kind) {
    case 1:
        res = btl_ply_win[id].group1;
        cnt = WINDOW_ROWS(group1);
        break;
    case 2:
        res = btl_ply_win[id].group2;
        cnt = WINDOW_ROWS(group2);
        break;
    case 3:
        res = btl_ply_win[id].group3;
        cnt = WINDOW_ROWS(group3);
        break;
    case 14:
        res = btl_ply_win[id].group14;
        cnt = WINDOW_ROWS(group14);
        break;
    case 4:
        res = btl_ply_win[id].group4;
        cnt = WINDOW_ROWS(group4);
        break;
    case BTL_WINDOW_LEFT:
        res = btl_ply_win[id].left;
        cnt = WINDOW_ROWS(left);
        break;
    case BTL_WINDOW_RIGHT:
        res = btl_ply_win[id].right;
        cnt = WINDOW_ROWS(right);
        break;
    case BTL_WINDOW_SUMMON:
        res = btl.selection.shared.summons;
        cnt = AEON_SLOTS;
        k = -1;
        for (id = 0, n = 0; id < BTL_PLAYER_SLOTS; id++) {
            BtlChr *c = MsGetChr(id);
            if (c->inUse != 0 && MsGetRamChrSummon(id) != 0) {
                if (MsGetRamChrMegas(id) != 0) {
                    if (k == 0) {
                        continue;
                    }
                    k = 0;
                    id = BTL_CMD_MAGUS_SISTERS;
                }
                res[n++] = id;
            }
        }
        for (; n < BTL_CHR_MAX; n++) {
            res[n] = BTL_NO_ACTOR;
        }
        break;
    case LIST_PLAYERS:
        res = btl.selection.shared.party.characters;
        cnt = BTL_CHR_MAX;
        for (id = 0, n = 0; id < BTL_PLAYER_SLOTS; id++) {
            BtlChr *c = MsGetChr(id);
            if (c->inUse != 0) {
                res[n++] = id;
            }
        }
        for (; n < BTL_CHR_MAX; n++) {
            res[n] = BTL_NO_ACTOR;
        }
        break;
    case BTL_WINDOW_ALLIES:
        res = btl.selection.active;
        cnt = BTL_CHR_MAX;
        n = 0;
        for (id = 0; id < BTL_MAIN_PARTY; id++) {
            BtlChr *c;
            k = btl.activeParty[id];
            c = MsGetChr(k);
            if (k != BTL_NO_ACTOR && PARTICIPATES(c)) {
                res[n++] = k;
            }
        }
        for (id = 0; id < BTL_PLAYER_SLOTS; id++) {
            BtlChr *c = MsGetChr(id);
            if (PARTICIPATES(c)) {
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
        for (; n < BTL_CHR_MAX; n++) {
            res[n] = BTL_NO_ACTOR;
        }
        break;
    case BTL_WINDOW_STATUS:
        res = btl.selection.selectable;
        cnt = BTL_CHR_MAX;
        n = 0;
        for (id = 0; id < BTL_MAIN_PARTY; id++) {
            BtlChr *c;
            k = btl.activeParty[id];
            c = MsGetChr(k);
            if (k != BTL_NO_ACTOR && c->hpListOn != 0 && PARTICIPATES(c)) {
                res[n++] = k;
            }
        }
        for (id = 0; id < BTL_PLAYER_SLOTS; id++) {
            BtlChr *c = MsGetChr(id);
            if (c->hpListOn != 0 && PARTICIPATES(c)) {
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
        for (; n < BTL_CHR_MAX; n++) {
            res[n] = BTL_NO_ACTOR;
        }
        break;
    case BTL_WINDOW_CHANGE:
        res = btl.selection.inactive;
        cnt = BTL_CHR_MAX;
        n = 0;
        for (id = 0; id < SAVE_RESERVE_SLOTS; id++) {
            BtlChr *c;
            k = btl.reserves[id];
            c = MsGetChr(k);
            if (k != BTL_NO_ACTOR && c->inUse != 0 && c->participation.bytes.active == 0 && c->condition.bytes.escaped == 0) {
                res[n++] = k;
            }
        }
        for (id = 0; id < BTL_VALEFOR; id++) {
            BtlChr *c = MsGetChr(id);
            if (c->inUse != 0 && c->participation.bytes.active == 0 && c->condition.bytes.escaped == 0) {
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
        for (; n < BTL_CHR_MAX; n++) {
            res[n] = BTL_NO_ACTOR;
        }
        break;
    case BTL_WINDOW_ENEMIES: {
        res = btl.selection.monsters;
        cnt = BTL_MON_COUNT;
        id = 0;
        n = 0;
        for (; id < BTL_MON_COUNT; id++) {
            BtlChr *c = MsGetMon(id);
            if (c->inUse == 0) continue;
            if (c->condition.bytes.escaped != 0) continue;
            if ((c->participation.packed & BATTLE_ACTIVE_OR_SCRIPT_MASK) == 0) continue;
            btl.selection.monsters[n++] = id + BTL_MON_TOP;
        }
        for (; n < BTL_MON_COUNT; n++) {
            btl.selection.monsters[n] = BTL_NO_ACTOR;
        }
        break;
    }
    case BTL_WINDOW_ITEM:
        res = btl.inventory.items;
        cnt = 20;
        break;
    case BTL_WINDOW_ITEM_2:
        res = btl.inventory.useItems;
        cnt = 50;
        break;
    case BTL_WINDOW_PREPARE:
        res = g_SaveData.itemIds;
        cnt = ITEM_SLOTS;
        break;
    case BTL_WINDOW_EQUIPMENT:
        res = btl_ply_win[id].weapons;
        cnt = EQUIPMENT_SLOTS;
        break;
    case BTL_WINDOW_EQUIPMENT_2:
        res = btl_ply_win[id].armor;
        cnt = EQUIPMENT_SLOTS;
        break;
    case BTL_WINDOW_GIL:
        res = &btl.selection.command;
        *res = GIL_COMMAND;
        cnt = 1;
        break;
    case BTL_WINDOW_GIL_2:
        res = &btl.selection.command;
        *res = GIL_COMMAND_ALT;
        cnt = 1;
        break;
    }

    if (out_cnt != 0) {
        *out_cnt = cnt;
    }
    return res;
}

#undef WINDOW_ROWS
#undef PARTICIPATES

char *MsGetSaveChrName(int id) {
    if (MsBtlChrNumCheck(id)) {
        return g_SaveChrNames[id];
    }
    return 0;
}

int MsGetSaveChrNameSize(int unused) {
    return sizeof(SaveCharacterName);
}

enum PartyFlagBit {
    PARTY_JOIN = 0,
    PARTY_LEFT = 1,
    PARTY_FIXED = 2,
    PARTY_EVER_JOINED = 4
};

int MsGetSavePlyJoin(int id) {
    return g_SavePartySlots[(u8)id].partyFlags & (1 << PARTY_JOIN);
}

int MsGetSavePlyJoined(int id) {
    return (g_SavePartySlots[(u8)id].partyFlags >> PARTY_EVER_JOINED) & 1;
}

void MsSetSavePlyBit4(int id, int on) {
    g_SavePartySlots[(u8)id].partyFlags = (g_SavePartySlots[(u8)id].partyFlags & ~(1 << PARTY_EVER_JOINED)) |
                                          ((on & 1) << PARTY_EVER_JOINED);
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
        g_SavePartySlots[id].partyFlags = (g_SavePartySlots[id].partyFlags & ~(1 << PARTY_JOIN)) | (join & 1);
        g_SavePartySlots[id].partyFlags = (g_SavePartySlots[id].partyFlags & ~(1 << PARTY_EVER_JOINED)) |
                                          ((join & 1) << PARTY_EVER_JOINED);
        if (id < BTL_VALEFOR) {
            int not_in;
            p = MsGetSaveInParty(0);
            not_in = 1;
            for (i = 0; i < SAVE_MEMBER_SLOTS; i++) {
                c = p[i];
                if (c == id) {
                    not_in = 0;
                    break;
                }
            }
            if (not_in != 0) {
                int cnt;
                p = MsGetSaveOutParty(&cnt);
                for (i = 0; i < cnt; i++) {
                    c = p[i];
                    if (c == BTL_NO_ACTOR) {
                        p[i] = id;
                        break;
                    }
                }
            }
        }
    } else {
        if (MsGetSavePlyLeft(id) == 0) {
            g_SavePartySlots[id].partyFlags &= ~(1 << PARTY_JOIN);
            p = MsGetSaveInParty(0);
            for (i = 0; i < SAVE_MEMBER_SLOTS; i++) {
                u8 *q = &p[i];
                c = *q;
                if (c == id) {
                    *q = BTL_NO_ACTOR;
                    break;
                }
            }
        }
    }
    MsSaveEncountCheck();
}

/* Search the reserves before the front line, both for a member already
 * in the roster and for a free slot when a member has just joined. */
int MsExchangeSaveParty(int actor, int destination) {
    int idx = -1;
    u8 *members = MsGetSaveInParty(0);
    int i;

    if (actor < 0) {
        actor = BTL_NO_ACTOR;
    }
    for (i = 0; i < SAVE_RESERVE_SLOTS; i++) {
        if (members[i + SAVE_FRONT_SLOTS] != BTL_NO_ACTOR && members[i + SAVE_FRONT_SLOTS] >= BTL_VALEFOR) {
            members[i + SAVE_FRONT_SLOTS] = BTL_NO_ACTOR;
        }
    }
    for (i = 0; i < SAVE_RESERVE_SLOTS; i++) {
        if (members[i + SAVE_FRONT_SLOTS] == actor) {
            idx = i + SAVE_FRONT_SLOTS;
            break;
        }
    }
    if (idx < 0) {
        for (i = 0; i < SAVE_FRONT_SLOTS; i++) {
            if (members[i] == actor) {
                idx = i;
                break;
            }
        }
    }
    if (idx < 0 && MsGetSavePlyJoin(actor) != 0) {
        for (i = 0; i < SAVE_RESERVE_SLOTS; i++) {
            if (members[i + SAVE_FRONT_SLOTS] == BTL_NO_ACTOR) {
                idx = i + SAVE_FRONT_SLOTS;
                break;
            }
        }
        if (idx < 0) {
            for (i = 0; i < SAVE_FRONT_SLOTS; i++) {
                if (members[i] == BTL_NO_ACTOR) {
                    idx = i;
                    break;
                }
            }
        }
    }
    if (idx >= 0 && destination >= 0) {
        u8 *dst = &members[destination];
        int prev = *dst;
        if (prev >= BTL_VALEFOR) {
            prev = BTL_NO_ACTOR;
        }
        if ((actor == BTL_NO_ACTOR || MsGetSavePlyFix(actor) == 0) &&
            (prev == BTL_NO_ACTOR || MsGetSavePlyFix(prev) == 0)) {
            members[idx] = prev;
            *dst = actor;
            return -1;
        }
    }
    return 0;
}

int MsGetSavePlyLeft(u8 id) {
    return (g_SavePartySlots[id].partyFlags >> PARTY_LEFT) & 1;
}

void MsSetSavePlyLeft(u8 id, int on) {
    g_SavePartySlots[id].partyFlags = (g_SavePartySlots[id].partyFlags & ~(1 << PARTY_LEFT)) | ((on & 1) << PARTY_LEFT);
}

int MsGetSavePlyFix(int id) {
    return (g_SavePartySlots[(u8)id].partyFlags >> PARTY_FIXED) & 1;
}

void MsSetSavePlyFix(u8 id, int on) {
    g_SavePartySlots[id].partyFlags = (g_SavePartySlots[id].partyFlags & ~(1 << PARTY_FIXED)) | ((on & 1) << PARTY_FIXED);
}

void MsGetSavePartyMember(int *first, int *second, int *third) {
    if (first != 0) {
        *first = g_SaveInParty[0];
    }
    if (second != 0) {
        *second = g_SaveInParty[1];
    }
    if (third != 0) {
        *third = g_SaveInParty[2];
    }
}

void MsSetSavePartyMember(int first, int second, int third) {
    MsExchangeSaveParty(first, 0);
    MsExchangeSaveParty(second, 1);
    MsExchangeSaveParty(third, 2);
}

SaveData *MsGetSaveEventAddress(void) {
    return &g_SaveData;
}

void MsSetSaveParty(void) {
    int i;
    for (i = 0; i < SAVE_FRONT_SLOTS; i++) {
        g_SaveInParty[i] = g_BtlParty[i];
    }
}

void MsSetSaveOutParty(void) {
    SaveData *s = &g_SaveData;
    u8 *d = &s->party.members[SAVE_FRONT_SLOTS];
    int i;

    for (i = 0; i < SAVE_RESERVE_SLOTS; i++) {
        *d++ = g_MsPartyReserveList[i];
    }
}

void MsSetSaveData(void) {
    int i;
    PartySlot *s;

    MsReturnParty();
    MsSetSaveParty();
    MsSetSaveOutParty();
    s = g_SavePartySlots;
    for (i = 0; i < BTL_PLAYER_SLOTS; i++, s++) {
        BattleChrParams *c = &MsGetChr(i)->params;
        int recovery;
        s->weapon = c->equipmentIds[0];
        s->armor = c->equipmentIds[1];
        recovery = c->recoveryBattles;
        if (c->currentHp > 0 || recovery != 0) {
            s->hp = c->currentHp;
        } else {
            s->hp = 1;
        }
        s->mp = c->currentMp;
        if (recovery != 0) {
            if (--recovery <= 0) {
                recovery = 0;
                s->hp = s->maxHp;
                s->mp = s->maxMp;
            }
        }
        s->recoveryBattles = recovery;
        s->hp = MsCheckRange(s->hp, 0, s->maxHp);
        s->mp = MsCheckRange(s->mp, 0, s->maxMp);
        s->overdriveMode = c->overdriveMode;
        s->overdrive = c->overdrive;
        s->overdriveMax = c->maxOverdrive;
    }
    for (i = BTL_VALEFOR; i < BTL_PLAYER_SLOTS; i++) {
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
    if (gil > SAVE_COUNTER_MAX) {
        gil = SAVE_COUNTER_MAX;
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

s32 MsGetSaveAP(u8 id) {
    return g_SaveData.slot[id].ap;
}

s32 MsGetSaveNextAP(int id) {
    return g_SaveData.slot[(u8)id].nextAp;
}

int MsGetNextAP(int id) {
    BattlePlayerData *player = MsGetExcelData(id, g_MsPlayerDataTable, 0);
    int level = g_SaveData.slot[id].sphereLevels + g_SaveData.slot[id].sphereLevelsUsed;
    if (level < CONSTANT_AP_LEVEL) {
        int squared = level * level;
        return ((level * player->apCubic * squared) / 100) +
               ((squared * player->apQuadratic) / 10) + ((level + 1) * player->apLinear);
    }
    return player->apAfterLevel100;
}

u32 MsSaveAddAP(int id, int amount) {
    u8 i = id;
    int add = MsCheckRange(amount, 0, SAVE_COUNTER_MAX);
    u32 next;
    g_SaveData.slot[i].ap = MsCheckRange(g_SaveData.slot[i].ap + add, 0, SAVE_COUNTER_MAX);
    g_SaveData.slot[i].nextAp = MsCheckRange(g_SaveData.slot[i].nextAp + add, 0, SAVE_COUNTER_MAX);
    while (1) {
        next = MsGetNextAP(i);
        if ((u32)g_SaveData.slot[i].nextAp >= next && (s32)next > 0 && g_SaveData.slot[i].sphereLevels < SPHERE_LEVEL_MAX) {
            g_SaveData.slot[i].nextAp -= next;
            g_SaveData.slot[i].sphereLevels = MsCheckRange(g_SaveData.slot[i].sphereLevels + 1, 0, SPHERE_LEVEL_MAX);
            continue;
        }
        break;
    }
    return next;
}

int MsGetSaveSP(int id) {
    return g_SaveData.slot[(u8)id].sphereLevels;
}

int MsPaySaveSP(int id, int cost) {
    u8 i = id;
    int remaining = g_SaveData.slot[i].sphereLevels - cost;

    if (remaining >= 0) {
        g_SaveData.slot[i].sphereLevels = remaining;
        g_SaveData.slot[i].sphereLevelsUsed = MsCheckRange(g_SaveData.slot[i].sphereLevelsUsed + cost, 0, CONSTANT_AP_LEVEL);
        return 0;
    }
    return -1;
}

PartySlot *MsGetSavePlayerPtr(int id) {
    if ((u8)id < BTL_PLAYER_SLOTS) {
        return &g_SavePartySlots[(u8)id];
    }
    return 0;
}

void MsSetSaveParamAll(void) {
    int i;
    g_BtlEncountOn = 1;
    for (i = 0; i < BTL_PLAYER_SLOTS; i++) {
        MsSetSaveParam(i);
    }
}

SphereGridBonuses *MsGetChrAbilityMap(int id, PartyStatBlock *out);

enum {
    STAT_VALUES = (int)(sizeof(PartyStatBlock) / sizeof(s32)),
    AEON_TIER_BATTLES = 30,
    AEON_TIER_MAX = 20
};

void MsSetSaveParam(int id)
{
    PartyStatBlock stat;
    PartyStatBlock percents;
    PartyStatBlock sum;
    PartySlot *slot = &g_SavePartySlots[id];
    int i;
    int j;
    int k;
    int limit;
    BattleDamagePercent *mods;

    for (i = 0; i < STAT_VALUES; i++) {
        stat.values[i] = 0;
        percents.values[i] = 0;
    }
    if (id >= BTL_VALEFOR) {
        BattlePlayerData *data = MsGetExcelData(id, btl.playerTable, 0);
        int total;
        int level;

        /* Aeons scale from Yuna's base and grid stats before equipment.
         * Luck is copied directly and has no row in the growth table. */
        MsGetChrAbilityMap(BTL_YUNA, &sum);
        sum.fields.maxHp = MsCheckRange(sum.fields.maxHp, 0, BTL_HP_CAP);
        sum.fields.maxMp = MsCheckRange(sum.fields.maxMp, 0, BTL_MP_CAP);
        sum.fields.stats[0] = MsCheckRange(sum.fields.stats[0], 1, 255);
        sum.fields.stats[1] = MsCheckRange(sum.fields.stats[1], 1, 255);
        sum.fields.stats[2] = MsCheckRange(sum.fields.stats[2], 1, 255);
        sum.fields.stats[3] = MsCheckRange(sum.fields.stats[3], 1, 255);
        sum.fields.stats[4] = MsCheckRange(sum.fields.stats[4], 1, 255);
        sum.fields.stats[5] = MsCheckRange(sum.fields.stats[5], 1, 255);
        sum.fields.stats[6] = MsCheckRange(sum.fields.stats[6], 0, 255);
        sum.fields.stats[7] = MsCheckRange(sum.fields.stats[7], 1, 255);
        total = sum.fields.stats[0] + sum.fields.stats[1] + sum.fields.stats[2] +
                sum.fields.stats[3] + sum.fields.stats[4] + sum.fields.stats[6] +
                sum.fields.stats[7] + sum.fields.maxHp / 100 + sum.fields.maxMp / 10;
        stat.fields.maxHp = total * data->hpMultiplier + sum.fields.maxHp * data->summonerHpPercent / 100;
        stat.fields.maxMp = total * data->mpMultiplierTenths / 10 + sum.fields.maxMp * data->summonerMpPercent / 100;
        stat.fields.stats[0] = total / data->growth[0].divisor + sum.fields.stats[0] * data->growth[0].summonerTenths / 10;
        stat.fields.stats[1] = total / data->growth[1].divisor + sum.fields.stats[1] * data->growth[1].summonerTenths / 10;
        stat.fields.stats[2] = total / data->growth[2].divisor + sum.fields.stats[2] * data->growth[2].summonerTenths / 10;
        stat.fields.stats[3] = total / data->growth[3].divisor + sum.fields.stats[3] * data->growth[3].summonerTenths / 10;
        stat.fields.stats[4] = total / data->growth[4].divisor + sum.fields.stats[4] * data->growth[4].summonerTenths / 10;
        stat.fields.stats[5] = sum.fields.stats[5];
        stat.fields.stats[6] = total / data->growth[5].divisor + sum.fields.stats[6] * data->growth[5].summonerTenths / 10;
        stat.fields.stats[7] = total / data->growth[6].divisor + sum.fields.stats[7] * data->growth[6].summonerTenths / 10;
        /* Apply the battle-count minimum before adding the aeon's own bonuses. */
        level = (u32)g_SaveMenu.battleCount / AEON_TIER_BATTLES;
        if (level > 0) {
            AeonStatMinimum *minimum;

            if (level > AEON_TIER_MAX) {
                level = AEON_TIER_MAX;
            }
            minimum = MsGetExcelData((level - 1) * AEON_SLOTS + id - BTL_VALEFOR, btl.aeonMinimumTable, 0);
            if (stat.fields.maxHp < minimum->hp) {
                stat.fields.maxHp = minimum->hp;
            }
            if (stat.fields.maxMp < minimum->mp) {
                stat.fields.maxMp = minimum->mp;
            }
            if (stat.fields.stats[0] < minimum->strength) {
                stat.fields.stats[0] = minimum->strength;
            }
            if (stat.fields.stats[1] < minimum->defense) {
                stat.fields.stats[1] = minimum->defense;
            }
            if (stat.fields.stats[2] < minimum->magic) {
                stat.fields.stats[2] = minimum->magic;
            }
            if (stat.fields.stats[3] < minimum->magicDefense) {
                stat.fields.stats[3] = minimum->magicDefense;
            }
            if (stat.fields.stats[7] < minimum->accuracy) {
                stat.fields.stats[7] = minimum->accuracy;
            }
            if (stat.fields.stats[6] < minimum->evasion) {
                stat.fields.stats[6] = minimum->evasion;
            }
            if (stat.fields.stats[4] < minimum->agility) {
                stat.fields.stats[4] = minimum->agility;
            }
        }
        stat.fields.maxHp += slot->baseHp;
        stat.fields.maxMp += slot->baseMp;
        stat.fields.stats[0] += slot->baseStats[0];
        stat.fields.stats[1] += slot->baseStats[1];
        stat.fields.stats[2] += slot->baseStats[2];
        stat.fields.stats[3] += slot->baseStats[3];
        stat.fields.stats[4] += slot->baseStats[4];
        stat.fields.stats[5] += slot->baseStats[5];
        stat.fields.stats[6] += slot->baseStats[6];
        stat.fields.stats[7] += slot->baseStats[7];
    } else {
        SphereGridBonuses *grid = MsGetChrAbilityMap(id, &stat);

        if (grid != 0) {
            for (i = 0; i < PLAYER_COMMAND_WORDS; i++) {
                slot->commandBits[i] |= grid->commandBits[i];
            }
        }
    }
    if (id == BTL_LULU) {
        /* Each known spell unlocks its counterpart in the Fury menu. */
        for (i = BTL_CMD_BLIZZARD; i < BTL_CMD_SHIELD; i++) {
            if (MsGetSaveCommand(id, i) != 0) {
                MsSetSaveCommand(id, i + (BTL_CMD_FURY_FIRST - BTL_CMD_BLIZZARD), 1);
            }
        }
    }
    for (k = 0; k < 3; k++) {
        slot->abilityFlags[k] = 0;
    }
    for (i = 0; i < 2; i++) {
        SaveEquipment *equip = MsGetSaveWeapon(i == 0 ? slot->weapon : slot->armor, 0);

        if (equip != 0) {
            for (j = 0; j < 4; j++) {
                u16 ability = equip->abilities[j];

                if (ability != 0 && ability != SLOT_EMPTY) {
                    BattleAutoAbility *autoAbility = MsGetExcelData(ability & TABLE_ROW_MASK, btl.autoAbilityTable, 0);
                    int mask;
                    int percent;

                    for (k = 0; k < 3; k++) {
                        slot->abilityFlags[k] |= autoAbility->abilityFlags[k];
                    }
                    mask = autoAbility->statMask;
                    percent = autoAbility->statPercent;
                    for (k = 0; k < STAT_VALUES; k++) {
                        if ((mask >> k) & 1) {
                            percents.values[k] += percent;
                        }
                    }
                }
            }
        }
    }
    for (k = 0; k < STAT_VALUES; k++) {
        if (percents.values[k] != 0) {
            stat.values[k] += stat.values[k] * percents.values[k] / 100;
        }
    }
    mods = &g_MsDamagePercentMods[id];
    mods->physicalBoost = percents.fields.physicalBoost;
    mods->magicBoost = percents.fields.magicBoost;
    mods->physicalReduction = percents.fields.physicalReduction;
    mods->magicReduction = percents.fields.magicReduction;
    if ((slot->abilityFlags[1] >> BTL_AB1_BREAK_HP_LIMIT) & 1) {
        limit = BTL_HP_BREAK_CAP;
    } else {
        limit = BTL_HP_CAP;
    }
    slot->maxHp = MsCheckRange(stat.fields.maxHp, 0, limit);
    if ((slot->abilityFlags[1] >> BTL_AB1_BREAK_MP_LIMIT) & 1) {
        limit = BTL_MP_BREAK_CAP;
    } else {
        limit = BTL_MP_CAP;
    }
    slot->maxMp = MsCheckRange(stat.fields.maxMp, 0, limit);
    slot->stats[0] = MsCheckRange(stat.fields.stats[0], 1, 255);
    slot->stats[1] = MsCheckRange(stat.fields.stats[1], 1, 255);
    slot->stats[2] = MsCheckRange(stat.fields.stats[2], 1, 255);
    slot->stats[3] = MsCheckRange(stat.fields.stats[3], 1, 255);
    slot->stats[4] = MsCheckRange(stat.fields.stats[4], 1, 255);
    slot->stats[5] = MsCheckRange(stat.fields.stats[5], 1, 255);
    slot->stats[6] = MsCheckRange(stat.fields.stats[6], 0, 255);
    slot->stats[7] = MsCheckRange(stat.fields.stats[7], 1, 255);
    slot->hp = MsCheckRange(slot->hp, 0, slot->maxHp);
    slot->mp = MsCheckRange(slot->mp, 0, slot->maxMp);
    if (MsGetSavePlyJoin(id) != 0 && ((slot->abilityFlags[2] >> BTL_AB2_NO_ENCOUNTERS) & 1)) {
        g_BtlEncountOn = 0;
    }
}


SphereGridBonuses *MsGetChrAbilityMap(int id, PartyStatBlock *out) {
    PartySlot *p = &g_SavePartySlots[id];
    SphereGridBonuses *grid = MsGetAbilityMap(id);
    s32 hp = p->baseHp;
    s32 mp;
    u8 strength, defense, magic, magicDefense, agility, luck, evasion, accuracy;

    out->fields.maxHp = hp;
    mp = p->baseMp;
    out->fields.maxMp = mp;
    strength = p->baseStats[0];
    out->fields.stats[0] = strength;
    defense = p->baseStats[1];
    out->fields.stats[1] = defense;
    magic = p->baseStats[2];
    out->fields.stats[2] = magic;
    magicDefense = p->baseStats[3];
    out->fields.stats[3] = magicDefense;
    agility = p->baseStats[4];
    out->fields.stats[4] = agility;
    luck = p->baseStats[5];
    out->fields.stats[5] = luck;
    evasion = p->baseStats[6];
    out->fields.stats[6] = evasion;
    accuracy = p->baseStats[7];
    out->fields.stats[7] = accuracy;
    if (grid != 0) {
        out->fields.maxHp = grid->hpUnits * 50 + hp;
        out->fields.maxMp = mp + grid->mpUnits * 5;
        out->fields.stats[0] = strength + grid->stats[0];
        out->fields.stats[1] = defense + grid->stats[1];
        out->fields.stats[2] = magic + grid->stats[2];
        out->fields.stats[3] = magicDefense + grid->stats[3];
        out->fields.stats[4] = agility + grid->stats[4];
        out->fields.stats[5] = luck + grid->stats[5];
        out->fields.stats[6] = evasion + grid->stats[6];
        out->fields.stats[7] = accuracy + grid->stats[7];
    }
    return grid;
}

u8 MsSaveEncountCheck(void) {
    int i;
    btl.encountOn = 1;
    for (i = 0; i < BTL_PLAYER_SLOTS; i++) {
        if (MsGetSavePlyJoin(i) != 0 && ((g_SavePartySlots[i].abilityFlags[2] >> BTL_AB2_NO_ENCOUNTERS) & 1)) {
            btl.encountOn = 0;
        }
    }
    return btl.encountOn;
}

void MsInitParamData(void) {
    MsStructClear(g_MsDamagePercentMods, sizeof(g_MsDamagePercentMods));
}

int MsGetSaveChrMan(int id) {
    BattlePlayerData *e = MsGetExcelData(id, g_MsPlayerDataTable, 0);

    return e->flags & 1;
}

int MsGetSaveChrFemale(int id) {
    BattlePlayerData *e = MsGetExcelData(id, g_MsPlayerDataTable, 0);

    return (e->flags >> 1) & 1;
}

int MsGetSaveChrSummon(int id) {
    BattlePlayerData *e = MsGetExcelData(id, g_MsPlayerDataTable, 0);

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
        *n = SAVE_FRONT_SLOTS;
    }
    return g_SaveInParty;
}

u8 *MsGetSaveOutParty(int *n) {
    if (n != 0) {
        *n = SAVE_RESERVE_SLOTS;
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

/* The first 96 commands belong to a character. Spiral Cut starts a
 * second bitset shared by the party. The menu has fewer shared words
 * than the save, so only its accessors check the shared index. */
enum {
    PANEL_SHARED_WORDS = (int)(sizeof(g_SaveData.commandPanel.sharedBits) / sizeof(u16)),
    SPHERE_MONITOR_BATTLE = 2
};

int MsSetSaveCommand(int id, int cmd, int on) {
    if ((cmd >> 12) == TABLE_COMMAND) {
        int i;
        int inv;
        int m;
        if (cmd < FIRST_SHARED_COMMAND) {
            PartySlot *p;
            cmd &= TABLE_ROW_MASK;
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
            cmd -= FIRST_SHARED_COMMAND;
            cmd &= TABLE_ROW_MASK;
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
    if ((cmd >> 12) == TABLE_COMMAND) {
        int i;
        int m;
        if (cmd < FIRST_SHARED_COMMAND) {
            PartySlot *p;
            cmd &= TABLE_ROW_MASK;
            p = &g_SavePartySlots[id];
            i = cmd / 16;
            cmd &= 15;
            m = 1 << cmd;
            if (p->commandBits[i] & m) {
                r = 1;
            }
        } else {
            SaveData *p;
            cmd -= FIRST_SHARED_COMMAND;
            cmd &= TABLE_ROW_MASK;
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

int MsSaveAddInfoData(int id, int kind) {
    int ret = 0;

    if (id < BTL_PLAYER_SLOTS && (u8)g_BtlBattleType != SPHERE_MONITOR_BATTLE) {
        switch (kind) {
        case 0:
            ret = g_SaveData.slot[id].battles;
            ret = MsCheckRange(ret + 1, 0, SAVE_COUNTER_MAX);
            g_SaveData.slot[id].battles = ret;
            break;
        case 1:
            ret = g_SaveData.slot[id].kills;
            ret = MsCheckRange(ret + 1, 0, SAVE_COUNTER_MAX);
            g_SaveData.slot[id].kills = ret;
            break;
        case 2:
            ret = g_SaveData.slot[id].knockouts;
            ret = MsCheckRange(ret + 1, 0, SAVE_COUNTER_MAX);
            g_SaveData.slot[id].knockouts = ret;
            break;
        case 3:
            ret = g_SaveData.slot[id].overdriveFills;
            ret = MsCheckRange(ret + 1, 0, SAVE_COUNTER_MAX);
            g_SaveData.slot[id].overdriveFills = ret;
            break;
        }
    }
    return ret;
}

int MsGetSaveCommandMenuPanel(int cmd) {
    int r = 0;
    if ((cmd >> 12) == TABLE_COMMAND) {
        SaveCommandPanel *p = MsGetSaveMenuPanel();
        int i;
        int m;
        if (cmd < FIRST_SHARED_COMMAND) {
            cmd &= TABLE_ROW_MASK;
            i = cmd / 16;
            cmd &= 15;
            m = 1 << cmd;
            if (p->characterBits[i] & m) {
                r = 1;
            }
        } else {
            cmd -= FIRST_SHARED_COMMAND;
            cmd &= TABLE_ROW_MASK;
            i = cmd / 16;
            cmd &= 15;
            m = 1 << cmd;
            if (i < PANEL_SHARED_WORDS) {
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

    if ((cmd >> 12) == TABLE_COMMAND) {
        SaveCommandPanel *p = MsGetSaveMenuPanel();
        int i;
        int mask;
        int clear;

        if (cmd < FIRST_SHARED_COMMAND) {
            cmd &= TABLE_ROW_MASK;
            i = cmd / 16;
            cmd &= 15;
            mask = 1 << cmd;
            clear = mask ^ 0xffff;
            if (enabled) {
                result = mask;
            }
            p->characterBits[i] = (p->characterBits[i] & clear) | result;
        } else {
            cmd -= FIRST_SHARED_COMMAND;
            cmd &= TABLE_ROW_MASK;
            i = cmd / 16;
            cmd &= 15;
            mask = 1 << cmd;
            clear = mask ^ 0xffff;
            if (enabled) {
                result = mask;
            }
            if (i < PANEL_SHARED_WORDS) {
                p->sharedBits[i] = (p->sharedBits[i] & clear) | result;
            }
        }
    }
    return result;
}


#ifndef FFX_PARTIAL_EE
/* MsSetSaveStartGame clears the entire save body, including the final
 * checksum. The inventory, party and Sphere Grid symbols refer to fields
 * of this same body. The memory card summary is stored separately. */
SaveData g_SaveData PAL_DATA("ms_save_body") = { 0 };

/* MsInitParamData clears one set of boosts and reductions per battle slot. */
BattleDamagePercent g_MsDamagePercentMods[BTL_CHR_MAX] PAL_DATA("ms_damage_percent") = { 0 };
#endif
