/* tu_266 0x23cbd0-0x2414f0: medium; ~Tk (config/tu_map.tsv) */
/* Save and load screens for the memory card. One state machine serves both: choice of the card slot, scan of the 99
 * files, file list with the party faces, formatting, and writing or reading the file with its CRC. The file also
 * builds the save paths, the icon.sys data with its title, and the summary at the start of each save.
 * TOMenuMakeSaveFileName sets the product code of the game language as the base of the file names. */
#include "common.h"
#include "ffx/battle_ids.h"
#include "ffx/menu_sound.h"
#include "ffx/menu_screens.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"
#include "ffx/globals.h"
#include "ffx/op_pad.h"
#include "ffx/menu_queue.h"

/* The EE code of this file was made with an int result. */
#define TOMenuCloseYesNoWindow EE_PROTO(int (*)(void), TOMenuCloseYesNoWindow)

enum { SAVE_FILE_COUNT = 99, SAVE_PORTS = 2, SAVE_PARTY_SIZE = 7, SAVE_VERSION = 1 };
enum { SAVE_VISIBLE_ROWS = 5, SAVE_ROW_HEIGHT = 48, SAVE_LIST_Y = 90, SAVE_LIST_BOTTOM = 326 };
enum { SAVE_ROW_SLIDE, SAVE_NEW_PAGE, SAVE_OLD_PAGE };
enum { SAVE_SCROLL_STEP = TK_WIPE_FULL / 10, SAVE_PAGE_STEP = TK_WIPE_FULL / 15, SAVE_HELP_STEP = TK_FADE_FULL / 8 };
enum { SAVE_SLOT_EMPTY, SAVE_SLOT_VALID, SAVE_SLOT_INVALID, SAVE_SLOT_FULL, SAVE_SLOT_OTHER_EMPTY };
enum { SAVE_CARD_PS2 = 2, SAVE_CARD_KB = 8192, SAVE_OPEN_READ = 1, SAVE_OPEN_WRITE_CREATE = 0x202 };
enum {
    SAVE_TEXT_CHOOSE_PORT = 0x2000, SAVE_TEXT_PORT_1 = 0x2001, SAVE_TEXT_PORT_2 = 0x2002,
    SAVE_TEXT_CHOOSE_SAVE = 0x2004, SAVE_TEXT_OVERWRITE = 0x2005, SAVE_TEXT_YES = 0x2006,
    SAVE_TEXT_NO = 0x2007, SAVE_TEXT_READING = 0x2008, SAVE_TEXT_WRITING = 0x2009,
    SAVE_TEXT_REMOVED_1 = 0x200A, SAVE_TEXT_FORMAT_PORT_1 = 0x200B, SAVE_TEXT_FORMATTING = 0x200D,
    SAVE_TEXT_FORMAT_ERROR = 0x200F, SAVE_TEXT_WAIT = 0x2010, SAVE_TEXT_SCANNING = 0x2011,
    SAVE_TEXT_CARD_ERROR_1 = 0x2012, SAVE_TEXT_NO_FILES_1 = 0x2013, SAVE_TEXT_EMPTY = 0x2014,
    SAVE_TEXT_WRITE_ERROR = 0x2015, SAVE_TEXT_READ_ERROR = 0x2016, SAVE_TEXT_INVALID = 0x2019,
    SAVE_TEXT_CHECKSUM_ERROR = 0x201D, SAVE_TEXT_CHOOSE_LOAD = 0x201F, SAVE_TEXT_UNAVAILABLE = 0x202A,
    SAVE_TEXT_NO_SPACE_1 = 0x202B, SAVE_TEXT_REMOVED_2 = 0x202D, SAVE_TEXT_NO_SPACE_2 = 0x202E,
    SAVE_TEXT_LEAVE_WITHOUT_SAVING = 0x202F, SAVE_TEXT_CARD_ERROR_2 = 0x2030, SAVE_TEXT_NO_FILES_2 = 0x2031
};

void MenuSave_PathData(char *dst, int slot)
{
    char buf[64];

    sprintf(buf, g_MenuSaveFilePath, slot);
    __builtin_memcpy(dst, g_MenuSavePathSlash, sizeof(g_MenuSavePathSlash));
    strcat(dst, buf);
    strcat(dst, g_MenuSavePathSlash);
    strcat(dst, buf);
}

void MenuSave_PathIcon(char *dst, int slot)
{
    char buf[64];

    sprintf(buf, g_MenuSaveFilePath, slot);
    __builtin_memcpy(dst, g_MenuSavePathSlash, sizeof(g_MenuSavePathSlash));
    strcat(dst, buf);
    strcat(dst, g_MenuSavePathSlash);
    sprintf(buf, g_MenuSaveIconFileName, slot);
    strcat(dst, buf);
}

void MenuSave_IconName(char *dst, int slot)
{
    char buf[0x40];

    sprintf(buf, g_MenuSaveIconFileName, slot);
    strcpy(dst, buf);
}

void MenuSave_PathIconSys(char *dst, int slot)
{
    char buf[64];

    sprintf(buf, g_MenuSaveFilePath, slot);
    __builtin_memcpy(dst, g_MenuSavePathSlash, sizeof(g_MenuSavePathSlash));
    strcat(dst, buf);
    strcat(dst, g_MenuSavePathSlash);
    strcat(dst, g_MenuSaveIconSysFileName);
}

void MenuSave_PathDir(char *dst, int slot)
{
    char buf[64];

    sprintf(buf, g_MenuSaveFilePath, slot);
    __builtin_memcpy(dst, g_MenuSavePathSlash, sizeof(g_MenuSavePathSlash));
    strcat(dst, buf);
}

/* Cached summaries for the 99 memory card slots. */
SaveSummary *TkMenuGetSaveFileInfo(int slot)
{
    int index;

    if (slot >= 0) {
        if (slot >= SAVE_FILE_COUNT) {
            index = SAVE_FILE_COUNT - 1;
        } else {
            index = slot;
        }
    } else {
        index = 0;
    }
    return &MENU_SAVE_LIST[index];
}

extern char g_MenuSaveNumber3DigitFmt[], g_MenuSaveNumber2DigitFmt[], g_MenuSaveSjisSpaceSlash[];
extern unsigned char g_MenuSaveSjisDigitBase[];
void MenuSave_FormatNumberSJIS(char *dst, int number, int digits, int pad)
{
    char buf[16];
    char code[3];
    char *digit;
    int started;
    if (digits == 3) sprintf(buf, g_MenuSaveNumber3DigitFmt, number);
    if (digits == 2) sprintf(buf, g_MenuSaveNumber2DigitFmt, number);
    digit = buf;
    *dst = 0;
    started = 0;
    while (digits > 0) {
        if (digits != 1 && *digit == '0' && pad != 0 && started == 0) {
            strcat(dst, g_MenuSaveSjisSpaceSlash);
        } else {
            code[0] = g_MenuSaveSjisDigitBase[0];
            code[1] = g_MenuSaveSjisDigitBase[1] + (unsigned char)*digit - '0';
            code[2] = 0;
            strcat(dst, code);
#ifndef FFX_MSG_LEGACY
            /* Earlier releases also blank zeros inside the hour count. */
            started = 1;
#endif
        }
        digits--;
        digit++;
    }
}

extern char g_MenuSaveTitleFF10Sjis[];
extern char g_MenuSaveTitleInterSjis[];
extern char g_MenuSaveSjisColon[];
extern char g_MenuSaveSjisBracketOpen[];
extern char g_MenuSaveSjisBracketClose[];

void MenuSave_DicText(char *dst, int slot, int secs, int area)
{
    char buf[0x40];
    int minutes = (secs / 60) % 60;
    int hours = secs / 3600;

    if (hours >= 1000) {
        hours = 999;
    }
    strcpy(dst, g_MenuSaveTitleFF10Sjis);
#ifndef FFX_MSG_LEGACY
    if (TOGetFFXLang() == 0) {
        strcat(dst, g_MenuSaveSjisSpaceSlash);
        strcat(dst, g_MenuSaveTitleInterSjis);
    }
#endif
    strcat(dst, g_MenuSaveSjisSpaceSlash);
    strcat(dst, g_MenuSaveSjisBracketOpen);
    MenuSave_FormatNumberSJIS(buf, slot + 1, 2, 0);
    strcat(dst, buf);
    strcat(dst, g_MenuSaveSjisBracketClose);
    strcat(dst, g_MenuSaveSjisSpaceSlash);
#ifndef FFX_MSG_LEGACY
    if (TOGetFFXLang() == 0) {
        strcat(dst, g_MenuSaveSjisSpaceSlash);
    } else
#endif
    {
        MenuSave_FormatNumberSJIS(buf, hours, 3, 1);
        strcat(dst, buf);
        strcat(dst, g_MenuSaveSjisColon);
        MenuSave_FormatNumberSJIS(buf, minutes, 2, 0);
        strcat(dst, buf);
    }
#ifndef FFX_TARGET_JP
#ifdef FFX_MSG_EARLY
    if (TOGetFFXLang() == 0)
#else
    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0)
#endif
#endif
    {
#ifdef FFX_MSG_EARLY
        TOMesToSjis(EE_PROTO(u8 *(*)(int), AtelGetSaveDicName)(area HOST_ONLY(, 0)), buf);
#else
        TOMesToSjis(AtelGetSaveDicName(area, MsGetSaveConfigEnglish()), buf);
#endif
        strcat(dst, buf);
    }
#ifndef FFX_TARGET_JP
    else {
        /* Non-Japanese menus use the second of the two offsets per name. */
#ifdef FFX_MSG_EARLY
        u16 *dic = EE_PROTO(u16 *(*)(void), MacroDic_SaveDicSection)(HOST_ONLY(0));
#else
        u16 *dic = MacroDic_SaveDicSection(MsGetSaveConfigEnglish());
#endif
        TOMesToSjis((u8 *)dic + dic[area * 2 + 1], buf);
        strcat(dst, buf);
    }
#endif
}

void TkMenuCopyLoadedSave(SaveData *dst, SaveFile *src)
{
    *dst = src->body;
}

void TkSetEvSaveStatus(SaveData *p);
u8 AtelGetAlbhedRikku(void);
int TkCalcCrc16(int size, u8 *data);

/* The September build and the two European demo discs log card operations. */
#if defined(FFX_TARGET_SEP28) || defined(FFX_TARGET_EUDEMO) || defined(FFX_TARGET_EUBETA)
#define SAVE_TRACE(args...) printf(args)
extern const char g_MenuSaveTraceMemoryInfo[];
extern const char g_MenuSaveTraceInitLoadFilePos[];
extern const char g_MenuSaveTraceListAddress[];
extern const char g_MenuSaveTraceFileAddress[];
extern const char g_MenuSaveTraceIconAddress[];
extern const char g_MenuSaveTraceIconSysAddress[];
extern const char g_MenuSaveTraceCrc[];
extern const char g_MenuSaveTraceScanDir[];
extern const char g_MenuSaveTraceScanOpen[];
extern const char g_MenuSaveTraceScanRead[];
extern const char g_MenuSaveTraceScanClose[];
extern const char g_MenuSaveTraceFileSize[];
extern const char g_MenuSaveTraceScanDirResult[];
extern const char g_MenuSaveTraceScanOpenResult[];
extern const char g_MenuSaveTraceScanReadResult[];
extern const char g_MenuSaveTraceBadVersion[];
extern const char g_MenuSaveTraceBadSize[];
extern const char g_MenuSaveTraceScanCloseResult[];
extern const char g_MenuSaveTraceFileKB[];
extern const char g_MenuSaveTraceCapacityRetry[];
extern const char g_MenuSaveTraceScanSyncError[];
extern const char g_MenuSaveTraceCapacityDone[];
extern const char g_MenuSaveTraceLastResult[];
extern const char g_MenuSaveTraceCapacity[];
extern const char g_MenuSaveTraceFileRequired[];
extern const char g_MenuSaveTraceWaitOpen[];
extern const char g_MenuSaveTraceDirName[];
extern const char g_MenuSaveTraceGetDir[];
extern const char g_MenuSaveTraceDirStart[];
extern const char g_MenuSaveTraceDirNext[];
extern const char g_MenuSaveTraceDirSync[];
extern const char g_MenuSaveTraceCacheEntry[];
extern const char g_MenuSaveTraceDirResult[];
extern const char g_MenuSaveTraceWaitError[];
extern const char g_MenuSaveTraceStatus[];
extern const char g_MenuSaveTraceWaitClose[];
extern const char g_MenuSaveTraceFormatCheck1[];
extern const char g_MenuSaveTraceFormatCheck4[];
extern const char g_MenuSaveTraceFormatCheck2[];
extern const char g_MenuSaveTraceFormatCheck3[];
extern const char g_MenuSaveTraceFormatCheck5[];
extern const char g_MenuSaveTraceFormatCheck6[];
extern const char g_MenuSaveTraceCheckDir[];
extern const char g_MenuSaveTraceMakeDir[];
extern const char g_MenuSaveTraceCheckIcon[];
extern const char g_MenuSaveTraceOpenIcon[];
extern const char g_MenuSaveTraceOpenIconSys[];
extern const char g_MenuSaveTraceOpenData[];
extern const char g_MenuSaveTraceWriteIcon[];
extern const char g_MenuSaveTraceWriteIconSys[];
extern const char g_MenuSaveTraceWriteData[];
extern const char g_MenuSaveTraceReadData[];
extern const char g_MenuSaveTraceGetInfo[];
extern const char g_MenuSaveTraceInfoResult[];
extern const char g_MenuSaveTraceWriteError[];
extern const char g_MenuSaveTraceReadDone[];
extern const char g_MenuSaveTraceCrcHeader[];
extern const char g_MenuSaveTraceCrcEnd[];
extern const char g_MenuSaveTraceCrcCalculated[];
extern const char g_MenuSaveTraceCrcError[];
extern const char g_MenuSaveTraceReadError[];
extern const char g_MenuSaveTraceReadCrcError[];
#else
#define SAVE_TRACE(args...) ((void)0)
#endif

int MenuSave_PackSave(SaveFile *file, SaveData *src, int slot)
{
    SaveSummary *hdr = &file->summary;
    SaveData *body = &file->body;
    u32 sequence;
    int max;
    int i;
#ifndef FFX_TARGET_JP
    u32 crc;
#endif

    memset(hdr, 0, sizeof(*hdr));
    file->body = *src;
    TkSetEvSaveStatus(&file->body);
    sequence = g_MenuSaveCounter;
    sequence++;
    g_MenuSaveCounter++;
    if (sequence > 0x80000000U) {
        sequence = 0x80000000U;
    }
    hdr->sequence = sequence;
    max = TkMenuGetPlayerListMax2();
    for (i = 0; i < max; i++) {
        hdr->party[i] = TkMenuGetPlayerFromIndex2(i);
    }
    for (; i < SAVE_PARTY_SIZE; i++) {
        hdr->party[i] = BTL_EMPTY_SLOT;
    }
    hdr->slot = slot;
    hdr->seconds = body->playSeconds;
    hdr->gil = TkMenuGetGil();
    hdr->area = AtelGetPlaceId();
#ifdef FFX_TARGET_JP
    hdr->checksum = 0;
#endif
    hdr->b1C = 0;
    hdr->version = SAVE_VERSION;
    hdr->alternatePortrait = AtelGetAlbhedRikku();
#ifndef FFX_MSG_EARLY
    hdr->language = MsGetSaveConfigEnglish();
#elif defined(FFX_TARGET_JP)
    body->checksum = 0;
#endif
    strcpy(hdr->name, MsGetSaveChrName(BTL_TIDUS));
#ifndef FFX_TARGET_JP
    body->checksum = 0;
    crc = TkCalcCrc16(sizeof(*body), (u8 *)body) & 0xFFFF;
    SAVE_TRACE(g_MenuSaveTraceCrc, crc);
    body->checksum = crc;
    hdr->checksum = crc;
#endif
    return hdr->seconds;
}

