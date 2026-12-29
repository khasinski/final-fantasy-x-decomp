/* tu_258 0x232c88-0x234910: low; ~Tk (config/tu_map.tsv) */
/* Name entry window: a grid of letters, a side list with commands such as delete, default name and finish, and the
 * line with the typed name. It names a character or an aeon and writes the result to the save data; without a target
 * it writes to a text field of the event save data. The key pages depend on the language. It is opened by the name
 * entry screen (tk_name_scene.c) and by the item screen for an aeon. */
#include "common.h"
#include "ffx/battle_ids.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/menu_screens.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"
#include "ffx/op_pad.h"

/* Early releases also allow page changes while naming a character. */
#ifdef FFX_TARGET_JP
#define NAME_ENTRY_HAS_PAGES() 1
#elif defined(FFX_MSG_EARLY)
#define NAME_ENTRY_HAS_PAGES() (FFXGetLang() == 0)
#else
#define NAME_ENTRY_HAS_PAGES() (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0 && g_TkMenuNameEntryChrId < 0)
#endif

enum { NAME_ENTRY_JP_COLUMNS = 8, NAME_ENTRY_INTL_COLUMNS = 10, NAME_ENTRY_CELLS = 32 };
#ifdef FFX_TARGET_JP
enum { NAME_ENTRY_COLUMNS = NAME_ENTRY_JP_COLUMNS };
#else
enum { NAME_ENTRY_COLUMNS = NAME_ENTRY_INTL_COLUMNS };
#endif

/* Keyboard messages encode two-byte glyphs with leads 06..2f. The
 * existing-name reader stops one earlier, treating 2f as a single byte. */
enum { NAME_LEAD_FIRST = 6, NAME_LEAD_LAST = 0x2F, NAME_SAVED_LEAD_LAST = 0x2E };

/* Each keyboard row uses three messages of five characters each. */
enum { NAME_KEY_BLOCK = 5, NAME_KEY_BLOCKS = 3, NAME_KEY_COLUMNS = NAME_KEY_BLOCK * NAME_KEY_BLOCKS };

/* Side commands live in Pt16.y. Row numbers coincide with command IDs
 * only on the layout that lists all three pages before Confirm. */
enum { NAME_SIDE_PAGE_0, NAME_SIDE_PAGE_1, NAME_SIDE_PAGE_2, NAME_SIDE_CONFIRM, NAME_SIDE_DELETE, NAME_SIDE_DEFAULT, NAME_SIDE_NONE };
enum { NAME_SINGLE_CONFIRM_ROW = 1, NAME_PAGED_CONFIRM_ROW = 3, NAME_PAGED_DELETE_ROW = 4 };

/* Texts for TOMenuGetNameMes, named after their use here */
enum {
    NAME_TEXT_ASK_CONFIRM = 0x2008, NAME_TEXT_YES = 0x2009, NAME_TEXT_NO = 0x200A,
    NAME_TEXT_HELP = 0x200B, NAME_TEXT_HELP_WORD = 0x200C, /* no character: a word for the event */
    NAME_TEXT_HELP_SUMMON = 0x204E /* an aeon, when the menu was opened for the name */
};

extern U4Id4 g_TkMenuNameEntryNoCharInfoJp;
extern U4Id4 g_TkMenuNameEntryNoCharInfoIntl;

U4Id4 *MenuNameEntry_GetCharInfo(void)
{
#ifndef FFX_MSG_EARLY
    if (g_TkMenuNameEntryChrId < 0) {
        if (TOGetFFXLang() == 0) {
            if (MsGetSaveConfigEnglish() == 0) {
                return &g_TkMenuNameEntryNoCharInfoJp;
            }
            return &g_TkMenuNameEntryNoCharInfoIntl;
        }
        return &g_TkMenuNameEntryNoCharInfoIntl;
    }
    if (TOGetFFXLang() == 0) {
        if (MsGetSaveConfigEnglish() == 0) {
            return &g_TkMenuNameEntryCharInfoJp[g_TkMenuNameEntryChrId];
        }
        return &g_TkMenuNameEntryCharInfoJp[g_TkMenuNameEntryChrId];
    }
    return &g_TkMenuNameEntryCharInfoIntl[g_TkMenuNameEntryChrId];
#else
    if (g_TkMenuNameEntryChrId < 0) {
        if (NAME_ENTRY_HAS_PAGES()) {
            return &g_TkMenuNameEntryNoCharInfoJp;
        }
        return &g_TkMenuNameEntryNoCharInfoIntl;
    }
    if (NAME_ENTRY_HAS_PAGES()) {
        return &g_TkMenuNameEntryCharInfoJp[g_TkMenuNameEntryChrId];
    }
    return &g_TkMenuNameEntryCharInfoIntl[g_TkMenuNameEntryChrId];
#endif
}

Pt16 *MenuNameEntry_CursorTable(void)
{
#ifdef FFX_MSG_EARLY
    if (NAME_ENTRY_HAS_PAGES()) {
        if (g_TkMenuNameEntryChrId < 0) {
            return g_TkMenuNameEntryCursorTableNoCharJp;
        }
        return g_TkMenuNameEntryCursorTableJp;
    }
    return g_TkMenuNameEntryCursorTableIntl;
#else
    if (TOGetFFXLang() == 0) {
        if (MsGetSaveConfigEnglish() == 0) {
            if (g_TkMenuNameEntryChrId < 0) {
                return g_TkMenuNameEntryCursorTableNoCharJp;
            }
            return g_TkMenuNameEntryCursorTableJp;
        }
        if (g_TkMenuNameEntryChrId < 0) {
            return g_TkMenuNameEntryCursorTableNoCharIntl;
        }
        return g_TkMenuNameEntryCursorTableIntl;
    }
    if (g_TkMenuNameEntryChrId < 0) {
        return g_TkMenuNameEntryCursorTableNoCharIntl;
    }
    return g_TkMenuNameEntryCursorTableIntl;
#endif
}

