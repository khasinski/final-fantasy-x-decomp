/* tu_266 0x23cbd0-0x2414f0: medium; ~Tk (config/tu_map.tsv) */
/* Save and load screens for the memory card. One state machine serves both: choice of the card slot, scan of the 99
 * files, file list with the party faces, formatting, and writing or reading the file with its CRC. The file also
 * builds the save paths, the icon.sys data with its title, and the summary at the start of each save.
 * TOMenuMakeSaveFileName sets the product code of the game language as the base of the file names. */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"
#include "ffx/globals.h"
#include "ffx/op_pad.h"

/* The EE code of this file was made with an int result. */
#define TOMenuCloseYesNoWindow EE_PROTO(int (*)(void), TOMenuCloseYesNoWindow)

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
        if (slot > 98) {
            index = 98;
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
            started = 1;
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
    if (TOGetFFXLang() == 0) {
        strcat(dst, g_MenuSaveSjisSpaceSlash);
        strcat(dst, g_MenuSaveTitleInterSjis);
    }
    strcat(dst, g_MenuSaveSjisSpaceSlash);
    strcat(dst, g_MenuSaveSjisBracketOpen);
    MenuSave_FormatNumberSJIS(buf, slot + 1, 2, 0);
    strcat(dst, buf);
    strcat(dst, g_MenuSaveSjisBracketClose);
    strcat(dst, g_MenuSaveSjisSpaceSlash);
    if (TOGetFFXLang() == 0) {
        strcat(dst, g_MenuSaveSjisSpaceSlash);
    } else {
        MenuSave_FormatNumberSJIS(buf, hours, 3, 1);
        strcat(dst, buf);
        strcat(dst, g_MenuSaveSjisColon);
        MenuSave_FormatNumberSJIS(buf, minutes, 2, 0);
        strcat(dst, buf);
    }
    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
        TOMesToSjis(AtelGetSaveDicName(area, MsGetSaveConfigEnglish()), buf);
        strcat(dst, buf);
    } else {
        u16 *dic = MacroDic_SaveDicSection(MsGetSaveConfigEnglish()); /* two offsets for each name */

        TOMesToSjis((u8 *)dic + dic[area * 2 + 1], buf);
        strcat(dst, buf);
    }
}

void TkMenuCopyLoadedSave(SaveData *dst, SaveFile *src)
{
    *dst = src->body;
}

void TkSetEvSaveStatus(SaveData *p);
u8 AtelGetAlbhedRikku(void);
int TkCalcCrc16(int size, u8 *data);

int MenuSave_PackSave(SaveFile *file, SaveData *src, int slot)
{
    SaveSummary *hdr = &file->summary;
    SaveData *body = &file->body;
    u32 sequence;
    int max;
    int i;
    u32 crc;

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
    for (; i < 7; i++) {
        hdr->party[i] = 0xFF;
    }
    hdr->slot = slot;
    hdr->seconds = body->playSeconds;
    hdr->gil = TkMenuGetGil();
    hdr->area = AtelGetPlaceId();
    hdr->b1C = 0;
    hdr->version = 1;
    hdr->alternatePortrait = AtelGetAlbhedRikku();
    hdr->language = MsGetSaveConfigEnglish();
    strcpy(hdr->name, MsGetSaveChrName(0));
    body->checksum = 0;
    crc = TkCalcCrc16(sizeof(SaveData), body) & 0xFFFF;
    body->checksum = crc;
    hdr->checksum = crc;
    return hdr->seconds;
}

typedef struct Blk40 { u8 d[0x40]; } Blk40;
typedef struct Blk30 { u8 d[0x30]; } Blk30;
typedef struct Blk10 { u8 d[0x10]; } Blk10;
extern Blk40 g_MenuSaveIconSysBgColors;
extern Blk30 g_MenuSaveIconSysLightDirs, g_MenuSaveIconSysLightColors;
extern Blk10 g_MenuSaveIconSysAmbient;

typedef struct McIconSys {
    u8 head[4];
    u8 pad4[2];
    u16 newLine;       /* byte of the title where the second line begins */
    u8 pad8[4];
    s32 transparency;  /* of the background */
    Blk40 backColors;  /* four corners */
    Blk30 lightDirs;
    Blk30 lightColors;
    Blk10 ambient;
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
    _TOGetMessageWH(0, TOMenuGetSaveMes(0x2000), &w0, &h0, 0, 0);
    winW = w0;
    h0 += 10;
    totalH = h0;
    _TOGetMessageWH(0, TOMenuGetSaveMes(0x2001), &w1, &h1, 0, 0);
    maxW = w1;
    totalH += 20;
    _TOGetMessageWH(0, TOMenuGetSaveMes(0x2002), &w1, &h1, 0, 0);
    if (maxW < w1) {
        maxW = w1;
    }
    totalH += 20;
    totalH += 0x1D;
    winW += 0x3E;
    winX = (0x200 - winW) / 2;
    winY = (0x1A0 - totalH) / 2;
    textX = (0x200 - maxW) / 2;
    {
        int dy = h0 + 0xD;
        textY = winY + dy;
    }
    TOMkpWindowPlain(winX, winY, winW, totalH);
    TOMkpShapeXY(0x2B, winX + 8, winY + 8);
    TOMkpBaseMesFont(TOMenuGetSaveMes(0x2000), winX + 0x2E, winY + 0xD, 0);
    for (i = 0; i < 2; i++, textY += 20) {
        int gray = (g_TkMenuSaveChoiceEnabled[i] == 0);
        TOMkpBaseMesFont(TOMenuGetSaveMes(0x2001 + i), textX, textY, gray);
        if (i == g_TkMenuSaveChoiceRow) {
            TOMakePktShapeCursor(0, textX, textY);
        }
    }
    TOMenuDrawKickTmp();
    TkVU1SyncPath();
}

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

    if (g_TkMenuLoadMode == 1) {
        text = TOMenuGetSaveMes(0x2000);
    } else {
        text = TOMenuGetSaveMes(0x2000);
    }
    _TOGetMessageWH(0, text, &w, &h, 0, 0);
    window->state = 0;
    g_TkMenuSaveChoiceWidth = 0;
    for (i = 0; i < 2; i++) {
        width = TkMenuDraw1612Width(TOMenuGetSaveMes(0x2001 + i));
        if (g_TkMenuSaveChoiceWidth < width) {
            g_TkMenuSaveChoiceWidth = width;
        }
    }
    TOSeqStartScene(1, g_MenuSaveSeqScene2);
    TOSeqStopScene(1, g_MenuSaveSeqScene3);
    TOSeqStopScene(1, g_MenuSaveSeqScene33);
    TOSeqStopScene(1, g_MenuSaveSeqScene34);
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