typedef struct IconBackdrop { s32 corners[4][4]; } IconBackdrop;
typedef struct IconLights { float light[3][4]; } IconLights;
typedef struct IconAmbient { float color[4]; } IconAmbient;
extern IconBackdrop g_MenuSaveIconSysBgColors;
extern IconLights g_MenuSaveIconSysLightDirs, g_MenuSaveIconSysLightColors;
extern IconAmbient g_MenuSaveIconSysAmbient;

typedef struct McIconSys {
    u8 head[4];
    u8 pad4[2];
    u16 newLine;       /* byte of the title where the second line begins */
    u8 pad8[4];
    s32 transparency;  /* of the background */
    IconBackdrop backColors;
    IconLights lightDirs;
    IconLights lightColors;
    IconAmbient ambient;
    char title[0x44];
    char icon1[0x40];
    char icon2[0x40];
    char icon3[0x40];
    u8 reserved[0x200];
} McIconSys;

void MenuSave_BuildIconSys(int slot, int secs, int area)
{
    char buf[0x100];
    McIconSys *sys = MENU_SAVE_ICON_SYS;

    memset(sys, 0, sizeof(*sys));
    sys->head[0] = 'P';
    sys->head[1] = 'S';
    sys->head[2] = '2';
    sys->head[3] = 'D';
    sys->newLine = 0x20;
    sys->transparency = 0x60;
    sys->backColors = g_MenuSaveIconSysBgColors;
    sys->lightDirs = g_MenuSaveIconSysLightDirs;
    sys->lightColors = g_MenuSaveIconSysLightColors;
    sys->ambient = g_MenuSaveIconSysAmbient;
    MenuSave_DicText(buf, slot, secs, area);
    strcpy(sys->title, buf);
    MenuSave_IconName(buf, slot);
    strcpy(sys->icon1, buf);
    strcpy(sys->icon2, buf);
    strcpy(sys->icon3, buf);
}

void TkMenuCtrlSaveChoiceNop(Task *window) {
}

extern s32 g_TkMenuSaveChoiceRow;
void TOMkpWindowPlain(int x, int y, int w, int h);

#ifdef FFX_TARGET_JP
/* As in TkMenuDrawMain, JP reserves a return register after drawing text. */
#define TOMkpBaseMesFont EE_PROTO(int (*)(void *, int, int, int), TOMkpBaseMesFont)
#endif

void TkMenuDrawSaveChoice(Task *window)
{
    s16 w0;
    s16 h0;
    s16 w1;
    s16 h1;
    s16 winW;
    s16 totalH;
    s16 maxW;
    s16 winX;
    s16 winY;
    int textX;
    int textY;
    int i;

    TkVU1SyncPath();
    TOMenuOpenPktBuffTmp();
    _TOGetMessageWH(0, TOMenuGetSaveMes(SAVE_TEXT_CHOOSE_PORT), &w0, &h0, 0, 0);
    winW = w0;
    h0 += 10;
    totalH = h0;
    _TOGetMessageWH(0, TOMenuGetSaveMes(SAVE_TEXT_PORT_1), &w1, &h1, 0, 0);
    maxW = w1;
    totalH += 20;
    _TOGetMessageWH(0, TOMenuGetSaveMes(SAVE_TEXT_PORT_2), &w1, &h1, 0, 0);
    if (maxW < w1) {
        maxW = w1;
    }
    totalH += 20;
    totalH += 0x1D;
    winW += 0x3E;
    winX = (MENU_SCREEN_W - winW) / 2;
    winY = (MENU_SCREEN_H - totalH) / 2;
    textX = (MENU_SCREEN_W - maxW) / 2;
    {
        int dy = h0 + 0xD;
        textY = winY + dy;
    }
    TOMkpWindowPlain(winX, winY, winW, totalH);
    TOMkpShapeXY(MENU_SHAPE_PROMPT_ICON, winX + 8, winY + 8);
    TOMkpBaseMesFont(TOMenuGetSaveMes(SAVE_TEXT_CHOOSE_PORT), winX + 0x2E, winY + 0xD, 0);
    for (i = 0; i < SAVE_PORTS; i++, textY += 20) {
        int gray = (g_TkMenuSaveChoiceEnabled[i] == 0);
        TOMkpBaseMesFont(TOMenuGetSaveMes(SAVE_TEXT_PORT_1 + i), textX, textY, gray);
        if (i == g_TkMenuSaveChoiceRow) {
            TOMakePktShapeCursor(0, textX, textY);
        }
    }
    TOMenuDrawKickTmp();
    TkVU1SyncPath();
}

#ifdef FFX_TARGET_JP
#undef TOMkpBaseMesFont
#endif

extern u16 g_TkMenuSaveChoiceWidth;
/* sequence scene names */
extern char g_MenuSaveSeqScene2[], g_MenuSaveSeqScene3[], g_MenuSaveSeqScene33[], g_MenuSaveSeqScene34[];

void TkMenuInitSaveChoice(Task *window)
{
    s16 w;
    s16 h;
    u8 *text;
    int i;
    int width;

    if (g_TkMenuWritingSave == 1) {
        text = TOMenuGetSaveMes(SAVE_TEXT_CHOOSE_PORT);
    } else {
        text = TOMenuGetSaveMes(SAVE_TEXT_CHOOSE_PORT);
    }
    _TOGetMessageWH(0, text, &w, &h, 0, 0);
    window->state = 0;
    g_TkMenuSaveChoiceWidth = 0;
    for (i = 0; i < SAVE_PORTS; i++) {
        width = TkMenuDraw1612Width(TOMenuGetSaveMes(SAVE_TEXT_PORT_1 + i));
        if (g_TkMenuSaveChoiceWidth < width) {
            g_TkMenuSaveChoiceWidth = width;
        }
    }
    TOSeqStartScene(TO_SEQ_MENU, g_MenuSaveSeqScene2);
    TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene3);
    TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene33);
    TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene34);
}

int TkMenuSaveChoiceCanClose(Task *window) { return 1; }

Task *TkMenuSaveLoad_OpenChoice(Task *source) {
    Task *t = TkMenuMainAllocWindow();

    g_TkMenuSaveChoiceWindow = t;
    MENU_CHILD(t)->source = source;
    t->onRegister = TkMenuInitSaveChoice;
    t->update = TkMenuCtrlSaveChoiceNop;
    t->draw = TkMenuDrawSaveChoice;
    t->canClose = TkMenuSaveChoiceCanClose;
    t->layer = 1;
    TkMenuMainRegistWindow(t);
    return t;
}

void TkMenuSaveLoad_CloseChoice(void) {
    if (g_TkMenuSaveChoiceWindow) {
        g_TkMenuSaveChoiceWindow->closeRequested = 1;
        g_TkMenuSaveChoiceWindow = 0;
    }
}

int TOSaveSlotShown(Task *window, int slot, int action) {
    int selectable;

    if (g_TkMenuWritingSave != 0) {
        slot = g_TkMenuSaveSlotStates[slot];
        if (slot >= SAVE_SLOT_EMPTY) {
            if (slot < SAVE_SLOT_FULL || slot == SAVE_SLOT_OTHER_EMPTY) {
                return 1;
            }
        }
        selectable = 0;
    } else {
        selectable = g_TkMenuSaveSlotStates[slot] == SAVE_SLOT_VALID;
    }
    return selectable;
}

void TkMenuSaveLoad_SubWindowDrawNop(Task *window) {
}

Task *TkMenuSaveLoad_OpenWindow(void) {
    Task *t = TkMenuMainAllocWindow();

    g_TkMenuSaveLoadSubWindow = t;
    t->onRegister = 0;
    t->update = 0;
    t->canClose = 0;
    t->control.step = 0;
    t->draw = TkMenuSaveLoad_SubWindowDrawNop;
    t->layer = 4;
    TkMenuMainRegistWindow(t);
    return t;
}

void TkMenuSaveLoad_CloseSubWindow(void) {
    if (g_TkMenuSaveLoadSubWindow) {
        g_TkMenuSaveLoadSubWindow->closeRequested = 1;
        g_TkMenuSaveLoadSubWindow = 0;
    }
}

void TODrawMesBox(u8 *text, int x, int y, int color);
void TODrawMesBoxFit(u8 *text, int x, int y, int color);

/* Only the Japanese message box uses the fixed slide destination. */
#ifdef FFX_TARGET_JP
#define SAVE_FIXED_MESSAGE_WIDTH() 1
#elif defined(FFX_MSG_EARLY)
#define SAVE_FIXED_MESSAGE_WIDTH() (FFXGetLang() == 0)
#else
#define SAVE_FIXED_MESSAGE_WIDTH() (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0)
#endif

void MenuSave_DrawMesBox(Task *window)
{
#ifndef FFX_TARGET_JP
    s16 w;
    s16 h;
#endif
    int ratio;
    int x;

    TkVU1SyncPath();
    TOMenuOpenPktBuffTmp();
    ratio = TkMenuGetHelpRatio();
    if (ratio == 0) {
        return;
    }
    if (SAVE_FIXED_MESSAGE_WIDTH()) {
        x = (ratio * 0x19E + ((TK_FADE_FULL - ratio) << 9)) / TK_FADE_FULL;
    }
#ifndef FFX_TARGET_JP
    else {
        _TOGetMessageWH(0, TkMenuSaveMes(MENU_RAW(window)->words[0] + SAVE_TEXT_PORT_1), &w, &h, 0, 0);
        x = ((0x1E2 - w) * ratio + ((TK_FADE_FULL - ratio) << 9)) / TK_FADE_FULL;
    }
#endif
    if (SAVE_FIXED_MESSAGE_WIDTH()) {
        TODrawMesBox(TkMenuSaveMes(MENU_RAW(window)->words[0] + SAVE_TEXT_PORT_1), x, 0x20, 0);
    } else {
        TODrawMesBoxFit(TkMenuSaveMes(MENU_RAW(window)->words[0] + SAVE_TEXT_PORT_1), x, 0x20, 0);
    }
    TOMenuDrawKickTmp();
    TkVU1SyncPath();
}

Task *MenuSave_OpenWindow2(int port) {
    Task *t = TkMenuMainAllocWindow();

    MENU_RAW(t)->words[0] = port;
    g_TkMenuSaveMesWindow = t;
    t->onRegister = 0;
    t->update = 0;
    t->canClose = 0;
    t->control.step = 0;
    t->draw = MenuSave_DrawMesBox;
    t->layer = 4;
    TkMenuMainRegistWindow(t);
    return t;
}

void TkMenuSaveLoadCloseWindow2(void) {
    if (g_TkMenuSaveMesWindow) {
        g_TkMenuSaveMesWindow->closeRequested = 1;
        g_TkMenuSaveMesWindow = 0;
    }
}

/* File list selection uses Task.state independently of the card I/O controller. */
enum {
    FILE_LIST_OPEN, FILE_LIST_RESET, FILE_LIST_SELECT,
    FILE_LIST_UP = 7, FILE_LIST_PAGE_UP, FILE_LIST_SLIDE_UP, FILE_LIST_SLIDE_PAGE_UP,
    FILE_LIST_DOWN, FILE_LIST_PAGE_DOWN, FILE_LIST_SLIDE_DOWN, FILE_LIST_SLIDE_PAGE_DOWN,
    FILE_LIST_ACCEPT, FILE_LIST_ACCEPTED, FILE_LIST_CANCEL, FILE_LIST_CANCELLED
};

int TkMenuRestartSelFileWindow(Task *window) {
    if (window != 0) {
        window->state = FILE_LIST_RESET;
    }
    NO_RESULT;
}