void MenuNameEntry_LoadLayout(void)
{
    TkMn2GetCommonPlate(&g_TkMenuNameEntrySidePlate, g_TkMenuNameEntrySeqRectFchplt, g_TkMenuNameEntrySeqColFchplt, g_TkMenuNameEntrySeqColFchplt, TK_SHAPE_ROW_LEFT, TK_SHAPE_ROW_BAR);
    TkMn2GetCommonPlate(&g_TkMenuNameEntryFramePlate, g_TkMenuNameEntrySeqRectNmfwnd, g_TkMenuNameEntrySeqColNmfwnd0, g_TkMenuNameEntrySeqColNmfwnd1, 0, 0);
    TkMn2GetCommonPlate(&g_TkMenuNameEntryKeyUsePlate, g_TkMenuNameEntrySeqRectNmnplt, g_TkMenuNameEntrySeqColNmnplt, g_TkMenuNameEntrySeqColNmnplt, 0, 0);
    g_TkMenuNameEntrySideNameStepY = TkMn2SeqGetNum(g_TkMenuNameEntrySeqNumFchplt);
    g_TkMenuNameEntryKeyColWidth = TkMn2SeqGetNum(g_TkMenuNameEntrySeqNumName1);
    g_TkMenuNameEntryKeyRowHeight = TkMn2SeqGetNum(g_TkMenuNameEntrySeqNumName2);
    g_TkMenuNameEntryKeyUseColor = TkMn2SeqGetColor(g_TkMenuNameEntrySeqColNmline);
    TkMn2SeqGetPos(g_TkMenuNameEntrySeqPosNface, g_TkMenuNameEntryFacePos);
    TkMn2SeqGetPos(g_TkMenuNameEntrySeqPosFchfont, &g_TkMenuNameEntrySideNamePos);
    TkMn2SeqGetPos(g_TkMenuNameEntrySeqPosNmline, g_TkMenuNameEntryKeyUsePosA);
    TkMn2SeqGetPos(g_TkMenuNameEntrySeqPosName, g_TkMenuNameEntryKeyUsePosB);
    TkMn2SeqGetPos(g_TkMenuNameEntrySeqPosKanaa, g_TkMenuNameEntryKeyBlockPos0);
    TkMn2SeqGetPos(g_TkMenuNameEntrySeqPosKanama, g_TkMenuNameEntryKeyBlockPos1);
    TkMn2SeqGetPos(g_TkMenuNameEntrySeqPosKanaga, g_TkMenuNameEntryKeyBlockPos2);
    TkMn2SeqGetPos(g_TkMenuNameEntrySeqPosAce, g_TkMenuNameEntryAcePos);
    TkMn2SeqGetRect(g_TkMenuNameEntrySeqRectNmline, g_TkMenuNameEntryKeyUseCellRect);
}

void MenuNameEntry_Commit(void)
{
#ifndef FFX_MSG_EARLY
    union { s32 word; u8 bytes[4]; } converted;
#endif
    u8 *out;
    u8 c;
    int i;

    if (g_TkMenuNameEntryChrId >= 0) {
#ifdef FFX_MSG_EARLY
        out = TOGetSaveChrName(g_TkMenuNameEntryChrId);
#else
        out = (u8 *)MsGetSaveChrName(g_TkMenuNameEntryChrId);
#endif
    } else {
        out = (u8 *)TkGetSaveEventAddress()->textEC;
    }
    i = 0;
    for (c = g_TkMenuNameEntryChars[0].on; c != 0; c = g_TkMenuNameEntryChars[i].on) {
#ifndef FFX_MSG_EARLY
        if (g_TkMenuNameEntryChrId >= 0 && TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
            converted.word = 0;
            Atel_NameToLang1((u8 *)&g_TkMenuNameEntryChars[i], converted.bytes);
            i++;
            *out++ = converted.bytes[0];
        } else
#endif
        {
            *out++ = c;
            if (c >= NAME_LEAD_FIRST && c <= NAME_LEAD_LAST) {
                *out++ = g_TkMenuNameEntryChars[i].b1;
            }
            i++;
        }
    }
    *out = 0;
}

void MenuNameEntry_ParseName(u8 *text)
{
    int i = 0;
    int c;

    for (c = *text++; c != 0; c = *text++, i++) {
        if (c >= NAME_LEAD_FIRST && c <= NAME_SAVED_LEAD_LAST) {
            g_TkMenuNameEntryChars[i].on = c;
            g_TkMenuNameEntryChars[i].b1 = *text++;
            g_TkMenuNameEntryChars[i].b2 = 0;
        } else {
            g_TkMenuNameEntryChars[i].on = c;
            g_TkMenuNameEntryChars[i].b1 = 0;
        }
    }
    for (; i < NAME_ENTRY_CELLS; i++) {
        g_TkMenuNameEntryChars[i].on = 0;
    }
}

void MenuNameEntry_LoadDefaultName(int chr)
{
    if (chr >= 0) {
#ifdef FFX_TARGET_JP
        MenuNameEntry_ParseName(TOMenuGetNameMes(g_TkMenuNameEntryCharInfoJp[chr].id));
#else
        if (TOGetFFXLang() == 0) {
            MenuNameEntry_ParseName(TOMenuGetNameMes(g_TkMenuNameEntryCharInfoJp[chr].id));
        } else {
            MenuNameEntry_ParseName(TOMenuGetNameMes(g_TkMenuNameEntryCharInfoIntl[chr].id));
        }
#endif
    }
}

void MenuNameEntry_CharWindowInitNop(Task *window) {
}

void MenuNameEntry_CharWindowCtrlNop(Task *window) {
}

void MenuNameEntry_DrawTargetFace(Task *window)
{
    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    TkMn2DrawStatusBG(TkMn2GetStatusBG(), 4);
    if (g_TkMenuNameEntryChrId >= 0) {
        if (g_TkMenuNameEntryChrId < BTL_VALEFOR) {
            TkMn2TransFaceTex(0);
            MenuPlayer_DrawFaceSlide(g_TkMenuNameEntryFacePos[0], g_TkMenuNameEntryFacePos[1], g_TkMenuFaceSlideRatio, g_TkMenuFaceSlideFromPos, g_TkMenuFaceSlideToPos);
        } else {
            TkMn2TransFaceTex(1);
            MenuNameEntry_DrawSummonFaceSlide(g_TkMenuNameEntryFacePos[0], g_TkMenuNameEntryFacePos[1], g_TkMenuFaceSlideRatio, g_TkMenuFaceSlideFromPos, g_TkMenuFaceSlideToPos);
        }
    }
    TkMn2DrawKickSyncPacket();
}

int MenuNameEntry_CharWindowCanClose(Task *window) { return 1; }

Task *MenuNameEntry_OpenCharWindow(int chr)
{
    Task *window = TkMenuMainAllocWindow();

    window->onRegister = MenuNameEntry_CharWindowInitNop;
    window->update = MenuNameEntry_CharWindowCtrlNop;
    window->draw = MenuNameEntry_DrawTargetFace;
    window->canClose = MenuNameEntry_CharWindowCanClose;
    window->layer = 3;
    MENU_RAW(window)->words[0] = chr;
    TkMenuMainRegistWindow(window);
    g_TkMenuFaceSlideFromPos = chr;
    g_TkMenuFaceSlideToPos = chr;
    g_TkMenuFacePlayerPos = chr;
    g_TkMenuFaceSlideRatio = 0;
    return window;
}