int TOSaveSlotShown(Task *window, int i, int action) {
    int ret;

    if (g_TkMenuLoadMode != 0) {
        i = g_TkMenuSaveSlotStates[i];
        if (i >= 0) {
            if (i < 3 || i == 4) {
                return 1;
            }
        }
        ret = 0;
    } else {
        ret = g_TkMenuSaveSlotStates[i] == 1;
    }
    return ret;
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

void MenuSave_DrawMesBox(Task *window)
{
    s16 w;
    s16 h;
    int ratio;
    int x;

    TkVU1SyncPath();
    TOMenuOpenPktBuffTmp();
    ratio = TkMenuGetHelpRatio();
    if (ratio == 0) {
        return;
    }
    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
        x = (ratio * 0x19E + ((0x1000 - ratio) << 9)) / 4096;
    } else {
        _TOGetMessageWH(0, TkMenuSaveMes(MENU_RAW(window)->words[0] + 0x2001), &w, &h, 0, 0);
        x = ((0x1E2 - w) * ratio + ((0x1000 - ratio) << 9)) / 4096;
    }
    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
        TODrawMesBox(TkMenuSaveMes(MENU_RAW(window)->words[0] + 0x2001), x, 0x20, 0);
    } else {
        TODrawMesBoxFit(TkMenuSaveMes(MENU_RAW(window)->words[0] + 0x2001), x, 0x20, 0);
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

int TkMenuRestartSelFileWindow(Task *window) {
    if (window != 0) {
        window->state = 1;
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
    case 0:
        *state = 2;
        break;
    case 1:
        t->selectionStep = 0;
        *state = 2;
        break;
    case 2:
        if (trg & OP_PAD_CIRCLE) {
            if (t->control.check != 0) {
                if (t->control.check(t, t->selection, t->selectionStep) != 0) {
                    if (t->selectionStep == t->requiredSelections - 1) {
                        if (t->playSound != 0) {
                            SndSepPlaySimple(0x80000001);
                        }
                    } else {
                        SndSepPlaySimple(0x80000001);
                    }
                    *state = 0xF;
                } else {
                    SndSepPlaySimple(0x80000003);
                    return;
                }
            } else {
                if (t->selectionStep == t->requiredSelections - 1) {
                    if (t->playSound != 0) {
                        SndSepPlaySimple(0x80000001);
                    }
                } else {
                    SndSepPlaySimple(0x80000001);
                }
                *state = 0xF;
            }
            break;
        } else if (trg & OP_PAD_CROSS) {
            PLAY_SE(0x80000004);
            *state = 0x11;
            break;
        } else if ((rep & OP_PAD_UP) && t->selection > 0) {
            PLAY_SE(0x80000001);
            t->selection--;
            if (t->selection < t->firstRow) {
                st = 7;
            } else {
                break;
            }
        } else if ((rep & OP_PAD_DOWN) && t->selection < (u16)t->itemCount - 1) {
            PLAY_SE(0x80000001);
            t->selection++;
            if (t->selection >= t->firstRow + t->extent) {
                st = 0xB;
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
                    st = 8;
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
                    st = 0xC;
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
    case 0x10:
    case 0x12:
        break;
    case 7:
        trg = 0;
        PLAY_SE(0x80000001);
        t->transition = 0x1000;
        t->firstRow--;
        t->targetRow = t->firstRow;
        *state = 9;
        st = 9;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 8:
        trg = 0;
        PLAY_SE(0x80000001);
        t->transition = 0x1000;
        *state = 0xA;
        st = 0xA;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 9:
        t->transition -= 0x199;
        if (t->transition <= 0 || (trg & OP_PAD_UP)) {
            trg = 0;
            t->selection -= t->firstRow - t->targetRow;
            t->firstRow = t->targetRow;
            t->transition = 0;
            *state = 2;
            st = 2;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 0xA:
        t->transition -= 0x111;
        if (t->transition <= 0) {
            t->selection -= t->firstRow - t->targetRow;
            t->firstRow = t->targetRow;
            t->transition = 0;
            *state = 2;
            st = 2;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 0xB:
        trg = 0;
        PLAY_SE(0x80000001);
        t->transition = -0x1000;
        t->firstRow++;
        t->targetRow = t->firstRow;
        *state = 0xD;
        st = 0xD;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 0xC:
        trg = 0;
        PLAY_SE(0x80000001);
        t->transition = -0x1000;
        *state = 0xE;
        st = 0xE;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 0xD:
        t->transition += 0x199;
        if (t->transition >= 0 || (trg & OP_PAD_DOWN)) {
            trg = 0;
            t->selection += t->targetRow - t->firstRow;
            t->firstRow = t->targetRow;
            t->transition = 0;
            *state = 2;
            st = 2;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 0xE:
        t->transition += 0x111;
        if (t->transition >= 0) {
            t->selection += t->targetRow - t->firstRow;
            t->firstRow = t->targetRow;
            t->transition = 0;
            *state = 2;
            st = 2;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 0xF:
        t->results[t->selectionStep] = t->selection;
        t->selectionStep++;
        if (t->selectionStep < t->requiredSelections) {
            *state = 2;
            break;
        }
        *state = 0x10;
        st = 0x10;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 0x11:
        t->selectionStep--;
        if (t->selectionStep >= 0) {
            *state = 2;
            break;
        }
        *state = 0x12;
        st = 0x12;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    }
}

void *MenuSave_KindText(int sel, SaveSummary *summary) {
    void *title;

    switch (sel) {
    case 1:
        title = summary->name;
        break;
    case 2:
        title = TkMenuSaveMes(0x2019);
        break;
    case 0:
    case 4:
        title = TkMenuSaveMes(0x2014);
        break;
    default:
        title = TkMenuSaveMes(0x202A);
        break;
    }
    return title;
}

extern char g_MenuSaveNumber2DigitFmt[];
void TOMkpStrFontM(char *text, int x, int y, int style);

void MenuSaveLoad_DrawSlotRow(Task *window, int x, int y, int idx, int mode)
{
    char unused[0x20];
    char buf[0x10];
    u8 state;
    int gray;
    SaveSummary *rec;
    void *title;
    int areaX;
    register int textX __asm__("$18"); /* DEBT(REG): keep the text position in s2 across draw calls. First the number, then the title. */

    switch (mode) {
    case 0:
        idx += window->firstRow;
        y -= (window->transition * 0x30) / 0x1000;
        break;
    case 1:
        idx += window->targetRow;
        break;
    case 2:
        idx += window->firstRow;
        break;
    }
    if (idx < 0 || idx >= (u16)window->itemCount) {
        return;
    }
    state = g_TkMenuSaveSlotStates[idx];
    if (g_TkMenuLoadMode == 1) {
        switch (state) {
        case 0:
        case 1:
        case 2:
        case 4:
            gray = 0;
            break;
        default:
            gray = 1;
            break;
        }
    } else {
        gray = (state != 1);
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
    if (TOGetFFXLang() == 0) {
        if (state == 1) {
            TOMkpMesFont1612Grey(title, textX, y, gray, 1);
        } else {
            TOMkpBaseMesFont(title, textX, y, gray);
        }
    } else {
        TOMkpBaseMesFont(title, x + 0x88, y, gray);
    }
    if (state == 1) {
        int areaY = y + 0x11;
        if (TOGetFFXLang() == 0) {
            TOMkpMesFont1612Grey(AtelGetSaveDicName(rec->area, rec->language), areaX, areaY, gray, rec->language);
        } else {
            TOMkpBaseMesFont(AtelGetSaveDicName(rec->area, MsGetSaveConfigEnglish()), x + 0x88, areaY, gray);
        }
        TOMenuDrawTimer(rec->seconds, x + 0x1B3, y + 5, 0, 0);
    }
}

void TkMenuDrawSelectedRowBarCaps(Task *window, int x, int y) { TkMenuDrawBarCaps_thunk(x, y + (window->selection - window->firstRow) * 15, 0x1B8); }

void TkMenuDrawSelectedRowSp30(Task *window, int x, int y) { TkMenuDrawSp30(x, y + (window->selection - window->firstRow) * 15, 0x80); }

void TOMkpFaceSprite(int id, int x, int y);

void TkMenuDrawSavePartyFaces(Task *window, int x, int y)
{
    u8 state = g_TkMenuSaveSlotStates[window->selection];
    SaveSummary *rec = TkMenuGetSaveFileInfo(window->selection);
    int i;

    if (state == 1) {
        TOMenuTransSmallFacePlyTex();
        TOMakePktScissor(0, 0, 0x1FF, 0x19F);
        for (i = 0; i < 7; i++) {
            if (rec->party[i] != 0xFF) {
                int id = rec->party[i];

                if (id == 6 && rec->alternatePortrait != 0) {
                    id = 7;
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
    int y = 0x5A;
    int baseY;

    TkVU1SyncPath();
    TOMenuOpenPktBuffTmp();
    baseY = 0x5A;
    TOMakePktScissor(0, 0x5A, 0x1FF, 0x146);
    if (window->firstRow == window->targetRow) {
        y = 0x2A;
        for (i = -1; i < 6; i++, y += 0x30) {
            MenuSaveLoad_DrawSlotRow(window, 0x1E, y, i, 0);
        }
    } else {
        for (i = 0; i < 5; i++, y += 0x30) {
            MenuSaveLoad_DrawSlotRow(window, 0x1E, y, i, 2);
        }
        i = 0;
        {
            int d = (window->transition * 0xEC) / 4096;
            y = baseY - d;
        }
        for (; i <= 4; i++, y += 0x30) {
            MenuSaveLoad_DrawSlotRow(window, 0x1E, y, i, 1);
        }
    }
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TkMenuDrawSavePartyFaces(window, 0x2A, 0x153);
    TOMakePktShapeCursor(0, 0x1E, (window->selection - window->firstRow) * 0x30 + baseY);
    TODrawScrollBar(0x1E3, 0x52, 0xA, 0xFC, window->firstRow, window->extent, (u16)window->itemCount);
    TOMenuDrawKickTmp();
    TkVU1SyncPath();
}

void MenuSaveLoad_WindowInit(Task *window) { window->state = 0; }

int MenuSaveLoad_WindowCanClose(Task *window) { return 1; }

Task *MenuSaveLoad_OpenWindow(Task *source)
{
    Task *t = TkMenuMainAllocWindow();

    g_TkMenuSaveFileWindow = t;
    if (g_TkMenuLoadMode != 0) {
        TkMenuSetHelpMessage(TkMenuSaveMes(0x2004));
    } else {
        TkMenuSetHelpMessage(TkMenuSaveMes(0x201F));
    }
    MENU_CHILD(t)->source = source;
    t->onRegister = MenuSaveLoad_WindowInit;
    t->update = TkMenuCtrlSelFileWindow;
    t->draw = MenuSaveLoad_DrawSlotList;
    t->canClose = MenuSaveLoad_WindowCanClose;
    t->control.check = TOSaveSlotShown;
    t->itemCount = 0x63;
    t->selection = 0;
    t->firstRow = 0;
    t->extent = 5;
    t->requiredSelections = 1;
    t->layer = 1;
    TkMenuMainRegistWindow(t);
    TOSeqStartScene(1, g_MenuSaveSeqScene3);
    TOSeqStartScene(1, g_MenuSaveSeqScene33);
    TOSeqStartScene(1, g_MenuSaveSeqScene34);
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
    u8 *p;

    g_TkMenuSaveHasValidSlot = 0;
    p = g_TkMenuSaveSlotStates;
    for (i = 0; i < 99; i++, p++) {
        switch (*p) {
        case 0:
        case 3:
            *p = 0;
            break;
        case 1:
        case 2:
        case 4:
            break;
        }
    }
    p = g_TkMenuSaveSlotStates;
    for (i = 0; i < 99; i++, p++) {
        switch (*p) {
        case 0:
            if (freeKB >= requiredKB) {
                freeKB -= requiredKB;
            } else {
                *p = 3;
            }
            break;
        case 1:
            g_TkMenuSaveHasValidSlot = 1;
            break;
        case 2:
        case 3:
        case 4:
            break;
        }
    }
}

extern s32 g_TkMenuMcCardType;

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
    case 0:
        if (MenuSave_McSync(1, 0, 0) == 0) {
            break;
        }
        g_TkMenuSaveSyncStep = 1;
    case 1:
        if (TkMcGetInfo(port, &g_TkMenuMcCardType, 0, 0) != 0) {
            break;
        }
        g_TkMenuSaveSyncStep = 2;
    case 2:
        if (MenuSave_McSync(1, 0, &res) == 1) {
            if (res == 0 && g_TkMenuMcCardType == 2) {
                g_TkMenuSaveChoiceEnabled[port] = 1;
            } else {
                g_TkMenuSaveChoiceEnabled[port] = 0;
            }
            g_TkMenuSaveSyncStep = 0;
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
    if (g_TkMenuSaveSyncStep == 2) {
        int r;

        ret = 0;
        r = MenuSave_McSync(1, 0, &res);
        if (r == 1) {
            if (res == 0 && g_TkMenuMcCardType == 2) {
                g_TkMenuSaveChoiceEnabled[port] = 1;
            } else {
                g_TkMenuSaveChoiceEnabled[port] = 0;
            }
            ret = 1;
            g_TkMenuSaveSyncStep = 0;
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
    g_TkMenuSaveSyncStep = 0;
}

void MenuSaveLoad_Reset(int port) {
    g_TkMenuSaveScanSlot = 0;
    g_TkMenuSaveScanState = 0;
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
    case 0:
        if (MenuSave_McSync(1, 0, 0) == 0) {
            break;
        }
        g_TkMenuSaveScanState = 1;
    case 1:
    case_1: {
        int r;

        g_TkMenuSaveSlotStates[g_TkMenuSaveScanSlot] = 0;
        g_TkMenuSaveSlotUsedKB[g_TkMenuSaveScanSlot] = 0;
        if (((g_AtelCardSlotUsedMask[g_TkMenuSaveScanSlot / 32] >> (g_TkMenuSaveScanSlot % 32)) & 1) == 0) {
            g_TkMenuSaveScanState = 9;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        r = TkMcGetDir(path, 0, 1, &g_TkMenuMcDirInfo);
        if (r != 0) {
            if (r < 0) {
                ret = -1;
            }
            break;
        }
        g_TkMenuSaveScanState = 2;
    }
    case 2:
        if (MenuSave_McSync(1, 0, &dirResult) != 1) {
            break;
        }
        if (dirResult > 0) {
            g_TkMenuSaveSlotUsedKB[g_TkMenuSaveScanSlot] += ((u32)g_TkMenuMcDirInfo.size + 0x3FF) / 1024;
            g_TkMenuSaveSlotUsedKB[g_TkMenuSaveScanSlot] += 1;
            g_TkMenuSaveSlotUsedKB[g_TkMenuSaveScanSlot] += (g_TkMenuSaveIconSize + 0x3FF) / 1024;
            g_TkMenuSaveSlotUsedKB[g_TkMenuSaveScanSlot] += 4;
            if (g_TkMenuMcDirInfo.size == sizeof(SaveFile)) {
                g_TkMenuSaveScanState = 3;
            } else {
                g_TkMenuSaveSlotStates[g_TkMenuSaveScanSlot] = 2;
                g_TkMenuSaveScanState = 9;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
        } else {
            if (dirResult == -4 || dirResult == -2 || dirResult == 0) {
                g_TkMenuSaveSlotStates[g_TkMenuSaveScanSlot] = 2;
                g_TkMenuSaveScanState = 9;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            ret = -1;
            break;
        }
    case 3: {
        int r = TkMcOpen(path, 1);

        if (r != 0) {
            if (r < 0) {
                ret = -1;
            }
            break;
        }
        g_TkMenuSaveScanState = 4;
    }
    case 4:
        if (MenuSave_McSync(1, 0, &openResult) != 1) {
            break;
        }
        if (openResult < 0) {
            ret = -1;
            break;
        }
        g_TkMenuMcFileHandle = openResult;
        g_TkMenuSaveScanState = 5;
    case 5: {
        int r = TkMcRead(g_TkMenuMcFileHandle, TkMenuGetSaveFileInfo(g_TkMenuSaveScanSlot), sizeof(SaveSummary));

        if (r != 0) {
            if (r < 0) {
                ret = -1;
            }
            break;
        }
        g_TkMenuSaveScanState = 6;
    }
    case 6:
        if (MenuSave_McSync(1, 0, &readResult) != 1) {
            break;
        }
        g_TkMenuSaveScanState = 7;
        if (readResult < 0) {
            break;
        }
        if (readResult == 0x40) {
            if (TkMenuGetSaveFileInfo(g_TkMenuSaveScanSlot)->version == 1) {
                SaveSummary *rec = TkMenuGetSaveFileInfo(g_TkMenuSaveScanSlot);

                g_TkMenuSaveSlotStates[g_TkMenuSaveScanSlot] = 1;
                if ((u32)g_MenuSaveCounter < rec->sequence) {
                    g_MenuSaveCounter = rec->sequence;
                    g_TkMenuSaveLatestSlot = g_TkMenuSaveScanSlot;
                }
            } else {
                g_TkMenuSaveSlotStates[g_TkMenuSaveScanSlot] = 2;
            }
        } else {
            g_TkMenuSaveSlotStates[g_TkMenuSaveScanSlot] = 2;
        }
    case 7: {
        int r = TkMcClose(g_TkMenuMcFileHandle);

        if (r != 0) {
            if (r < 0) {
                ret = -1;
            }
            break;
        }
        g_TkMenuSaveScanState = 8;
    }
    case 8:
        if (MenuSave_McSync(1, 0, &closeResult) != 1) {
            break;
        }
        if (closeResult < 0 && closeResult != -4) {
            ret = -1;
        }
        g_TkMenuSaveScanState = 9;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 9:
        if (++g_TkMenuSaveScanSlot < 99) {
            g_TkMenuSaveScanState = 1;
            MenuSave_PathData(path, g_TkMenuSaveScanSlot);
            goto case_1; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        g_TkMenuSaveScanState = 10;
    case 10: {
        int r = TkMcGetInfo(port, 0, &g_TkMenuMcFreeKB, &g_TkMenuMcFormatState);

        if (r != 0) {
            if (r < 0) {
                ret = -1;
            }
            break;
        }
        g_TkMenuSaveScanState = 11;
    }
    case 11:
        if (MenuSave_McSync(1, 0, &infoResult) != 1) {
            break;
        }
        g_TkMenuSaveScanState = 12;
        ret = 1;
        if (infoResult == 0) {
            if (g_TkMenuMcFormatState == 0) {
                g_TkMenuMcFreeKB = 0x2000;
            }
        } else {
            ret = -1;
            if (infoResult == -2) {
                g_TkMenuMcFreeKB = 0x2000;
                ret = 1;
            }
        }
        MenuSaveLoad_MarkSlots(g_TkMenuMcFreeKB, g_TkMenuSaveRequiredKB);
        break;
    case 12:
        ret = g_TkMenuSaveScanResult;
        break;
    }
    g_TkMenuSaveScanResult = ret;
    if (ret < 0) {
        MenuSaveLoad_Reset(g_TkMenuSaveChoiceRow);
    }
    return ret;
}

extern McTblGetDir g_AtelCardDirEntry;
extern Task *g_TkMenuSaveSubCmdWindow;
extern s32 g_TkMenuSaveSelectedSlot;
extern s32 g_TkMenuSaveCursorSlot;
void TkMenuSetHelpRatioDiff2(int diff);
int TkMcFormat(void);
void TOMenuHelpSetExtMode(int, int);
int TkMn2GetMenuMode(void);
void TOSwapInternationalEnvInit(int);

void TkMenuCtrlSaveLoad(Task *t)
{
    s32 *state = &t->control.step;
    u32 pad = TOMenuGetControlPad();
    u32 rep = TOMenuGetControlPadRep();
    u32 trg = TOMenuGetControlPadTrg();
    int st = *state;

loop:
    switch (st) {
    case 0:
        MenuSaveLoad_ResetToggles();
        TkMenuSaveLoad_OpenWindow();
        *state = 1;
        g_TkMenuSaveChoiceRow = 0;
        g_TkMenuSaveChoiceEnabled[0] = 0;
        g_TkMenuSaveChoiceEnabled[1] = 0;
        break;
    case 1:
        *state = 3;
    case 3:
        MenuSaveLoad_SyncToggle();
        if (g_TkMenuSaveSyncPort != 0) {
            *state = 4;
        }
        break;
    case 4:
        MenuSaveLoad_SyncToggle();
        if (g_TkMenuSaveSyncPort == 0) {
            *state = 5;
        }
        break;
    case 5:
        MenuSaveLoad_SyncToggle();
        if (g_TkMenuSaveSyncPort != 0) {
            *state = 6;
        }
        break;
    case 6:
        MenuSaveLoad_SyncToggle();
        if (g_TkMenuSaveSyncPort == 0) {
            MenuSave_OpenWindow2(0);
            *state = 8;
        }
        break;
    case 7:
        MenuSaveLoad_ResetToggles();
        g_TkMenuSaveChoiceEnabled[0] = 0;
        g_TkMenuSaveChoiceEnabled[1] = 0;
        TkMenuSetHelpRatioDiff2(-0x200);
        *state = 8;
        break;
    case 8:
        GetCD();
        *state = 9;
        st = 9;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 9:
        TkMenuSetHelpMessage(TkMenuSaveMes(0x2000));
        *state = 10;
        TkMenuSaveLoad_OpenChoice(t);
        break;
    case 10:
        MenuSaveLoad_SyncToggle();
        if (trg & OP_PAD_CIRCLE) {
            if (g_TkMenuSaveChoiceEnabled[g_TkMenuSaveChoiceRow] != 0) {
                PLAY_SE(0x80000001);
                EE_PROTO(int (*)(int), TkMcSetExecPort)(g_TkMenuSaveChoiceRow);
                *state = 0x10;
            } else {
                PLAY_SE(0x80000003);
            }
        } else if (trg & OP_PAD_CROSS) {
            PLAY_SE(0x80000004);
            TkMenuSaveLoad_CloseChoice();
            if (g_TkMenuLoadMode != 0 && g_TkMenuSaveLoadDoneFlag == 0) {
                st = 0xB;
            } else {
                st = 0x6D;
            }
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        } else if (rep & (OP_PAD_UP | OP_PAD_DOWN)) {
            PLAY_SE(0x80000001);
            g_TkMenuSaveChoiceRow = (g_TkMenuSaveChoiceRow == 0);
        }
        break;
    case 0xB: {
        u8 *message = TkMenuSaveMes(0x202F);
        u8 *yes = TkMenuSaveMes(0x2006);
        u8 *no = TkMenuSaveMes(0x2007);

        TkMenuSetHelpMessage(0);
        TkMenuOpenSubCmdWindow(message, yes, no);
        *state = 0xC;
        break;
    }
    case 0xC: {
        Task *w = TOMenuGetYesNoWindow();

        if (w->selectionStep < 0) {
            TOMenuCloseYesNoWindow();
            st = 7;
        } else if (w->selectionStep != 0) {
            int sel = w->selection;
            TOMenuCloseYesNoWindow();
            st = (sel == 0) ? 0x6D : 7;
        } else {
            break;
        }
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    }
    case 0xD: {
        u8 *msg;

        MenuSaveLoad_ResetToggles();
        TkMenuSaveLoadCloseWindow();
        TkMenuSetHelpMessage(0);
        TOMenuCloseYesNoWindow();
        TOSeqStopScene(1, g_MenuSaveSeqScene3);
        TOSeqStopScene(1, g_MenuSaveSeqScene33);
        TOSeqStopScene(1, g_MenuSaveSeqScene34);
        if (g_TkMenuSaveChoiceRow != 0) {
            msg = TkMenuSaveMes(0x202D);
        } else {
            msg = TkMenuSaveMes(0x200A);
        }
        TkMenuSetHelpRatioDiff2(-0x200);
        MenuSubCmd_OpenA(msg, 0, 0);
        *state = 0xF;
        break;
    }
    case 0xE: {
        u8 *msg;

        MenuSaveLoad_ResetToggles();
        TkMenuSetHelpMessage(0);
        TkMenuSaveLoadCloseWindow();
        TOMenuCloseYesNoWindow();
        TOSeqStopScene(1, g_MenuSaveSeqScene3);
        TOSeqStopScene(1, g_MenuSaveSeqScene33);
        TOSeqStopScene(1, g_MenuSaveSeqScene34);
        if (g_TkMenuSaveChoiceRow != 0) {
            msg = TkMenuSaveMes(0x2030);
        } else {
            msg = TkMenuSaveMes(0x2012);
        }
        MenuSubCmd_OpenA(msg, 0, 0);
        *state = 0xF;
        break;
    }
    case 0xF:
        MenuSaveLoad_SyncToggle();
        if (trg != 0) {
            TOMenuCloseYesNoWindow();
            TkMenuSetHelpRatioDiff2(-0x200);
            PLAY_SE(0x80000001);
            *state = 7;
        }
        break;
    case 0x10: {
        Task **subWindow = &g_TkMenuSaveSubCmdWindow;

        *subWindow = MenuSubCmd_OpenC(TkMenuSaveMes(0x2010), 0, 0);
        TkMenuSetHelpRatioDiff2(0x200);
        MenuSaveLoad_Reset(g_TkMenuSaveChoiceRow);
        TkMenuSaveLoad_CloseChoice();
        TkMenuSetHelpMessage(TkMenuSaveMes(0x2011));
        *state = 0x14;
        break;
    }
    case 0x11:
        TkMenuSetHelpRatioDiff2(0x200);
        MenuSaveLoad_Reset(g_TkMenuSaveChoiceRow);
        TkMenuSaveLoad_CloseChoice();
        TkMenuSaveLoadCloseWindow();
        TOSeqStopScene(1, g_MenuSaveSeqScene3);
        TOSeqStopScene(1, g_MenuSaveSeqScene33);
        TOSeqStopScene(1, g_MenuSaveSeqScene34);
        TkMenuSetHelpMessage(TkMenuSaveMes(0x2011));
        *state = 0x12;
        break;
    case 0x12: {
        int r = TkMcGetInfo(g_TkMenuSaveChoiceRow, &g_TkMenuMcCardType, 0, 0);

        if (r == 0) {
            *state = 0x13;
        }
        if (r < 0) {
            *state = 0xE;
        }
        break;
    }
    case 0x13: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res >= -2 && g_TkMenuMcCardType == 2) {
                *state = 0x14;
            } else {
                *state = 0xE;
            }
        }
        if (r < 0) {
            *state = 0xE;
        }
        break;
    }
    case 0x14:
        *state = 0x15;
    case 0x15: {
        int res;

        if (MenuSave_McSync(1, 0, &res) != 0) {
            *state = 0x16;
            st = 0x16;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }
    case 0x16: {
        int i;

        for (i = 3; i >= 0; i--) {
            g_AtelCardSlotUsedMask[i] = 0;
        }
        TkMcMakePath(g_AtelCardPathBuf, g_MenuSaveFilePath);
        if (TkMcGetDir(g_AtelCardPathBuf, 0, 1, &g_AtelCardDirEntry) == 0) {
            *state = 0x18;
            st = 0x18;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        *state = 0xE;
        break;
    }
    case 0x17:
        if (TkMcGetDir(g_AtelCardPathBuf, 1, 1, &g_AtelCardDirEntry) == 0) {
            *state = 0x18;
            st = 0x18;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        *state = 0xE;
        /* fallthrough */
    case 0x18: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 0) {
            break;
        }
        if (r < 0) {
            *state = 0xE;
        }
        if (res == 1) {
            int slot = TkParseLast2Digits(g_AtelCardDirEntry.name);

            g_AtelCardSlotUsedMask[slot / 32] |= 1 << slot;
            *state = 0x17;
            st = 0x17;
        } else if (res == 0 || res == -2) {
            *state = 0x19;
            st = 0x19;
        } else {
            *state = 0xE;
            break;
        }
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    }
    case 0x19: {
        int r = TkMcGetInfo(g_TkMenuSaveChoiceRow, 0, 0, 0);

        if (r == 0) {
            *state = 0x1A;
            st = 0x1A;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = 0xE;
        }
        break;
    }
    case 0x1A: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res == 0 || res == -2) {
                *state = 0x1B;
            } else {
                *state = 0xE;
            }
        }
        if (r < 0) {
            *state = 0xE;
        }
        /* fallthrough */
    }
    case 0x1B: {
        int r = MenuSaveLoad_ScanSlots(g_TkMenuSaveChoiceRow);

        if (r < 0) {
            *state = 0xE;
            break;
        }
        if (TkMenuGetHelpRatio() == 0x1000 && r != 0 && TOMenuGetFirstReadEndFlag() == 1) {
            *state = 0x1E;
        }
        break;
    }
    case 0x1C:
        TkMenuSetHelpRatioDiff2(-0x200);
        *state = 0x1D;
        break;
    case 0x1D:
        if (TkMenuGetHelpRatio() == 0) {
            *state = 7;
        }
        break;
    case 0x1E: {
        int r;

        TOMenuCloseYesNoWindow();
        if (TkMcGetLoadFilePos(g_TkMenuSaveChoiceRow) < 0) {
            g_TkMenuSaveCursorSlot = g_TkMenuSaveLatestSlot;
        } else {
            g_TkMenuSaveCursorSlot = TkMcGetLoadFilePos(g_TkMenuSaveChoiceRow);
        }
        r = TkMcGetInfo(g_TkMenuSaveChoiceRow, 0, 0, 0);
        if (r == 0) {
            *state = 0x1F;
            st = 0x1F;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = 0xE;
        }
        break;
    }
    case 0x1F: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res == 0) {
                *state = 0x20;
                st = 0x20;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            *state = 0xE;
        }
        if (r < 0) {
            *state = 0xE;
        }
        break;
    }
    case 0x20:
        if (g_TkMenuLoadMode != 0) {
            if (g_TkMenuSaveHasValidSlot == 0 && g_TkMenuMcFreeKB < g_TkMenuSaveRequiredKB) {
                u8 *msg;

                PLAY_SE(0x80000003);
                msg = (g_TkMenuSaveChoiceRow != 0) ? TkMenuSaveMes(0x202E) : TkMenuSaveMes(0x202B);
                TkMenuSetHelpRatioDiff2(-0x200);
                TkMenuOpenSubCmdWindow(msg, 0, 0);
                TkMenuSetHelpMessage(0);
                *state = 0x22;
                break;
            }
        } else {
            if (g_TkMenuSaveHasValidSlot == 0) {
                u8 *msg;

                PLAY_SE(0x80000003);
                msg = (g_TkMenuSaveChoiceRow != 0) ? TkMenuSaveMes(0x2031) : TkMenuSaveMes(0x2013);
                TkMenuOpenSubCmdWindow(msg, 0, 0);
                TkMenuSetHelpMessage(0);
                *state = 0x22;
                break;
            }
        }
        *state = 0x21;
        st = 0x21;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 0x22:
        MenuSaveLoad_ResetToggles();
        *state = 0x23;
        break;
    case 0x23:
        MenuSaveLoad_SyncToggle();
        if (g_TkMenuSaveChoiceEnabled[g_TkMenuSaveChoiceRow] == 0) {
            TOMenuCloseYesNoWindow();
            TkMenuSetHelpRatioDiff2(-0x200);
            *state = 0xD;
        } else if (g_TOMenuYesNoWindow->selectionStep != 0) {
            TOMenuCloseYesNoWindow();
            TkMenuSetHelpRatioDiff2(-0x200);
            *state = 7;
        }
        break;
    case 0x21: {
        Task *w;

        PLAY_SE(0x80000010);
        MenuSaveLoad_OpenWindow(t);
        w = g_TkMenuSaveFileWindow;
        w->selection = g_TkMenuSaveCursorSlot;
        w->firstRow = (u16)g_TkMenuSaveCursorSlot - (w->extent >> 1);
        if (w->firstRow >= (u16)w->itemCount - w->extent) {
            w->firstRow = (u16)w->itemCount - w->extent;
        }
        if (g_TkMenuSaveFileWindow->firstRow < 0) {
            g_TkMenuSaveFileWindow->firstRow = 0;
        }
        g_TkMenuSaveFileWindow->targetRow = g_TkMenuSaveFileWindow->firstRow;
        MenuSaveLoad_ResetToggles();
        *state = 0x25;
        break;
    }
    case 0x24:
        TkMenuMainClearSelectWindow(g_TkMenuSaveFileWindow);
        MenuSaveLoad_ResetToggles();
        if (g_TkMenuLoadMode != 0) {
            TkMenuSetHelpMessage(TkMenuSaveMes(0x2004));
        } else {
            TkMenuSetHelpMessage(TkMenuSaveMes(0x201F));
        }
        *state = 0x25;
    case 0x25:
        MenuSaveLoad_SyncToggle();
        if (g_TkMenuSaveChoiceEnabled[g_TkMenuSaveChoiceRow] == 0) {
            *state = 0xD;
        } else if (g_TkMenuSaveFileWindow->selectionStep > 0) {
            g_TkMenuSaveSelectedSlot = g_TkMenuSaveFileWindow->results[0];
            if (g_TkMenuLoadMode != 0) {
                *state = 0x27;
            } else {
                *state = 0x60;
            }
        } else if (g_TkMenuSaveFileWindow->selectionStep < 0) {
            TkMenuSaveLoadCloseWindow();
            TOSeqStopScene(1, g_MenuSaveSeqScene3);
            TOSeqStopScene(1, g_MenuSaveSeqScene33);
            TOSeqStopScene(1, g_MenuSaveSeqScene34);
            *state = 0x1C;
        }
        break;
    case 0x27:
        if (g_TkMenuSaveSlotStates[g_TkMenuSaveSelectedSlot] != 1 && g_TkMenuSaveSlotStates[g_TkMenuSaveSelectedSlot] != 2) {
            *state = 0x2B;
            st = 0x2B;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        {
            int need = g_TkMenuSaveRequiredKB - g_TkMenuSaveSlotUsedKB[g_TkMenuSaveSelectedSlot];

            if (g_TkMenuSaveSlotStates[g_TkMenuSaveSelectedSlot] == 2 && g_TkMenuMcFreeKB < need) {
                u8 *msg;

                PLAY_SE(0x80000003);
                msg = (g_TkMenuSaveChoiceRow != 0) ? TkMenuSaveMes(0x202E) : TkMenuSaveMes(0x202B);
                TkMenuOpenSubCmdWindow(msg, 0, 0);
                TkMenuSetHelpMessage(0);
                *state = 0x26;
            } else {
                u8 *message = TkMenuSaveMes(0x2005);
                u8 *yes = TkMenuSaveMes(0x2006);
                u8 *no = TkMenuSaveMes(0x2007);

                TkMenuOpenSubCmdWindow(message, yes, no);
                *state = 0x28;
            }
        }
        break;
    case 0x26:
        MenuSaveLoad_SyncToggle();
        if (g_TkMenuSaveChoiceEnabled[g_TkMenuSaveChoiceRow] == 0) {
            TOMenuCloseYesNoWindow();
            TkMenuSaveLoadCloseWindow();
            TkMenuSetHelpRatioDiff2(-0x200);
            TOSeqStopScene(1, g_MenuSaveSeqScene3);
            TOSeqStopScene(1, g_MenuSaveSeqScene33);
            TOSeqStopScene(1, g_MenuSaveSeqScene34);
            *state = 0xD;
        } else if (g_TOMenuYesNoWindow->selectionStep != 0) {
            TOMenuCloseYesNoWindow();
            *state = 0x29;
            st = 0x29;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 0x28:
        MenuSaveLoad_SyncToggle();
        if (g_TkMenuSaveChoiceEnabled[g_TkMenuSaveChoiceRow] == 0) {
            TOMenuCloseYesNoWindow();
            *state = 0xD;
        } else if (g_TOMenuYesNoWindow->selectionStep != 0) {
            if (g_TOMenuYesNoWindow->selection != 0 || g_TOMenuYesNoWindow->selectionStep < 0) {
                TOMenuCloseYesNoWindow();
                *state = 0x29;
                st = 0x29;
            } else {
                TOMenuCloseYesNoWindow();
                *state = 0x3F;
                st = 0x3F;
            }
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 0x29:
        *state = 0x2A;
    case 0x2A:
        *state = 0x24;
        break;
    case 0x2B:
        *state = 0x2C;
    case 0x2C:
        if (MenuSaveLoad_FinishSyncToggle() != 0) {
            *state = 0x2D;
            st = 0x2D;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 0x2D: {
        int r = TkMcGetInfo(g_TkMenuSaveChoiceRow, &g_TkMenuMcCardType, 0, &g_TkMenuMcFormatState);

        if (r == 0) {
            *state = 0x2E;
        }
        if (r < 0) {
            *state = 0x5E;
        }
        break;
    }
    case 0x2E: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res != 0 || g_TkMenuMcCardType != 2) {
                *state = 0x5E;
            }
            if (g_TkMenuMcFormatState != 0) {
                *state = 0x3F;
            } else {
                *state = 0x2F;
                st = 0x2F;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
        }
        if (r < 0) {
            *state = 0x5E;
        }
        break;
    }
    case 0x2F: {
        int r = TkMcGetInfo(g_TkMenuSaveChoiceRow, &g_TkMenuMcCardType, 0, &g_TkMenuMcFormatState);

        if (r == 0) {
            *state = 0x30;
        }
        if (r < 0) {
            *state = 0x5E;
        }
        break;
    }
    case 0x30: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res != 0 || g_TkMenuMcCardType != 2) {
                *state = 0x5E;
            }
            if (g_TkMenuMcFormatState != 0) {
                *state = 0x3F;
            } else {
                *state = 0x31;
                st = 0x31;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
        }
        if (r < 0) {
            *state = 0x5E;
        }
        break;
    }
    case 0x31:
        *state = 0x32;
    case 0x32:
        if (MenuSaveLoad_FinishSyncToggle() != 0) {
            *state = 0x33;
            st = 0x33;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 0x33: {
        u8 *message = TkMenuSaveMes(g_TkMenuSaveChoiceRow + 0x200B);
        u8 *yes = TkMenuSaveMes(0x2006);
        u8 *no = TkMenuSaveMes(0x2007);

        TkMenuOpenSubCmdWindow(message, yes, no);
        *state = 0x34;
        break;
    }
    case 0x34:
        MenuSaveLoad_SyncToggle();
        if (g_TkMenuSaveChoiceEnabled[g_TkMenuSaveChoiceRow] == 0) {
            TOMenuCloseYesNoWindow();
            *state = 0xD;
        } else if (g_TOMenuYesNoWindow->selectionStep != 0) {
            if (g_TOMenuYesNoWindow->selection != 0 || g_TOMenuYesNoWindow->selectionStep < 0) {
                TOMenuCloseYesNoWindow();
                *state = 0x35;
                st = 0x35;
            } else {
                TOMenuCloseYesNoWindow();
                *state = 0x37;
                st = 0x37;
            }
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 0x35:
        *state = 0x36;
    case 0x36:
        *state = 0x24;
        break;
    case 0x37:
        *state = 0x38;
    case 0x38:
        if (MenuSaveLoad_FinishSyncToggle() != 0) {
            *state = 0x39;
            st = 0x39;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 0x39: {
        Task **subWindow = &g_TkMenuSaveSubCmdWindow;
        int r = TkMcFormat();

        TkMenuSetHelpMessage(TkMenuSaveMes(0x200D));
        *subWindow = MenuSubCmd_OpenC(TkMenuSaveMes(0x2010), 0, 0);
        if (r == 0) {
            *state = 0x3A;
        }
        break;
    }
    case 0x3A: {
        int res;

        if (MenuSave_McSync(1, 0, &res) == 1) {
            if (res != 0) {
                *state = 0x3D;
                st = 0x3D;
            } else {
                *state = 0x3B;
                st = 0x3B;
            }
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }
    case 0x3B:
        TOMenuCloseYesNoWindow();
        *state = 0x3C;
        st = 0x3C;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 0x3C:
        *state = 0x3F;
        st = 0x3F;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 0x3D:
        TOMenuCloseYesNoWindow();
        TkMenuOpenSubCmdWindow(TkMenuSaveMes(0x200F), 0, 0);
        TkMenuSaveLoadCloseWindow();
        TkMenuSetHelpMessage(0);
        TOSeqStopScene(1, g_MenuSaveSeqScene3);
        TOSeqStopScene(1, g_MenuSaveSeqScene33);
        TOSeqStopScene(1, g_MenuSaveSeqScene34);
        *state = 0x3E;
        break;
    case 0x3F: {
        Task **subWindow = &g_TkMenuSaveSubCmdWindow;

        TkMenuSetHelpMessage(TkMenuSaveMes(0x2009));
        *subWindow = MenuSubCmd_OpenC(TkMenuSaveMes(0x2010), 0, 0);
        MenuSaveLoad_FinishSyncToggle();
        *state = 0x40;
        break;
    }
    case 0x40:
        if (MenuSaveLoad_FinishSyncToggle() != 0) {
            *state = 0x41;
            st = 0x41;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 0x41: {
        char buf[0x80];
        int r;

        MenuSave_PathDir(buf, g_TkMenuSaveSelectedSlot);
        r = TkMcGetDir(buf, 0, 1, &g_TkMenuMcDirInfo);
        if (r == 0) {
            *state = 0x42;
            st = 0x42;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = 0x5E;
        }
        break;
    }
    case 0x42: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res > 0) {
                *state = 0x45;
                st = 0x45;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            if (res == -4 || res == 0) {
                *state = 0x43;
                st = 0x43;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            *state = 0x5E;
        }
        if (r < 0) {
            *state = 0x5E;
        }
        break;
    }
    case 0x43: {
        char buf[0x80];
        int r;

        MenuSave_PathDir(buf, g_TkMenuSaveSelectedSlot);
        r = TkMcMkdir(buf);
        if (r == 0) {
            *state = 0x44;
            st = 0x44;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = 0x5E;
        }
        break;
    }
    case 0x44: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res == -4 || res == 0) {
                *state = 0x45;
                st = 0x45;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            *state = 0x5E;
        }
        if (r < 0) {
            *state = 0x5E;
        }
        break;
    }
    case 0x45: {
        char buf[0x80];
        int r;

        MenuSave_PathIcon(buf, g_TkMenuSaveSelectedSlot);
        r = TkMcGetDir(buf, 0, 1, &g_TkMenuMcDirInfo);
        if (r == 0) {
            *state = 0x46;
            st = 0x46;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = 0x5E;
        }
        break;
    }
    case 0x46: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res > 0) {
                if ((g_TkMenuMcDirInfo.size + 0x3FF) / 1024 == (g_TkMenuSaveIconSize + 0x3FF) / 1024) {
                    *state = 0x4D;
                    st = 0x4D;
                } else {
                    *state = 0x47;
                    st = 0x47;
                }
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            if (res == -4 || res == 0) {
                *state = 0x47;
                st = 0x47;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            *state = 0x5E;
        }
        if (r < 0) {
            *state = 0x5E;
        }
        break;
    }
    case 0x47: {
        char buf[0x80];
        int r;

        MenuSave_PathIcon(buf, g_TkMenuSaveSelectedSlot);
        r = TkMcOpen(buf, 0x202);
        if (r == 0) {
            *state = 0x48;
            st = 0x48;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = 0x5E;
        }
        break;
    }
    case 0x48: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res >= 0) {
                g_TkMenuMcFileHandle = res;
                *state = 0x49;
                st = 0x49;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            *state = 0x5E;
        }
        if (r < 0) {
            *state = 0x5E;
        }
        break;
    }
    case 0x49: {
        int sz = g_TkMenuSaveIconSize;
        int r = MenuSave_McWrite(g_TkMenuMcFileHandle, MENU_SAVE_ICON, sz);

        if (r == 0) {
            *state = 0x4A;
            st = 0x4A;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = 0x5E;
        }
        break;
    }
    case 0x4A: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res >= 0) {
                *state = 0x4B;
                st = 0x4B;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            break;
        }
        if (r < 0) {
            *state = 0x5E;
        }
        break;
    }
    case 0x4B: {
        int r = TkMcClose(g_TkMenuMcFileHandle);

        if (r == 0) {
            *state = 0x4C;
            st = 0x4C;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = 0x5E;
        }
        break;
    }
    case 0x4C: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res >= 0) {
                *state = 0x4D;
                st = 0x4D;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            *state = 0x5E;
        }
        if (r < 0) {
            *state = 0x5E;
        }
        break;
    }
    case 0x4D: {
        char buf[0x80];
        int r;

        MenuSave_PathIconSys(buf, g_TkMenuSaveSelectedSlot);
        r = TkMcOpen(buf, 0x202);
        if (r == 0) {
            *state = 0x4E;
            st = 0x4E;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = 0x5E;
        }
        break;
    }
    case 0x4E: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res >= 0) {
                g_TkMenuMcFileHandle = res;
                *state = 0x4F;
                st = 0x4F;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            *state = 0x5E;
        }
        if (r < 0) {
            *state = 0x5E;
        }
        break;
    }
    case 0x4F: {
        int area = AtelGetPlaceId();
        SaveData *save = TkGetSaveEventAddress();
        int secs = MenuSave_PackSave(MENU_SAVE_FILE, save, g_TkMenuSaveSelectedSlot);
        int r;

        MenuSave_BuildIconSys(g_TkMenuSaveSelectedSlot, secs, area);
        r = MenuSave_McWrite(g_TkMenuMcFileHandle, MENU_SAVE_ICON_SYS, sizeof(McIconSys));
        if (r == 0) {
            *state = 0x50;
            st = 0x50;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = 0x5E;
        }
        break;
    }
    case 0x50: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res >= 0) {
                *state = 0x51;
                st = 0x51;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            break;
        }
        if (r < 0) {
            *state = 0x5E;
        }
        break;
    }
    case 0x51: {
        int r = TkMcClose(g_TkMenuMcFileHandle);

        if (r == 0) {
            *state = 0x52;
            st = 0x52;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = 0x5E;
        }
        break;
    }
    case 0x52: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res >= 0) {
                *state = 0x53;
                st = 0x53;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            *state = 0x5E;
        }
        if (r < 0) {
            *state = 0x5E;
        }
        break;
    }
    case 0x53: {
        char buf[0x80];
        int r;

        MenuSave_PathData(buf, g_TkMenuSaveSelectedSlot);
        r = TkMcOpen(buf, 0x202);
        if (r == 0) {
            *state = 0x54;
            st = 0x54;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = 0x5E;
        }
        break;
    }
    case 0x54: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res >= 0) {
                g_TkMenuMcFileHandle = res;
                *state = 0x55;
                st = 0x55;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            *state = 0x5E;
        }
        if (r < 0) {
            *state = 0x5E;
        }
        break;
    }
    case 0x55: {
        int r = MenuSave_McWrite(g_TkMenuMcFileHandle, MENU_SAVE_FILE, sizeof(SaveFile));

        if (r == 0) {
            *state = 0x56;
            st = 0x56;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = 0x5E;
        }
        break;
    }
    case 0x56: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res >= 0) {
                *state = 0x57;
                st = 0x57;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            break;
        }
        if (r < 0) {
            *state = 0x5E;
        }
        break;
    }
    case 0x57: {
        int r = TkMcClose(g_TkMenuMcFileHandle);

        if (r == 0) {
            *state = 0x58;
            st = 0x58;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = 0x5E;
        }
        break;
    }
    case 0x58: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res >= 0) {
                *state = 0x59;
                st = 0x59;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            *state = 0x5E;
        }
        if (r < 0) {
            *state = 0x5E;
        }
        break;
    }
    case 0x59:
        *state = 0x5A;
        break;
    case 0x5A:
        if (TkMcGetInfo(g_TkMenuSaveChoiceRow, 0, &g_TkMenuMcFreeKB, 0) == 0) {
            *state = 0x5B;
            st = 0x5B;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 0x5B: {
        int res;

        if (MenuSave_McSync(1, 0, &res) == 1) {
            if (res == 0) {
                *state = 0x5C;
            } else if (res != -2) {
                *state = 0x5E;
            } else {
                g_TkMenuMcFreeKB = 0x2000;
                *state = 0x5E;
            }
            MenuSaveLoad_MarkSlots(g_TkMenuMcFreeKB, g_TkMenuSaveRequiredKB);
        }
        break;
    }
    case 0x5C:
        TOMenuCloseYesNoWindow();
        memcpy(TkMenuGetSaveFileInfo(g_TkMenuSaveSelectedSlot), MENU_SAVE_FILE, sizeof(SaveSummary));
        g_TkMenuSaveSlotStates[g_TkMenuSaveSelectedSlot] = 1;
        g_TkMenuSaveLoadDoneFlag = 1;
        TkMcSetLoadFilePos(g_TkMenuSaveChoiceRow, g_TkMenuSaveSelectedSlot);
        PLAY_SE(0x8000002B);
        *state = 0x5D;
    case 0x5D:
        MenuSaveLoad_MarkSlots(g_TkMenuMcFreeKB, g_TkMenuSaveRequiredKB);
        *state = 0x24;
        break;
    case 0x5E:
        TOMenuCloseYesNoWindow();
        TkMenuOpenSubCmdWindow(TkMenuSaveMes(0x2015), 0, 0);
        TkMenuSaveLoadCloseWindow();
        TOSeqStopScene(1, g_MenuSaveSeqScene3);
        TOSeqStopScene(1, g_MenuSaveSeqScene33);
        TOSeqStopScene(1, g_MenuSaveSeqScene34);
        TkMenuSetHelpMessage(0);
        *state = 0x5F;
        break;
    case 0x60:
        *state = 0x61;
    case 0x61:
        if (MenuSaveLoad_FinishSyncToggle() != 0) {
            *state = 0x62;
        }
        break;
    case 0x62: {
        Task **subWindow = &g_TkMenuSaveSubCmdWindow;
        char buf[0x80];
        int r;

        TkMenuSetHelpMessage(TkMenuSaveMes(0x2008));
        *subWindow = MenuSubCmd_OpenC(TkMenuSaveMes(0x2010), 0, 0);
        MenuSave_PathData(buf, g_TkMenuSaveSelectedSlot);
        r = TkMcOpen(buf, 1);
        if (r == 0) {
            *state = 0x63;
            st = 0x63;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = 0x6A;
        }
        break;
    }
    case 0x63: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res >= 0) {
                g_TkMenuMcFileHandle = res;
                *state = 0x64;
                st = 0x64;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            *state = 0x6A;
        }
        if (r < 0) {
            *state = 0x6A;
        }
        break;
    }
    case 0x64: {
        int r = TkMcRead(g_TkMenuMcFileHandle, MENU_SAVE_FILE, sizeof(SaveFile));

        if (r == 0) {
            *state = 0x65;
            st = 0x65;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = 0x6A;
        }
        break;
    }
    case 0x65: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res >= 0) {
                *state = 0x66;
                st = 0x66;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            break;
        }
        if (r < 0) {
            *state = 0x6A;
        }
        break;
    }
    case 0x66: {
        int r = TkMcClose(g_TkMenuMcFileHandle);

        if (r == 0) {
            *state = 0x67;
            st = 0x67;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (r < 0) {
            *state = 0x6A;
        }
        break;
    }
    case 0x67: {
        int res;
        int r = MenuSave_McSync(1, 0, &res);

        if (r == 1) {
            if (res >= 0) {
                *state = 0x68;
                st = 0x68;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            *state = 0x6A;
        }
        if (r < 0) {
            *state = 0x6A;
        }
        break;
    }
    case 0x68: {
        SaveData *body = &MENU_SAVE_FILE->body;
        SaveSummary *rec = TkMenuGetSaveFileInfo(g_TkMenuSaveSelectedSlot);

        if (rec->checksum != 0) {
            u16 crc = body->checksum;

            body->checksum = 0;
            if (rec->checksum != (u16)TkCalcCrc16(sizeof(*body), body) || rec->checksum != crc) {
                *state = 0x6B;
                break;
            }
        } else {
            if ((u16)body->checksum != 0) {
                *state = 0x6B;
                break;
            }
        }
        PLAY_SE(0x8000006A);
        g_TkMenuSaveLoadDoneFlag = 1;
        TkMcSetLoadFilePos(g_TkMenuSaveChoiceRow, g_TkMenuSaveSelectedSlot);
        TkMenuSaveLoadCloseWindow();
        TOMenuCloseYesNoWindow();
        TkMenuCopyLoadedSave(TkGetSaveEventAddress(), MENU_SAVE_FILE);
        TkMenuSetHelpMessage(TkMenuSaveMes(0x2008));
        TkRefreshSoundMode();
        TkRefreshHDD();
        TOSeqStopScene(1, g_MenuSaveSeqScene3);
        TOSeqStopScene(1, g_MenuSaveSeqScene33);
        TOSeqStopScene(1, g_MenuSaveSeqScene34);
        TkMenuUpdateAllPara();
        *state = 0x69;
        break;
    }
    case 0x69:
        g_TkMenuSaveLoadLangSwapPending = 1;
        *state = 0x6D;
        break;
    case 0x6A:
        TOMenuCloseYesNoWindow();
        TkMenuOpenSubCmdWindow(TkMenuSaveMes(0x2016), 0, 0);
        TkMenuSaveLoadCloseWindow();
        TOSeqStopScene(1, g_MenuSaveSeqScene3);
        TOSeqStopScene(1, g_MenuSaveSeqScene33);
        TOSeqStopScene(1, g_MenuSaveSeqScene34);
        TkMenuSetHelpMessage(0);
        PLAY_SE(0x80000003);
        *state = 0x6C;
        break;
    case 0x6B:
        TOMenuCloseYesNoWindow();
        TkMenuOpenSubCmdWindow(TkMenuSaveMes(0x201D), 0, 0);
        TkMenuSaveLoadCloseWindow();
        TOSeqStopScene(1, g_MenuSaveSeqScene3);
        TOSeqStopScene(1, g_MenuSaveSeqScene33);
        TOSeqStopScene(1, g_MenuSaveSeqScene34);
        TkMenuSetHelpMessage(0);
        PLAY_SE(0x80000003);
        *state = 0x6C;
        break;
    case 0x3E:
    case 0x5F:
    case 0x6C:
        if (g_TOMenuYesNoWindow->selectionStep != 0) {
            TOMenuCloseYesNoWindow();
            *state = 7;
        }
        break;
    case 0x6D:
        TOMenuHelpSetExtMode(0, g_TkMenuSaveLoadDoneFlag);
        if ((TkMn2GetMenuMode() & 0xFFFF0000) != 0) {
            TkMn2SetMainFrameRatioDiff(0x10);
        }
        *state = 0x6E;
    case 0x6E:
        if ((TkMn2GetMenuMode() & 0xFFFF0000) != 0) {
            if (TkMn2GetMainFrameRatio() < 0x80) {
                break;
            }
            *state = 0x6F;
            break;
        }
        *state = 0x6F;
    case 0x6F:
        if (TOGetFFXLangSwapFlag() == 1 && g_TkMenuSaveLoadLangSwapPending == 1) {
            TOSwapInternationalEnvInit(MsGetSaveConfigEnglish());
            *state = 0x70;
        } else {
            *state = 0x71;
        }
        break;
    case 0x70:
        if (TOSwapInternationalEnvExecNonBlock() == 1) {
            g_TkMenuSaveLoadLangSwapPending = 0;
            *state = 0x71;
        }
        break;
    case 0x71: {
        int _pad;
        __asm__("" : : "m"(_pad)); /* DEBT(FAKE): preserve the unused stack slot during menu teardown. */
        TkMenuSaveLoadCloseWindow2();
        if (g_TkMenuLoadMode != 0) {
            TkMenuMainSleepMenu(0xF);
            TkMenuMainActiveMenu(1, 0);
        } else {
            TkMenuMainSleepMenu(0x10);
        }
        break;
    }
    case 2:
        break;
    }
}