void TkMenuCtrlSelFileWindow(Task *t)
{
    s32 *state = &t->state;
    u32 pad = TOMenuGetControlPad();
    u32 rep = TOMenuGetControlPadRep();
    u32 trg = TOMenuGetControlPadTrg();
    int st = *state;

loop:
    switch (st) {
    case FILE_LIST_OPEN:
        *state = FILE_LIST_SELECT;
        break;
    case FILE_LIST_RESET:
        t->selectionStep = 0;
        *state = FILE_LIST_SELECT;
        break;
    case FILE_LIST_SELECT:
        if (trg & OP_PAD_CIRCLE) {
            if (t->control.check != 0) {
                if (t->control.check(t, t->selection, t->selectionStep) != 0) {
                    if (t->selectionStep == t->requiredSelections - 1) {
                        if (t->playSound != 0) {
                            SndSepPlaySimple(MENU_SE_CURSOR);
                        }
                    } else {
                        SndSepPlaySimple(MENU_SE_CURSOR);
                    }
                    *state = FILE_LIST_ACCEPT;
                } else {
                    SndSepPlaySimple(MENU_SE_ERROR);
                    return;
                }
            } else {
                if (t->selectionStep == t->requiredSelections - 1) {
                    if (t->playSound != 0) {
                        SndSepPlaySimple(MENU_SE_CURSOR);
                    }
                } else {
                    SndSepPlaySimple(MENU_SE_CURSOR);
                }
                *state = FILE_LIST_ACCEPT;
            }
            break;
        } else if (trg & OP_PAD_CROSS) {
            PLAY_SE(MENU_SE_CANCEL);
            *state = FILE_LIST_CANCEL;
            break;
        } else if ((rep & OP_PAD_UP) && t->selection > 0) {
            PLAY_SE(MENU_SE_CURSOR);
            t->selection--;
            if (t->selection < t->firstRow) {
                st = FILE_LIST_UP;
            } else {
                break;
            }
        } else if ((rep & OP_PAD_DOWN) && t->selection < (u16)t->itemCount - 1) {
            PLAY_SE(MENU_SE_CURSOR);
            t->selection++;
            if (t->selection >= t->firstRow + t->extent) {
                st = FILE_LIST_DOWN;
            } else {
                break;
            }
        } else {
            int next;

            if ((rep & OP_PAD_L2) && pad == OP_PAD_L2 && t->selection > 0) {
                next = t->firstRow - t->extent;

                if (next < 0) {
                    next = 0;
                }
                if (next != t->firstRow) {
                    t->targetRow = next;
                    st = FILE_LIST_PAGE_UP;
                    goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
                }
            }
            if ((rep & OP_PAD_R2) && pad == OP_PAD_R2 && t->selection < (u16)t->itemCount - 1) {
                int maxTop = (u16)t->itemCount - t->extent;

                next = t->firstRow + t->extent;
                if (next >= maxTop) {
                    next = maxTop;
                    if (next < 0) {
                        next = 0;
                    }
                }
                if (next != t->firstRow) {
                    t->targetRow = next;
                    st = FILE_LIST_PAGE_DOWN;
                } else {
                    break;
                }
            } else {
                break;
            }
        }
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 3:
    case 4:
    case 5:
    case 6:
    case FILE_LIST_ACCEPTED:
    case FILE_LIST_CANCELLED:
        break;
    case FILE_LIST_UP:
        trg = 0;
        PLAY_SE(MENU_SE_CURSOR);
        t->transition = TK_WIPE_FULL;
        t->firstRow--;
        t->targetRow = t->firstRow;
        *state = FILE_LIST_SLIDE_UP;
        st = FILE_LIST_SLIDE_UP;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case FILE_LIST_PAGE_UP:
        trg = 0;
        PLAY_SE(MENU_SE_CURSOR);
        t->transition = TK_WIPE_FULL;
        *state = FILE_LIST_SLIDE_PAGE_UP;
        st = FILE_LIST_SLIDE_PAGE_UP;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case FILE_LIST_SLIDE_UP:
        t->transition -= SAVE_SCROLL_STEP;
        if (t->transition <= 0 || (trg & OP_PAD_UP)) {
            trg = 0;
            t->selection -= t->firstRow - t->targetRow;
            t->firstRow = t->targetRow;
            t->transition = 0;
            *state = FILE_LIST_SELECT;
            st = FILE_LIST_SELECT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case FILE_LIST_SLIDE_PAGE_UP:
        t->transition -= SAVE_PAGE_STEP;
        if (t->transition <= 0) {
            t->selection -= t->firstRow - t->targetRow;
            t->firstRow = t->targetRow;
            t->transition = 0;
            *state = FILE_LIST_SELECT;
            st = FILE_LIST_SELECT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case FILE_LIST_DOWN:
        trg = 0;
        PLAY_SE(MENU_SE_CURSOR);
        t->transition = -TK_WIPE_FULL;
        t->firstRow++;
        t->targetRow = t->firstRow;
        *state = FILE_LIST_SLIDE_DOWN;
        st = FILE_LIST_SLIDE_DOWN;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case FILE_LIST_PAGE_DOWN:
        trg = 0;
        PLAY_SE(MENU_SE_CURSOR);
        t->transition = -TK_WIPE_FULL;
        *state = FILE_LIST_SLIDE_PAGE_DOWN;
        st = FILE_LIST_SLIDE_PAGE_DOWN;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case FILE_LIST_SLIDE_DOWN:
        t->transition += SAVE_SCROLL_STEP;
        if (t->transition >= 0 || (trg & OP_PAD_DOWN)) {
            trg = 0;
            t->selection += t->targetRow - t->firstRow;
            t->firstRow = t->targetRow;
            t->transition = 0;
            *state = FILE_LIST_SELECT;
            st = FILE_LIST_SELECT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case FILE_LIST_SLIDE_PAGE_DOWN:
        t->transition += SAVE_PAGE_STEP;
        if (t->transition >= 0) {
            t->selection += t->targetRow - t->firstRow;
            t->firstRow = t->targetRow;
            t->transition = 0;
            *state = FILE_LIST_SELECT;
            st = FILE_LIST_SELECT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case FILE_LIST_ACCEPT:
        t->results[t->selectionStep] = t->selection;
        t->selectionStep++;
        if (t->selectionStep < t->requiredSelections) {
            *state = FILE_LIST_SELECT;
            break;
        }
        *state = FILE_LIST_ACCEPTED;
        st = FILE_LIST_ACCEPTED;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case FILE_LIST_CANCEL:
        t->selectionStep--;
        if (t->selectionStep >= 0) {
            *state = FILE_LIST_SELECT;
            break;
        }
        *state = FILE_LIST_CANCELLED;
        st = FILE_LIST_CANCELLED;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    }
}

void *MenuSave_KindText(int slotState, SaveSummary *summary) {
    void *title;

    switch (slotState) {
    case SAVE_SLOT_VALID:
        title = summary->name;
        break;
    case SAVE_SLOT_INVALID:
        title = TkMenuSaveMes(SAVE_TEXT_INVALID);
        break;
    case SAVE_SLOT_EMPTY:
    case SAVE_SLOT_OTHER_EMPTY:
        title = TkMenuSaveMes(SAVE_TEXT_EMPTY);
        break;
    default:
        title = TkMenuSaveMes(SAVE_TEXT_UNAVAILABLE);
        break;
    }
    return title;
}

extern char g_MenuSaveNumber2DigitFmt[];
void TOMkpStrFontM(char *text, int x, int y, int style);

void MenuSaveLoad_DrawSlotRow(Task *window, int x, int y, int idx, int mode)
{
#ifndef FFX_MSG_EARLY
    char unused[0x20];
#endif
    char buf[0x10];
    u8 state;
    int gray;
    SaveSummary *rec;
    void *title;
    int areaX;
    /* DEBT(REG): without the pins, PAL swaps the row index and text
     * coordinate and the early file lists change the call sequence. */
#ifdef FFX_TARGET_JP
    register int textX EE_ONLY(__asm__("$19"));
    register int ready EE_ONLY(__asm__("$3"));
#elif defined(FFX_MSG_EARLY)
    register int textX EE_ONLY(__asm__("$17"));
#else
    register int textX EE_ONLY(__asm__("$18"));
#endif

    switch (mode) {
    case SAVE_ROW_SLIDE:
        idx += window->firstRow;
        y -= (window->transition * SAVE_ROW_HEIGHT) / TK_WIPE_FULL;
        break;
    case SAVE_NEW_PAGE:
        idx += window->targetRow;
        break;
    case SAVE_OLD_PAGE:
        idx += window->firstRow;
        break;
    }
    if (idx < 0 || idx >= (u16)window->itemCount) {
        return;
    }
    state = g_TkMenuSaveSlotStates[idx];
    if (g_TkMenuWritingSave == 1) {
        switch (state) {
        case SAVE_SLOT_EMPTY:
        case SAVE_SLOT_VALID:
        case SAVE_SLOT_INVALID:
        case SAVE_SLOT_OTHER_EMPTY:
            gray = 0;
            break;
        default:
            gray = 1;
            break;
        }
    } else {
        gray = (state != SAVE_SLOT_VALID);
    }
    TOMkpWindowFrame(x, y, 0x7A, 0x27, 0x80372D22, 0x80524641);
    textX = x + 0x5A;
    TOMkpShapeXY(0x10F, x, y);
    TODrawBoxXYWHC2(x + 0x7A, y, 0x143, 0x27, 0x8048211D, 0x805C393C);
    TOMkpShapeXY(0x10C, x + 0x1BD, y);
    sprintf(buf, g_MenuSaveNumber2DigitFmt, idx + 1);
    TOMkpStrFontM(buf, textX, y + 2, 0x25);
    textX = x + 0x92;
    areaX = x + 0x92;
    rec = TkMenuGetSaveFileInfo(idx);
    title = MenuSave_KindText(state, rec);
#ifdef FFX_TARGET_JP
    TOMkpBaseMesFont(title, textX, y, gray);
    ready = SAVE_SLOT_VALID;
    if (state == ready) {
        int areaY = y + 0x11;
        u8 *area = EE_PROTO(u8 *(*)(int), AtelGetSaveDicName)(rec->area HOST_ONLY(, 0));

        TOMkpBaseMesFont(area, areaX, areaY, gray);
        EE_PROTO(void (*)(u32, int, int, int), TOMenuDrawTimer)(rec->seconds, x + 0x1BD, y + 0x16, 0x25 HOST_ONLY(, 0x25));
    }
#elif defined(FFX_MSG_EARLY)
    if (TOGetFFXLang() == 0) {
        TOMkpBaseMesFont(title, textX, y, gray);
    } else {
        TOMkpBaseMesFont(title, x + 0x88, y, gray);
    }
    if (state == SAVE_SLOT_VALID) {
        int areaY = y + 0x11;
        if (TOGetFFXLang() == 0) {
            TOMkpBaseMesFont(EE_PROTO(u8 *(*)(int), AtelGetSaveDicName)(rec->area HOST_ONLY(, 0)), areaX, areaY, gray);
        } else {
            TOMkpBaseMesFont(EE_PROTO(u8 *(*)(int), AtelGetSaveDicName)(rec->area HOST_ONLY(, 0)), x + 0x88, areaY, gray);
        }
        if (TOGetFFXLang() == 0) {
            TOMenuDrawTimer(rec->seconds, x + 0x1BD, areaY + 5, 0x25, 0x25);
        } else {
            TOMenuDrawTimer(rec->seconds, x + 0x1B3, y + 5, 0, 0x25);
        }
    }
#else
    if (TOGetFFXLang() == 0) {
        if (state == SAVE_SLOT_VALID) {
            TOMkpMesFont1612Grey(title, textX, y, gray, 1);
        } else {
            TOMkpBaseMesFont(title, textX, y, gray);
        }
    } else {
        TOMkpBaseMesFont(title, x + 0x88, y, gray);
    }
    if (state == SAVE_SLOT_VALID) {
        int areaY = y + 0x11;
        if (TOGetFFXLang() == 0) {
            TOMkpMesFont1612Grey(AtelGetSaveDicName(rec->area, rec->language), areaX, areaY, gray, rec->language);
        } else {
            TOMkpBaseMesFont(AtelGetSaveDicName(rec->area, MsGetSaveConfigEnglish()), x + 0x88, areaY, gray);
        }
        TOMenuDrawTimer(rec->seconds, x + 0x1B3, y + 5, 0, 0);
    }
#endif
}

void TkMenuDrawSelectedRowBarCaps(Task *window, int x, int y) { TkMenuDrawBarCaps_thunk(x, y + (window->selection - window->firstRow) * 15, 0x1B8); }

void TkMenuDrawSelectedRowSp30(Task *window, int x, int y) { TkMenuDrawSp30(x, y + (window->selection - window->firstRow) * 15, 0x80); }

void TOMkpFaceSprite(int id, int x, int y);

void TkMenuDrawSavePartyFaces(Task *window, int x, int y)
{
    u8 state = g_TkMenuSaveSlotStates[window->selection];
    SaveSummary *rec = TkMenuGetSaveFileInfo(window->selection);
    int i;

    if (state == SAVE_SLOT_VALID) {
        TOMenuTransSmallFacePlyTex();
        TOMakePktScissor(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
        for (i = 0; i < SAVE_PARTY_SIZE; i++) {
            if (rec->party[i] != BTL_EMPTY_SLOT) {
                int id = rec->party[i];

                if (id == BTL_RIKKU && rec->alternatePortrait != 0) {
                    id = SAVE_PARTY_SIZE; /* Rikku's alternate texture follows the seven normal faces. */
                }
                TOMkpFaceSprite(id, x, y);
                x += 0x3B;
            }
        }
    }
}

void MenuSaveLoad_DrawSlotRow(Task *window, int x, int y, int idx, int mode);

void MenuSaveLoad_DrawSlotList(Task *window)
{
    int i;
    int y = SAVE_LIST_Y;
    int baseY;

    TkVU1SyncPath();
    TOMenuOpenPktBuffTmp();
    baseY = SAVE_LIST_Y;
    TOMakePktScissor(0, SAVE_LIST_Y, MENU_SCREEN_W - 1, SAVE_LIST_BOTTOM);
    if (window->firstRow == window->targetRow) {
        y = SAVE_LIST_Y - SAVE_ROW_HEIGHT;
        for (i = -1; i < SAVE_VISIBLE_ROWS + 1; i++, y += SAVE_ROW_HEIGHT) {
            MenuSaveLoad_DrawSlotRow(window, 0x1E, y, i, SAVE_ROW_SLIDE);
        }
    } else {
        for (i = 0; i < SAVE_VISIBLE_ROWS; i++, y += SAVE_ROW_HEIGHT) {
            MenuSaveLoad_DrawSlotRow(window, 0x1E, y, i, SAVE_OLD_PAGE);
        }
        i = 0;
        {
            int offset = (window->transition * (SAVE_LIST_BOTTOM - SAVE_LIST_Y)) / TK_WIPE_FULL;
            y = baseY - offset;
        }
        for (; i < SAVE_VISIBLE_ROWS; i++, y += SAVE_ROW_HEIGHT) {
            MenuSaveLoad_DrawSlotRow(window, 0x1E, y, i, SAVE_NEW_PAGE);
        }
    }
    TODrawScissorXYWH(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    TkMenuDrawSavePartyFaces(window, 0x2A, 0x153);
    TOMakePktShapeCursor(0, 0x1E, (window->selection - window->firstRow) * SAVE_ROW_HEIGHT + baseY);
    TODrawScrollBar(0x1E3, 0x52, 0xA, 0xFC, window->firstRow, window->extent, (u16)window->itemCount);
    TOMenuDrawKickTmp();
    TkVU1SyncPath();
}

void MenuSaveLoad_WindowInit(Task *window) { window->state = FILE_LIST_OPEN; }

int MenuSaveLoad_WindowCanClose(Task *window) { return 1; }

Task *MenuSaveLoad_OpenWindow(Task *source)
{
    Task *t = TkMenuMainAllocWindow();

    g_TkMenuSaveFileWindow = t;
    if (g_TkMenuWritingSave != 0) {
        TkMenuSetHelpMessage(TkMenuSaveMes(SAVE_TEXT_CHOOSE_SAVE));
    } else {
        TkMenuSetHelpMessage(TkMenuSaveMes(SAVE_TEXT_CHOOSE_LOAD));
    }
    MENU_CHILD(t)->source = source;
    t->onRegister = MenuSaveLoad_WindowInit;
    t->update = TkMenuCtrlSelFileWindow;
    t->draw = MenuSaveLoad_DrawSlotList;
    t->canClose = MenuSaveLoad_WindowCanClose;
    t->control.check = TOSaveSlotShown;
    t->itemCount = SAVE_FILE_COUNT;
    t->selection = 0;
    t->firstRow = 0;
    t->extent = SAVE_VISIBLE_ROWS;
    t->requiredSelections = 1;
    t->layer = 1;
    TkMenuMainRegistWindow(t);
    TOSeqStartScene(TO_SEQ_MENU, g_MenuSaveSeqScene3);
    TOSeqStartScene(TO_SEQ_MENU, g_MenuSaveSeqScene33);
    TOSeqStartScene(TO_SEQ_MENU, g_MenuSaveSeqScene34);
    return t;
}

void TkMenuSaveLoadCloseWindow(void) {
    if (g_TkMenuSaveFileWindow) {
        g_TkMenuSaveFileWindow->closeRequested = 1;
        g_TkMenuSaveFileWindow = 0;
    }
}


void MenuSaveLoad_MarkSlots(int freeKB, int requiredKB)
{
    int i;
    u8 *status;

    g_TkMenuSaveHasValidSlot = 0;
    /* Re-evaluate free slots after every write. Existing files can
     * still be overwritten, even when the card cannot fit a new one. */
    status = g_TkMenuSaveSlotStates;
    for (i = 0; i < SAVE_FILE_COUNT; i++, status++) {
        switch (*status) {
        case SAVE_SLOT_EMPTY:
        case SAVE_SLOT_FULL:
            *status = SAVE_SLOT_EMPTY;
            break;
        case SAVE_SLOT_VALID:
        case SAVE_SLOT_INVALID:
        case SAVE_SLOT_OTHER_EMPTY:
            break;
        }
    }
    status = g_TkMenuSaveSlotStates;
    for (i = 0; i < SAVE_FILE_COUNT; i++, status++) {
        switch (*status) {
        case SAVE_SLOT_EMPTY:
            if (freeKB >= requiredKB) {
                freeKB -= requiredKB;
            } else {
                *status = SAVE_SLOT_FULL;
            }
            break;
        case SAVE_SLOT_VALID:
            g_TkMenuSaveHasValidSlot = 1;
            break;
        case SAVE_SLOT_INVALID:
        case SAVE_SLOT_FULL:
        case SAVE_SLOT_OTHER_EMPTY:
            break;
        }
    }
}

extern s32 g_TkMenuMcCardType;

enum { CARD_POLL_IDLE, CARD_POLL_INFO, CARD_POLL_WAIT };
enum {
    SCAN_START, SCAN_DIRECTORY, SCAN_DIRECTORY_WAIT, SCAN_OPEN, SCAN_OPEN_WAIT,
    SCAN_READ_HEADER, SCAN_READ_WAIT, SCAN_CLOSE, SCAN_CLOSE_WAIT, SCAN_NEXT,
    SCAN_CAPACITY, SCAN_CAPACITY_WAIT, SCAN_DONE
};

void MenuSaveLoad_SyncToggle(void)
{
    int res;
    int port;

    if (g_TkMenuSaveSyncPort != 0) {
        port = 1;
    } else {
        port = 0;
    }
    switch (g_TkMenuSaveSyncStep) {
    case CARD_POLL_IDLE:
        if (MenuSave_McSync(1, 0, 0) == 0) {
            break;
        }
        g_TkMenuSaveSyncStep = CARD_POLL_INFO;
        /* fall through */
    case CARD_POLL_INFO:
        if (TkMcGetInfo(port, &g_TkMenuMcCardType, 0, 0) != 0) {
            break;
        }
        g_TkMenuSaveSyncStep = CARD_POLL_WAIT;
        /* fall through */
    case CARD_POLL_WAIT:
        if (MenuSave_McSync(1, 0, &res) == 1) {
            if (res == 0 && g_TkMenuMcCardType == SAVE_CARD_PS2) {
                g_TkMenuSaveChoiceEnabled[port] = 1;
            } else {
                g_TkMenuSaveChoiceEnabled[port] = 0;
            }
            g_TkMenuSaveSyncStep = CARD_POLL_IDLE;
            g_TkMenuSaveSyncPort = g_TkMenuSaveSyncPort == 0;
        }
        break;
    }
}

int MenuSaveLoad_FinishSyncToggle(void)
{
    int res;
    int port;
    int ret;

    if (g_TkMenuSaveSyncPort != 0) {
        port = 1;
    } else {
        port = 0;
    }
    ret = 1;
    if (g_TkMenuSaveSyncStep == CARD_POLL_WAIT) {
        int r;

        ret = 0;
        r = MenuSave_McSync(1, 0, &res);
        if (r == 1) {
            if (res == 0 && g_TkMenuMcCardType == SAVE_CARD_PS2) {
                g_TkMenuSaveChoiceEnabled[port] = 1;
            } else {
                g_TkMenuSaveChoiceEnabled[port] = 0;
            }
            ret = 1;
            g_TkMenuSaveSyncStep = CARD_POLL_IDLE;
            g_TkMenuSaveSyncPort = g_TkMenuSaveSyncPort == 0;
        }
        if (r < 0) {
            ret = 1;
        }
    }
    return ret;
}

void MenuSaveLoad_ResetToggles(void) {
    g_TkMenuSaveSyncPort = 0;
    g_TkMenuSaveSyncStep = CARD_POLL_IDLE;
}

void MenuSaveLoad_Reset(int port) {
    g_TkMenuSaveScanSlot = 0;
    g_TkMenuSaveScanState = SCAN_START;
    g_MenuSaveCounter = 0;
    g_TkMenuSaveLatestSlot = 0;
    MENU_RAW(g_TkMenuSaveMesWindow)->words[0] = port;
}

extern s32 g_AtelCardSlotUsedMask[];
extern u8 g_TkMenuSaveSlotUsedKB[];
extern McTblGetDir g_TkMenuMcDirInfo;
extern s32 g_TkMenuSaveIconSize;
extern s32 g_TkMenuMcFileHandle;
extern s32 g_TkMenuMcFreeKB;
extern s32 g_TkMenuMcFormatState;
extern s32 g_TkMenuSaveScanResult;

int MenuSaveLoad_ScanSlots(int port)
{
    char path[0x80];
    int dirResult;
    int openResult;
    int readResult;
    int closeResult;
    int infoResult;
    int ret = 0;

    MenuSave_PathData(path, g_TkMenuSaveScanSlot);
loop:
    switch (g_TkMenuSaveScanState) {
    case SCAN_START:
        if (MenuSave_McSync(1, 0, 0) == 0) {
            break;
        }
        g_TkMenuSaveScanState = SCAN_DIRECTORY;
        /* fall through */
    case SCAN_DIRECTORY:
    scanDirectory: {
        int r;

        g_TkMenuSaveSlotStates[g_TkMenuSaveScanSlot] = SAVE_SLOT_EMPTY;
        g_TkMenuSaveSlotUsedKB[g_TkMenuSaveScanSlot] = 0;
        if (((g_AtelCardSlotUsedMask[g_TkMenuSaveScanSlot / 32] >> (g_TkMenuSaveScanSlot % 32)) & 1) == 0) {
            g_TkMenuSaveScanState = SCAN_NEXT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        r = TkMcGetDir(path, 0, 1, &g_TkMenuMcDirInfo);
        if (r != 0) {
            if (r < 0) {
                SAVE_TRACE(g_MenuSaveTraceScanDir, r);
                ret = -1;
            }
            break;
        }
        g_TkMenuSaveScanState = SCAN_DIRECTORY_WAIT;
    }
        /* fall through */
    case SCAN_DIRECTORY_WAIT:
        if (MenuSave_McSync(1, 0, &dirResult) != 1) {
            break;
        }
        if (dirResult > 0) {
            g_TkMenuSaveSlotUsedKB[g_TkMenuSaveScanSlot] += ((u32)g_TkMenuMcDirInfo.size + 0x3FF) / 1024;
            g_TkMenuSaveSlotUsedKB[g_TkMenuSaveScanSlot] += 1;
            g_TkMenuSaveSlotUsedKB[g_TkMenuSaveScanSlot] += (g_TkMenuSaveIconSize + 0x3FF) / 1024;
            g_TkMenuSaveSlotUsedKB[g_TkMenuSaveScanSlot] += 4;
            SAVE_TRACE(g_MenuSaveTraceFileSize, g_TkMenuSaveScanSlot, g_TkMenuMcDirInfo.size, sizeof(SaveFile));
            if (g_TkMenuMcDirInfo.size == sizeof(SaveFile)) {
                g_TkMenuSaveScanState = SCAN_OPEN;
            } else {
                g_TkMenuSaveSlotStates[g_TkMenuSaveScanSlot] = SAVE_SLOT_INVALID;
                g_TkMenuSaveScanState = SCAN_NEXT;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
        } else {
            if (dirResult == -4 || dirResult == -2 || dirResult == 0) {
                g_TkMenuSaveSlotStates[g_TkMenuSaveScanSlot] = SAVE_SLOT_INVALID;
                g_TkMenuSaveScanState = SCAN_NEXT;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            SAVE_TRACE(g_MenuSaveTraceScanDirResult, dirResult);
            ret = -1;
            break;
        }
        /* fall through */
    case SCAN_OPEN: {
        int r = TkMcOpen(path, SAVE_OPEN_READ);

        if (r != 0) {
            if (r < 0) {
                SAVE_TRACE(g_MenuSaveTraceScanOpen, r);
                ret = -1;
            }
            break;
        }
        g_TkMenuSaveScanState = SCAN_OPEN_WAIT;
    }
        /* fall through */
    case SCAN_OPEN_WAIT:
        if (MenuSave_McSync(1, 0, &openResult) != 1) {
            break;
        }
        if (openResult < 0) {
            SAVE_TRACE(g_MenuSaveTraceScanOpenResult, openResult);
            ret = -1;
            break;
        }
        g_TkMenuMcFileHandle = openResult;
        g_TkMenuSaveScanState = SCAN_READ_HEADER;
        /* fall through */
    case SCAN_READ_HEADER: {
        int r = TkMcRead(g_TkMenuMcFileHandle, TkMenuGetSaveFileInfo(g_TkMenuSaveScanSlot), sizeof(SaveSummary));

        if (r != 0) {
            if (r < 0) {
                SAVE_TRACE(g_MenuSaveTraceScanRead, r);
                ret = -1;
            }
            break;
        }
        g_TkMenuSaveScanState = SCAN_READ_WAIT;
    }
        /* fall through */
    case SCAN_READ_WAIT:
        if (MenuSave_McSync(1, 0, &readResult) != 1) {
            break;
        }
        g_TkMenuSaveScanState = SCAN_CLOSE;
        if (readResult >= 0) {
            if (readResult == sizeof(SaveSummary)) {
                SaveSummary *summary = TkMenuGetSaveFileInfo(g_TkMenuSaveScanSlot);

                if (summary->version == SAVE_VERSION) {
                    SaveSummary *rec = TkMenuGetSaveFileInfo(g_TkMenuSaveScanSlot);

                    g_TkMenuSaveSlotStates[g_TkMenuSaveScanSlot] = SAVE_SLOT_VALID;
                    if ((u32)g_MenuSaveCounter < rec->sequence) {
                        g_MenuSaveCounter = rec->sequence;
                        g_TkMenuSaveLatestSlot = g_TkMenuSaveScanSlot;
                    }
                } else {
                    SAVE_TRACE(g_MenuSaveTraceBadVersion, summary->version);
                    g_TkMenuSaveSlotStates[g_TkMenuSaveScanSlot] = SAVE_SLOT_INVALID;
                }
            } else {
                SAVE_TRACE(g_MenuSaveTraceBadSize, readResult);
                g_TkMenuSaveSlotStates[g_TkMenuSaveScanSlot] = SAVE_SLOT_INVALID;
            }
        } else {
            SAVE_TRACE(g_MenuSaveTraceScanReadResult, readResult);
            break;
        }
        /* fall through */
    case SCAN_CLOSE: {
        int r = TkMcClose(g_TkMenuMcFileHandle);

        if (r != 0) {
            if (r < 0) {
                SAVE_TRACE(g_MenuSaveTraceScanClose, r);
                ret = -1;
            }
            break;
        }
        g_TkMenuSaveScanState = SCAN_CLOSE_WAIT;
    }
        /* fall through */
    case SCAN_CLOSE_WAIT:
        if (MenuSave_McSync(1, 0, &closeResult) != 1) {
            break;
        }
        if (closeResult < 0) {
            SAVE_TRACE(g_MenuSaveTraceScanCloseResult, closeResult);
            if (closeResult != -4) {
                ret = -1;
            }
        }
        g_TkMenuSaveScanState = SCAN_NEXT;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case SCAN_NEXT:
        SAVE_TRACE(g_MenuSaveTraceFileKB, g_TkMenuSaveScanSlot, g_TkMenuSaveSlotUsedKB[g_TkMenuSaveScanSlot]);
        if (++g_TkMenuSaveScanSlot < SAVE_FILE_COUNT) {
            g_TkMenuSaveScanState = SCAN_DIRECTORY;
            MenuSave_PathData(path, g_TkMenuSaveScanSlot);
            goto scanDirectory; /* DEBT(GOTO): skip the idle poll between consecutive slots. */
        }
        g_TkMenuSaveScanState = SCAN_CAPACITY;
        /* fall through */
    case SCAN_CAPACITY: {
        int r = TkMcGetInfo(port, 0, &g_TkMenuMcFreeKB, &g_TkMenuMcFormatState);

        if (r != 0) {
            SAVE_TRACE(g_MenuSaveTraceCapacityRetry);
            if (r < 0) {
                SAVE_TRACE(g_MenuSaveTraceGetInfo, r);
                ret = -1;
            }
            break;
        }
        g_TkMenuSaveScanState = SCAN_CAPACITY_WAIT;
    }
        /* fall through */
    case SCAN_CAPACITY_WAIT: {
        int r = MenuSave_McSync(1, 0, &infoResult);

        if (r == 1) {
            SAVE_TRACE(g_MenuSaveTraceCapacityDone);
            g_TkMenuSaveScanState = SCAN_DONE;
            ret = 1;
            if (infoResult == 0) {
                if (g_TkMenuMcFormatState == 0) {
                    g_TkMenuMcFreeKB = SAVE_CARD_KB;
                }
            } else {
                SAVE_TRACE(g_MenuSaveTraceInfoResult, infoResult);
                ret = -1;
                if (infoResult == -2) {
                    g_TkMenuMcFreeKB = SAVE_CARD_KB;
                    ret = 1;
                }
            }
            MenuSaveLoad_MarkSlots(g_TkMenuMcFreeKB, g_TkMenuSaveRequiredKB);
        } else if (r < 0) {
            SAVE_TRACE(g_MenuSaveTraceScanSyncError);
        }
        break;
    }
    case SCAN_DONE:
        SAVE_TRACE(g_MenuSaveTraceLastResult, g_TkMenuSaveScanResult);
        ret = g_TkMenuSaveScanResult;
        break;
    }
    g_TkMenuSaveScanResult = ret;
    if (ret < 0) {
        MenuSaveLoad_Reset(g_TkMenuSaveChoiceRow);
    }
    if (ret > 0) {
        SAVE_TRACE(g_MenuSaveTraceCapacity, g_TkMenuMcFreeKB);
        SAVE_TRACE(g_MenuSaveTraceFileRequired, g_TkMenuSaveRequiredKB);
    }
    return ret;
}

extern McTblGetDir g_AtelCardDirEntry;
extern Task *g_TkMenuSaveSubCmdWindow;
extern s32 g_TkMenuSaveSelectedSlot;
extern s32 g_TkMenuSaveCursorSlot;
void TkMenuSetHelpRatioDiff2(int diff);
int TkMcFormat(void);
void TOMenuHelpSetExtMode(int mode, int arg);
int TkMn2GetMenuMode(void);
void TOSwapInternationalEnvInit(int english);

/* Full-screen controller, V5Proc.state. A request followed by a WAIT
 * state starts one asynchronous memory card operation and polls it.
 * The controller can run several states on a single frame via st. */
enum {
    SAVE_START, SAVE_PROBE, SAVE_IDLE,
    SAVE_PROBE_PORT_1, SAVE_PROBE_PORT_2, SAVE_RECHECK_PORT_1, SAVE_RECHECK_PORT_2,
    SAVE_RESET_PORTS, SAVE_BEFORE_CHOICE, SAVE_OPEN_CHOICE, SAVE_CHOOSE_PORT,
    SAVE_CONFIRM_EXIT, SAVE_WAIT_EXIT, SAVE_CARD_REMOVED, SAVE_CARD_ERROR, SAVE_WAIT_CARD_ERROR,

    SAVE_BEGIN_SCAN = 0x10, SAVE_RESCAN, SAVE_RESCAN_INFO, SAVE_RESCAN_INFO_WAIT,
    SAVE_PREPARE_DIR, SAVE_WAIT_IDLE, SAVE_FIND_FIRST, SAVE_FIND_NEXT, SAVE_WAIT_DIR,
    SAVE_CHECK_CARD, SAVE_CHECK_CARD_WAIT, SAVE_SCAN_FILES, SAVE_HIDE_PORT, SAVE_WAIT_HIDE_PORT,
    SAVE_RESTORE_CURSOR, SAVE_WAIT_CURSOR,

    SAVE_CHECK_SPACE = 0x20, SAVE_OPEN_LIST, SAVE_NO_CHOICE, SAVE_WAIT_NO_CHOICE,
    SAVE_RESET_LIST, SAVE_SELECT_FILE, SAVE_WAIT_NO_SPACE, SAVE_CHECK_OVERWRITE,
    SAVE_CONFIRM_OVERWRITE, SAVE_CANCEL_OVERWRITE, SAVE_RETURN_TO_LIST,
    SAVE_NEW_FILE, SAVE_WAIT_NEW_FILE, SAVE_CHECK_FORMAT, SAVE_CHECK_FORMAT_WAIT, SAVE_RECHECK_FORMAT,

    SAVE_RECHECK_FORMAT_WAIT = 0x30, SAVE_BEFORE_PROMPT, SAVE_WAIT_PROMPT,
    SAVE_ASK_FORMAT, SAVE_CONFIRM_FORMAT, SAVE_CANCEL_FORMAT, SAVE_RETURN_FROM_FORMAT,
    SAVE_BEFORE_FORMAT, SAVE_WAIT_POLL, SAVE_FORMAT, SAVE_FORMAT_WAIT,
    SAVE_FORMAT_DONE, SAVE_AFTER_FORMAT, SAVE_FORMAT_ERROR, SAVE_DISMISS_FORMAT_ERROR,
    SAVE_BEGIN_WRITE,

    SAVE_WAIT_WRITE = 0x40, SAVE_CHECK_DIR, SAVE_CHECK_DIR_WAIT, SAVE_CREATE_DIR, SAVE_CREATE_DIR_WAIT,
    SAVE_CHECK_ICON, SAVE_CHECK_ICON_WAIT, SAVE_OPEN_ICON, SAVE_OPEN_ICON_WAIT,
    SAVE_WRITE_ICON, SAVE_WRITE_ICON_WAIT, SAVE_CLOSE_ICON, SAVE_CLOSE_ICON_WAIT,
    SAVE_OPEN_ICON_SYS, SAVE_OPEN_ICON_SYS_WAIT, SAVE_WRITE_ICON_SYS,

    SAVE_WRITE_ICON_SYS_WAIT = 0x50, SAVE_CLOSE_ICON_SYS, SAVE_CLOSE_ICON_SYS_WAIT,
    SAVE_OPEN_DATA, SAVE_OPEN_DATA_WAIT, SAVE_WRITE_DATA, SAVE_WRITE_DATA_WAIT,
    SAVE_CLOSE_DATA, SAVE_CLOSE_DATA_WAIT, SAVE_AFTER_WRITE, SAVE_QUERY_SPACE, SAVE_QUERY_SPACE_WAIT,
    SAVE_WRITE_DONE, SAVE_REFRESH_LIST, SAVE_WRITE_ERROR, SAVE_DISMISS_WRITE_ERROR,

    SAVE_BEGIN_READ = 0x60, SAVE_WAIT_READ, SAVE_OPEN_FOR_READ, SAVE_OPEN_FOR_READ_WAIT,
    SAVE_READ_DATA, SAVE_READ_DATA_WAIT, SAVE_CLOSE_READ, SAVE_CLOSE_READ_WAIT,
    SAVE_APPLY_DATA, SAVE_READ_DONE, SAVE_READ_ERROR,
    /* JP omits the checksum error. Subsequent states shift down by one. */
#ifndef FFX_TARGET_JP
    SAVE_BAD_CHECKSUM = 0x6B,
    SAVE_DISMISS_ERROR,
#else
    SAVE_DISMISS_ERROR = 0x6B,
#endif
    SAVE_FADE_OUT,
    SAVE_WAIT_FADE,
    SAVE_AFTER_FADE,
#ifndef FFX_MSG_EARLY
    SAVE_CHECK_LANGUAGE = SAVE_AFTER_FADE,
    SAVE_SWAP_LANGUAGE,
    SAVE_CLOSE
#else
    SAVE_CLOSE = SAVE_AFTER_FADE
#endif
};

/* The menu dispatcher passes its V5Proc. The two child window constructors
 * retain the opaque parent pointer in their usual Task.source slot. */
void TkMenuCtrlSaveLoad(V5Proc *menu)
{
    s32 *state = &menu->state;
    u32 pad = TOMenuGetControlPad();
    u32 rep = TOMenuGetControlPadRep();
    u32 trg = TOMenuGetControlPadTrg();
    int st = *state;

loop:
    switch (st) {
    case SAVE_START:
        MenuSaveLoad_ResetToggles();
        TkMenuSaveLoad_OpenWindow();
        *state = SAVE_PROBE;
        g_TkMenuSaveChoiceRow = 0;
        g_TkMenuSaveChoiceEnabled[0] = 0;
        g_TkMenuSaveChoiceEnabled[1] = 0;
        break;
    case SAVE_PROBE:
        *state = SAVE_PROBE_PORT_1;
        /* fall through */
    case SAVE_PROBE_PORT_1:
        MenuSaveLoad_SyncToggle();
        if (g_TkMenuSaveSyncPort != 0) {
            *state = SAVE_PROBE_PORT_2;
        }
        break;
    case SAVE_PROBE_PORT_2:
        MenuSaveLoad_SyncToggle();
        if (g_TkMenuSaveSyncPort == 0) {
            *state = SAVE_RECHECK_PORT_1;
        }
        break;
    case SAVE_RECHECK_PORT_1:
        MenuSaveLoad_SyncToggle();
        if (g_TkMenuSaveSyncPort != 0) {
            *state = SAVE_RECHECK_PORT_2;
        }
        break;
    case SAVE_RECHECK_PORT_2:
        MenuSaveLoad_SyncToggle();
        if (g_TkMenuSaveSyncPort == 0) {
            MenuSave_OpenWindow2(0);
            *state = SAVE_BEFORE_CHOICE;
        }
        break;
    case SAVE_RESET_PORTS:
        MenuSaveLoad_ResetToggles();
        g_TkMenuSaveChoiceEnabled[0] = 0;
        g_TkMenuSaveChoiceEnabled[1] = 0;
        TkMenuSetHelpRatioDiff2(-SAVE_HELP_STEP);
        *state = SAVE_BEFORE_CHOICE;
        break;
    case SAVE_BEFORE_CHOICE:
        GetCD();
        *state = SAVE_OPEN_CHOICE;
        st = SAVE_OPEN_CHOICE;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case SAVE_OPEN_CHOICE:
        TkMenuSetHelpMessage(TkMenuSaveMes(SAVE_TEXT_CHOOSE_PORT));
        *state = SAVE_CHOOSE_PORT;
        TkMenuSaveLoad_OpenChoice((Task *)menu);
        break;
    case SAVE_CHOOSE_PORT:
        MenuSaveLoad_SyncToggle();
        if (trg & OP_PAD_CIRCLE) {
            if (g_TkMenuSaveChoiceEnabled[g_TkMenuSaveChoiceRow] != 0) {
                PLAY_SE(MENU_SE_CURSOR);
                EE_PROTO(int (*)(int), TkMcSetExecPort)(g_TkMenuSaveChoiceRow);
                *state = SAVE_BEGIN_SCAN;
            } else {
                PLAY_SE(MENU_SE_ERROR);
            }
        } else if (trg & OP_PAD_CROSS) {
            PLAY_SE(MENU_SE_CANCEL);
            TkMenuSaveLoad_CloseChoice();
            if (g_TkMenuWritingSave != 0 && g_TkMenuSaveLoadDoneFlag == 0) {
                st = SAVE_CONFIRM_EXIT;
            } else {
                st = SAVE_FADE_OUT;
            }
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        } else if (rep & (OP_PAD_UP | OP_PAD_DOWN)) {
            PLAY_SE(MENU_SE_CURSOR);
            g_TkMenuSaveChoiceRow = (g_TkMenuSaveChoiceRow == 0);
        }
        break;
    case SAVE_CONFIRM_EXIT: {
        u8 *message = TkMenuSaveMes(SAVE_TEXT_LEAVE_WITHOUT_SAVING);
        u8 *yes = TkMenuSaveMes(SAVE_TEXT_YES);
        u8 *no = TkMenuSaveMes(SAVE_TEXT_NO);

        TkMenuSetHelpMessage(0);
        TkMenuOpenSubCmdWindow(message, yes, no);
        *state = SAVE_WAIT_EXIT;
        break;
    }
    case SAVE_WAIT_EXIT: {
        Task *prompt = TOMenuGetYesNoWindow();

        if (prompt->selectionStep < 0) {
            TOMenuCloseYesNoWindow();
            st = SAVE_RESET_PORTS;
        } else if (prompt->selectionStep != 0) {
            int choice = prompt->selection;
            TOMenuCloseYesNoWindow();
            st = (choice == 0) ? SAVE_FADE_OUT : SAVE_RESET_PORTS;
        } else {
            break;
        }
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    }
    case SAVE_CARD_REMOVED: {
        u8 *msg;

        MenuSaveLoad_ResetToggles();
        TkMenuSaveLoadCloseWindow();
        TkMenuSetHelpMessage(0);
        TOMenuCloseYesNoWindow();
        TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene3);
        TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene33);
        TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene34);
        if (g_TkMenuSaveChoiceRow != 0) {
            msg = TkMenuSaveMes(SAVE_TEXT_REMOVED_2);
        } else {
            msg = TkMenuSaveMes(SAVE_TEXT_REMOVED_1);
        }
        TkMenuSetHelpRatioDiff2(-SAVE_HELP_STEP);
        MenuSubCmd_OpenA(msg, 0, 0);
        *state = SAVE_WAIT_CARD_ERROR;
        break;
    }
    case SAVE_CARD_ERROR: {
        u8 *msg;

        MenuSaveLoad_ResetToggles();
        TkMenuSetHelpMessage(0);
        TkMenuSaveLoadCloseWindow();
        TOMenuCloseYesNoWindow();
        TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene3);
        TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene33);
        TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene34);
        if (g_TkMenuSaveChoiceRow != 0) {
            msg = TkMenuSaveMes(SAVE_TEXT_CARD_ERROR_2);
        } else {
            msg = TkMenuSaveMes(SAVE_TEXT_CARD_ERROR_1);
        }
        MenuSubCmd_OpenA(msg, 0, 0);
        *state = SAVE_WAIT_CARD_ERROR;
        break;
    }
    case SAVE_WAIT_CARD_ERROR:
        MenuSaveLoad_SyncToggle();
        if (trg != 0) {
            TOMenuCloseYesNoWindow();
            TkMenuSetHelpRatioDiff2(-SAVE_HELP_STEP);
            PLAY_SE(MENU_SE_CURSOR);
            *state = SAVE_RESET_PORTS;
        }
        break;
    case SAVE_BEGIN_SCAN: {
        Task **subWindow = &g_TkMenuSaveSubCmdWindow;

        *subWindow = MenuSubCmd_OpenC(TkMenuSaveMes(SAVE_TEXT_WAIT), 0, 0);
        SAVE_TRACE(g_MenuSaveTraceWaitOpen);
        TkMenuSetHelpRatioDiff2(SAVE_HELP_STEP);
        MenuSaveLoad_Reset(g_TkMenuSaveChoiceRow);
        TkMenuSaveLoad_CloseChoice();
        TkMenuSetHelpMessage(TkMenuSaveMes(SAVE_TEXT_SCANNING));
        *state = SAVE_PREPARE_DIR;
        break;
    }
    case SAVE_RESCAN:
        TkMenuSetHelpRatioDiff2(SAVE_HELP_STEP);
        MenuSaveLoad_Reset(g_TkMenuSaveChoiceRow);
        TkMenuSaveLoad_CloseChoice();
        TkMenuSaveLoadCloseWindow();
        TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene3);
        TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene33);
        TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene34);
        TkMenuSetHelpMessage(TkMenuSaveMes(SAVE_TEXT_SCANNING));
        *state = SAVE_RESCAN_INFO;
        break;
    case SAVE_RESCAN_INFO: {
        int r = TkMcGetInfo(g_TkMenuSaveChoiceRow, &g_TkMenuMcCardType, 0, 0);

        if (r == 0) {
            *state = SAVE_RESCAN_INFO_WAIT;
        }
        if (r < 0) {
            *state = SAVE_CARD_ERROR;
        }
        break;
    }
    case SAVE_RESCAN_INFO_WAIT: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res >= -2 && g_TkMenuMcCardType == SAVE_CARD_PS2) {
                *state = SAVE_PREPARE_DIR;
            } else {
                *state = SAVE_CARD_ERROR;
            }
        }
        if (r < 0) {
            *state = SAVE_CARD_ERROR;
        }
        break;
    }
    case SAVE_PREPARE_DIR:
        *state = SAVE_WAIT_IDLE;
        /* fall through */
    case SAVE_WAIT_IDLE: {
        int res;

        if (MenuSave_McSync(1, 0, &res) != 0) {
            *state = SAVE_FIND_FIRST;
            st = SAVE_FIND_FIRST;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }
    case SAVE_FIND_FIRST: {
        int i;
        int result;

        for (i = 3; i >= 0; i--) {
            g_AtelCardSlotUsedMask[i] = 0;
        }
        TkMcMakePath(g_AtelCardPathBuf, g_MenuSaveFilePath);
        SAVE_TRACE(g_MenuSaveTraceDirName, g_AtelCardPathBuf);
        result = TkMcGetDir(g_AtelCardPathBuf, 0, 1, &g_AtelCardDirEntry);
        SAVE_TRACE(g_MenuSaveTraceGetDir, result);
        if (result == 0) {
            *state = SAVE_WAIT_DIR;
            st = SAVE_WAIT_DIR;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        SAVE_TRACE(g_MenuSaveTraceDirStart);
        *state = SAVE_CARD_ERROR;
        break;
    }
    case SAVE_FIND_NEXT:
        if (TkMcGetDir(g_AtelCardPathBuf, 1, 1, &g_AtelCardDirEntry) == 0) {
            *state = SAVE_WAIT_DIR;
            st = SAVE_WAIT_DIR;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        SAVE_TRACE(g_MenuSaveTraceDirNext);
        *state = SAVE_CARD_ERROR;
        /* fallthrough */
    case SAVE_WAIT_DIR: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 0) {
            break;
        }
        if (r < 0) {
            SAVE_TRACE(g_MenuSaveTraceDirSync);
            *state = SAVE_CARD_ERROR;
        }
        if (res == 1) {
            int slot = TkParseLast2Digits(g_AtelCardDirEntry.name);

            SAVE_TRACE(g_MenuSaveTraceCacheEntry, slot);
            /* EE variable shifts take the low five bits of the slot. */
            g_AtelCardSlotUsedMask[slot / 32] |= 1U << (slot HOST_ONLY(& 31));
            *state = SAVE_FIND_NEXT;
            st = SAVE_FIND_NEXT;
        } else if (res == 0 || res == -2) {
            *state = SAVE_CHECK_CARD;
            st = SAVE_CHECK_CARD;
        } else {
            SAVE_TRACE(g_MenuSaveTraceDirResult);
            *state = SAVE_CARD_ERROR;
            break;
        }
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    }
    case SAVE_CHECK_CARD: {
        int r = TkMcGetInfo(g_TkMenuSaveChoiceRow, 0, 0, 0);

        if (r == 0) {
            *state = SAVE_CHECK_CARD_WAIT;
            st = SAVE_CHECK_CARD_WAIT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            SAVE_TRACE(g_MenuSaveTraceWaitError);
            *state = SAVE_CARD_ERROR;
        }
        break;
    }
    case SAVE_CHECK_CARD_WAIT: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res == 0 || res == -2) {
                *state = SAVE_SCAN_FILES;
            } else {
                *state = SAVE_CARD_ERROR;
            }
        }
        if (r < 0) {
            *state = SAVE_CARD_ERROR;
        }
        /* fallthrough */
    }
    case SAVE_SCAN_FILES: {
        int r = MenuSaveLoad_ScanSlots(g_TkMenuSaveChoiceRow);

        if (r < 0) {
            *state = SAVE_CARD_ERROR;
            break;
        }
        if (r != 0) {
            SAVE_TRACE(g_MenuSaveTraceStatus, r);
        }
        if (TkMenuGetHelpRatio() == TK_FADE_FULL && r != 0 && TOMenuGetFirstReadEndFlag() == 1) {
            *state = SAVE_RESTORE_CURSOR;
        }
        break;
    }
    case SAVE_HIDE_PORT:
        TkMenuSetHelpRatioDiff2(-SAVE_HELP_STEP);
        *state = SAVE_WAIT_HIDE_PORT;
        break;
    case SAVE_WAIT_HIDE_PORT:
        if (TkMenuGetHelpRatio() == 0) {
            *state = SAVE_RESET_PORTS;
        }
        break;
    case SAVE_RESTORE_CURSOR: {
        int r;

        TOMenuCloseYesNoWindow();
        SAVE_TRACE(g_MenuSaveTraceWaitClose);
        if (TkMcGetLoadFilePos(g_TkMenuSaveChoiceRow) < 0) {
            g_TkMenuSaveCursorSlot = g_TkMenuSaveLatestSlot;
        } else {
            g_TkMenuSaveCursorSlot = TkMcGetLoadFilePos(g_TkMenuSaveChoiceRow);
        }
        r = TkMcGetInfo(g_TkMenuSaveChoiceRow, 0, 0, 0);
        if (r == 0) {
            *state = SAVE_WAIT_CURSOR;
            st = SAVE_WAIT_CURSOR;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            SAVE_TRACE(g_MenuSaveTraceWaitError);
            *state = SAVE_CARD_ERROR;
        }
        break;
    }
    case SAVE_WAIT_CURSOR: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res == 0) {
                *state = SAVE_CHECK_SPACE;
                st = SAVE_CHECK_SPACE;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            *state = SAVE_CARD_ERROR;
        }
        if (r < 0) {
            *state = SAVE_CARD_ERROR;
        }
        break;
    }
    case SAVE_CHECK_SPACE:
        if (g_TkMenuWritingSave != 0) {
            if (g_TkMenuSaveHasValidSlot == 0 && g_TkMenuMcFreeKB < g_TkMenuSaveRequiredKB) {
                u8 *msg;

                PLAY_SE(MENU_SE_ERROR);
                msg = (g_TkMenuSaveChoiceRow != 0) ? TkMenuSaveMes(SAVE_TEXT_NO_SPACE_2) : TkMenuSaveMes(SAVE_TEXT_NO_SPACE_1);
                TkMenuSetHelpRatioDiff2(-SAVE_HELP_STEP);
                TkMenuOpenSubCmdWindow(msg, 0, 0);
                TkMenuSetHelpMessage(0);
                *state = SAVE_NO_CHOICE;
                break;
            }
        } else {
            if (g_TkMenuSaveHasValidSlot == 0) {
                u8 *msg;

                PLAY_SE(MENU_SE_ERROR);
                msg = (g_TkMenuSaveChoiceRow != 0) ? TkMenuSaveMes(SAVE_TEXT_NO_FILES_2) : TkMenuSaveMes(SAVE_TEXT_NO_FILES_1);
                TkMenuOpenSubCmdWindow(msg, 0, 0);
                TkMenuSetHelpMessage(0);
                *state = SAVE_NO_CHOICE;
                break;
            }
        }
        *state = SAVE_OPEN_LIST;
        st = SAVE_OPEN_LIST;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case SAVE_NO_CHOICE:
        MenuSaveLoad_ResetToggles();
        *state = SAVE_WAIT_NO_CHOICE;
        break;
    case SAVE_WAIT_NO_CHOICE:
        MenuSaveLoad_SyncToggle();
        if (g_TkMenuSaveChoiceEnabled[g_TkMenuSaveChoiceRow] == 0) {
            TOMenuCloseYesNoWindow();
            TkMenuSetHelpRatioDiff2(-SAVE_HELP_STEP);
            *state = SAVE_CARD_REMOVED;
        } else if (g_TOMenuYesNoWindow->selectionStep != 0) {
            TOMenuCloseYesNoWindow();
            TkMenuSetHelpRatioDiff2(-SAVE_HELP_STEP);
            *state = SAVE_RESET_PORTS;
        }
        break;
    case SAVE_OPEN_LIST: {
        Task *list;

        PLAY_SE(MENU_SE_SAVE_LIST);
        MenuSaveLoad_OpenWindow((Task *)menu);
        list = g_TkMenuSaveFileWindow;
        list->selection = g_TkMenuSaveCursorSlot;
        list->firstRow = (u16)g_TkMenuSaveCursorSlot - (list->extent >> 1);
        if (list->firstRow >= (u16)list->itemCount - list->extent) {
            list->firstRow = (u16)list->itemCount - list->extent;
        }
        if (g_TkMenuSaveFileWindow->firstRow < 0) {
            g_TkMenuSaveFileWindow->firstRow = 0;
        }
        g_TkMenuSaveFileWindow->targetRow = g_TkMenuSaveFileWindow->firstRow;
        MenuSaveLoad_ResetToggles();
        *state = SAVE_SELECT_FILE;
        break;
    }
    case SAVE_RESET_LIST:
        TkMenuMainClearSelectWindow(g_TkMenuSaveFileWindow);
        MenuSaveLoad_ResetToggles();
        if (g_TkMenuWritingSave != 0) {
            TkMenuSetHelpMessage(TkMenuSaveMes(SAVE_TEXT_CHOOSE_SAVE));
        } else {
            TkMenuSetHelpMessage(TkMenuSaveMes(SAVE_TEXT_CHOOSE_LOAD));
        }
        *state = SAVE_SELECT_FILE;
        /* fall through */
    case SAVE_SELECT_FILE:
        MenuSaveLoad_SyncToggle();
        if (g_TkMenuSaveChoiceEnabled[g_TkMenuSaveChoiceRow] == 0) {
            *state = SAVE_CARD_REMOVED;
        } else if (g_TkMenuSaveFileWindow->selectionStep > 0) {
            g_TkMenuSaveSelectedSlot = g_TkMenuSaveFileWindow->results[0];
            if (g_TkMenuWritingSave != 0) {
                *state = SAVE_CHECK_OVERWRITE;
            } else {
                *state = SAVE_BEGIN_READ;
            }
        } else if (g_TkMenuSaveFileWindow->selectionStep < 0) {
            TkMenuSaveLoadCloseWindow();
            TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene3);
            TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene33);
            TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene34);
            *state = SAVE_HIDE_PORT;
        }
        break;
    case SAVE_CHECK_OVERWRITE:
        if (g_TkMenuSaveSlotStates[g_TkMenuSaveSelectedSlot] != SAVE_SLOT_VALID &&
            g_TkMenuSaveSlotStates[g_TkMenuSaveSelectedSlot] != SAVE_SLOT_INVALID) {
            *state = SAVE_NEW_FILE;
            st = SAVE_NEW_FILE;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        {
            int neededKB = g_TkMenuSaveRequiredKB - g_TkMenuSaveSlotUsedKB[g_TkMenuSaveSelectedSlot];

            if (g_TkMenuSaveSlotStates[g_TkMenuSaveSelectedSlot] == SAVE_SLOT_INVALID && g_TkMenuMcFreeKB < neededKB) {
                u8 *msg;

                PLAY_SE(MENU_SE_ERROR);
                msg = (g_TkMenuSaveChoiceRow != 0) ? TkMenuSaveMes(SAVE_TEXT_NO_SPACE_2) : TkMenuSaveMes(SAVE_TEXT_NO_SPACE_1);
                TkMenuOpenSubCmdWindow(msg, 0, 0);
                TkMenuSetHelpMessage(0);
                *state = SAVE_WAIT_NO_SPACE;
            } else {
                u8 *message = TkMenuSaveMes(SAVE_TEXT_OVERWRITE);
                u8 *yes = TkMenuSaveMes(SAVE_TEXT_YES);
                u8 *no = TkMenuSaveMes(SAVE_TEXT_NO);

                TkMenuOpenSubCmdWindow(message, yes, no);
                *state = SAVE_CONFIRM_OVERWRITE;
            }
        }
        break;
    case SAVE_WAIT_NO_SPACE:
        MenuSaveLoad_SyncToggle();
        if (g_TkMenuSaveChoiceEnabled[g_TkMenuSaveChoiceRow] == 0) {
            TOMenuCloseYesNoWindow();
            TkMenuSaveLoadCloseWindow();
            TkMenuSetHelpRatioDiff2(-SAVE_HELP_STEP);
            TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene3);
            TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene33);
            TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene34);
            *state = SAVE_CARD_REMOVED;
        } else if (g_TOMenuYesNoWindow->selectionStep != 0) {
            TOMenuCloseYesNoWindow();
            *state = SAVE_CANCEL_OVERWRITE;
            st = SAVE_CANCEL_OVERWRITE;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case SAVE_CONFIRM_OVERWRITE:
        MenuSaveLoad_SyncToggle();
        if (g_TkMenuSaveChoiceEnabled[g_TkMenuSaveChoiceRow] == 0) {
            TOMenuCloseYesNoWindow();
            *state = SAVE_CARD_REMOVED;
        } else if (g_TOMenuYesNoWindow->selectionStep != 0) {
            if (g_TOMenuYesNoWindow->selection != 0 || g_TOMenuYesNoWindow->selectionStep < 0) {
                TOMenuCloseYesNoWindow();
                *state = SAVE_CANCEL_OVERWRITE;
                st = SAVE_CANCEL_OVERWRITE;
            } else {
                TOMenuCloseYesNoWindow();
                *state = SAVE_BEGIN_WRITE;
                st = SAVE_BEGIN_WRITE;
            }
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case SAVE_CANCEL_OVERWRITE:
        *state = SAVE_RETURN_TO_LIST;
        /* fall through */
    case SAVE_RETURN_TO_LIST:
        *state = SAVE_RESET_LIST;
        break;
    case SAVE_NEW_FILE:
        *state = SAVE_WAIT_NEW_FILE;
        /* fall through */
    case SAVE_WAIT_NEW_FILE:
        if (MenuSaveLoad_FinishSyncToggle() != 0) {
            *state = SAVE_CHECK_FORMAT;
            st = SAVE_CHECK_FORMAT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case SAVE_CHECK_FORMAT: {
        int r = TkMcGetInfo(g_TkMenuSaveChoiceRow, &g_TkMenuMcCardType, 0, &g_TkMenuMcFormatState);

        if (r == 0) {
            *state = SAVE_CHECK_FORMAT_WAIT;
        }
        if (r < 0) {
            SAVE_TRACE(g_MenuSaveTraceFormatCheck1);
            *state = SAVE_WRITE_ERROR;
        }
        break;
    }
    case SAVE_CHECK_FORMAT_WAIT: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res != 0 || g_TkMenuMcCardType != SAVE_CARD_PS2) {
                SAVE_TRACE(g_MenuSaveTraceFormatCheck2);
                *state = SAVE_WRITE_ERROR;
            }
            if (g_TkMenuMcFormatState != 0) {
                *state = SAVE_BEGIN_WRITE;
            } else {
                *state = SAVE_RECHECK_FORMAT;
                st = SAVE_RECHECK_FORMAT;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
        }
        if (r < 0) {
            SAVE_TRACE(g_MenuSaveTraceFormatCheck3);
            *state = SAVE_WRITE_ERROR;
        }
        break;
    }
    case SAVE_RECHECK_FORMAT: {
        int r = TkMcGetInfo(g_TkMenuSaveChoiceRow, &g_TkMenuMcCardType, 0, &g_TkMenuMcFormatState);

        if (r == 0) {
            *state = SAVE_RECHECK_FORMAT_WAIT;
        }
        if (r < 0) {
            SAVE_TRACE(g_MenuSaveTraceFormatCheck4);
            *state = SAVE_WRITE_ERROR;
        }
        break;
    }
    case SAVE_RECHECK_FORMAT_WAIT: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res != 0 || g_TkMenuMcCardType != SAVE_CARD_PS2) {
                SAVE_TRACE(g_MenuSaveTraceFormatCheck5);
                *state = SAVE_WRITE_ERROR;
            }
            if (g_TkMenuMcFormatState != 0) {
                *state = SAVE_BEGIN_WRITE;
            } else {
                *state = SAVE_BEFORE_PROMPT;
                st = SAVE_BEFORE_PROMPT;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
        }
        if (r < 0) {
            SAVE_TRACE(g_MenuSaveTraceFormatCheck6);
            *state = SAVE_WRITE_ERROR;
        }
        break;
    }
    case SAVE_BEFORE_PROMPT:
        *state = SAVE_WAIT_PROMPT;
        /* fall through */
    case SAVE_WAIT_PROMPT:
        if (MenuSaveLoad_FinishSyncToggle() != 0) {
            *state = SAVE_ASK_FORMAT;
            st = SAVE_ASK_FORMAT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case SAVE_ASK_FORMAT: {
        u8 *message = TkMenuSaveMes(g_TkMenuSaveChoiceRow + SAVE_TEXT_FORMAT_PORT_1);
        u8 *yes = TkMenuSaveMes(SAVE_TEXT_YES);
        u8 *no = TkMenuSaveMes(SAVE_TEXT_NO);

        TkMenuOpenSubCmdWindow(message, yes, no);
        *state = SAVE_CONFIRM_FORMAT;
        break;
    }
    case SAVE_CONFIRM_FORMAT:
        MenuSaveLoad_SyncToggle();
        if (g_TkMenuSaveChoiceEnabled[g_TkMenuSaveChoiceRow] == 0) {
            TOMenuCloseYesNoWindow();
            *state = SAVE_CARD_REMOVED;
        } else if (g_TOMenuYesNoWindow->selectionStep != 0) {
            if (g_TOMenuYesNoWindow->selection != 0 || g_TOMenuYesNoWindow->selectionStep < 0) {
                TOMenuCloseYesNoWindow();
                *state = SAVE_CANCEL_FORMAT;
                st = SAVE_CANCEL_FORMAT;
            } else {
                TOMenuCloseYesNoWindow();
                *state = SAVE_BEFORE_FORMAT;
                st = SAVE_BEFORE_FORMAT;
            }
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case SAVE_CANCEL_FORMAT:
        *state = SAVE_RETURN_FROM_FORMAT;
        /* fall through */
    case SAVE_RETURN_FROM_FORMAT:
        *state = SAVE_RESET_LIST;
        break;
    case SAVE_BEFORE_FORMAT:
        *state = SAVE_WAIT_POLL;
        /* fall through */
    case SAVE_WAIT_POLL:
        if (MenuSaveLoad_FinishSyncToggle() != 0) {
            *state = SAVE_FORMAT;
            st = SAVE_FORMAT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case SAVE_FORMAT: {
        Task **subWindow = &g_TkMenuSaveSubCmdWindow;
        int r = TkMcFormat();

        TkMenuSetHelpMessage(TkMenuSaveMes(SAVE_TEXT_FORMATTING));
        *subWindow = MenuSubCmd_OpenC(TkMenuSaveMes(SAVE_TEXT_WAIT), 0, 0);
        if (r == 0) {
            *state = SAVE_FORMAT_WAIT;
        }
        break;
    }
    case SAVE_FORMAT_WAIT: {
        int res;

        if (MenuSave_McSync(1, 0, &res) == 1) {
            if (res != 0) {
                *state = SAVE_FORMAT_ERROR;
                st = SAVE_FORMAT_ERROR;
            } else {
                *state = SAVE_FORMAT_DONE;
                st = SAVE_FORMAT_DONE;
            }
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }
    case SAVE_FORMAT_DONE:
        TOMenuCloseYesNoWindow();
        *state = SAVE_AFTER_FORMAT;
        st = SAVE_AFTER_FORMAT;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case SAVE_AFTER_FORMAT:
        *state = SAVE_BEGIN_WRITE;
        st = SAVE_BEGIN_WRITE;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case SAVE_FORMAT_ERROR:
        TOMenuCloseYesNoWindow();
        TkMenuOpenSubCmdWindow(TkMenuSaveMes(SAVE_TEXT_FORMAT_ERROR), 0, 0);
        TkMenuSaveLoadCloseWindow();
        TkMenuSetHelpMessage(0);
        TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene3);
        TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene33);
        TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene34);
        *state = SAVE_DISMISS_FORMAT_ERROR;
        break;
    case SAVE_BEGIN_WRITE: {
        Task **subWindow = &g_TkMenuSaveSubCmdWindow;

        TkMenuSetHelpMessage(TkMenuSaveMes(SAVE_TEXT_WRITING));
        *subWindow = MenuSubCmd_OpenC(TkMenuSaveMes(SAVE_TEXT_WAIT), 0, 0);
        MenuSaveLoad_FinishSyncToggle();
        *state = SAVE_WAIT_WRITE;
        break;
    }
    case SAVE_WAIT_WRITE:
        if (MenuSaveLoad_FinishSyncToggle() != 0) {
            *state = SAVE_CHECK_DIR;
            st = SAVE_CHECK_DIR;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case SAVE_CHECK_DIR: {
        char path[0x80];
        int r;

        MenuSave_PathDir(path, g_TkMenuSaveSelectedSlot);
        r = TkMcGetDir(path, 0, 1, &g_TkMenuMcDirInfo);
        if (r == 0) {
            *state = SAVE_CHECK_DIR_WAIT;
            st = SAVE_CHECK_DIR_WAIT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = SAVE_WRITE_ERROR;
        }
        break;
    }
    case SAVE_CHECK_DIR_WAIT: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res > 0) {
                *state = SAVE_CHECK_ICON;
                st = SAVE_CHECK_ICON;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            if (res == -4 || res == 0) {
                *state = SAVE_CREATE_DIR;
                st = SAVE_CREATE_DIR;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            SAVE_TRACE(g_MenuSaveTraceCheckDir, res);
            *state = SAVE_WRITE_ERROR;
        }
        if (r < 0) {
            *state = SAVE_WRITE_ERROR;
        }
        break;
    }
    case SAVE_CREATE_DIR: {
        char path[0x80];
        int r;

        MenuSave_PathDir(path, g_TkMenuSaveSelectedSlot);
        r = TkMcMkdir(path);
        if (r == 0) {
            *state = SAVE_CREATE_DIR_WAIT;
            st = SAVE_CREATE_DIR_WAIT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = SAVE_WRITE_ERROR;
        }
        break;
    }
    case SAVE_CREATE_DIR_WAIT: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res == -4 || res == 0) {
                *state = SAVE_CHECK_ICON;
                st = SAVE_CHECK_ICON;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            SAVE_TRACE(g_MenuSaveTraceMakeDir, res);
            *state = SAVE_WRITE_ERROR;
        }
        if (r < 0) {
            *state = SAVE_WRITE_ERROR;
        }
        break;
    }
    case SAVE_CHECK_ICON: {
        char path[0x80];
        int r;

        MenuSave_PathIcon(path, g_TkMenuSaveSelectedSlot);
        r = TkMcGetDir(path, 0, 1, &g_TkMenuMcDirInfo);
        if (r == 0) {
            *state = SAVE_CHECK_ICON_WAIT;
            st = SAVE_CHECK_ICON_WAIT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = SAVE_WRITE_ERROR;
        }
        break;
    }
    case SAVE_CHECK_ICON_WAIT: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res > 0) {
                /* An existing .ico of the same size in KiB is reused.
                 * The icon.sys title is always rebuilt with the new time. */
                if ((g_TkMenuMcDirInfo.size + 0x3FF) / 1024 == (g_TkMenuSaveIconSize + 0x3FF) / 1024) {
                    *state = SAVE_OPEN_ICON_SYS;
                    st = SAVE_OPEN_ICON_SYS;
                } else {
                    *state = SAVE_OPEN_ICON;
                    st = SAVE_OPEN_ICON;
                }
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            if (res == -4 || res == 0) {
                *state = SAVE_OPEN_ICON;
                st = SAVE_OPEN_ICON;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            SAVE_TRACE(g_MenuSaveTraceCheckIcon, res);
            *state = SAVE_WRITE_ERROR;
        }
        if (r < 0) {
            *state = SAVE_WRITE_ERROR;
        }
        break;
    }
    case SAVE_OPEN_ICON: {
        char path[0x80];
        int r;

        MenuSave_PathIcon(path, g_TkMenuSaveSelectedSlot);
        r = TkMcOpen(path, SAVE_OPEN_WRITE_CREATE);
        if (r == 0) {
            *state = SAVE_OPEN_ICON_WAIT;
            st = SAVE_OPEN_ICON_WAIT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = SAVE_WRITE_ERROR;
        }
        break;
    }
    case SAVE_OPEN_ICON_WAIT: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res >= 0) {
                g_TkMenuMcFileHandle = res;
                *state = SAVE_WRITE_ICON;
                st = SAVE_WRITE_ICON;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            SAVE_TRACE(g_MenuSaveTraceOpenIcon, res);
            *state = SAVE_WRITE_ERROR;
        }
        if (r < 0) {
            *state = SAVE_WRITE_ERROR;
        }
        break;
    }
    case SAVE_WRITE_ICON: {
        int iconBytes = g_TkMenuSaveIconSize;
        int r = MenuSave_McWrite(g_TkMenuMcFileHandle, MENU_SAVE_ICON, iconBytes);

        if (r == 0) {
            *state = SAVE_WRITE_ICON_WAIT;
            st = SAVE_WRITE_ICON_WAIT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = SAVE_WRITE_ERROR;
        }
        break;
    }
    case SAVE_WRITE_ICON_WAIT: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res >= 0) {
                *state = SAVE_CLOSE_ICON;
                st = SAVE_CLOSE_ICON;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            SAVE_TRACE(g_MenuSaveTraceWriteIcon, res);
            break;
        }
        if (r < 0) {
            *state = SAVE_WRITE_ERROR;
        }
        break;
    }
    case SAVE_CLOSE_ICON: {
        int r = TkMcClose(g_TkMenuMcFileHandle);

        if (r == 0) {
            *state = SAVE_CLOSE_ICON_WAIT;
            st = SAVE_CLOSE_ICON_WAIT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = SAVE_WRITE_ERROR;
        }
        break;
    }
    case SAVE_CLOSE_ICON_WAIT: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res >= 0) {
                *state = SAVE_OPEN_ICON_SYS;
                st = SAVE_OPEN_ICON_SYS;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            *state = SAVE_WRITE_ERROR;
        }
        if (r < 0) {
            *state = SAVE_WRITE_ERROR;
        }
        break;
    }
    case SAVE_OPEN_ICON_SYS: {
        char path[0x80];
        int r;

        MenuSave_PathIconSys(path, g_TkMenuSaveSelectedSlot);
        r = TkMcOpen(path, SAVE_OPEN_WRITE_CREATE);
        if (r == 0) {
            *state = SAVE_OPEN_ICON_SYS_WAIT;
            st = SAVE_OPEN_ICON_SYS_WAIT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = SAVE_WRITE_ERROR;
        }
        break;
    }
    case SAVE_OPEN_ICON_SYS_WAIT: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res >= 0) {
                g_TkMenuMcFileHandle = res;
                *state = SAVE_WRITE_ICON_SYS;
                st = SAVE_WRITE_ICON_SYS;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            SAVE_TRACE(g_MenuSaveTraceOpenIconSys, res);
            *state = SAVE_WRITE_ERROR;
        }
        if (r < 0) {
            *state = SAVE_WRITE_ERROR;
        }
        break;
    }
    case SAVE_WRITE_ICON_SYS: {
        int area = AtelGetPlaceId();
        SaveData *save = TkGetSaveEventAddress();
        int secs = MenuSave_PackSave(MENU_SAVE_FILE, save, g_TkMenuSaveSelectedSlot);
        int r;

        MenuSave_BuildIconSys(g_TkMenuSaveSelectedSlot, secs, area);
        r = MenuSave_McWrite(g_TkMenuMcFileHandle, MENU_SAVE_ICON_SYS, sizeof(McIconSys));
        if (r == 0) {
            *state = SAVE_WRITE_ICON_SYS_WAIT;
            st = SAVE_WRITE_ICON_SYS_WAIT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = SAVE_WRITE_ERROR;
        }
        break;
    }
    case SAVE_WRITE_ICON_SYS_WAIT: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res >= 0) {
                *state = SAVE_CLOSE_ICON_SYS;
                st = SAVE_CLOSE_ICON_SYS;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            SAVE_TRACE(g_MenuSaveTraceWriteIconSys, res);
            break;
        }
        if (r < 0) {
            *state = SAVE_WRITE_ERROR;
        }
        break;
    }
    case SAVE_CLOSE_ICON_SYS: {
        int r = TkMcClose(g_TkMenuMcFileHandle);

        if (r == 0) {
            *state = SAVE_CLOSE_ICON_SYS_WAIT;
            st = SAVE_CLOSE_ICON_SYS_WAIT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = SAVE_WRITE_ERROR;
        }
        break;
    }
    case SAVE_CLOSE_ICON_SYS_WAIT: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res >= 0) {
                *state = SAVE_OPEN_DATA;
                st = SAVE_OPEN_DATA;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            *state = SAVE_WRITE_ERROR;
        }
        if (r < 0) {
            *state = SAVE_WRITE_ERROR;
        }
        break;
    }
    case SAVE_OPEN_DATA: {
        char path[0x80];
        int r;

        MenuSave_PathData(path, g_TkMenuSaveSelectedSlot);
        r = TkMcOpen(path, SAVE_OPEN_WRITE_CREATE);
        if (r == 0) {
            *state = SAVE_OPEN_DATA_WAIT;
            st = SAVE_OPEN_DATA_WAIT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = SAVE_WRITE_ERROR;
        }
        break;
    }
    case SAVE_OPEN_DATA_WAIT: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res >= 0) {
                g_TkMenuMcFileHandle = res;
                *state = SAVE_WRITE_DATA;
                st = SAVE_WRITE_DATA;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            SAVE_TRACE(g_MenuSaveTraceOpenData, res);
            *state = SAVE_WRITE_ERROR;
        }
        if (r < 0) {
            *state = SAVE_WRITE_ERROR;
        }
        break;
    }
    case SAVE_WRITE_DATA: {
        int r = MenuSave_McWrite(g_TkMenuMcFileHandle, MENU_SAVE_FILE, sizeof(SaveFile));

        if (r == 0) {
            *state = SAVE_WRITE_DATA_WAIT;
            st = SAVE_WRITE_DATA_WAIT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = SAVE_WRITE_ERROR;
        }
        break;
    }
    case SAVE_WRITE_DATA_WAIT: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res >= 0) {
                *state = SAVE_CLOSE_DATA;
                st = SAVE_CLOSE_DATA;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            SAVE_TRACE(g_MenuSaveTraceWriteData, res);
            break;
        }
        if (r < 0) {
            *state = SAVE_WRITE_ERROR;
        }
        break;
    }
    case SAVE_CLOSE_DATA: {
        int r = TkMcClose(g_TkMenuMcFileHandle);

        if (r == 0) {
            *state = SAVE_CLOSE_DATA_WAIT;
            st = SAVE_CLOSE_DATA_WAIT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = SAVE_WRITE_ERROR;
        }
        break;
    }
    case SAVE_CLOSE_DATA_WAIT: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res >= 0) {
                *state = SAVE_AFTER_WRITE;
                st = SAVE_AFTER_WRITE;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            *state = SAVE_WRITE_ERROR;
        }
        if (r < 0) {
            *state = SAVE_WRITE_ERROR;
        }
        break;
    }
    case SAVE_AFTER_WRITE:
        *state = SAVE_QUERY_SPACE;
        break;
    case SAVE_QUERY_SPACE: {
        int r = TkMcGetInfo(g_TkMenuSaveChoiceRow, 0, &g_TkMenuMcFreeKB, 0);

        if (r == 0) {
            *state = SAVE_QUERY_SPACE_WAIT;
            st = SAVE_QUERY_SPACE_WAIT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            SAVE_TRACE(g_MenuSaveTraceGetInfo, r);
        }
        break;
    }
    case SAVE_QUERY_SPACE_WAIT: {
        int res;

        if (MenuSave_McSync(1, 0, &res) == 1) {
            if (res == 0) {
                *state = SAVE_WRITE_DONE;
            } else {
                SAVE_TRACE(g_MenuSaveTraceInfoResult, res);
                if (res != -2) {
                    *state = SAVE_WRITE_ERROR;
                } else {
                    g_TkMenuMcFreeKB = SAVE_CARD_KB;
                    *state = SAVE_WRITE_ERROR;
                }
            }
            MenuSaveLoad_MarkSlots(g_TkMenuMcFreeKB, g_TkMenuSaveRequiredKB);
        }
        break;
    }
    case SAVE_WRITE_DONE:
        TOMenuCloseYesNoWindow();
        memcpy(TkMenuGetSaveFileInfo(g_TkMenuSaveSelectedSlot), MENU_SAVE_FILE, sizeof(SaveSummary));
        g_TkMenuSaveSlotStates[g_TkMenuSaveSelectedSlot] = SAVE_SLOT_VALID;
        g_TkMenuSaveLoadDoneFlag = 1;
        TkMcSetLoadFilePos(g_TkMenuSaveChoiceRow, g_TkMenuSaveSelectedSlot);
        PLAY_SE(MENU_SE_SAVE_COMPLETE);
        *state = SAVE_REFRESH_LIST;
        /* fall through */
    case SAVE_REFRESH_LIST:
        MenuSaveLoad_MarkSlots(g_TkMenuMcFreeKB, g_TkMenuSaveRequiredKB);
        *state = SAVE_RESET_LIST;
        break;
    case SAVE_WRITE_ERROR:
        SAVE_TRACE(g_MenuSaveTraceWriteError);
        TOMenuCloseYesNoWindow();
        TkMenuOpenSubCmdWindow(TkMenuSaveMes(SAVE_TEXT_WRITE_ERROR), 0, 0);
        TkMenuSaveLoadCloseWindow();
        TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene3);
        TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene33);
        TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene34);
        TkMenuSetHelpMessage(0);
        *state = SAVE_DISMISS_WRITE_ERROR;
        break;
    case SAVE_BEGIN_READ:
        *state = SAVE_WAIT_READ;
        /* fall through */
    case SAVE_WAIT_READ:
        if (MenuSaveLoad_FinishSyncToggle() != 0) {
            *state = SAVE_OPEN_FOR_READ;
        }
        break;
    case SAVE_OPEN_FOR_READ: {
        Task **subWindow = &g_TkMenuSaveSubCmdWindow;
        char path[0x80];
        int r;

        TkMenuSetHelpMessage(TkMenuSaveMes(SAVE_TEXT_READING));
        *subWindow = MenuSubCmd_OpenC(TkMenuSaveMes(SAVE_TEXT_WAIT), 0, 0);
        MenuSave_PathData(path, g_TkMenuSaveSelectedSlot);
        r = TkMcOpen(path, SAVE_OPEN_READ);
        if (r == 0) {
            *state = SAVE_OPEN_FOR_READ_WAIT;
            st = SAVE_OPEN_FOR_READ_WAIT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = SAVE_READ_ERROR;
        }
        break;
    }
    case SAVE_OPEN_FOR_READ_WAIT: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res >= 0) {
                g_TkMenuMcFileHandle = res;
                *state = SAVE_READ_DATA;
                st = SAVE_READ_DATA;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            SAVE_TRACE(g_MenuSaveTraceOpenData, res);
            *state = SAVE_READ_ERROR;
        }
        if (r < 0) {
            *state = SAVE_READ_ERROR;
        }
        break;
    }
    case SAVE_READ_DATA: {
        int r = TkMcRead(g_TkMenuMcFileHandle, MENU_SAVE_FILE, sizeof(SaveFile));

        if (r == 0) {
            *state = SAVE_READ_DATA_WAIT;
            st = SAVE_READ_DATA_WAIT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = SAVE_READ_ERROR;
        }
        break;
    }
    case SAVE_READ_DATA_WAIT: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res >= 0) {
                *state = SAVE_CLOSE_READ;
                st = SAVE_CLOSE_READ;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            SAVE_TRACE(g_MenuSaveTraceReadData, res);
            break;
        }
        if (r < 0) {
            *state = SAVE_READ_ERROR;
        }
        break;
    }
    case SAVE_CLOSE_READ: {
        int r = TkMcClose(g_TkMenuMcFileHandle);

        if (r == 0) {
            *state = SAVE_CLOSE_READ_WAIT;
            st = SAVE_CLOSE_READ_WAIT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = SAVE_READ_ERROR;
        }
        break;
    }
    case SAVE_CLOSE_READ_WAIT: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res >= 0) {
                *state = SAVE_APPLY_DATA;
                st = SAVE_APPLY_DATA;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            *state = SAVE_READ_ERROR;
        }
        if (r < 0) {
            *state = SAVE_READ_ERROR;
        }
        break;
    }
    case SAVE_APPLY_DATA: {
#ifndef FFX_TARGET_JP
        SaveData *body = &MENU_SAVE_FILE->body;
        SaveSummary *rec;

        SAVE_TRACE(g_MenuSaveTraceReadDone);
        rec = TkMenuGetSaveFileInfo(g_TkMenuSaveSelectedSlot);

        /* The first JP version wrote zeros in both checksum fields.
         * Otherwise match the computed CRC against both saved copies. */
        if (rec->checksum != 0) {
            u16 crc = body->checksum;
            u16 calculated;

            body->checksum = 0;
            calculated = (u16)TkCalcCrc16(sizeof(*body), (u8 *)body);
            SAVE_TRACE(g_MenuSaveTraceCrcHeader, rec->checksum);
            SAVE_TRACE(g_MenuSaveTraceCrcEnd, crc);
            SAVE_TRACE(g_MenuSaveTraceCrcCalculated, calculated);
            if (rec->checksum != calculated || rec->checksum != crc) {
                *state = SAVE_BAD_CHECKSUM;
                break;
            }
        } else {
            if ((u16)body->checksum != 0) {
                SAVE_TRACE(g_MenuSaveTraceCrcError);
                *state = SAVE_BAD_CHECKSUM;
                break;
            }
        }
#endif
        PLAY_SE(MENU_SE_LOAD_COMPLETE);
        g_TkMenuSaveLoadDoneFlag = 1;
        TkMcSetLoadFilePos(g_TkMenuSaveChoiceRow, g_TkMenuSaveSelectedSlot);
        TkMenuSaveLoadCloseWindow();
        TOMenuCloseYesNoWindow();
        TkMenuCopyLoadedSave(TkGetSaveEventAddress(), MENU_SAVE_FILE);
#ifndef FFX_MSG_LEGACY
        TkMenuSetHelpMessage(TkMenuSaveMes(SAVE_TEXT_READING));
#endif
        TkRefreshSoundMode();
        TkRefreshHDD();
        TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene3);
        TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene33);
        TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene34);
        TkMenuUpdateAllPara();
        *state = SAVE_READ_DONE;
        break;
    }
    case SAVE_READ_DONE:
#ifndef FFX_MSG_EARLY
        g_TkMenuSaveLoadLangSwapPending = 1;
#endif
        *state = SAVE_FADE_OUT;
        break;
    case SAVE_READ_ERROR:
        SAVE_TRACE(g_MenuSaveTraceReadError);
        TOMenuCloseYesNoWindow();
        TkMenuOpenSubCmdWindow(TkMenuSaveMes(SAVE_TEXT_READ_ERROR), 0, 0);
        TkMenuSaveLoadCloseWindow();
        TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene3);
        TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene33);
        TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene34);
        TkMenuSetHelpMessage(0);
#ifndef FFX_TARGET_JP
        PLAY_SE(MENU_SE_ERROR);
        *state = SAVE_DISMISS_ERROR;
        break;
    case SAVE_BAD_CHECKSUM:
        SAVE_TRACE(g_MenuSaveTraceReadCrcError);
        TOMenuCloseYesNoWindow();
        TkMenuOpenSubCmdWindow(TkMenuSaveMes(SAVE_TEXT_CHECKSUM_ERROR), 0, 0);
        TkMenuSaveLoadCloseWindow();
        TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene3);
        TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene33);
        TOSeqStopScene(TO_SEQ_MENU, g_MenuSaveSeqScene34);
        TkMenuSetHelpMessage(0);
        PLAY_SE(MENU_SE_ERROR);