void MenuNameEntry_SideWindowInitNop(Task *window) {
}

void MenuNameEntry_SideWindowCtrlNop(Task *window) {
}

void MenuNameEntry_DrawSideCursor(Task *unused, int x, int y) {
    if (g_TkMenuNameEntryInSide == 1) {
        x += g_TkMenuNameEntrySidePlate.rect[0];
        y += g_TkMenuNameEntrySidePlate.rect[1];
        TkMn2DrawHandCursor(x + g_TkMenuNameEntrySideNamePos.x, y + g_TkMenuNameEntrySideNamePos.y + g_TkMenuNameEntrySideCursor * g_TkMenuNameEntrySideNameStepY, 0);
    }
}

#ifdef FFX_MSG_EARLY
/* The highlighted side command and the active keyboard page shared a slot. */
#define g_TkMenuNameEntryPage g_TkMenuNameEntryLastSide
#else
extern s32 g_TkMenuNameEntryPage;
#endif
extern s32 g_TkMenuNameEntryLastSide;
extern s32 g_TkMenuNameEntrySideFlag;
extern u8 *g_TkMenuNameEntryHelp;


void MenuNameEntry_DrawSideNames(Task *window)
{
    FlagRec plate;
    int x;
    int y;
    Pt16 *entry;

    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    x = g_TkMenuNameEntrySidePlate.rect[0];
    y = g_TkMenuNameEntrySidePlate.rect[1];
    plate = g_TkMenuNameEntrySidePlate;
    entry = MenuNameEntry_CursorTable();
    while ((u16)entry->x != 0) {
        int textX;
        int textY;
        u8 *text;
        int width;

        plate.rect[0] = x;
        plate.rect[1] = y;
        TkMn2DrawCommonPlateL(&plate);
        textX = x + g_TkMenuNameEntrySideNamePos.x;
        textY = y + g_TkMenuNameEntrySideNamePos.y;
        text = TOMenuGetNameMes((u16)entry->x);
        width = TkMn2StringWidth(text);
        TkMn2DrawMesL(textX, textY, text, 0);
        if ((u16)entry->y == g_TkMenuNameEntryLastSide) {
            TkMn2DrawEntryBar(0, textX, textY, width);
        }
        y += g_TkMenuNameEntrySideNameStepY;
        entry++;
    }
    MenuNameEntry_DrawSideCursor(window, 0, 0);
    TkMn2DrawKickSyncPacket();
}

int MenuNameEntry_SideWindowCanClose(Task *window) { return 1; }

int MenuNameEntry_SideSelectionCheck(Task *window, int index, int action)
{
    if (index == NAME_PAGED_DELETE_ROW) {
        return g_TkMenuNameEntryChars[0].on != 0;
    } else if (index == NAME_PAGED_CONFIRM_ROW) {
        if (g_TkMenuNameEntryChrId < 0) {
            return 1;
        }
        return g_TkMenuNameEntryChars[0].on != 0;
    }
    return 1;
}

Task *MenuNameEntry_RegistWindow(void) {
    Task *window = TkMenuMainAllocWindow();

    window->onRegister = MenuNameEntry_SideWindowInitNop;
    window->update = MenuNameEntry_SideWindowCtrlNop;
    window->draw = MenuNameEntry_DrawSideNames;
    window->canClose = MenuNameEntry_SideWindowCanClose;
    window->control.check = MenuNameEntry_SideSelectionCheck;
    window->layer = 3;
    TkMenuMainRegistWindow(window);
    return window;
}

void MenuNameEntry_WindowInitNop(Task *window) {
}

/* zero-terminated id lists (three u16 per entry) */
extern u16 g_TkMenuNameEntryKeyPage2[], g_TkMenuNameEntryKeysIntl[], g_TkMenuNameEntryKeysJpEnglish[];
extern u16 *g_TkMenuNameEntryKeyPageTable[];

static inline u16 *MenuNameEntry_GetKeys(void)
{
#ifdef FFX_MSG_EARLY
    if (NAME_ENTRY_HAS_PAGES()) {
        return g_TkMenuNameEntryKeyPageTable[g_TkMenuNameEntryPage];
    }
#else
    if (TOGetFFXLang() == 0) {
        if (MsGetSaveConfigEnglish() == 0) {
            if (g_TkMenuNameEntryChrId < 0) {
                return g_TkMenuNameEntryKeyPageTable[g_TkMenuNameEntryPage];
            }
            return g_TkMenuNameEntryKeyPage2;
        }
        return g_TkMenuNameEntryKeysJpEnglish;
    }
#ifdef FFX_TARGET_INTL
    if (TOGetFFXLang() == 0x11 || TOGetFFXLang() == 0x12) {
        return g_TkMenuNameEntryKeysJpEnglish;
    }
#endif
#endif
    return g_TkMenuNameEntryKeysIntl;
}

s32 MenuNameEntry_KeyRowCount(void)
{
    u16 *keys;
    s32 count;

    keys = MenuNameEntry_GetKeys();
    for (count = 0; *keys != 0; keys++) {
        count++;
    }
    return count / NAME_KEY_BLOCKS;
}

int MenuNameEntry_CursorCount(void) {
    Pt16 *entry = MenuNameEntry_CursorTable();
    int count;

    for (count = 0; entry->x != 0; entry++) {
        count++;
    }
    return count;
}

void MenuNameEntry_SetCell(int col, int row) {
    g_TkMenuNameEntryKeyCell = col + row * NAME_KEY_COLUMNS;
}

void MenuNameEntry_TypeKey(void)
{
    U4Id4 *info = MenuNameEntry_GetCharInfo();
    u16 *keys;
    u8 *text;
    int col;
    int length;
    int c;

    keys = MenuNameEntry_GetKeys();
    col = g_TkMenuNameEntryKeyCell % NAME_KEY_BLOCK;
    text = TOMenuGetNameMes(keys[g_TkMenuNameEntryKeyCell / NAME_KEY_BLOCK]);
    while (col > 0) {
        c = *text++;
        if ((u8)(c - NAME_LEAD_FIRST) <= NAME_LEAD_LAST - NAME_LEAD_FIRST) {
            text++;
        }
        col--;
    }
    length = 0;
    do {
        if (g_TkMenuNameEntryChars[length].on == 0) {
            break;
        }
        length++;
    } while (1);
    if (length >= info->maxLength) {
        length = info->maxLength - 1;
    }
    c = *text++;
    g_TkMenuNameEntryChars[length].on = c;
    if (c >= NAME_LEAD_FIRST && c <= NAME_LEAD_LAST) {
        g_TkMenuNameEntryChars[length].b1 = *text;
        g_TkMenuNameEntryChars[length].b2 = 0;
    } else {
        g_TkMenuNameEntryChars[length].b1 = 0;
    }
    g_TkMenuNameEntryChars[length + 1].on = 0;
}