void MenuSaveLoad_DrawNop(void) {
}

void TkMenuSetSaveRequiredKB(void) {
    g_TkMenuSaveRequiredKB = TkCdSizeKBCached();
}

void MenuSave_RegistNop(void) {
}

void TOLoadMenuOpen(Task *t)
{
    int i;

    g_TkMenuSaveLoadDoneFlag = 0;
    TkMcSetDebugLock(1);
    D_0069A640 = 0;
    {
        s32 *step = &t->control.step;
        *step = 0;
    }
    for (i = 0; i < 2; i++) {
        g_TkMenuSaveChoiceEnabled[i] = 0;
    }
    MenuSaveLoad_ResetToggles();
    g_TkMenuLoadMode = 1;
    TkMenuSetScreenX2Flag(0);
    TkMn2SetMainFrameRatioDiff(-0x10);
}

void TOSaveMenuOpen(Task *t)
{
    int i;

    g_TkMenuSaveLoadDoneFlag = 0;
    TkMcSetDebugLock(1);
    D_0069A640 = 0;
    {
        s32 *step = &t->control.step;
        *step = 0;
    }
    for (i = 0; i < 2; i++) {
        g_TkMenuSaveChoiceEnabled[i] = 0;
    }
    MenuSaveLoad_ResetToggles();
    g_TkMenuLoadMode = 0;
    TkMenuSetScreenX2Flag(0);
    TkMn2SetMainFrameRatioDiff(-0x10);
}