#endif
        *state = SAVE_DISMISS_ERROR;
        break;
    case SAVE_DISMISS_FORMAT_ERROR:
    case SAVE_DISMISS_WRITE_ERROR:
    case SAVE_DISMISS_ERROR:
        if (g_TOMenuYesNoWindow->selectionStep != 0) {
            TOMenuCloseYesNoWindow();
            *state = SAVE_RESET_PORTS;
        }
        break;
    case SAVE_FADE_OUT:
        TOMenuHelpSetExtMode(0, g_TkMenuSaveLoadDoneFlag);
        if ((TkMn2GetMenuMode() & TK_MENU_MODE_MASK) != 0) {
            TkMn2SetMainFrameRatioDiff(0x10);
        }
        *state = SAVE_WAIT_FADE;
        /* fall through */
    case SAVE_WAIT_FADE:
        if ((TkMn2GetMenuMode() & TK_MENU_MODE_MASK) != 0) {
            if (TkMn2GetMainFrameRatio() < 0x80) {
                break;
            }
            *state = SAVE_AFTER_FADE;
            break;
        }
        *state = SAVE_AFTER_FADE;
        /* fall through */
#ifndef FFX_MSG_EARLY
    case SAVE_CHECK_LANGUAGE:
#if defined(FFX_TARGET_USA) || defined(FFX_TARGET_JP_INTL)
        if (g_TOLangSwapFlag == 1 && g_TkMenuSaveLoadLangSwapPending == 1) {
#elif defined(FFX_TARGET_OCT26)
        if (FFXGetLang() == 0 && g_TkMenuSaveLoadLangSwapPending == 1) {
#else
        if (TOGetFFXLangSwapFlag() == 1 && g_TkMenuSaveLoadLangSwapPending == 1) {
#endif
            TOSwapInternationalEnvInit(MsGetSaveConfigEnglish());
            *state = SAVE_SWAP_LANGUAGE;
        } else {
            *state = SAVE_CLOSE;
        }
        break;
    case SAVE_SWAP_LANGUAGE:
        if (TOSwapInternationalEnvExecNonBlock() == 1) {
            g_TkMenuSaveLoadLangSwapPending = 0;
            *state = SAVE_CLOSE;
        }
        break;
#endif
    case SAVE_CLOSE: {
        /* DEBT(FAKE): without this unused stack slot the EE frame shrinks
         * by 16 bytes (1120 to 1104 on PAL). No data is consumed. */
        int reserved;
        __asm__("" : "=m"(reserved));
        TkMenuSaveLoadCloseWindow2();
        if (g_TkMenuWritingSave != 0) {
            TkMenuMainSleepMenu(TK_MENU_SAVE);
            TkMenuMainActiveMenu(TK_MENU_MAIN, 0);
        } else {
            TkMenuMainSleepMenu(TK_MENU_LOAD);
        }
        break;
    }
    case SAVE_IDLE:
        break;
    }
}