void MenuNameEntry_DeleteKey(void)
{
    int i = 0;

    do {
        if (g_TkMenuNameEntryChars[i].on == 0) {
            break;
        }
        i++;
    } while (1);
    if (i != 0) {
        i--;
        g_TkMenuNameEntryChars[i].on = 0;
    }
}

static __inline__ int MenuPadHit(int pad, int mask)
{
    return pad & mask;
}

/* Steps of the window (MenuNameEntry_WindowCtrl), in order from 0 */
enum {
    NAME_ENTRY_START, NAME_ENTRY_WAIT_READ, NAME_ENTRY_OPEN, NAME_ENTRY_RESTART, NAME_ENTRY_INPUT, NAME_ENTRY_COMMIT,
    NAME_ENTRY_COMMITTED, NAME_ENTRY_ASK, NAME_ENTRY_ANSWER, NAME_ENTRY_CLOSE, NAME_ENTRY_FRAME_OUT, NAME_ENTRY_DONE
};

/* Pad input while the cursor is in the side column (pages, default name, delete, confirm). Returns 1 if the name was
   confirmed or the cursor moved; the caller does not use the result, but the merged tails show that there is one. */
static inline int MenuNameEntry_CtrlSideColumn(s32 *state, u32 rep, u32 trg, int entryCount)
{
    if (trg & OP_PAD_CIRCLE) {
        u16 id = MenuNameEntry_CursorTable()[g_TkMenuNameEntrySideCursor].y;

        switch (id) {
        case NAME_SIDE_PAGE_0:
        case NAME_SIDE_PAGE_1:
        case NAME_SIDE_PAGE_2:
#ifndef FFX_MSG_EARLY
            MenuNameEntry_SetCell(0, g_TkMenuNameEntryKeyCell / NAME_KEY_COLUMNS);
            g_TkMenuNameEntryInSide = 0;
            PLAY_SE(MENU_SE_CURSOR);
            g_TkMenuNameEntryPage = id;
            g_TkMenuNameEntryLastSide = id;
#else
            if (id != g_TkMenuNameEntryPage) {
                PLAY_SE(MENU_SE_CURSOR);
            }
            g_TkMenuNameEntryPage = id;
#endif
            break;
        case NAME_SIDE_CONFIRM:
#ifndef FFX_MSG_EARLY
            g_TkMenuNameEntryLastSide = id;
#endif
            if (g_TkMenuNameEntryChrId < 0) {
                PLAY_SE(MENU_SE_CURSOR);
                *state = NAME_ENTRY_COMMIT;
            } else if (g_TkMenuNameEntryChars[0].on != 0) {
                PLAY_SE(MENU_SE_CURSOR);
                *state = NAME_ENTRY_ASK;
                return 1;
            } else {
                PLAY_SE(MENU_SE_ERROR);
            }
            break;
        case NAME_SIDE_DEFAULT:
#ifndef FFX_MSG_EARLY
            g_TkMenuNameEntryLastSide = id;
#endif
            PLAY_SE(MENU_SE_CURSOR);
            MenuNameEntry_LoadDefaultName(g_TkMenuNameEntryChrId);
            break;
        case NAME_SIDE_DELETE:
#ifndef FFX_MSG_EARLY
            g_TkMenuNameEntryLastSide = id;
#endif
            if (g_TkMenuNameEntryChars[0].on != 0) {
                PLAY_SE(MENU_SE_CANCEL);
                MenuNameEntry_DeleteKey();
            } else {
                PLAY_SE(MENU_SE_ERROR);
            }
            break;
        case NAME_SIDE_NONE:
            break;
        }
    }
    if (rep & OP_PAD_UP) {
        g_TkMenuNameEntrySideCursor--;
        if (g_TkMenuNameEntrySideCursor < 0) {
            g_TkMenuNameEntrySideCursor = entryCount - 1;
        }
        SndSepPlaySimple(MENU_SE_CURSOR);
        return 1;
    } else if (rep & OP_PAD_DOWN) {
        g_TkMenuNameEntrySideCursor++;
        if (g_TkMenuNameEntrySideCursor >= entryCount) {
            g_TkMenuNameEntrySideCursor = 0;
        }
        SndSepPlaySimple(MENU_SE_CURSOR);
        return 1;
    } else if (rep & OP_PAD_RIGHT) {
#ifndef FFX_MSG_EARLY
        g_TkMenuNameEntrySideCursor = g_TkMenuNameEntryPage;
        g_TkMenuNameEntryLastSide = g_TkMenuNameEntryPage;
#endif
        if (g_TkMenuNameEntrySideFlag == 0) {
            MenuNameEntry_SetCell(0, g_TkMenuNameEntryKeyCell / NAME_KEY_COLUMNS);
        }
        g_TkMenuNameEntryInSide = 0;
        SndSepPlaySimple(MENU_SE_CURSOR);
        return 1;
    } else if (rep & OP_PAD_LEFT) {
#ifndef FFX_MSG_EARLY
        g_TkMenuNameEntrySideCursor = g_TkMenuNameEntryPage;
        g_TkMenuNameEntryLastSide = g_TkMenuNameEntryPage;
#endif
        if (g_TkMenuNameEntrySideFlag == 0) {
            MenuNameEntry_SetCell(NAME_KEY_COLUMNS - 1, g_TkMenuNameEntryKeyCell / NAME_KEY_COLUMNS);
        }
        g_TkMenuNameEntryInSide = 0;
        SndSepPlaySimple(MENU_SE_CURSOR);
        return 1;
    }
    return 0;
}