void MenuSaveLoad_SleepNop(void) {
}

void MenuSaveLoad_ClearDebugLock(void) { TkMcSetDebugLock(0); }

void TkMenuClearLoadFilePos(int port) { TkMcSetLoadFilePos(port, -1); }

void TkMenuClearLoadFilePosAll(void) {
    TkMenuClearLoadFilePos(0);
    TkMenuClearLoadFilePos(1);
}

void func_002413C8(void) {
}

void TOMenuMakeSaveFileName(void)
{
    switch (TOGetFFXLang()) {
    case 0:
        strcpy(g_MenuSaveFilePath, g_MenuSaveProductSlps25088);
        break;
    case 1:
        strcpy(g_MenuSaveFilePath, g_MenuSaveProductSlus20312);
        break;
    case 2:
        strcpy(g_MenuSaveFilePath, g_MenuSaveProductSces50490);
        break;
    case 3:
        strcpy(g_MenuSaveFilePath, g_MenuSaveProductSces50492);
        break;
    case 4:
        strcpy(g_MenuSaveFilePath, g_MenuSaveProductSces50491);
        break;
    case 5:
        strcpy(g_MenuSaveFilePath, g_MenuSaveProductSces50493);
        break;
    case 6:
        strcpy(g_MenuSaveFilePath, g_MenuSaveProductSces50494);
        break;
    case 16:
        strcpy(g_MenuSaveFilePath, g_MenuSaveProductSlps25088);
        break;
    case 17:
        strcpy(g_MenuSaveFilePath, g_MenuSaveProductSlpm65115);
        break;
    case 18:
        strcpy(g_MenuSaveFilePath, g_MenuSaveProductTestKr);
        break;
    }
    strcat(g_MenuSaveFilePath, g_MenuSaveFileSuffixFmt);
    g_TkMenuSaveLoadLangSwapPending = 0;
}