int MenuSaveLoad_DrawNop(V5Proc *menu) {
    NO_RESULT;
}

void TkMenuSetSaveRequiredKB(V5Proc *menu, int mode) {
    SAVE_TRACE(g_MenuSaveTraceMemoryInfo);
    SAVE_TRACE(g_MenuSaveTraceListAddress, MENU_SAVE_LIST);
    SAVE_TRACE(g_MenuSaveTraceFileAddress, MENU_SAVE_FILE);
    SAVE_TRACE(g_MenuSaveTraceIconAddress, MENU_SAVE_ICON);
    SAVE_TRACE(g_MenuSaveTraceIconSysAddress, MENU_SAVE_ICON_SYS);
    g_TkMenuSaveRequiredKB = TkCdSizeKBCached();
}

void MenuSave_RegistNop(V5Proc *menu, int mode) {
}

#ifndef FFX_TARGET_JP
/* The first Japanese disc has a fixed path. The previews build it at
 * menu open and use the original Japanese product number as fallback. */
#ifdef FFX_MSG_EARLY
extern char g_MenuSaveProductSlps25050[];
#define MENU_SAVE_JP_PRODUCT g_MenuSaveProductSlps25050
#else
#define MENU_SAVE_JP_PRODUCT g_MenuSaveProductSlps25088
#endif