void MenuNameEntry_WindowCtrl(Task *window)
{
    u32 rep;
    u32 trg;
    int rows;
    int entryCount;
    s32 *state;

    TOMenuGetControlPad();
    rep = TOMenuGetControlPadRep();
    trg = TOMenuGetControlPadTrg();
    TkMn2CalcStatusBGRatio();
    rows = MenuNameEntry_KeyRowCount();
    entryCount = MenuNameEntry_CursorCount();
    while (g_TkMenuNameEntryKeyCell >= rows * NAME_KEY_COLUMNS) {
        g_TkMenuNameEntryKeyCell -= NAME_KEY_COLUMNS;
    }
    state = &window->state;
    switch (*state) {
    case NAME_ENTRY_START:
        TkMenuSetHelpMessage(g_TkMenuNameEntryHelp);
        *state = NAME_ENTRY_WAIT_READ;
        /* fall through */
    case NAME_ENTRY_WAIT_READ:
        TkMenuSetHelpMessage(g_TkMenuNameEntryHelp);
        if (TOMenuGetFirstReadEndFlag() != 0) {
            *state = NAME_ENTRY_OPEN;
        }
        break;
    case NAME_ENTRY_OPEN:
        TkMn2SetMainFrameRatioDiff(-0x10);
        *state = NAME_ENTRY_INPUT;
        /* fall through */
    case NAME_ENTRY_RESTART:
        *state = NAME_ENTRY_INPUT;
        /* fall through */
    case NAME_ENTRY_INPUT:
        if (NAME_ENTRY_HAS_PAGES()) {
            if (MenuPadHit(trg, OP_PAD_L1) || MenuPadHit(trg, OP_PAD_L2)) {
                PLAY_SE(MENU_SE_CANCEL);
                g_TkMenuNameEntryPage--;
                if (g_TkMenuNameEntryPage < 0) {
                    g_TkMenuNameEntryPage = NAME_SIDE_PAGE_2;
                }
                g_TkMenuNameEntrySideCursor = g_TkMenuNameEntryPage;
#ifndef FFX_MSG_EARLY
                g_TkMenuNameEntryLastSide = g_TkMenuNameEntryPage;
#endif
                rows = MenuNameEntry_KeyRowCount();
                break;
            } else if (trg & (OP_PAD_R2 | OP_PAD_R1)) {
                PLAY_SE(MENU_SE_CANCEL);
                g_TkMenuNameEntryPage++;
                if (g_TkMenuNameEntryPage > NAME_SIDE_PAGE_2) {
                    g_TkMenuNameEntryPage = NAME_SIDE_PAGE_0;
                }
                g_TkMenuNameEntrySideCursor = g_TkMenuNameEntryPage;
#ifndef FFX_MSG_EARLY
                g_TkMenuNameEntryLastSide = g_TkMenuNameEntryPage;
#endif
                rows = MenuNameEntry_KeyRowCount();
                break;
            }
        }
        if (trg & OP_PAD_START) {
            MenuNameEntry_CursorTable();
            PLAY_SE(MENU_SE_CURSOR);
            if (g_TkMenuNameEntryInSide != 1) {
#ifdef FFX_TARGET_JP
                g_TkMenuNameEntrySideFlag = 1;
                g_TkMenuNameEntryInSide = 1;
                g_TkMenuNameEntrySideCursor = NAME_PAGED_CONFIRM_ROW;
#else
                g_TkMenuNameEntryInSide = 1;
                g_TkMenuNameEntrySideFlag = 1;
#if !defined(FFX_MSG_EARLY) && !defined(FFX_TARGET_OCT26)
                if (TOGetFFXLang() == 0) {
                    if (MsGetSaveConfigEnglish() == 0) {
                        if (g_TkMenuNameEntryChrId < 0) {
                            g_TkMenuNameEntrySideCursor = NAME_PAGED_CONFIRM_ROW;
                        } else {
                            g_TkMenuNameEntrySideCursor = NAME_SINGLE_CONFIRM_ROW;
                        }
                    } else {
                        if (g_TkMenuNameEntryChrId < 0) {
                            g_TkMenuNameEntrySideCursor = NAME_SINGLE_CONFIRM_ROW;
                        } else {
                            g_TkMenuNameEntrySideCursor = NAME_SINGLE_CONFIRM_ROW;
                        }
                    }
                } else {
                    g_TkMenuNameEntrySideCursor = NAME_SINGLE_CONFIRM_ROW;
                }
#elif defined(FFX_TARGET_OCT26)
                /* This build writes 3 again even after selecting the first row. */
                if (FFXGetLang() == 0) {
                    if (MsGetSaveConfigEnglish() == 0 && g_TkMenuNameEntryChrId < 0) {
                        g_TkMenuNameEntrySideCursor = 0;
                    } else {
                        g_TkMenuNameEntrySideCursor = NAME_PAGED_CONFIRM_ROW;
                    }
                }
                g_TkMenuNameEntrySideCursor = NAME_PAGED_CONFIRM_ROW;
#else
                if (NAME_ENTRY_HAS_PAGES()) {
                    g_TkMenuNameEntrySideCursor = NAME_PAGED_CONFIRM_ROW;
                } else {
                    g_TkMenuNameEntrySideCursor = NAME_SINGLE_CONFIRM_ROW;
                }
#endif
#endif
            } else {
                g_TkMenuNameEntryInSide = 0;
                g_TkMenuNameEntrySideFlag = 1;
            }
            break;
        }
        if (trg & OP_PAD_SELECT) {
            MenuNameEntry_CursorTable();
            PLAY_SE(MENU_SE_CURSOR);
            if (g_TkMenuNameEntryInSide != 1) {
                g_TkMenuNameEntryInSide = 1;
                g_TkMenuNameEntrySideFlag = 1;
            } else {
                g_TkMenuNameEntryInSide = 0;
                g_TkMenuNameEntrySideFlag = 1;
            }
            break;
        }
        if (g_TkMenuNameEntryInSide != 0) {
            MenuNameEntry_CtrlSideColumn(state, rep, trg, entryCount);
        } else {
            int col = g_TkMenuNameEntryKeyCell % NAME_KEY_COLUMNS;
            int row = g_TkMenuNameEntryKeyCell / NAME_KEY_COLUMNS;

            if (trg & OP_PAD_CIRCLE) {
                PLAY_SE(MENU_SE_CURSOR);
                MenuNameEntry_TypeKey();
            } else if (trg & OP_PAD_CROSS) {
                if (g_TkMenuNameEntryChars[0].on != 0) {
                    PLAY_SE(MENU_SE_CANCEL);
                    MenuNameEntry_DeleteKey();
                } else {
                    PLAY_SE(MENU_SE_ERROR);
                }
            } else if (rep & OP_PAD_UP) {
                int target = row - 1;

                if (target < 0) {
                    target = rows - 1;
                }
                PLAY_SE(MENU_SE_CURSOR);
                MenuNameEntry_SetCell(col, target);
            } else if (rep & OP_PAD_DOWN) {
                int target = row + 1;

                if (target >= rows) {
                    target = 0;
                }
                PLAY_SE(MENU_SE_CURSOR);
                MenuNameEntry_SetCell(col, target);
            } else if (rep & OP_PAD_LEFT) {
                if (col == 0) {
                    g_TkMenuNameEntrySideFlag = 0;
                    g_TkMenuNameEntryInSide = 1;
                } else {
                    col--;
                }
                PLAY_SE(MENU_SE_CURSOR);
                MenuNameEntry_SetCell(col, row);
            } else if (rep & OP_PAD_RIGHT) {
                if (col < NAME_KEY_COLUMNS - 1) {
                    col++;
                } else {
                    g_TkMenuNameEntrySideFlag = 0;
                    g_TkMenuNameEntryInSide = 1;
                }
                PLAY_SE(MENU_SE_CURSOR);
                MenuNameEntry_SetCell(col, row);
            }
        }
        break;
    case NAME_ENTRY_ASK: {
        u8 *message = TOMenuGetNameMes(NAME_TEXT_ASK_CONFIRM);
        u8 *yes = TOMenuGetNameMes(NAME_TEXT_YES);
        u8 *no = TOMenuGetNameMes(NAME_TEXT_NO);

        TkMenuOpenSubCmdWindow(message, yes, no);
        TOMenuGetYesNoWindow()->layer = 5;
        *state = NAME_ENTRY_ANSWER;
        break;
    }
    case NAME_ENTRY_ANSWER: {
        Task *yesNo = TOMenuGetYesNoWindow();

        if (yesNo != 0) {
            if (yesNo->selectionStep < 0) {
                /* EE_PROTO: the original probably had no prototype here: the code keeps $v0 free for an int result. */
                EE_PROTO(int (*)(void), TOMenuCloseYesNoWindow)();
                *state = NAME_ENTRY_RESTART;
            } else if (yesNo->selectionStep != 0) {
                int selection = yesNo->selection;

                TOMenuCloseYesNoWindow();
                switch (selection) {
                case 0:
                    *state = NAME_ENTRY_COMMIT;
                    break;
                case 1:
                    *state = NAME_ENTRY_RESTART;
                    break;
                }
            }
        }
        break;
    }
    case NAME_ENTRY_COMMIT:
        MenuNameEntry_Commit();
        *state = NAME_ENTRY_COMMITTED;
        break;
    case NAME_ENTRY_COMMITTED:
        *state = NAME_ENTRY_CLOSE;
        break;
    case NAME_ENTRY_CLOSE:
        if ((TkMenuMainGetMenuActiveMask() & (1 << TK_MENU_ITEM)) == 0) {
            TkMn2SetMainFrameRatioDiff(0x10);
        }
        *state = NAME_ENTRY_FRAME_OUT;
        /* fall through */
    case NAME_ENTRY_FRAME_OUT:
        if ((TkMenuMainGetMenuActiveMask() & (1 << TK_MENU_ITEM)) != 0 || TkMn2GetMainFrameRatio() >= 0x80) {
            if (window->data.status.background != 0) {
                window->data.status.background->closeRequested = 1;
            }
            window->data.status.panel->closeRequested = 1;
            window->itemCount = 1;
            *state = NAME_ENTRY_DONE;
        }
        break;
    case NAME_ENTRY_DONE:
        break;
    }
    while (g_TkMenuNameEntryKeyCell >= rows * NAME_KEY_COLUMNS) {
        g_TkMenuNameEntryKeyCell -= NAME_KEY_COLUMNS;
    }
}

extern s32 g_TkMenuNameEntryKeyColWidth;
extern s32 g_TkMenuNameEntryKeyRowHeight;
extern s16 g_TkMenuNameEntryKeyBlockPos0[];
extern s16 g_TkMenuNameEntryKeyBlockPos1[];
extern s16 g_TkMenuNameEntryKeyBlockPos2[];

void MenuNameEntry_DrawKeyCursor(Task *unused, int offsetX, int offsetY)
{
    int cell = g_TkMenuNameEntryKeyCell;
    int col = cell % NAME_KEY_COLUMNS;
    int x = offsetX + (col % NAME_KEY_BLOCK) * g_TkMenuNameEntryKeyColWidth;
    int y = offsetY + (cell / NAME_KEY_COLUMNS) * g_TkMenuNameEntryKeyRowHeight;
    int inSide;

    switch (col / NAME_KEY_BLOCK) {
    case 0:
        x += g_TkMenuNameEntryKeyBlockPos0[0];
        y += g_TkMenuNameEntryKeyBlockPos0[1];
        break;
    case 1:
        x += g_TkMenuNameEntryKeyBlockPos1[0];
        y += g_TkMenuNameEntryKeyBlockPos1[1];
        break;
    case 2:
        x += g_TkMenuNameEntryKeyBlockPos2[0];
        y += g_TkMenuNameEntryKeyBlockPos2[1];
        break;
    }
    inSide = (g_TkMenuNameEntryInSide != 0);
    if (inSide == 0) {
        TkMn2DrawHandCursor(x, y, inSide);
    }
}

void MenuNameEntry_DrawTypedName(Task *unused)
{
    FlagRec plate;
    U4Id4 *info;
    int offset;
    int x;
    int y;
    int barY;
    int i;

    info = MenuNameEntry_GetCharInfo();
    plate = g_TkMenuNameEntryKeyUsePlate;
    /* DEBT(FAKE): without a barrier GCC moves the plate copy across the
     * window argument setup. With fixed columns, reserve the offset register
     * too or the position table takes s4. Both paths set offset below. */
#if defined(FFX_MSG_EARLY) && !defined(FFX_TARGET_JP)
    __asm__("" : "+m"(plate));
#else
    __asm__("" : "+m"(plate), "=r"(offset));
#endif
    TkMn2DrawCommonWindow(&plate);
#if defined(FFX_MSG_EARLY) && !defined(FFX_TARGET_JP)
    if (NAME_ENTRY_HAS_PAGES()) {
        offset = ((NAME_ENTRY_JP_COLUMNS - info->maxLength) * g_TkMenuNameEntryKeyColWidth) / 2;
    } else {
        offset = ((NAME_ENTRY_INTL_COLUMNS - info->maxLength) * g_TkMenuNameEntryKeyColWidth) / 2;
    }
#else
    offset = ((NAME_ENTRY_COLUMNS - info->maxLength) * g_TkMenuNameEntryKeyColWidth) / 2;
#endif
    x = offset + (g_TkMenuNameEntryKeyUsePosB[0] + plate.rect[0]);
    y = plate.rect[1] + g_TkMenuNameEntryKeyUsePosB[1];
    for (i = 0; i < info->maxLength; i++) {
        char *text = (char *)&g_TkMenuNameEntryChars[i];
        if (*text == 0) {
            break;
        }
        TkMn2DrawMesL(x, y, text, 0);
        x += g_TkMenuNameEntryKeyColWidth;
    }
    x = offset + (g_TkMenuNameEntryKeyUsePosA[0] + plate.rect[0]);
    y = plate.rect[1] + g_TkMenuNameEntryKeyUsePosA[1];
    barY = plate.rect[1] + g_TkMenuNameEntryKeyUsePosB[1];
    for (i = 0; i < info->maxLength; i++) {
        TkMn2DrawRect(x, y, g_TkMenuNameEntryKeyUseCellRect[2], g_TkMenuNameEntryKeyUseCellRect[3], g_TkMenuNameEntryKeyUseColor, g_TkMenuNameEntryKeyUseColor);
        if (g_TkMenuNameEntryChars[i].on != 0 && g_TkMenuNameEntryChars[i + 1].on == 0) {
            TkMn2DrawWindowEntryBar(1, x, barY, g_TkMenuNameEntryKeyUseCellRect[2]);
        }
        x += g_TkMenuNameEntryKeyColWidth;
    }
}