#if defined(FFX_TARGET_JP_INTL) || defined(FFX_MSG_LEGACY)
enum { SAVE_LANG_DE = 2, SAVE_LANG_FR, SAVE_LANG_IT, SAVE_LANG_ES, SAVE_LANG_UK };
#else
enum { SAVE_LANG_UK = 2, SAVE_LANG_DE, SAVE_LANG_FR, SAVE_LANG_IT, SAVE_LANG_ES };
#endif

static inline void menuSetSaveName(int language)
{
    switch (language) {
    case 0:
        strcpy(g_MenuSaveFilePath, MENU_SAVE_JP_PRODUCT);
        break;
    case 1:
        strcpy(g_MenuSaveFilePath, g_MenuSaveProductSlus20312);
        break;
    case SAVE_LANG_UK:
        strcpy(g_MenuSaveFilePath, g_MenuSaveProductSces50490);
        break;
    case SAVE_LANG_DE:
        strcpy(g_MenuSaveFilePath, g_MenuSaveProductSces50492);
        break;
    case SAVE_LANG_FR:
        strcpy(g_MenuSaveFilePath, g_MenuSaveProductSces50491);
        break;
    case SAVE_LANG_IT:
        strcpy(g_MenuSaveFilePath, g_MenuSaveProductSces50493);
        break;
    case SAVE_LANG_ES:
        strcpy(g_MenuSaveFilePath, g_MenuSaveProductSces50494);
        break;
#if defined(FFX_TARGET_JP_INTL) || defined(FFX_MSG_LEGACY)
    default:
        strcpy(g_MenuSaveFilePath, MENU_SAVE_JP_PRODUCT);
        break;
#else
    case 16:
        strcpy(g_MenuSaveFilePath, MENU_SAVE_JP_PRODUCT);
        break;
    case 17:
        strcpy(g_MenuSaveFilePath, g_MenuSaveProductSlpm65115);
        break;
    case 18:
        strcpy(g_MenuSaveFilePath, g_MenuSaveProductTestKr);
        break;
#endif
    }
    strcat(g_MenuSaveFilePath, g_MenuSaveFileSuffixFmt);
#ifndef FFX_MSG_EARLY
    g_TkMenuSaveLoadLangSwapPending = 0;
#else
    g_TkMenuSaveLoadDoneFlag = 0;
#endif
}
#undef MENU_SAVE_JP_PRODUCT
#endif