void MenuNameEntry_DrawKeys(Task *unused)
{
    u8 ch[4];
    u16 *keys;
    int x = 0;
    int y = 0;
    int block;

    keys = MenuNameEntry_GetKeys();
    block = 0;
    while (1) {
        u16 id;
        u8 *text;
        int charX;
        u8 c;

        switch (block % NAME_KEY_BLOCKS) {
        case 0:
            x = g_TkMenuNameEntryKeyBlockPos0[0];
            y = g_TkMenuNameEntryKeyBlockPos0[1];
            break;
        case 1:
            x = g_TkMenuNameEntryKeyBlockPos1[0];
            y = g_TkMenuNameEntryKeyBlockPos1[1];
            break;
        case 2:
            x = g_TkMenuNameEntryKeyBlockPos2[0];
            y = g_TkMenuNameEntryKeyBlockPos2[1];
            break;
        }
        y += g_TkMenuNameEntryKeyRowHeight * (block / NAME_KEY_BLOCKS);
        id = *keys++;
        if (id == 0) {
            break;
        }
        text = TOMenuGetNameMes(id);
        charX = x;
        while ((c = *text++) != 0) {
            if (c >= NAME_LEAD_FIRST && c <= NAME_LEAD_LAST) {
                ch[0] = c;
                ch[1] = *text++;
                ch[2] = 0;
            } else {
                ch[0] = c;
                ch[1] = 0;
            }
            TkMn2DrawMesL(charX, y, ch, 0);
            charX += g_TkMenuNameEntryKeyColWidth;
        }
        block++;
    }
}

void MenuNameEntry_Draw(Task *window)
{
    FlagRec plate;

    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    plate = g_TkMenuNameEntryFramePlate;
    TkMn2DrawCommonWindow(&plate);
    MenuNameEntry_DrawTypedName(window);
    MenuNameEntry_DrawKeys(window);
    MenuNameEntry_DrawKeyCursor(window, 0, 0);
    TkMn2DrawKickSyncPacket();
}

int MenuNameEntry_WindowCanClose(Task *window) { return 1; }

extern char g_TkMenuNameEntryEmptyName[];
int TkMn2GetMenuMode(void);

Task *TkMenuOpenNameEntryWindow(int mode, int chr)
{
    Task *window;

    if ((u32)chr >= BTL_PLAYER_SLOTS) {
        chr = -1;
        mode = 1;
    }
    g_TkMenuNameEntryHelp = 0;
    if (chr < 0) {
        g_TkMenuNameEntryHelp = TOMenuGetNameMes(NAME_TEXT_HELP_WORD);
    } else if ((TkMn2GetMenuMode() & TK_MENU_MODE_NAME_ENTRY) != 0 && chr >= BTL_VALEFOR) {
        g_TkMenuNameEntryHelp = TOMenuGetNameMes(NAME_TEXT_HELP_SUMMON);
    } else {
        g_TkMenuNameEntryHelp = TOMenuGetNameMes(NAME_TEXT_HELP);
    }
    TkMn2InitStatusBG();
    TMn2SetStatusBGDiff(TK_STATUS_BG_STEP);
    window = TkMenuMainAllocWindow();
    window->data.status.mode = mode;
    window->data.status.color = chr;
    window->onRegister = MenuNameEntry_WindowInitNop;
    window->update = MenuNameEntry_WindowCtrl;
    window->draw = MenuNameEntry_Draw;
    window->canClose = MenuNameEntry_WindowCanClose;
    window->layer = 4;
    TkMenuMainRegistWindow(window);
    g_TkMenuNameEntryChrId = chr;
#ifdef FFX_MSG_EARLY
    g_TkMenuNameEntryPage = NAME_SIDE_PAGE_0;
#else
    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0 && g_TkMenuNameEntryChrId >= 0) {
        g_TkMenuNameEntryPage = NAME_SIDE_PAGE_2;
    } else {
        g_TkMenuNameEntryPage = NAME_SIDE_PAGE_0;
    }
    g_TkMenuNameEntryLastSide = g_TkMenuNameEntryPage;
#endif
    g_TkMenuNameEntryKeyCell = 0;
    if (mode == 0) {
        window->data.status.background = MenuNameEntry_OpenCharWindow(chr);
        g_TkMenuNameEntryInSide = 1;
#ifdef FFX_MSG_EARLY
        if (NAME_ENTRY_HAS_PAGES()) {
            g_TkMenuNameEntrySideCursor = NAME_PAGED_CONFIRM_ROW;
        } else {
            g_TkMenuNameEntrySideCursor = NAME_SINGLE_CONFIRM_ROW;
        }
#else
        if (TOGetFFXLang() == 0) {
            if (MsGetSaveConfigEnglish() == 0) {
                if (g_TkMenuNameEntryChrId < 0) {
                    g_TkMenuNameEntrySideCursor = 0;
                } else {
                    g_TkMenuNameEntrySideCursor = NAME_SINGLE_CONFIRM_ROW;
                }
            } else {
                g_TkMenuNameEntrySideCursor = NAME_SINGLE_CONFIRM_ROW;
            }
        } else {
            g_TkMenuNameEntrySideCursor = NAME_SINGLE_CONFIRM_ROW;
        }
#endif
    } else {
        window->data.status.background = 0;
        g_TkMenuNameEntryInSide = 0;
        g_TkMenuNameEntrySideCursor = 0;
    }
    MenuNameEntry_LoadLayout();
    TkMn2GetStatusPos();
    window->data.status.panel = MenuNameEntry_RegistWindow();
    if (chr >= 0) {
        MenuNameEntry_ParseName(TOGetSaveChrName(chr));
    } else {
        TkGetSaveEventAddress();
        MenuNameEntry_ParseName((u8 *)g_TkMenuNameEntryEmptyName);
    }
    g_TkMenuNameEntryWindow = window;
    return window;
}