/* The PC symbol TOLoadMenuOpen was mapped to this entry. On PS2, menu
 * 15 enables overwrites and reaches MenuSave_McWrite with a full SaveFile. */
void TkMenuOpenSaveWriter(V5Proc *menu, int arg)
{
    int i;

#if defined(FFX_TARGET_JP_INTL) || (defined(FFX_MSG_LEGACY) && !defined(FFX_TARGET_JP))
    menuSetSaveName(g_TOLang);
#endif
#if !defined(FFX_MSG_EARLY) || defined(FFX_TARGET_JP)
    g_TkMenuSaveLoadDoneFlag = 0;
#endif
    TkMcSetDebugLock(1);
    D_0069A640 = 0;
    menu->state = SAVE_START;
    for (i = 0; i < SAVE_PORTS; i++) {
        g_TkMenuSaveChoiceEnabled[i] = 0;
    }
    MenuSaveLoad_ResetToggles();
    g_TkMenuWritingSave = 1;
    TkMenuSetScreenX2Flag(0);
    TkMn2SetMainFrameRatioDiff(-0x10);
}

/* Menu 16 offers existing files and reads a SaveFile with TkMcRead. */
void TkMenuOpenSaveReader(V5Proc *menu, int arg)
{
    int i;

#if defined(FFX_TARGET_JP_INTL) || (defined(FFX_MSG_LEGACY) && !defined(FFX_TARGET_JP))
    menuSetSaveName(g_TOLang);
#endif
#if !defined(FFX_MSG_EARLY) || defined(FFX_TARGET_JP)
    g_TkMenuSaveLoadDoneFlag = 0;
#endif
    TkMcSetDebugLock(1);
    D_0069A640 = 0;
    menu->state = SAVE_START;
    for (i = 0; i < SAVE_PORTS; i++) {
        g_TkMenuSaveChoiceEnabled[i] = 0;
    }
    MenuSaveLoad_ResetToggles();
    g_TkMenuWritingSave = 0;
    TkMenuSetScreenX2Flag(0);
    TkMn2SetMainFrameRatioDiff(-0x10);
}

void MenuSaveLoad_SleepNop(V5Proc *menu) {
}

void MenuSaveLoad_ClearDebugLock(V5Proc *menu) { TkMcSetDebugLock(0); }

void TkMenuClearLoadFilePos(int port)
{
    SAVE_TRACE(g_MenuSaveTraceInitLoadFilePos);
    TkMcSetLoadFilePos(port, -1);
}

void TkMenuClearLoadFilePosAll(void) {
    TkMenuClearLoadFilePos(0);
    TkMenuClearLoadFilePos(1);
}

void func_002413C8(void) {
}

#if defined(FFX_TARGET_JP_INTL) || defined(FFX_MSG_US)
void TOMenuMakeSaveFileName(int language)
{
    menuSetSaveName(language);
}
#elif !defined(FFX_MSG_EARLY)
void TOMenuMakeSaveFileName(void)
{
    menuSetSaveName(TOGetFFXLang());
}
#endif

#ifndef FFX_PARTIAL_EE
/* Load and save use the same controller. They register and open separately. */
V5Proc g_TkMenuSaveWriteProcs PAL_DATA("tk_load") = {
    .update = (int (*)())TkMenuCtrlSaveLoad,
    .draw = MenuSaveLoad_DrawNop,
    .onRegister = TkMenuSetSaveRequiredKB,
    .activate = TkMenuOpenSaveWriter,
    .sleep = MenuSaveLoad_SleepNop,
    .remove = MenuSaveLoad_ClearDebugLock,
};

V5Proc g_TkMenuSaveReadProcs PAL_DATA("tk_save") = {
    .update = (int (*)())TkMenuCtrlSaveLoad,
    .draw = MenuSaveLoad_DrawNop,
    .onRegister = MenuSave_RegistNop,
    .activate = TkMenuOpenSaveReader,
    .sleep = MenuSaveLoad_SleepNop,
    .remove = MenuSaveLoad_ClearDebugLock,
};
#endif

#ifndef FFX_PARTIAL_EE
/* MenuSave_BuildIconSys copies the four background corners, three lights
 * and ambient color into the memory card browser's icon.sys. */
IconBackdrop g_MenuSaveIconSysBgColors PAL_DATA("icon_bg") = { {
    { 0, 0, 128, 0 }, { 0, 0, 128, 0 },
    { 0, 0,  32, 0 }, { 0, 0,  32, 0 }
} };
IconLights g_MenuSaveIconSysLightDirs PAL_DATA("icon_dirs") = { {
    {  0.5f,  0.5f,  0.5f, 0.0f },
    {  0.0f, -0.4f, -0.1f, 0.0f },
    { -0.5f, -0.5f,  0.5f, 0.0f }
} };
IconLights g_MenuSaveIconSysLightColors PAL_DATA("icon_colors") = { {
    { 0.48f, 0.48f, 0.03f, 0.0f },
    { 0.50f, 0.33f, 0.20f, 0.0f },
    { 0.14f, 0.14f, 0.38f, 0.0f }
} };
IconAmbient g_MenuSaveIconSysAmbient PAL_DATA("icon_ambient") = { { 0.5f, 0.5f, 0.5f, 0.0f } };

/* TOMenuMakeSaveFileName picks a product prefix before adding the slot
 * format. The icon in that directory has its own slot format. */
char g_MenuSaveProductSlps25088[] PAL_DATA("save_slps25088") = "BISLPS-25088";
char g_MenuSaveProductSlus20312[] PAL_DATA("save_slus20312") = "BASLUS-20312";
char g_MenuSaveProductSces50490[] PAL_DATA("save_sces50490") = "BESCES-50490";
char g_MenuSaveProductSces50492[] PAL_DATA("save_sces50492") = "BESCES-50492";
char g_MenuSaveProductSces50494[] PAL_DATA("save_sces50494") = "BESCES-50494";
char g_MenuSaveProductSces50493[] PAL_DATA("save_sces50493") = "BESCES-50493";
char g_MenuSaveProductSces50491[] PAL_DATA("save_sces50491") = "BESCES-50491";
char g_MenuSaveProductSlpm65115[] PAL_DATA("save_slpm65115") = "BISLPM-65115";
char g_MenuSaveProductTestKr[] PAL_DATA("save_testkr") = "TESTKR-00000";
char g_MenuSaveFileSuffixFmt[] PAL_DATA("save_suffix") = "FF0906%02d";
char g_MenuSaveIconFileName[] PAL_DATA("save_icon") = "010906%02d.ico";

/* MenuSave_DicText writes the title in Shift-JIS. The number formatter
 * takes the two bytes of full-width zero and adds the digit to byte two. */
char g_MenuSaveTitleFF10Sjis[] PAL_DATA("save_title") = "\x82\x65\x82\x65\x82\x50\x82\x4f"; /* ＦＦ１０ */
char g_MenuSaveTitleInterSjis[] PAL_DATA("save_inter") = "\x83\x43\x83\x93\x83\x5e\x81\x5b"; /* インター */
unsigned char g_MenuSaveSjisDigitBase[2] PAL_DATA("save_zero") = { 0x82, 0x4f };
char g_MenuSaveSjisColon[] PAL_DATA("save_colon") = "\x81\x46";
char g_MenuSaveSjisSpaceSlash[] PAL_DATA("save_space") = "\x81\x40";
char g_MenuSaveSjisBracketOpen[] PAL_DATA("save_open") = "\x81\x6d";
char g_MenuSaveSjisBracketClose[] PAL_DATA("save_close") = "\x81\x6e";
#endif