void MenuNameEntry_SleepWhenDone(void)
{
    if ((u16)g_TkMenuNameEntryWindow->itemCount != 0) {
        TkMenuMainSleepMenu(TK_MENU_NAME_ENTRY);
        TOClearAllEntries();
    }
}

#ifndef FFX_PARTIAL_EE
extern u16 g_TkMenuNameEntryKeyPage0[], g_TkMenuNameEntryKeyPage1[];
u16 *g_TkMenuNameEntryKeyPageTable[3] PAL_DATA("key_pages") = {
    g_TkMenuNameEntryKeyPage0, g_TkMenuNameEntryKeyPage1, g_TkMenuNameEntryKeyPage2
};
#endif

#ifndef FFX_PARTIAL_EE
/* Message IDs and maximum input lengths for each of the 18 character slots. */
#define CHARACTER_NAMES { \
    {0x200D, 8}, {0x200D, 8}, {0x200D, 8}, {0x200D, 8}, {0x200D, 8}, {0x200D, 8}, \
    {0x200D, 8}, {0x200D, 8}, {0x200E, 8}, {0x200F, 8}, {0x2010, 8}, {0x2011, 8}, \
    {0x2012, 8}, {0x2013, 8}, {0x2014, 8}, {0x2015, 8}, {0x2016, 8}, {0x2017, 8} \
}
U4Id4 g_TkMenuNameEntryCharInfoJp[BTL_PLAYER_SLOTS] PAL_DATA("names_jp") = CHARACTER_NAMES;
U4Id4 g_TkMenuNameEntryCharInfoIntl[BTL_PLAYER_SLOTS] PAL_DATA("names_intl") = CHARACTER_NAMES;
#undef CHARACTER_NAMES

/* The first zero message ID terminates MenuNameEntry_CursorCount. */
Pt16 g_TkMenuNameEntryCursorTableIntl[5] PAL_DATA("cursor_intl") = {
    {0x2000, NAME_SIDE_PAGE_0}, {0x2003, NAME_SIDE_CONFIRM}, {0x2004, NAME_SIDE_DELETE}, {0x2005, NAME_SIDE_DEFAULT}, {0, 0}
};
Pt16 g_TkMenuNameEntryCursorTableJp[5] PAL_DATA("cursor_jp") = {
    {0x2002, NAME_SIDE_PAGE_2}, {0x2003, NAME_SIDE_CONFIRM}, {0x2004, NAME_SIDE_DELETE}, {0x2005, NAME_SIDE_DEFAULT}, {0, 0}
};
Pt16 g_TkMenuNameEntryCursorTableNoCharJp[6] PAL_DATA("cursor_other_jp") = {
    {0x2000, NAME_SIDE_PAGE_0}, {0x2001, NAME_SIDE_PAGE_1}, {0x2002, NAME_SIDE_PAGE_2},
    {0x2003, NAME_SIDE_CONFIRM}, {0x2004, NAME_SIDE_DELETE}, {0, 0}
};
Pt16 g_TkMenuNameEntryCursorTableNoCharIntl[4] PAL_DATA("cursor_other_intl") = {
    {0x2000, NAME_SIDE_PAGE_0}, {0x2003, NAME_SIDE_CONFIRM}, {0x2004, NAME_SIDE_DELETE}, {0, 0}
};
#endif

#ifndef FFX_PARTIAL_EE
/* MenuNameEntry_GetCharInfo handles names without a character slot. */
U4Id4 g_TkMenuNameEntryNoCharInfoJp PAL_DATA("name_other_jp") = { 0x200d, 8 };
U4Id4 g_TkMenuNameEntryNoCharInfoIntl PAL_DATA("name_other_intl") = { 0x200d, 10 };

/* Each keyboard row uses three message IDs. MenuNameEntry_KeyRowCount
 * scans through the last row to the terminating zero. */
u16 g_TkMenuNameEntryKeyPage1[] PAL_DATA("name_page1") = {
    0x2018, 0x2019, 0x201a,
    0x201b, 0x201c, 0x201d,
    0x201e, 0x201f, 0x2020,
    0x2021, 0x2022, 0x2023,
    0x2024, 0x2025, 0x2026,
    0x2027, 0x2028, 0x2029,
    0
};
u16 g_TkMenuNameEntryKeyPage0[] PAL_DATA("name_page0") = {
    0x202a, 0x202b, 0x202c,
    0x202d, 0x202e, 0x202f,
    0x2030, 0x2031, 0x2032,
    0x2033, 0x2034, 0x2035,
    0x2036, 0x2037, 0x2038,
    0x2039, 0x203a, 0x203b,
    0
};
u16 g_TkMenuNameEntryKeyPage2[] PAL_DATA("name_page2") = {
    0x203c, 0x203d, 0x203e,
    0x203f, 0x2040, 0x2041,
    0x2048, 0x2049, 0x204a,
    0x204b, 0x204c, 0x204d,
    0x2042, 0x2043, 0x2044,
    0x2045, 0x2046, 0x2047,
    0
};
u16 g_TkMenuNameEntryKeysIntl[] PAL_DATA("name_keys_intl") = {
    0x2018, 0x2019, 0x201a,
    0x201b, 0x201c, 0x201d,
    0x201e, 0x201f, 0x2020,
    0x2021, 0x2022, 0x2023,
    0x2024, 0x2025, 0x2026,
    0x2027, 0x2028, 0x2029,
    0x202a, 0x202b, 0x202c,
    0x202d, 0x202e, 0x202f,
    0x2030, 0x2031, 0x2032,
    0x2033, 0x2034, 0x2035,
    0
};
u16 g_TkMenuNameEntryKeysJpEnglish[] PAL_DATA("name_keys_jp_en") = {
    0x2018, 0x2019, 0x201a,
    0x201b, 0x201c, 0x201d,
    0x201e, 0x201f, 0x2020,
    0x2021, 0x2022, 0x2023,
    0x2030, 0x2031, 0x2032,
    0x2033, 0x2034, 0x2035,
    0
};
#endif
