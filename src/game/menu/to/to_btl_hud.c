/* tu_243 0x218a78-0x21d048: low; ~TOBtlDrawInfoWin (config/tu_map.tsv) */
/* The information and Overdrive windows of the battle screen, updated and drawn every frame by the battle window code
 * in to_btl_menu.c. They are the target info window with its scrolling text, the Libra window, the limit timer, and the
 * button, timing and stick input for the Overdrives of Auron, Tidus and Lulu, whose result goes to the battle code.
 * The Wakka window is driven by overlay 09609. The end draws HP, MP and Overdrive of the party. */
#include "common.h"
#include "ffx/menu_work_addr.h"
#include "ffx/menu_vram.h"
#include "ffx/battle_menu_ext.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_sound.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_panel.h"
#include "ffx/text.h"
#include "ffx/menu_track.h"
#include "ffx/globals.h"
#include "ffx/gs_psm.h"
#include "ffx/op_pad.h"
#include "ffx/menu_screens.h"
#include "ffx/btl_menu_window.h"

void TOMkpBtlRatioNumber(float value, int x, int y, u32 color);
void TOBtlSetInfoWinMes(int chr);

extern u16 g_TOBtlInfoWinMesLastTarget;

extern char g_TOBtlValueSlashStr[];
void TOBtlDrawGradientBarThreePart(int x, int y, int w, int h, int bar);
void TOBtlDrawInfoWinElementLamp(int chr, int kind, int x, int y);
void TOBtlDrawInfoWinStatus(int unusedChr, int x, int y);

/* The four elemental rows index both the lamp shapes and the gradients. */
enum {
    INFO_WEAK = 0, INFO_ABSORB, INFO_IMMUNE, INFO_HALF, INFO_ELEMENT_ROWS,
    INFO_STATUS_BAR = 5, INFO_DIVIDER = 6
};
enum {
    INFO_WIDTH = 169, INFO_HP_HEIGHT = 22,
    INFO_ROW_HEIGHT = 16, INFO_ROW_WIDTH = INFO_WIDTH - 6,
    INFO_BAR_END_WIDTH = 40,
    INFO_STATUS_DELAY = 20,
    INFO_SHORT_TEXT = 1, INFO_DETAIL_TEXT = 2,
    INFO_POPUPS = 4, INFO_SCROLL_GAP = 20, INFO_SCROLL_STEP = 2
};

/* A scrolling copy starts the next one before leaving the left edge. */
enum { POPUP_UNUSED = 0, POPUP_SCROLLING = 2, POPUP_TRAILING = 3, POPUP_STATIC = 8 };

void TOBtlDrawInfoWin(int chr, int x, int y)
{
    s16 h;
    s16 rowY;
    s16 rowX;
    int hpY;
    int weak;
    int absorbed;
    int immune;
    int halved;

    if (g_TOBtlInfoWinOpen != 0) {
        weak = TOBtlElementLampFlags(chr, INFO_WEAK);
        absorbed = TOBtlElementLampFlags(chr, INFO_ABSORB);
        immune = TOBtlElementLampFlags(chr, INFO_IMMUNE);
        halved = TOBtlElementLampFlags(chr, INFO_HALF);
        h = INFO_HP_HEIGHT;
        if (weak != 0) {
            h = INFO_HP_HEIGHT + INFO_ROW_HEIGHT;
        }
        if (absorbed != 0) {
            h += INFO_ROW_HEIGHT;
        }
        if (immune != 0) {
            h += INFO_ROW_HEIGHT;
        }
        if (halved != 0) {
            h += INFO_ROW_HEIGHT;
        }
        if (TO_USE_JAPANESE_FONT()) {
            if (g_TOBtlInfoWinParam.statusCount > 0) {
                h += INFO_ROW_HEIGHT + 2;
            }
        } else {
            if (g_TOBtlInfoWinParam.statusCount > 0) {
                h += 24;
            }
        }
        TODrawScissorXYWH(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
        TOMkpBtlWindowFrame(x, y, INFO_WIDTH, h);
        TOMkpShapeXY(0x1AA, x + 0x24, y);
        rowY = y + 3;
        rowX = x + 3;
        hpY = rowY + 2;
        TOMkpShapeXY(MENU_SHAPE_A2(MENU_SHAPE_HP), rowX + 2, hpY);
        TOMkpValueFont3d80(MsGetRamChrHP(chr), rowX + 0x54, hpY, 0);
        TOMkpFont3d80String(g_TOBtlValueSlashStr, rowX + 0x5A, hpY);
        TOMkpValueFont3d80(MsGetRamChrHPmax(chr), rowX + 0xA0, hpY, 0);
        rowY += INFO_ROW_HEIGHT;
        if (weak != 0) {
            TOBtlDrawGradientBarThreePart(rowX, rowY, INFO_ROW_WIDTH, INFO_ROW_HEIGHT, INFO_WEAK);
            TOBtlDrawGradientBarThreePart(rowX, rowY, INFO_ROW_WIDTH, 1, INFO_DIVIDER);
            TOBtlDrawInfoWinElementLamp(chr, INFO_WEAK, rowX, rowY);
            rowY += INFO_ROW_HEIGHT;
        }
        if (absorbed != 0) {
            TOBtlDrawGradientBarThreePart(rowX, rowY, INFO_ROW_WIDTH, INFO_ROW_HEIGHT, INFO_ABSORB);
            TOBtlDrawGradientBarThreePart(rowX, rowY, INFO_ROW_WIDTH, 1, INFO_DIVIDER);
            TOBtlDrawInfoWinElementLamp(chr, INFO_ABSORB, rowX, rowY);
            rowY += INFO_ROW_HEIGHT;
        }
        if (immune != 0) {
            TOBtlDrawGradientBarThreePart(rowX, rowY, INFO_ROW_WIDTH, INFO_ROW_HEIGHT, INFO_IMMUNE);
            TOBtlDrawGradientBarThreePart(rowX, rowY, INFO_ROW_WIDTH, 1, INFO_DIVIDER);
            TOBtlDrawInfoWinElementLamp(chr, INFO_IMMUNE, rowX, rowY);
            rowY += INFO_ROW_HEIGHT;
        }
        if (halved != 0) {
            TOBtlDrawGradientBarThreePart(rowX, rowY, INFO_ROW_WIDTH, INFO_ROW_HEIGHT, INFO_HALF);
            TOBtlDrawGradientBarThreePart(rowX, rowY, INFO_ROW_WIDTH, 1, INFO_DIVIDER);
            TOBtlDrawInfoWinElementLamp(chr, INFO_HALF, rowX, rowY);
            rowY += INFO_ROW_HEIGHT;
        }
        if (g_TOBtlInfoWinParam.statusCount > 0) {
            rowY += 2;
            if (TO_USE_JAPANESE_FONT()) {
                TOBtlDrawGradientBarThreePart(rowX, rowY, INFO_ROW_WIDTH, INFO_ROW_HEIGHT, INFO_STATUS_BAR);
            } else {
                TOBtlDrawGradientBarThreePart(rowX, rowY, INFO_ROW_WIDTH, 22, INFO_STATUS_BAR);
            }
            TOBtlDrawInfoWinStatus(chr, rowX, rowY + 2);
            rowY += INFO_ROW_HEIGHT; /* Without the last advance EE turns the call into a jump. */
        }
    }
}

void TOBtlInitInfoWinMes(void)
{
    int i;

    g_TOBtlInfoWinMesOpen = 0;
    g_TOBtlInfoWinMesLastTarget = BTL_NO_ACTOR;
    g_TOBtlInfoWinMesOriginX = g_TOBtlHelpMesWH[0] + 80;
    g_TOBtlInfoWinMesOriginY = 12;
    g_TOBtlInfoWinMesScissorX1 = g_TOBtlHelpMesWH[0] + 80;
    g_TOBtlInfoWinMesScissorY1 = 12;
    g_TOBtlInfoWinMesScissorX2 = 430;
    g_TOBtlInfoWinMesScissorY2 = 36;
    g_TOBtlInfoWinMesCount = 0;
    for (i = 0; i < INFO_POPUPS; i++) {
        g_TOBtlInfoWinMesPopups[i].state = POPUP_UNUSED;
        g_TOBtlInfoWinMesPopups[i].originX = g_TOBtlInfoWinMesOriginX;
        g_TOBtlInfoWinMesPopups[i].originY = g_TOBtlInfoWinMesOriginY;
        g_TOBtlInfoWinMesPopups[i].windowWidth = g_TOBtlInfoWinMesScissorX2 - g_TOBtlInfoWinMesScissorX1;
        g_TOBtlInfoWinMesPopups[i].x = g_TOBtlInfoWinMesScissorX1;
        g_TOBtlInfoWinMesPopups[i].y = g_TOBtlInfoWinMesScissorY1;
        g_TOBtlInfoWinMesPopups[i].textWidth = 0;
        g_TOBtlInfoWinMesPopups[i].text = 0;
    }
}

void TOBtlCtrlInfoWinMes(void)
{
    BattleMessagePopup popups[INFO_POPUPS];
    int i;
    int count;

    if (g_TOBtlMenuWindowStack[g_BtlActionDepth].isTarget != 1) {
        g_TOBtlInfoWinMesOpen = 0;
        return;
    }
    if (MsMenuCheckLook() == -1 && (u16)(toTarget.selectedId - BTL_MON_TOP) < BTL_MON_COUNT) {
        if (g_TOBtlInfoWinMesLastTarget != toTarget.selectedId) {
            TOBtlSetInfoWinMes(toTarget.selectedId);
            g_TOBtlInfoWinMesLastTarget = toTarget.selectedId;
        }
        g_TOBtlInfoWinMesOpen = 1;
    } else {
        g_TOBtlInfoWinMesOpen = 0;
    }
    if (MsMenuCheckChrLive(toTarget.selectedId) == 1 && (u16)(toTarget.selectedId - BTL_MON_TOP) < BTL_MON_COUNT) {
        if (g_TOBtlInfoWinMesLastTarget != toTarget.selectedId) {
            TOBtlSetInfoWinMes(toTarget.selectedId);
            g_TOBtlInfoWinMesLastTarget = toTarget.selectedId;
        }
        g_TOBtlInfoWinMesOpen = 1;
    }
    if (g_TOBtlInfoWinMesPopups[0].state == POPUP_STATIC) {
        return;
    }
    memset(popups, 0, sizeof(popups));
    for (i = 0; i < INFO_POPUPS; i++) {
        if (g_TOBtlInfoWinMesPopups[i].state != POPUP_UNUSED) {
            g_TOBtlInfoWinMesPopups[i].x -= INFO_SCROLL_STEP;
        }
    }
    for (i = 0; i < INFO_POPUPS - 1; i++) {
        if (g_TOBtlInfoWinMesPopups[i].state == POPUP_SCROLLING
            && g_TOBtlInfoWinMesPopups[i].x + g_TOBtlInfoWinMesPopups[i].textWidth < g_TOBtlInfoWinMesScissorX2 - INFO_SCROLL_GAP) {
            g_TOBtlInfoWinMesPopups[i + 1].state = POPUP_SCROLLING;
            g_TOBtlInfoWinMesPopups[i + 1].x = g_TOBtlInfoWinMesScissorX2;
            g_TOBtlInfoWinMesPopups[i + 1].text = g_TOBtlInfoWinMesPopups[i].text;
            g_TOBtlInfoWinMesPopups[i + 1].y = g_TOBtlInfoWinMesPopups[i].y;
            g_TOBtlInfoWinMesPopups[i + 1].textWidth = g_TOBtlInfoWinMesPopups[i].textWidth;
            g_TOBtlInfoWinMesPopups[i].state = POPUP_TRAILING;
        }
    }
    for (i = 0; i < INFO_POPUPS; i++) {
        if (g_TOBtlInfoWinMesPopups[i].state == POPUP_TRAILING
            && g_TOBtlInfoWinMesPopups[i].x + g_TOBtlInfoWinMesPopups[i].textWidth < g_TOBtlInfoWinMesScissorX1) {
            g_TOBtlInfoWinMesPopups[i].state = POPUP_UNUSED;
        }
    }
    count = 0;
    for (i = 0; i < INFO_POPUPS; i++) {
        if (g_TOBtlInfoWinMesPopups[i].state != POPUP_UNUSED) {
            popups[count] = g_TOBtlInfoWinMesPopups[i];
            count++;
        }
    }
    __builtin_memcpy(g_TOBtlInfoWinMesPopups, popups, sizeof(popups));
    g_TOBtlInfoWinMesCount = count;
}


void TOBtlDrawInfoWinMes(int unusedChr)
{
    int i;

    if (g_TOBtlInfoWinMesOpen != 0 && (MsGetSaveMenu()->options.flags >> 10) & 1) {
        TODrawScissorXY2(g_TOBtlInfoWinMesScissorX1, g_TOBtlInfoWinMesScissorY1, g_TOBtlInfoWinMesScissorX2, g_TOBtlInfoWinMesScissorY2);
        for (i = 0; i < INFO_POPUPS; i++) {
            if (g_TOBtlInfoWinMesPopups[i].state != POPUP_UNUSED) {
                TOMkpBaseMesFontPlain(g_TOBtlInfoWinMesPopups[i].text, g_TOBtlInfoWinMesPopups[i].x, g_TOBtlInfoWinMesPopups[i].y);
            }
        }
        TODrawScissorXYWH(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    }
}

void TOBtlSetInfoWinParam(int chr)
{
    s16 w;
    s16 h;
    int bits;
    int i;
    u8 *turns;
    u8 *text;

    memset(&g_TOBtlInfoWinParam, 0, sizeof(InfoWinParam));
    g_TOBtlInfoWinParam.character = chr;
    g_TOBtlInfoWinParam.framesLeft = INFO_STATUS_DELAY;
    g_TOBtlInfoWinParam.statusIndex = 0;
    g_TOBtlInfoWinParam.statusCount = 0;
    g_TOBtlInfoWinParam.hp = MsGetRamChrHP(chr);
    g_TOBtlInfoWinParam.maxHp = MsGetRamChrHPmax(chr);
    bits = MsMenuBitStatus(g_TOBtlInfoWinParam.character);
    for (i = 0; i < BTL_TIMED_FIRST; i++) {
        if ((bits >> i) & 1) {
            g_TOBtlInfoWinParam.statusText[g_TOBtlInfoWinParam.statusCount++] = i + BTL_STATUS_TEXT_FIRST;
        }
    }
    turns = MsMenuCountStatus(g_TOBtlInfoWinParam.character);
    for (i = 0; i < BTL_TIMED_COUNT; i++) {
        if (turns[i] != 0) {
            g_TOBtlInfoWinParam.statusText[g_TOBtlInfoWinParam.statusCount++] = i + BTL_STATUS_TEXT_TIMED;
        }
    }
    bits = MsMenuBitStatus2(g_TOBtlInfoWinParam.character);
    for (i = 0; i <= BTL_ST2_DOOM; i++) {
        if ((bits >> i) & 1) {
            g_TOBtlInfoWinParam.statusText[g_TOBtlInfoWinParam.statusCount++] = i + BTL_STATUS_TEXT_SECOND;
        }
    }
    text = MsGetMenuChrInfo(chr, INFO_SHORT_TEXT);
    _TOGetMessageWH(0, text, &w, &h, 0, 0);
    g_TOBtlInfoWinMesPopups[0].state = POPUP_SCROLLING;
    g_TOBtlInfoWinMesPopups[0].textWidth = w;
    g_TOBtlInfoWinMesPopups[0].text = text;
    g_TOBtlInfoWinMesCount = 1;
}

void TOBtlSetInfoWinMes(int chr)
{
    s16 size[2];
    u8 *text;

    TOBtlInitInfoWinMes();
    text = MsGetMenuChrInfo(chr, INFO_SHORT_TEXT);
    _TOGetMessageWH(0, text, &size[0], &size[1], 0, 0);
    if (size[0] < g_TOBtlInfoWinMesPopups[0].windowWidth) {
        g_TOBtlInfoWinMesPopups[0].state = POPUP_STATIC;
    } else {
        g_TOBtlInfoWinMesPopups[0].state = POPUP_SCROLLING;
    }
    g_TOBtlInfoWinMesCount = 1;
    g_TOBtlInfoWinMesPopups[0].x = g_TOBtlInfoWinMesOriginX;
    g_TOBtlInfoWinMesPopups[0].y = g_TOBtlInfoWinMesOriginY;
    g_TOBtlInfoWinMesPopups[0].textWidth = size[0];
    g_TOBtlInfoWinMesPopups[0].text = text;
}

int TOBtlElementLampFlags(int chr, int kind)
{
    int elements;

    switch (kind) {
    case INFO_WEAK:
        elements = MsMenuWeakElement(chr);
        break;
    case INFO_ABSORB:
        elements = MsMenuAbsElement(chr);
        break;
    case INFO_IMMUNE:
        elements = MsMenuInvElement(chr);
        break;
    case INFO_HALF:
        elements = MsMenuHalfElement(chr);
        break;
    }
    return elements;
}

void TOBtlDrawInfoWinElementLamp(int chr, int kind, int x, int y)
{
    /* Direct mask tests lose the EE shifts on the last three lamps. */
    enum { ICE_BIT = 1, THUNDER_BIT = 2, WATER_BIT = 3 };
    V4Rect4 icon = g_TOBtlElementLampIconShapeIds;
    V4Rect4 off = g_TOBtlElementLampOffShapeIds;
    u32 elements = TOBtlElementLampFlags(chr, kind);

    /* Each row starts with all four lamps on. Cover the missing elements
     * in sheet order, which differs from their bit order in the command. */
    TOMkpShapeXY(icon.v[kind], x + 24, y);
    if (!(elements & BTL_ELEM_FIRE)) {
        TOMkpShapeXY(off.v[0], x + 24, y);
    }
    if (!((elements >> THUNDER_BIT) & 1)) {
        TOMkpShapeXY(off.v[1], x + 24, y);
    }
    if (!((elements >> WATER_BIT) & 1)) {
        TOMkpShapeXY(off.v[2], x + 24, y);
    }
    if (!((elements >> ICE_BIT) & 1)) {
        TOMkpShapeXY(off.v[3], x + 24, y);
    }
}

void TOBtlDrawInfoWinStatus(int unusedChr, int x, int y)
{
    /* The EE reads a full word even when _TOGetMessageWH wrote only its
     * low half. TOTextWidth12Out uses the whole word for Japanese. */
    union { int word; s16 half; } size[2];
    u8 *text;

    if (--g_TOBtlInfoWinParam.framesLeft == -1) {
        g_TOBtlInfoWinParam.framesLeft = INFO_STATUS_DELAY;
        if (++g_TOBtlInfoWinParam.statusIndex == g_TOBtlInfoWinParam.statusCount) {
            g_TOBtlInfoWinParam.statusIndex = 0;
        }
    }
    text = MsMenuGetText(MENU_TEXT_MENU1, g_TOBtlInfoWinParam.statusText[g_TOBtlInfoWinParam.statusIndex], 1);
    if (TO_USE_JAPANESE_FONT()) {
        TOTextWidth12Out(text, &size[0].word);
        TOMkpStrFontMCode(text, x + (INFO_WIDTH - size[0].word) / 2, y);
    } else {
        _TOGetMessageWH(0, text, &size[0].half, &size[1].half, 0, 0);
        TOMkpBaseMesFontPlain(text, x + (INFO_WIDTH - size[0].word) / 2, y);
    }
}

typedef struct {
    u8 c[7][4][4];
} LibraBarPal;

extern LibraBarPal g_TOBtlThreePartBarPal;

void TOBtlDrawGradientBarThreePart(int x, int y, int w, int h, int bar)
{
    R4Quad quad;
    LibraBarPal palette = g_TOBtlThreePartBarPal;
    s16 middleW = w - 2 * INFO_BAR_END_WIDTH;
    int middleX;

    TOSetPolyG4A_XYWH(&quad, x, y, INFO_BAR_END_WIDTH, h);
    TOSetPolyG4A_RGBA(&quad, 0, palette.c[bar][0][0], palette.c[bar][0][1], palette.c[bar][0][2], palette.c[bar][0][3]);
    TOSetPolyG4A_RGBA(&quad, 1, palette.c[bar][1][0], palette.c[bar][1][1], palette.c[bar][1][2], palette.c[bar][1][3]);
    TOSetPolyG4A_RGBA(&quad, 2, palette.c[bar][0][0], palette.c[bar][0][1], palette.c[bar][0][2], palette.c[bar][0][3]);
    TOSetPolyG4A_RGBA(&quad, 3, palette.c[bar][1][0], palette.c[bar][1][1], palette.c[bar][1][2], palette.c[bar][1][3]);
    TODrawPolyG4A(&quad);

    middleX = x + INFO_BAR_END_WIDTH;
    TOSetPolyG4A_XYWH(&quad, middleX, y, middleW, h);
    TOSetPolyG4A_RGBA(&quad, 0, palette.c[bar][1][0], palette.c[bar][1][1], palette.c[bar][1][2], palette.c[bar][1][3]);
    TOSetPolyG4A_RGBA(&quad, 1, palette.c[bar][2][0], palette.c[bar][2][1], palette.c[bar][2][2], palette.c[bar][2][3]);
    TOSetPolyG4A_RGBA(&quad, 2, palette.c[bar][1][0], palette.c[bar][1][1], palette.c[bar][1][2], palette.c[bar][1][3]);
    TOSetPolyG4A_RGBA(&quad, 3, palette.c[bar][2][0], palette.c[bar][2][1], palette.c[bar][2][2], palette.c[bar][2][3]);
    TODrawPolyG4A(&quad);

    TOSetPolyG4A_XYWH(&quad, middleX + middleW, y, INFO_BAR_END_WIDTH, h);
    TOSetPolyG4A_RGBA(&quad, 0, palette.c[bar][2][0], palette.c[bar][2][1], palette.c[bar][2][2], palette.c[bar][2][3]);
    TOSetPolyG4A_RGBA(&quad, 1, palette.c[bar][3][0], palette.c[bar][3][1], palette.c[bar][3][2], palette.c[bar][3][3]);
    TOSetPolyG4A_RGBA(&quad, 2, palette.c[bar][2][0], palette.c[bar][2][1], palette.c[bar][2][2], palette.c[bar][2][3]);
    TOSetPolyG4A_RGBA(&quad, 3, palette.c[bar][3][0], palette.c[bar][3][1], palette.c[bar][3][2], palette.c[bar][3][3]);
    TODrawPolyG4A(&quad);
}

/* The Scan overlay waits for LIBRA_CONFIRMED, then requests closure
 * through TOBtlLibraSetState6. The panel stays visible in between. */
enum {
    LIBRA_IDLE, LIBRA_OPEN, LIBRA_OPENING, LIBRA_SHOW, LIBRA_WAIT_INPUT,
    LIBRA_CONFIRMED, LIBRA_CLOSE, LIBRA_STOP_SCENE, LIBRA_RESET
};

void TOBtlSetLibraWindowParam(int chr)
{
    int i;
    u8 *resist;
    u16 flags;

    g_TOBtlLibraState.info.framesLeft = INFO_STATUS_DELAY;
    g_TOBtlLibraState.info.character = chr;
    g_TOBtlLibraState.info.statusIndex = 0;
    g_TOBtlLibraState.info.statusCount = 0;
    g_TOBtlLibraState.info.hp = MsGetRamChrHP(chr);
    g_TOBtlLibraState.info.maxHp = MsGetRamChrHPmax(chr);
    resist = MsMenuDefBitStatus(chr);
    for (i = 0; i < BTL_TIMED_FIRST; i++) {
        if (i == BTL_ST_THREATEN) {
            if (resist[BTL_ST_THREATEN] == 0) {
                g_TOBtlLibraState.info.statusText[g_TOBtlLibraState.info.statusCount++] = BTL_STATUS_TEXT_FIRST + BTL_ST_THREATEN;
            }
        } else {
            if (resist[i] == 0xFF) {
                g_TOBtlLibraState.info.statusText[g_TOBtlLibraState.info.statusCount++] = i + BTL_STATUS_TEXT_FIRST;
            }
        }
    }
    resist = MsMenuDefCountStatus(chr);
    for (i = 0; i < BTL_TIMED_COUNT; i++) {
        if (resist[i] == 0xFF) {
            g_TOBtlLibraState.info.statusText[g_TOBtlLibraState.info.statusCount++] = i + BTL_STATUS_TEXT_TIMED;
        }
    }
    flags = MsMenuDefBitStatus2(chr);
    for (i = 0; i <= BTL_ST2_DOOM; i++) {
        if (i != BTL_ST2_AUTO_LIFE && ((flags >> i) & 1)) {
            g_TOBtlLibraState.info.statusText[g_TOBtlLibraState.info.statusCount++] = i + BTL_STATUS_TEXT_SECOND;
        }
    }
}

s16 TOBtlLibraGetState(void)
{
    return g_TOBtlLibraState.phase;
}

extern char g_TOBtlLibraSeqDum28[];
extern char g_TOBtlLibraSeqDum29[];
extern char g_TOBtlLibraSeqDumm2[];
extern char g_TOBtlLibraSeqDum37[];
extern char g_TOBtlLibraSeqDumm37[];
extern char g_TOBtlLibraSeqDum38[];
extern char g_TOBtlLibraSeqDumm38[];
extern char g_TOBtlLibraSeqDumm3[];
extern char g_TOBtlLibraSeqDumm1[];
extern char g_TOBtlLibraSeqDum39[];
extern char g_TOBtlLibraSeqDum30[];
/* Width is the halfword between Y and height. EE relocates it as Y+2. */
extern s16 g_TOBtlLibraWinRectW __asm__("g_TOBtlLibraWinRectY+2");
extern s16 g_TOBtlLibraWinRectH;
extern s16 g_TOBtlLibraNameRectX;
extern s16 g_TOBtlLibraNameRectY;
extern s16 g_TOBtlLibraNameRectW;
extern s16 g_TOBtlLibraNameRectH;
extern s16 g_TOBtlLibraHpX;
extern s16 g_TOBtlLibraHpY;
extern s16 g_TOBtlLibraShape1F8X;
extern s16 g_TOBtlLibraShape1F8Y;
extern s16 g_TOBtlLibraStrValueX;
extern s16 g_TOBtlLibraStrValueY;
extern s16 g_TOBtlLibraShape1F9X;
extern s16 g_TOBtlLibraShape1F9Y;
extern s16 g_TOBtlLibraMagValueX;
extern s16 g_TOBtlLibraMagValueY;
extern s16 g_TOBtlLibraElementX;
extern s16 g_TOBtlLibraElementY;
extern s16 g_TOBtlLibraShape1FAX;
extern s16 g_TOBtlLibraShape1FAY;
extern s16 g_TOBtlLibraTextRectX;
extern s16 g_TOBtlLibraTextRectY;
extern s16 g_TOBtlLibraTextRectW;
extern s16 g_TOBtlLibraTextRectH;
extern s16 g_TOBtlLibraRightRectX;
extern s16 g_TOBtlLibraRightRectY;
extern s16 g_TOBtlLibraRightRectW;

void TOBtlInitLibraWindow(void)
{
    TOSeqGetRect(TO_SEQ_BATTLE, g_TOBtlLibraSeqDum28, &g_TOBtlLibraWinRectX, &g_TOBtlLibraWinRectY, &g_TOBtlLibraWinRectW, &g_TOBtlLibraWinRectH);
    TOSeqGetRect(TO_SEQ_BATTLE, g_TOBtlLibraSeqDum29, &g_TOBtlLibraNameRectX, &g_TOBtlLibraNameRectY, &g_TOBtlLibraNameRectW, &g_TOBtlLibraNameRectH);
    TOSeqGetPoint(TO_SEQ_BATTLE, g_TOBtlLibraSeqDumm2, &g_TOBtlLibraHpX, &g_TOBtlLibraHpY);
    TOSeqGetPoint(TO_SEQ_BATTLE, g_TOBtlLibraSeqDum37, &g_TOBtlLibraShape1F8X, &g_TOBtlLibraShape1F8Y);
    TOSeqGetPoint(TO_SEQ_BATTLE, g_TOBtlLibraSeqDumm37, &g_TOBtlLibraStrValueX, &g_TOBtlLibraStrValueY);
    TOSeqGetPoint(TO_SEQ_BATTLE, g_TOBtlLibraSeqDum38, &g_TOBtlLibraShape1F9X, &g_TOBtlLibraShape1F9Y);
    TOSeqGetPoint(TO_SEQ_BATTLE, g_TOBtlLibraSeqDumm38, &g_TOBtlLibraMagValueX, &g_TOBtlLibraMagValueY);
    TOSeqGetPoint(TO_SEQ_BATTLE, g_TOBtlLibraSeqDumm3, &g_TOBtlLibraElementX, &g_TOBtlLibraElementY);
    TOSeqGetPoint(TO_SEQ_BATTLE, g_TOBtlLibraSeqDumm1, &g_TOBtlLibraShape1FAX, &g_TOBtlLibraShape1FAY);
    TOSeqGetRect(TO_SEQ_BATTLE, g_TOBtlLibraSeqDum39, &g_TOBtlLibraTextRectX, &g_TOBtlLibraTextRectY, &g_TOBtlLibraTextRectW, &g_TOBtlLibraTextRectH);
    TOSeqGetRect(TO_SEQ_BATTLE, g_TOBtlLibraSeqDum30, &g_TOBtlLibraRightRectX, &g_TOBtlLibraRightRectY, &g_TOBtlLibraRightRectW, &g_TOBtlLibraRightRectH);
    memset(&g_TOBtlLibraState, 0, sizeof(LibraState));
    g_TOBtlLibraState.phase = LIBRA_IDLE;
}

void TOBtlCtrlLibraWindow(void)
{
    switch (g_TOBtlLibraState.phase) {
    case LIBRA_IDLE:
        break;
    case LIBRA_OPEN:
        TOSeqStartSceneDrawContinue(TO_SEQ_BATTLE, g_TOBtlLibraSeqBlib);
        g_TOBtlLibraState.phase++;
        break;
    case LIBRA_OPENING:
        if (TOSeqCheckTermScene(TO_SEQ_BATTLE, g_TOBtlLibraSeqBlib) == 1) {
            g_TOBtlLibraState.phase++;
        }
        break;
    case LIBRA_WAIT_INPUT:
        if (!(g_TOMenuPadTrigger & OP_PAD_CIRCLE)) {
            break;
        }
        SndPlayClick(TO_CLICK_CURSOR);
        /* fallthrough */
    case LIBRA_SHOW:
    case LIBRA_CLOSE:
        g_TOBtlLibraState.phase++;
        break;
    case LIBRA_STOP_SCENE:
        TOSeqStopScene(TO_SEQ_BATTLE, g_TOBtlLibraSeqBlib);
        g_TOBtlLibraState.phase++;
        break;
    case LIBRA_RESET:
        g_TOBtlLibraState.phase = LIBRA_IDLE;
        break;
    }
}

void TOBtlDrawLibraWindow(void)
{
    switch (g_TOBtlLibraState.phase) {
    case LIBRA_IDLE:
    case LIBRA_OPEN:
    case LIBRA_OPENING:
        break;
    case LIBRA_SHOW:
    case LIBRA_WAIT_INPUT:
    case LIBRA_CONFIRMED:
    case LIBRA_CLOSE:
        _TOBtlDrawLibraLeft(g_TOBtlLibraWinRectX, g_TOBtlLibraWinRectY);
        _TOBtlDrawLibraRight(g_TOBtlLibraWinRectX, g_TOBtlLibraWinRectY);
        break;
    case LIBRA_STOP_SCENE:
    case LIBRA_RESET:
        break;
    }
}

void TOBtlOpenLibraWindow(int chr)
{
    g_TOBtlLibraState.phase = LIBRA_OPEN;
    g_TOBtlLibraState.info.character = chr;
    TOBtlSetLibraWindowParam(chr);
}

void TOBtlLibraSetState6(void)
{
    g_TOBtlLibraState.phase = LIBRA_CLOSE;
}

void _TOBtlDrawLibraLeft(s32 x, s32 y)
{
    s16 size[2];
    int partX;
    int partY;
    int valueY;
    int i;

    _TOGetMessageWH(0, MsGetRamChrName(g_TOBtlLibraState.info.character), &size[0], &size[1], 0, 0);
    TOMkpBaseMesFont(MsGetRamChrName(g_TOBtlLibraState.info.character), x + g_TOBtlLibraNameRectX + (g_TOBtlLibraNameRectW - size[0]) / 2, y + g_TOBtlLibraNameRectY, 0);
    partX = x + g_TOBtlLibraHpX;
    partY = y + g_TOBtlLibraHpY;
    TODrawBoxXYWHC2(partX, partY, 0x9D, 0xE, 0x42000000, 0x42000000);
    TOMkpShapeXY(MENU_SHAPE_A2(MENU_SHAPE_HP), partX, partY);
    valueY = partY + 1;
    TOMkpValueFont3d80(MsGetRamChrHP(g_TOBtlLibraState.info.character), partX + 0x50, valueY, 0);
    TOMkpFont3d80String(g_TOBtlValueSlashStr, partX + 0x55, valueY);
    TOMkpValueFont3d80(MsGetRamChrHPmax(g_TOBtlLibraState.info.character), partX + 0x9B, valueY, 0);
    TOMkpShapeXY(MENU_SHAPE_LIBRA_STRENGTH, g_TOBtlLibraWinRectX + g_TOBtlLibraShape1F8X, g_TOBtlLibraWinRectY + g_TOBtlLibraShape1F8Y);
    TOMkpValueFontMClutRight(MsGetRamChrStr(g_TOBtlLibraState.info.character), x + g_TOBtlLibraStrValueX, y + g_TOBtlLibraStrValueY, 0);
    TOMkpShapeXY(MENU_SHAPE_LIBRA_MAGIC, g_TOBtlLibraWinRectX + g_TOBtlLibraShape1F9X, g_TOBtlLibraWinRectY + g_TOBtlLibraShape1F9Y);
    TOMkpValueFontMClutRight(MsGetRamChrMag(g_TOBtlLibraState.info.character), x + g_TOBtlLibraMagValueX, y + g_TOBtlLibraMagValueY, 0);
    partX = x + g_TOBtlLibraElementX;
    partY = y + g_TOBtlLibraElementY;
    for (i = 0; i < INFO_ELEMENT_ROWS; i++) {
        TOBtlDrawGradientBarThreePart(partX, partY, INFO_ROW_WIDTH, INFO_ROW_HEIGHT, i);
        TOBtlDrawGradientBarThreePart(partX, partY, INFO_ROW_WIDTH, 1, INFO_DIVIDER);
        TOBtlDrawInfoWinElementLamp(g_TOBtlLibraState.info.character, i, partX, partY);
        partY += INFO_ROW_HEIGHT;
    }
    TOBtlDrawGradientBarThreePart(partX, partY, INFO_ROW_WIDTH, 1, INFO_DIVIDER);
    TOMkpShapeXY(0x1FA, x + g_TOBtlLibraShape1FAX, y + g_TOBtlLibraShape1FAY);
    if (g_TOBtlLibraState.info.statusCount > 0) {
        u8 *text;
        g_TOBtlLibraState.info.framesLeft--;
        if (g_TOBtlLibraState.info.framesLeft == -1) {
            g_TOBtlLibraState.info.framesLeft = INFO_STATUS_DELAY;
            g_TOBtlLibraState.info.statusIndex++;
            if (g_TOBtlLibraState.info.statusIndex == g_TOBtlLibraState.info.statusCount) {
                g_TOBtlLibraState.info.statusIndex = 0;
            }
        }
        text = MsMenuGetText(MENU_TEXT_MENU1, g_TOBtlLibraState.info.statusText[g_TOBtlLibraState.info.statusIndex], 1);
        _TOGetMessageWH(0, text, &size[0], &size[1], 0, 0);
        TOMkpBaseMesFont(text, x + g_TOBtlLibraTextRectX + (g_TOBtlLibraTextRectW - size[0]) / 2, y + g_TOBtlLibraTextRectY, 0);
    }
}

void _TOBtlDrawLibraRight(s32 x, s32 y)
{
    s16 size[2];
    s32 widthDiff;
    s32 heightDiff;
    u8 *text;

    text = MsGetMenuChrInfo(g_TOBtlLibraChr, INFO_DETAIL_TEXT);
    _TOGetMessageWH(0, text, &size[0], &size[1], 0, 0);
    widthDiff = g_TOBtlLibraRightRectW - size[0];
    heightDiff = g_TOBtlLibraRightRectH - size[1];
    TOMkpBaseMesFontPlain(text, x + g_TOBtlLibraRightRectX + widthDiff / 2, y + g_TOBtlLibraRightRectY + heightDiff / 2);
}

enum { TIMER_HIDDEN, TIMER_STANDBY, TIMER_RUNNING };

/* Auron and Tidus report a success flag after the result animation.
 * Lulu shares the opening phases but reports a cast count on timeout. */
enum {
    LIMIT_IDLE, LIMIT_START, LIMIT_OPENING, LIMIT_READY, LIMIT_INPUT,
    LIMIT_SUCCESS, LIMIT_WAIT_SUCCESS, LIMIT_TIMEOUT, LIMIT_STOP_SCENE,
    LIMIT_CLOSING, LIMIT_REPORT
};
enum {
    LIMIT_TIDUS_PROMPT = 0x3010,
    LIMIT_AURON_PROMPT = 0x3011,
    LIMIT_LULU_PROMPT = 0x3012,
    LIMIT_WAKKA_PROMPT = 0x3013
};

void TOBtlInitLimitTimer(void)
{
    g_TOBtlLimitTimer.unk08 = 0;
    g_TOBtlLimitTimer.elapsedFrames = 0;
    g_TOBtlLimitTimer.duration = 0;
    g_TOBtlLimitTimer.remaining = 0;
    g_TOBtlLimitTimer.displayed = 0;
    TOSeqGetPoint(TO_SEQ_BATTLE, g_TOBtlLimitTimerSeqDum201, &g_TOBtlLimitTimer.x, &g_TOBtlLimitTimer.y);
    g_TOBtlLimitTimer.state = TIMER_HIDDEN;
    if (SndIsSepPlay(MENU_SE_OVERDRIVE_TIMER) != 0) {
        SndSepStop(MENU_SE_OVERDRIVE_TIMER);
    }
}

void TOBtlSetLimitTimerPos(s16 x, s16 y)
{
    g_TOBtlLimitTimer.x = x;
    g_TOBtlLimitTimer.y = y;
}

void TOBtlSetLimitTimerDuration(float seconds)
{
    g_TOBtlLimitTimer.duration = seconds;
    g_TOBtlLimitTimer.remaining = seconds;
    g_TOBtlLimitTimer.displayed = seconds;
    g_TOBtlLimitTimer.state = TIMER_STANDBY;
}

void TOBtlCtrlLimitTimer(void)
{
    int hundredths;

    if (g_TOBtlLimitTimer.state == TIMER_RUNNING) {
        g_TOBtlLimitTimer.elapsedFrames += 1.0f;
#ifdef FFX_MSG_LEGACY
        g_TOBtlLimitTimer.remaining = g_TOBtlLimitTimer.duration - g_TOBtlLimitTimer.elapsedFrames / 30.0f;
#else
#ifdef FFX_TARGET_JP_INTL
        if (FFXGetLang() == 0 || FFXGetLang() == 1) {
#else
        if (TOGetFFXVideoMode() == 0) {
#endif
            g_TOBtlLimitTimer.remaining = g_TOBtlLimitTimer.duration - g_TOBtlLimitTimer.elapsedFrames / 30.0f;
        } else {
            g_TOBtlLimitTimer.remaining = g_TOBtlLimitTimer.duration - g_TOBtlLimitTimer.elapsedFrames / 25.0f;
        }
#endif
        if (g_TOBtlLimitTimer.remaining <= 0.0) {
            g_TOBtlLimitTimer.remaining = 0.0f;
            g_TOBtlLimitTimer.displayed = 0.0f;
        } else {
            /* The hundredths digit is cosmetic. Only remaining controls timeout. */
            hundredths = MsRnd() % 10;
            g_TOBtlLimitTimer.displayed = ((int)(g_TOBtlLimitTimer.remaining * 10.0f) * 10 + hundredths) / 100.0f;
        }
    }
}

void TOBtlDrawLimitTimer(void)
{
    if (g_TOBtlLimitTimer.state == TIMER_HIDDEN) {
        return;
    }
    if (g_TOBtlLimitTimer.displayed < 1.0) {
        TOMkpBtlRatioNumber(g_TOBtlLimitTimer.displayed, g_TOBtlLimitTimer.x, g_TOBtlLimitTimer.y, 0x80008080);
    } else {
        TOMkpBtlRatioNumber(g_TOBtlLimitTimer.displayed, g_TOBtlLimitTimer.x, g_TOBtlLimitTimer.y, 0x80808080);
    }
}

void TOBtlStartLimitTimer(void)
{
    if (g_TOBtlLimitTimer.state != TIMER_RUNNING) {
        g_TOBtlLimitTimer.state = TIMER_RUNNING;
        if (SndIsSepPlay(MENU_SE_OVERDRIVE_TIMER) != 0) {
            return;
        }
        SndSepPlaySimple(MENU_SE_OVERDRIVE_TIMER);
    }
}

void TOBtlStopLimitTimer(void)
{
    g_TOBtlLimitTimer.state = TIMER_STANDBY;
    if (SndIsSepPlay(MENU_SE_OVERDRIVE_TIMER)) {
        SndSepStop(MENU_SE_OVERDRIVE_TIMER);
    }
}

void TOBtlStandbyLimitTimer(void)
{
    g_TOBtlLimitTimer.state = TIMER_STANDBY;
    if (SndIsSepPlay(MENU_SE_OVERDRIVE_TIMER)) {
        SndSepStop(MENU_SE_OVERDRIVE_TIMER);
    }
}

void TOBtlClearLimitTimer(void)
{
    g_TOBtlLimitTimer.state = TIMER_HIDDEN;
    if (SndIsSepPlay(MENU_SE_OVERDRIVE_TIMER)) {
        SndSepStop(MENU_SE_OVERDRIVE_TIMER);
    }
}

/* These aliases refer to remaining and duration, respectively. Neither
 * getter returns the displayed time with its randomized last digit. */
float TOBtlGetLimitTimerNowTime(void)
{
    return g_TOBtlLimitTimerNowTime;
}

float TOBtlGetLimitTimerStartTime(void)
{
    return g_TOBtlLimitTimerStartTime;
}

s16 TOBtlGetAuronLimitWindowStatus(void)
{
    return g_TOBtlAuronLimitWin.state;
}

void TOBtlInitAuronLimitWindow(void)
{
    TOSeqGetNum(TO_SEQ_BATTLE, g_TOBtlLimitWinSeqDum225, &g_TOBtlLimitWinTextY);
    TOInitPadData();
    TOBtlInitLimitTimer();
    memset(&g_TOBtlAuronLimitWin, 0, sizeof(g_TOBtlAuronLimitWin));
    g_TOBtlAuronLimitWin.state = LIMIT_IDLE;
    TOSeqGetPoint(TO_SEQ_BATTLE, g_TOBtlAuronLimitSeqDum217, &g_TOBtlAuronLimitWin.x, &g_TOBtlAuronLimitWin.y);
    g_TOBtlAuronLimitWin.position = 0;
    g_TOBtlAuronLimitWin.h6 = 4;
}

void TOBtlCtrlAuronLimitWindow(void)
{
    switch (g_TOBtlAuronLimitWin.state) {
    case LIMIT_IDLE:
        break;
    case LIMIT_START:
        g_TOBtlAuronLimitSuccess = 0;
        TOSeqStartSceneDrawContinue(TO_SEQ_BATTLE, g_TOBtlAuronLimitSeqBauro);
        g_TOBtlAuronLimitWin.state++;
        break;
    case LIMIT_OPENING:
        if (TOSeqCheckTermScene(TO_SEQ_BATTLE, g_TOBtlAuronLimitSeqBauro) == 1) {
            TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlAuronLimitSeqBauro2);
            g_TOBtlAuronLimitWin.state++;
        }
        break;
    case LIMIT_READY:
        TOBtlStandbyLimitTimer();
        g_TOBtlAuronLimitWin.state++;
        break;
    case LIMIT_INPUT:
        TOBtlStartLimitTimer();
        if (TOBtlGetLimitTimerNowTime() <= 0.0f) {
            g_TOBtlAuronLimitWin.state = LIMIT_TIMEOUT;
            break;
        }
        if (g_TOMenuPadTrigger != 0) {
            if (g_TOMenuPadTrigger == g_TOBtlAuronLimitWin.buttons[g_TOBtlAuronLimitWin.position]) {
                g_TOBtlAuronLimitWin.position++;
            } else {
                SndPlayClick(TO_CLICK_OVERDRIVE_MISS);
                g_TOBtlAuronLimitWin.position = 0;
            }
            if (g_TOBtlAuronLimitWin.position >= g_TOBtlAuronLimitWin.buttonCount) {
                g_TOBtlAuronLimitWin.state = LIMIT_SUCCESS;
            }
        }
        break;
    case LIMIT_SUCCESS:
        TOBtlStopLimitTimer();
        g_TOBtlAuronLimitSuccess = 1;
        TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlAuronLimitSeqBgood);
        SndPlayClick(TO_CLICK_OVERDRIVE_SUCCESS);
        g_TOBtlAuronLimitWin.state = LIMIT_WAIT_SUCCESS;
        break;
    case LIMIT_WAIT_SUCCESS:
        if (TOSeqCheckTermScene(TO_SEQ_BATTLE, g_TOBtlAuronLimitSeqBgood) == 1) {
            TOSeqStopScene(TO_SEQ_BATTLE, g_TOBtlAuronLimitSeqBauro);
            TOSeqStopScene(TO_SEQ_BATTLE, g_TOBtlAuronLimitSeqBauro2);
            g_TOBtlAuronLimitWin.state = LIMIT_CLOSING;
        }
        break;
    case LIMIT_TIMEOUT:
        TOBtlStopLimitTimer();
        g_TOBtlAuronLimitSuccess = 0;
        g_TOBtlAuronLimitWin.state = LIMIT_STOP_SCENE;
        break;
    case LIMIT_STOP_SCENE:
        TOSeqStopScene(TO_SEQ_BATTLE, g_TOBtlAuronLimitSeqBauro);
        TOSeqStopScene(TO_SEQ_BATTLE, g_TOBtlAuronLimitSeqBauro2);
        g_TOBtlAuronLimitWin.state = LIMIT_CLOSING;
        break;
    case LIMIT_CLOSING:
        g_TOBtlAuronLimitWin.state++;
        break;
    case LIMIT_REPORT:
        MsMenuLimitSetRequest(BTL_AURON, g_TOBtlAuronLimitSuccess, TOBtlGetLimitTimerNowTime(), TOBtlGetLimitTimerStartTime());
        TOBtlInitLimitTimer();
        g_TOBtlAuronLimitWin.state = LIMIT_IDLE;
        break;
    }
}

void TOBtlDrawAuronLimitWindow(void)
{
    s16 size[2];
    u8 *text;
    int i;

    switch (g_TOBtlAuronLimitWin.state) {
    case LIMIT_IDLE:
    case LIMIT_START:
    case LIMIT_OPENING:
    case LIMIT_SUCCESS:
    case LIMIT_WAIT_SUCCESS:
    case LIMIT_TIMEOUT:
    case LIMIT_STOP_SCENE:
    case LIMIT_CLOSING:
    case LIMIT_REPORT:
        break;
    case LIMIT_READY:
    case LIMIT_INPUT:
        for (i = g_TOBtlAuronLimitWin.position; i < g_TOBtlAuronLimitWin.buttonCount; i++) {
            TOMkpPadButtonData(g_TOBtlAuronLimitWin.buttons[i], g_TOBtlAuronLimitWin.x + i * 30, g_TOBtlAuronLimitWin.y);
        }
        text = MsGetRomBtlText(LIMIT_AURON_PROMPT, 0);
        _TOGetMessageWH(0, text, &size[0], &size[1], 0, 0);
        TOMkpBaseMesFont(text, (MENU_SCREEN_W - size[0]) / 2, g_TOBtlLimitWinTextY, 0);
        break;
    }
}

void TOBtlOpenAuronLimitWindow(int kind)
{
    int level = 0;

    switch (kind) {
    case BTL_OD_SHOOTING_STAR:
        level = 0;
        break;
    case BTL_OD_DRAGON_FANG:
        level = 1;
        break;
    case BTL_OD_BANISHING_BLADE:
        level = 2;
        break;
    case BTL_OD_TORNADO:
        level = 3;
        break;
    }
    TOBtlSetLimitTimerDuration(NkzGetAuronLimitTime(level));
    /* The data accessor returns bytes. Here each button is a 16-bit pad mask. */
    g_TOBtlAuronLimitWin.buttons = (u16 *)NkzGetAuronLimitButtonData(level);
    for (g_TOBtlAuronLimitWin.buttonCount = 0; g_TOBtlAuronLimitWin.buttons[g_TOBtlAuronLimitWin.buttonCount] != 0xFFFF; g_TOBtlAuronLimitWin.buttonCount++) {
    }
    g_TOBtlAuronLimitWin.state = LIMIT_START;
}

void TOBtlCloseAuronLimitWindow(void)
{
    g_TOBtlAuronLimitWin.state = LIMIT_CLOSING;
}

s16 TOBtlGetTidusLimitWindowStatus(void)
{
    return g_TOBtlTidusLimitWin.state;
}

void TOBtlInitTidusLimitWindow(void)
{
    TOSeqGetNum(TO_SEQ_BATTLE, g_TOBtlLimitWinSeqDum225, &g_TOBtlLimitWinTextY);
    TOInitPadData();
    TOBtlInitLimitTimer();
    memset(&g_TOBtlTidusLimitWin, 0, sizeof(g_TOBtlTidusLimitWin));
    g_TOBtlTidusLimitWin.state = LIMIT_IDLE;
    TOSeqGetPoint(TO_SEQ_BATTLE, g_TOBtlTidusLimitSeqDum202, &g_TOBtlTidusLimitWin.x, &g_TOBtlTidusLimitWin.y);
    TOSeqGetNum(TO_SEQ_BATTLE, g_TOBtlTidusLimitSeqDum2021, &g_TOBtlTidusLimitWin.width);
    TOSeqGetColor(TO_SEQ_BATTLE, g_TOBtlTidusLimitSeqDum203, &g_TOBtlTidusLimitWin.targetColor);
}

void TOBtlCtrlTidusLimitWindow(void)
{
    switch (g_TOBtlTidusLimitWin.state) {
    case LIMIT_IDLE:
        break;
    case LIMIT_START:
        g_TOBtlTidusLimitSuccess = 0;
        TOSeqStartSceneDrawContinue(TO_SEQ_BATTLE, g_TOBtlTidusLimitSeqBtidu);
        g_TOBtlTidusLimitWin.state++;
        break;
    case LIMIT_OPENING:
        if (TOSeqCheckTermScene(TO_SEQ_BATTLE, g_TOBtlTidusLimitSeqBtidu) == 1) {
            g_TOBtlTidusLimitWin.state++;
        }
        break;
    case LIMIT_READY:
        TOBtlStandbyLimitTimer();
        g_TOBtlTidusLimitWin.state++;
        break;
    case LIMIT_INPUT: {
        int previousTrigger;
        int trigger;
        int cursorX;

        TOBtlStartLimitTimer();
        previousTrigger = TkGetControlerTrigHist(0, 0, -1);
        trigger = TkGetControlerTrigHist(0, 0, 0);
        if (TOBtlGetLimitTimerNowTime() <= 0.0f) {
            g_TOBtlTidusLimitWin.state = LIMIT_TIMEOUT;
            break;
        }
        if (previousTrigger & OP_PAD_CIRCLE) {
            cursorX = g_TOBtlTidusLimitWin.cursorX;
            if (cursorX >= g_TOBtlTidusLimitWin.targetLeft && cursorX <= g_TOBtlTidusLimitWin.targetRight) {
                g_TOBtlTidusLimitWin.state = LIMIT_SUCCESS;
                break;
            }
            SndPlayClick(TO_CLICK_ERROR);
            g_TOBtlTidusLimitWin.cursorSpeed = (g_TOBtlTidusLimitWin.cursorSpeed < 0) ? -g_TOBtlTidusLimitWin.cursorSpeed : g_TOBtlTidusLimitWin.cursorSpeed;
            g_TOBtlTidusLimitWin.cursorX = g_TOBtlTidusLimitWin.x;
        } else if (trigger & OP_PAD_CIRCLE) {
            cursorX = g_TOBtlTidusLimitWin.cursorX;
            if (cursorX >= g_TOBtlTidusLimitWin.targetLeft && cursorX <= g_TOBtlTidusLimitWin.targetRight) {
                g_TOBtlTidusLimitWin.state = LIMIT_SUCCESS;
                break;
            }
            SndPlayClick(TO_CLICK_ERROR);
            g_TOBtlTidusLimitWin.cursorSpeed = (g_TOBtlTidusLimitWin.cursorSpeed < 0) ? -g_TOBtlTidusLimitWin.cursorSpeed : g_TOBtlTidusLimitWin.cursorSpeed;
            g_TOBtlTidusLimitWin.cursorX = g_TOBtlTidusLimitWin.x;
        }
        /* Reflect any overshoot so neither end of the bar costs a frame. */
        g_TOBtlTidusLimitWin.cursorX += g_TOBtlTidusLimitWin.cursorSpeed;
        if (g_TOBtlTidusLimitWin.cursorX > g_TOBtlTidusLimitWin.x + g_TOBtlTidusLimitWin.width) {
            g_TOBtlTidusLimitWin.cursorX = (g_TOBtlTidusLimitWin.x + g_TOBtlTidusLimitWin.width) - (g_TOBtlTidusLimitWin.cursorX - (g_TOBtlTidusLimitWin.x + g_TOBtlTidusLimitWin.width));
            g_TOBtlTidusLimitWin.cursorSpeed *= -1;
        }
        if (g_TOBtlTidusLimitWin.cursorX < g_TOBtlTidusLimitWin.x) {
            g_TOBtlTidusLimitWin.cursorX = g_TOBtlTidusLimitWin.x + (g_TOBtlTidusLimitWin.x - g_TOBtlTidusLimitWin.cursorX);
            g_TOBtlTidusLimitWin.cursorSpeed *= -1;
        }
        break;
    }
    case LIMIT_SUCCESS:
        TOBtlStopLimitTimer();
        g_TOBtlTidusLimitSuccess = 1;
        TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlAuronLimitSeqBgood);
        SndPlayClick(TO_CLICK_OVERDRIVE_SUCCESS);
        g_TOBtlTidusLimitWin.state = LIMIT_WAIT_SUCCESS;
        break;
    case LIMIT_WAIT_SUCCESS:
        if (TOSeqCheckTermScene(TO_SEQ_BATTLE, g_TOBtlAuronLimitSeqBgood) == 1) {
            TOSeqStopScene(TO_SEQ_BATTLE, g_TOBtlTidusLimitSeqBtidu);
            g_TOBtlTidusLimitWin.state = LIMIT_CLOSING;
        }
        break;
    case LIMIT_TIMEOUT:
        TOBtlStopLimitTimer();
        g_TOBtlTidusLimitSuccess = 0;
        g_TOBtlTidusLimitWin.state = LIMIT_STOP_SCENE;
        break;
    case LIMIT_STOP_SCENE:
        TOSeqStopScene(TO_SEQ_BATTLE, g_TOBtlTidusLimitSeqBtidu);
        g_TOBtlTidusLimitWin.state = LIMIT_CLOSING;
        break;
    case LIMIT_CLOSING:
        g_TOBtlTidusLimitWin.state++;
        break;
    case LIMIT_REPORT:
        MsMenuLimitSetRequest(BTL_TIDUS, g_TOBtlTidusLimitSuccess, TOBtlGetLimitTimerNowTime(), TOBtlGetLimitTimerStartTime());
        TOBtlInitLimitTimer();
        g_TOBtlTidusLimitWin.state = LIMIT_IDLE;
        break;
    }
}

void TOBtlDrawTidusLimitWindow(void)
{
    s16 size[2];
    u8 *text;

    switch (g_TOBtlTidusLimitWin.state) {
    case LIMIT_IDLE:
    case LIMIT_START:
    case LIMIT_OPENING:
    case LIMIT_SUCCESS:
    case LIMIT_WAIT_SUCCESS:
    case LIMIT_TIMEOUT:
    case LIMIT_STOP_SCENE:
    case LIMIT_CLOSING:
    case LIMIT_REPORT:
        break;
    case LIMIT_READY:
    case LIMIT_INPUT:
        TOMkpShapeThreePartBar(g_TOBtlTidusLimitWin.x, g_TOBtlTidusLimitWin.y, g_TOBtlTidusLimitWin.width);
        TODrawBoxXYWHC2(g_TOBtlTidusLimitWin.targetLeft, g_TOBtlTidusLimitWin.y, g_TOBtlTidusLimitWin.targetWidth, 9, g_TOBtlTidusLimitWin.targetColor, g_TOBtlTidusLimitWin.targetColor);
        TOMkpShapeXY(MENU_SHAPE_TIDUS_CURSOR, g_TOBtlTidusLimitWin.cursorX, g_TOBtlTidusLimitWin.y);
        text = MsGetRomBtlText(LIMIT_TIDUS_PROMPT, 0);
        _TOGetMessageWH(0, text, &size[0], &size[1], 0, 0);
        TOMkpBaseMesFont(text, (MENU_SCREEN_W - size[0]) / 2, g_TOBtlLimitWinTextY, 0);
        break;
    }
}

void TOBtlOpenTidusLimitWindow(int kind)
{
    int level = 0;

    switch (kind) {
    case BTL_OD_SPIRAL_CUT:
        level = 0;
        break;
    case BTL_OD_SLICE_AND_DICE:
        level = 1;
        break;
    case BTL_OD_ENERGY_RAIN:
        level = 2;
        break;
    case BTL_OD_BLITZ_ACE:
        level = 3;
        break;
    }
    TOBtlSetLimitTimerDuration(NkzGetTidusLimitTime(level));
    g_TOBtlTidusLimitWin.cursorSpeed = NkzGetTidusLimitCursorSpeed(level);
    g_TOBtlTidusLimitWin.cursorX = g_TOBtlTidusLimitWin.x;
    g_TOBtlTidusLimitWin.targetWidth = NkzGetTidusLimitTargetWidth(level);
    g_TOBtlTidusLimitWin.targetLeft = g_TOBtlTidusLimitWin.x + g_TOBtlTidusLimitWin.width / 2 - g_TOBtlTidusLimitWin.targetWidth / 2;
    g_TOBtlTidusLimitWin.targetRight = g_TOBtlTidusLimitWin.x + g_TOBtlTidusLimitWin.width / 2 + g_TOBtlTidusLimitWin.targetWidth / 2;
    g_TOBtlTidusLimitWin.state = LIMIT_START;
}

void TOBtlCloseTidusLimitWindow(void)
{
    g_TOBtlTidusLimitWin.state = LIMIT_CLOSING;
}

s16 TOBtlGetLuluLimitWindowStatus(void)
{
    return g_TOBtlLuluLimitWin.state;
}

/* Fury reads consecutive corners of the right stick. Four transitions
 * return to the start, so both direction tables compare five samples. */
enum {
    FURY_UP_RIGHT = 4, FURY_DOWN_RIGHT, FURY_DOWN_LEFT, FURY_UP_LEFT,
    FURY_NO_DIRECTION = 0xff,
    FURY_STICK_LOW = 0x60, FURY_STICK_HIGH = 0xa0,
    FURY_CORNERS = 4, FURY_CYCLE = FURY_CORNERS + 1,
    FURY_MAX_CASTS = 16, FURY_FILL_STEP = 3
};
enum { FURY_UNUSED = 5, FURY_REPORT, FURY_CLOSING, FURY_STOP_SCENE, FURY_RESET };

void TOBtlInitLuluLimitWindow(void)
{
    TOSeqGetNum(TO_SEQ_BATTLE, g_TOBtlLimitWinSeqDum225, &g_TOBtlLimitWinTextY);
    TOInitPadData();
    TOBtlInitLimitTimer();
    memset(&g_TOBtlLuluLimitWin, 0, sizeof(g_TOBtlLuluLimitWin));
    g_TOBtlLuluLimitWin.state = LIMIT_IDLE;
    TOSeqGetPoint(TO_SEQ_BATTLE, g_TOBtlLuluLimitSeqDum209, &g_TOBtlLuluLimitWin.x, &g_TOBtlLuluLimitWin.y);
    g_TOBtlLuluLimitWin.width = 192;
    TOSeqGetColor(TO_SEQ_BATTLE, g_TOBtlLuluLimitSeqDum210, &g_TOBtlLuluLimitWin.color0);
    TOSeqGetColor(TO_SEQ_BATTLE, g_TOBtlLuluLimitSeqDum211, &g_TOBtlLuluLimitWin.color1);
    TOSeqGetPoint(TO_SEQ_BATTLE, g_TOBtlLuluLimitSeqDum212, &g_TOBtlLuluLimitWin.countX, &g_TOBtlLuluLimitWin.countY);
}

void TOBtlCtrlLuluLimitWindow(void)
{
    DirSeq8 clockwise = g_TOBtlLuluLimitClockwiseSeq;
    DirSeq8 counterClockwise = g_TOBtlLuluLimitCounterClockwiseSeq;
    int dir = FURY_NO_DIRECTION;
    int i;

    switch (g_TOBtlLuluLimitWin.state) {
    case LIMIT_IDLE:
        break;
    case LIMIT_START:
        TOSeqStartSceneDrawContinue(TO_SEQ_BATTLE, g_TOBtlLuluLimitSeqBlulu);
        g_TOBtlLuluLimitWin.state++;
        break;
    case LIMIT_OPENING:
        if (TOSeqCheckTermScene(TO_SEQ_BATTLE, g_TOBtlLuluLimitSeqBlulu) == 1) {
            TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlLuluLimitSeqBlulu2);
            g_TOBtlLuluLimitWin.state++;
        }
        break;
    case LIMIT_READY:
        TOBtlStartLimitTimer();
        g_TOBtlLuluLimitWin.state++;
        break;
    case LIMIT_INPUT:
        if (TOBtlGetLimitTimerNowTime() <= 0.0f) {
            g_TOBtlLuluLimitWin.state = FURY_REPORT;
            break;
        }
        for (i = 0; i < 2; i++) {
            u8 stickX;
            u8 stickY;

            if (i == 0) {
                stickX = TkGetControlerAnalogHist(0, 0, OP_PAD_RIGHT_X, -1);
                stickY = TkGetControlerAnalogHist(0, 0, OP_PAD_RIGHT_Y, -1);
            } else {
                stickX = TkGetControlerAnalogHist(0, 0, OP_PAD_RIGHT_X, 0);
                stickY = TkGetControlerAnalogHist(0, 0, OP_PAD_RIGHT_Y, 0);
            }
            if (stickX >= FURY_STICK_HIGH && stickY < FURY_STICK_LOW) {
                dir = FURY_UP_RIGHT;
            } else if (stickX >= FURY_STICK_HIGH && stickY >= FURY_STICK_HIGH) {
                dir = FURY_DOWN_RIGHT;
            } else if (stickX < FURY_STICK_LOW && stickY >= FURY_STICK_HIGH) {
                dir = FURY_DOWN_LEFT;
            } else if (stickX < FURY_STICK_LOW && stickY < FURY_STICK_LOW) {
                dir = FURY_UP_LEFT;
            }
            if (dir != FURY_NO_DIRECTION) {
                if (g_TOBtlLuluLimitWin.seqCount == 0) {
                    g_TOBtlLuluLimitWin.seq[0] = dir;
                    g_TOBtlLuluLimitWin.seqCount++;
                } else if (g_TOBtlLuluLimitWin.seq[g_TOBtlLuluLimitWin.seqCount - 1] != dir) {
                    g_TOBtlLuluLimitWin.seq[g_TOBtlLuluLimitWin.seqCount++] = dir;
                }
            }
        }
        if (g_TOBtlLuluLimitWin.seqCount >= FURY_CYCLE) {
            s8 first = g_TOBtlLuluLimitWin.seq[0];

            if (memcmp(g_TOBtlLuluLimitWin.seq, &clockwise.d[first - FURY_UP_RIGHT], FURY_CYCLE) == 0
                || memcmp(g_TOBtlLuluLimitWin.seq, &counterClockwise.d[FURY_UP_LEFT - first], FURY_CYCLE) == 0) {
                TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlLuluLimitSeqBgoodl);
                if (g_TOBtlLuluLimitWin.casts >= FURY_MAX_CASTS) {
                    g_TOBtlLuluLimitWin.casts = FURY_MAX_CASTS;
                } else {
                    g_TOBtlLuluLimitWin.turns++;
                    if (g_TOBtlLuluLimitWin.turns >= g_TOBtlLuluLimitThresholdTbl[g_TOBtlLuluLimitWin.casts]) {
                        g_TOBtlLuluLimitWin.casts++;
                    }
                }
            }
            memmove(g_TOBtlLuluLimitWin.seq, &g_TOBtlLuluLimitWin.seq[FURY_CORNERS], sizeof(g_TOBtlLuluLimitWin.seq) - FURY_CORNERS);
            g_TOBtlLuluLimitWin.seqCount = 0;
        }
        if (g_TOBtlLuluLimitWin.fill < (g_TOBtlLuluLimitWin.width / FURY_MAX_CASTS) * g_TOBtlLuluLimitWin.casts) {
            g_TOBtlLuluLimitWin.fill += FURY_FILL_STEP;
        } else {
            g_TOBtlLuluLimitWin.fill = (g_TOBtlLuluLimitWin.width / FURY_MAX_CASTS) * g_TOBtlLuluLimitWin.casts;
        }
        break;
    case FURY_UNUSED:
        break;
    case FURY_REPORT:
        TOBtlStopLimitTimer();
        TOBtlInitLimitTimer();
        MsMenuLimitSetRequest(BTL_LULU, g_TOBtlLuluLimitWin.casts, TOBtlGetLimitTimerNowTime(), TOBtlGetLimitTimerStartTime());
        g_TOBtlLuluLimitWin.state = FURY_CLOSING;
        break;
    case FURY_CLOSING:
        g_TOBtlLuluLimitWin.state++;
        break;
    case FURY_STOP_SCENE:
        TOSeqStopScene(TO_SEQ_BATTLE, g_TOBtlLuluLimitSeqBlulu);
        TOSeqStopScene(TO_SEQ_BATTLE, g_TOBtlLuluLimitSeqBlulu2);
        g_TOBtlLuluLimitWin.state++;
        break;
    case FURY_RESET:
        g_TOBtlLuluLimitWin.state = LIMIT_IDLE;
        break;
    }
}

void TOBtlDrawLuluLimitWindow(void)
{
    s16 size[2];
    u8 *text;

    switch (g_TOBtlLuluLimitWin.state) {
    case LIMIT_IDLE:
    case LIMIT_START:
    case LIMIT_OPENING:
    case FURY_UNUSED:
    case FURY_REPORT:
    case FURY_CLOSING:
    case FURY_STOP_SCENE:
    case FURY_RESET:
        break;
    case LIMIT_READY:
    case LIMIT_INPUT:
        TOMkpBtlLimitLuluMidareCounter(g_TOBtlLuluLimitWin.casts, g_TOBtlLuluLimitWin.countX, g_TOBtlLuluLimitWin.countY, 0x80808080);
        TODrawBoxXYWHC2FW(g_TOBtlLuluLimitWin.x, g_TOBtlLuluLimitWin.y, g_TOBtlLuluLimitWin.fill, 9, g_TOBtlLuluLimitWin.color0, g_TOBtlLuluLimitWin.color1, g_TOBtlLuluLimitWin.width);
        TOMkpShapeThreePartBar(g_TOBtlLuluLimitWin.x, g_TOBtlLuluLimitWin.y, g_TOBtlLuluLimitWin.width);
        text = MsGetRomBtlText(LIMIT_LULU_PROMPT, 0);
        _TOGetMessageWH(0, text, &size[0], &size[1], 0, 0);
        TOMkpBaseMesFont(text, (MENU_SCREEN_W - size[0]) / 2, g_TOBtlLimitWinTextY, 0);
        break;
    }
}

void TOBtlOpenLuluLimitWindow(s32 commandId)
{
    s32 kind = commandId - BTL_CMD_FURY_FIRST;

    TOBtlSetLimitTimerDuration(NkzGetLuluLimitTime(kind));
    NkzSetLuluLimitTbl(kind);
    g_TOBtlLuluLimitWin.casts = 1;
    g_TOBtlLuluLimitWin.turns = *g_TOBtlLuluLimitThresholdTbl;
    g_TOBtlLuluLimitWin.fill = FURY_FILL_STEP;
    g_TOBtlLuluLimitWin.state = LIMIT_START;
}

void TOBtlCloseLuluLimitWindow(void)
{
    g_TOBtlLuluLimitWin.state = FURY_CLOSING;
}

/* Sixteen digits: the turns of the stick that each further cast needs. */
void TOBtlSetLuluLimitTbl(u8 *digits)
{
    int i;

    for (i = 0; i < FURY_MAX_CASTS; i++) {
        if (i == 0) {
            g_TOBtlLuluLimitThresholdTbl[0] = digits[0] - '0';
        } else {
            int step = digits[i] - '0';

            g_TOBtlLuluLimitThresholdTbl[i] = g_TOBtlLuluLimitThresholdTbl[i - 1] + step;
        }
    }
}

void TOBtlInitWakkaLimitWindow(void)
{
    TOInitPadData();
    TOSeqGetNum(TO_SEQ_BATTLE, g_TOBtlLimitWinSeqDum225, &g_TOBtlLimitWinTextY);
    g_TOBtlWakkaLimitWinState = 0;
}

void TOBtlOpenWakkaLimitWindow(void)
{
    TOBtlCloseSignWindow();
    TOSeqStartSceneDrawContinue(TO_SEQ_BATTLE, g_TOBtlWakkaLimitSeqBwakk);
    g_TOBtlWakkaLimitWinState = 1;
}

void TOBtlCloseWakkaLimitWindow(void)
{
    TOSeqStopScene(TO_SEQ_BATTLE, g_TOBtlWakkaLimitSeqBwakk);
    g_TOBtlWakkaLimitWinState = 0;
}

int TOBtlGetWakkaLimitWindowStatus(void)
{
    if (g_TOBtlWakkaLimitWinState == 1) {
        return TOSeqCheckTermScene(TO_SEQ_BATTLE, g_TOBtlWakkaLimitSeqBwakk);
    }
    return 0;
}

void TOBtlStartWakkaSuccessAnm(void)
{
    TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlAuronLimitSeqBgood);
    SndPlayClick(TO_CLICK_OVERDRIVE_SUCCESS);
}

int TOBtlGetWakkaSuccessAnmStatus(void)
{
    return TOSeqCheckTermScene(TO_SEQ_BATTLE, g_TOBtlAuronLimitSeqBgood);
}

void TOBtlDrawWakkaLimitWindow(void)
{
    s16 size[2];
    u8 *text;

    if (g_TOBtlWakkaLimitWinState != 0) {
        TOTransTexture();
        TOTransImageHL(TOGetBtlMenuTexAdrs(), TO_VRAM_BTL_MENU, SCE_GS_PSMT8, 0, 0, 256, 256);
        TOSetPktBuffAdrs(TO_BUF_CMD_REC_ADDR, TO_BUF_CMD_REC_SIZE, TO_BUF_CMD_REC_KICK);
        TOOpenPktbuff();
        TOSeqDraw(TO_SEQ_BATTLE, 4);
        /* TOSeqCtrl holds a looping scene in state 3 until TOSeqStopScene. */
        if (TOSeqGetSceneStatus(TO_SEQ_BATTLE, g_TOBtlWakkaLimitSeqBwakk) == 3) {
            text = MsGetRomBtlText(LIMIT_WAKKA_PROMPT, 0);
            _TOGetMessageWH(0, text, &size[0], &size[1], 0, 0);
            TOMkpBaseMesFont(text, (MENU_SCREEN_W - size[0]) / 2, g_TOBtlLimitWinTextY, 0);
        }
        TOClosePktbuff();
        TODrawKick();
    }
}

void TOBtlPadScrollNop(BattleMenuWindow *window)
{
}

void TOBtlPadScrollUp(BattleMenuWindow *window)
{
    BtlPadScrollData scroll = g_TOBtlPadScrollData;

    window->scrollY -= TOGetLineFeedHeight();
    window->draw = TOBtlPadScrollNop;
}

void TOBtlPadScrollDown(BattleMenuWindow *window)
{
    BtlPadScrollData scroll = g_TOBtlPadScrollData;

    if (g_TOBtlPadScrollKeepStart == 0) {
        g_TOBtlPadScrollStart = window->scrollY;
    }
    window->scrollY += TOGetLineFeedHeight();
    window->draw = TOBtlPadScrollNop;
}

void TODrawCommandValue(int owner, int commandId, int kind, int x, int y, int color)
{
    enum { COMMAND_VALUE_MP = 0x100, COMMAND_VALUE_ITEM_COUNT = 0x200 };
    u8 *textBase;
    int value;
    BattleActionData *command = MsGetComData(commandId, &textBase);

    switch (kind) {
    case COMMAND_VALUE_MP:
        value = MsGetCommandMP(owner, command);
        break;
    case COMMAND_VALUE_ITEM_COUNT:
        value = MsGetSaveItemNum(commandId);
        break;
    }
    if (value != 0) {
        TOMkpValueFontLClutRightType(2, value, x, y, color);
    }
}

/* With no explicit menuTargetFlags the active actor's row is highlighted.
 * The three other layouts highlight the command's selected targets. */
enum {
    STATUS_TARGET_HP = 0, STATUS_TARGET_MP, STATUS_TARGET_EFFECTS, STATUS_ACTIVE,
    STATUS_ROWS = 3, STATUS_VALUE_FRAMES = 10
};

typedef struct {
    u8 pad00[0xC];
    s32 hp;
    s32 displayedHp;
    s32 hpStep;
    s8 hpFramesLeft;
    u8 hpColor;
    u8 pad1A[0xA];
    s32 mp;
    s32 displayedMp;
    s32 mpStep;
    s8 mpFramesLeft;
    u8 mpColor;
    u8 pad32[2];
    s32 gaugeTargetWidth;
    s32 gaugeWidth;
    s16 statusTimer;
    s16 statusIndex;
    s16 statusCount;
    u16 statusText[39];
} BtlStatusWinEnt;

extern u16 g_TOBtlStatusWinChrIds[STATUS_ROWS];
extern BtlStatusWinEnt g_TOBtlStatusWinEnt[STATUS_ROWS];
int TOBtlMakeStatusBuff(int chr, u16 *textIds);

void TOBtlInitStatusWin(void)
{
    s32 count;
    u16 *ids;
    int i;

    memset(g_TOBtlStatusWinEnt, 0, sizeof(g_TOBtlStatusWinEnt));
    ids = TOGetSaveWindow(0, BTL_WINDOW_STATUS, &count);
    for (i = 0; i < STATUS_ROWS; i++) {
        g_TOBtlStatusWinChrIds[i] = ids[i];
    }
    for (i = 0; i < STATUS_ROWS; i++) {
        if (g_TOBtlStatusWinChrIds[i] != BTL_NO_ACTOR) {
            int gauge;
            int gaugeMax;

            g_TOBtlStatusWinEnt[i].displayedHp = g_TOBtlStatusWinEnt[i].hp = MsGetRamChrHP(g_TOBtlStatusWinChrIds[i]);
            g_TOBtlStatusWinEnt[i].hpStep = 0;
            g_TOBtlStatusWinEnt[i].hpFramesLeft = 0;

            g_TOBtlStatusWinEnt[i].displayedMp = g_TOBtlStatusWinEnt[i].mp = MsGetRamChrMP(g_TOBtlStatusWinChrIds[i]);
            g_TOBtlStatusWinEnt[i].mpStep = 0;
            g_TOBtlStatusWinEnt[i].mpFramesLeft = 0;

            gauge = MsGetChrLimitGauge(g_TOBtlStatusWinChrIds[i]);
            gaugeMax = MsGetChrLimitGaugeMax(g_TOBtlStatusWinChrIds[i]);
            g_TOBtlStatusWinEnt[i].gaugeWidth = g_TOBtlStatusWinEnt[i].gaugeTargetWidth = (gauge * g_TOBtlGaugeFillW) / gaugeMax;
            g_TOBtlStatusWinEnt[i].statusCount = TOBtlMakeStatusBuff(g_TOBtlStatusWinChrIds[i], g_TOBtlStatusWinEnt[i].statusText);
            g_TOBtlStatusWinEnt[i].statusTimer = INFO_STATUS_DELAY;
        }
    }
}

void TOBtlSetStatusWinMode(s8 mode);

void TOBtlCtrlStatusWin(void)
{
    u8 *textBase;
    s32 count;
    u16 *ids;
    int i;

    if (g_TOBtlActiveChrIdx == BTL_NO_ACTOR) {
        TOBtlSetStatusWinMode(STATUS_ACTIVE);
    } else {
        BattleActionData *command = MsGetComData(g_TOBtlMenuWindowStack[g_BtlActionDepth].commandId, &textBase);
        u8 flags = command->menuTargetFlags;
        if (flags & 1) {
            int mode = (flags >> 1) & 3;
            if (g_TOBtlStatusWinMode != mode) {
                TOBtlInitStatusWin();
            }
            TOBtlSetStatusWinMode(mode);
        } else {
            TOBtlInitStatusWin();
            TOBtlSetStatusWinMode(STATUS_ACTIVE);
        }
    }

    ids = TOGetSaveWindow(0, BTL_WINDOW_STATUS, &count);
    if (memcmp(ids, g_TOBtlStatusWinChrIds, sizeof(g_TOBtlStatusWinChrIds)) != 0) {
        TOBtlInitStatusWin();
    }

    for (i = 0; i < STATUS_ROWS; i++) {
        if (g_TOBtlStatusWinChrIds[i] != BTL_NO_ACTOR) {
            int hp = MsGetRamChrHP(g_TOBtlStatusWinChrIds[i]);
            int mp = MsGetRamChrMP(g_TOBtlStatusWinChrIds[i]);
            int maxHp = MsGetRamChrHPmax(g_TOBtlStatusWinChrIds[i]);
            MsGetRamChrMPmax(g_TOBtlStatusWinChrIds[i]);

            /* Integer steps can leave a remainder. Both counters snap to
             * the actual values on the frame after the countdown. */
            if (hp != g_TOBtlStatusWinEnt[i].hp) {
                int diff = hp - g_TOBtlStatusWinEnt[i].hp;
                g_TOBtlStatusWinEnt[i].hpFramesLeft = STATUS_VALUE_FRAMES;
                g_TOBtlStatusWinEnt[i].hpStep = diff / STATUS_VALUE_FRAMES;
                g_TOBtlStatusWinEnt[i].hp = hp;
            }
            if (g_TOBtlStatusWinEnt[i].hpFramesLeft > 0) {
                g_TOBtlStatusWinEnt[i].displayedHp += g_TOBtlStatusWinEnt[i].hpStep;
                g_TOBtlStatusWinEnt[i].hpFramesLeft--;
            } else {
                g_TOBtlStatusWinEnt[i].displayedHp = hp;
                g_TOBtlStatusWinEnt[i].hpStep = 0;
                g_TOBtlStatusWinEnt[i].hpFramesLeft = 0;
            }
            g_TOBtlStatusWinEnt[i].hpColor = TOBtlGetChrParamFontColor(g_TOBtlStatusWinEnt[i].displayedHp, maxHp);

            if (mp != g_TOBtlStatusWinEnt[i].mp) {
                int diff = mp - g_TOBtlStatusWinEnt[i].mp;
                g_TOBtlStatusWinEnt[i].mpFramesLeft = STATUS_VALUE_FRAMES;
                g_TOBtlStatusWinEnt[i].mpStep = diff / STATUS_VALUE_FRAMES;
                g_TOBtlStatusWinEnt[i].mp = mp;
            }
            if (g_TOBtlStatusWinEnt[i].mpFramesLeft > 0) {
                g_TOBtlStatusWinEnt[i].displayedMp += g_TOBtlStatusWinEnt[i].mpStep;
                g_TOBtlStatusWinEnt[i].mpFramesLeft--;
            } else {
                g_TOBtlStatusWinEnt[i].displayedMp = mp;
                g_TOBtlStatusWinEnt[i].mpStep = 0;
                g_TOBtlStatusWinEnt[i].mpFramesLeft = 0;
            }
            g_TOBtlStatusWinEnt[i].mpColor = 0;

            if (MsGetChrLimitGaugeMax(g_TOBtlStatusWinChrIds[i]) > 0) {
                int gauge = MsGetChrLimitGauge(g_TOBtlStatusWinChrIds[i]);
                int gaugeMax = MsGetChrLimitGaugeMax(g_TOBtlStatusWinChrIds[i]);
                g_TOBtlStatusWinEnt[i].gaugeTargetWidth = (gauge * g_TOBtlGaugeFillW) / gaugeMax;
            } else {
                g_TOBtlStatusWinEnt[i].gaugeTargetWidth = 0;
            }
            if (g_TOBtlStatusWinEnt[i].gaugeWidth < g_TOBtlStatusWinEnt[i].gaugeTargetWidth) {
                g_TOBtlStatusWinEnt[i].gaugeWidth += BTL_GAUGE_FILL_STEP;
            }
            if (g_TOBtlStatusWinEnt[i].gaugeWidth > g_TOBtlStatusWinEnt[i].gaugeTargetWidth) {
                g_TOBtlStatusWinEnt[i].gaugeWidth = g_TOBtlStatusWinEnt[i].gaugeTargetWidth;
            }
        }
    }
}

extern s32 g_TOBtlStatusWinColorA0;
extern s32 g_TOBtlStatusWinColorA1;
extern s32 g_TOBtlStatusWinColorB0;
extern s32 g_TOBtlStatusWinColorB1;

void ToMakeBtlEasyEdgeFontChrName(int x0, int y0, int x1, int y1, u32 c0, u32 c1);
void TOBtlDrawStatusLimitGauge(int fillW, int x, int y);

/* Mark behind a row: a bar with a light upper and a dark lower edge, both fade in over the first 50 pixels */
#define DRAW_ROW_MARK(x, y, width, color) \
    { \
        TOMkpShapePair(MENU_SHAPE_STATUS_MARK, MENU_SHAPE_STATUS_MARK_BAR, x, y, width, color[0], color[1]); \
        ToMakeBtlEasyEdgeFontChrName(x, y, x + 0x32, y, 0x00808080, 0x80A0A0A0); \
        ToMakeBtlEasyEdgeFontChrName(x + 0x32, y, x + 0x32 + width, y, 0x80A0A0A0, 0x80A0A0A0); \
        ToMakeBtlEasyEdgeFontChrName(x, y + 0x13, x + 0x32, y + 0x13, 0x00808080, 0x80000000); \
        ToMakeBtlEasyEdgeFontChrName(x + 0x32, y + 0x13, x + 0x32 + width, y + 0x13, 0x80000000, 0x80000000); \
    }

#ifdef FFX_MSG_EARLY
#define DRAW_ROW_NAME_JP(i, x, y) \
    { \
        w = TOTextWidth12Raw(MsGetRamChrName(g_TOBtlStatusWinChrIds[i])); \
        TOMkpStrFontMCodeColour(MsGetRamChrName(g_TOBtlStatusWinChrIds[i]), x - w, y, g_TOBtlStatusWinEnt[i].hpColor); \
    }
#else
#define DRAW_ROW_NAME_JP(i, x, y) \
    { \
        w = TOGetTextWidth(MsGetSaveChrName(g_TOBtlStatusWinChrIds[i]), 1); \
        TOMkpMesFont1612Grey(MsGetSaveChrName(g_TOBtlStatusWinChrIds[i]), x - w, y, g_TOBtlStatusWinEnt[i].hpColor, 1); \
    }
#endif

/* Name of the character in row i, its right end at x. Uses w and h. */
#ifdef FFX_TARGET_JP
#define DRAW_ROW_NAME DRAW_ROW_NAME_JP
#else
#define DRAW_ROW_NAME(i, x, y) \
    { \
        if (TO_USE_JAPANESE_FONT()) { \
            DRAW_ROW_NAME_JP(i, x, y); \
        } else { \
            _TOGetMessageWH(0, MsGetRamChrName(g_TOBtlStatusWinChrIds[i]), &w, &h, 0, 0); \
            TOMkpBaseMesFont(MsGetRamChrName(g_TOBtlStatusWinChrIds[i]), x - w, y, g_TOBtlStatusWinEnt[i].hpColor); \
        } \
    }
#endif

void TOBtlDrawStatusWin(void)
{
    s16 pos[2];
    s32 activeColor[2];
    s32 targetColor[2];
    s16 namePos[2];
    s16 plateRect[4];
    u8 plateColor[4];
    s16 hpIconPos[2];
    s16 hpValuePos[2];
    s16 mpIconPos[2];
    s16 mpValuePos[2];
    s16 gaugeFrameRect[4];
    s16 gaugeFillRect[4];
    s16 w;
    s16 h;
    s16 width;
    int i;

    TOMakePktScissor(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    for (i = 0; i < STATUS_ROWS; i++) {
        if (g_TOBtlStatusWinChrIds[i] != BTL_NO_ACTOR) {
            pos[0] = g_TOBtlStatusWinX;
            pos[1] = g_TOBtlStatusWinY + i * g_TOBtlStatusWinRowStep;
            width = g_TOBtlStatusWinWidth;
            activeColor[0] = g_TOBtlStatusWinColorA0;
            activeColor[1] = g_TOBtlStatusWinColorA1;
            targetColor[0] = g_TOBtlStatusWinColorB0;
            targetColor[1] = g_TOBtlStatusWinColorB1;
            namePos[0] = pos[0] + g_TOBtlStatusWinPartOfsX;
            namePos[1] = pos[1] + g_TOBtlStatusWinPartOfsY;
            plateRect[0] = pos[0] + g_TOBtlStatusWinParamOfsX;
            plateRect[1] = pos[1] + g_TOBtlStatusWinParamOfsY;
            plateRect[2] = g_TOBtlParamPlateW;
            plateRect[3] = g_TOBtlStatusWinParamOfsY;
            plateColor[0] = g_TOBtlParamPlateColorR;
            plateColor[1] = g_TOBtlParamPlateColorG;
            plateColor[2] = g_TOBtlParamPlateColorB;
            plateColor[3] = g_TOBtlParamPlateColorA;
            hpIconPos[0] = g_TOBtlParamPlateHpIconOfsX + plateRect[0];
            hpIconPos[1] = g_TOBtlParamPlateHpIconOfsY + plateRect[1];
            hpValuePos[0] = g_TOBtlParamPlateHpValueOfsX + plateRect[0];
            hpValuePos[1] = g_TOBtlParamPlateHpValueOfsY + plateRect[1];
            mpIconPos[0] = g_TOBtlParamPlateMpIconOfsX + plateRect[0];
            mpIconPos[1] = g_TOBtlParamPlateMpIconOfsY + plateRect[1];
            mpValuePos[0] = g_TOBtlParamPlateMpValueOfsX + plateRect[0];
            mpValuePos[1] = g_TOBtlParamPlateMpValueOfsY + plateRect[1];
            gaugeFrameRect[0] = g_TOBtlGaugeFrameX + plateRect[0];
            gaugeFrameRect[1] = g_TOBtlGaugeFrameY + plateRect[1];
            gaugeFrameRect[2] = g_TOBtlGaugeFrameW;
            gaugeFrameRect[3] = g_TOBtlGaugeFrameH;
            gaugeFillRect[0] = g_TOBtlGaugeFillOfsX + gaugeFrameRect[0];
            gaugeFillRect[1] = g_TOBtlGaugeFillOfsY + gaugeFrameRect[1];
            gaugeFillRect[2] = g_TOBtlGaugeFillW;
            gaugeFillRect[3] = g_TOBtlGaugeFillH;

            switch (g_TOBtlStatusWinMode) {
            case STATUS_ACTIVE:
                if (g_TOBtlActiveChrIdx == g_TOBtlStatusWinChrIds[i]) {
                    DRAW_ROW_MARK(pos[0], pos[1], width, activeColor);
                }
                DRAW_ROW_NAME(i, namePos[0], namePos[1]);
                TOMkpShapeXY(MENU_SHAPE_A2(MENU_SHAPE_HP), hpIconPos[0], hpIconPos[1]);
                TOMkpValueFontMClutRight(g_TOBtlStatusWinEnt[i].displayedHp, hpValuePos[0], hpValuePos[1], g_TOBtlStatusWinEnt[i].hpColor);
                TOMkpShapeXY(MENU_SHAPE_A2(MENU_SHAPE_MP), mpIconPos[0], mpIconPos[1]);
                TOMkpValueFontMClutRight(g_TOBtlStatusWinEnt[i].displayedMp, mpValuePos[0], mpValuePos[1], g_TOBtlStatusWinEnt[i].mpColor);
                TOBtlDrawStatusLimitGauge(g_TOBtlStatusWinEnt[i].gaugeWidth, gaugeFrameRect[0], gaugeFrameRect[1]);
                break;
            case STATUS_TARGET_HP:
                if ((toTarget.selectedMask >> g_TOBtlStatusWinChrIds[i]) & 1) {
                    DRAW_ROW_MARK(pos[0], pos[1], width, targetColor);
                }
                DRAW_ROW_NAME(i, namePos[0], namePos[1]);
                TOMkpShapeXY(MENU_SHAPE_A2(MENU_SHAPE_HP), hpIconPos[0], hpIconPos[1]);
                TOMkpValueFontMClutRight(g_TOBtlStatusWinEnt[i].displayedHp, hpValuePos[0], hpValuePos[1], g_TOBtlStatusWinEnt[i].hpColor);
                TOMkpEasyStrFontM(g_TOBtlValueSlashStr, hpValuePos[0] + 8, hpValuePos[1]);
                EE_PROTO(void (*)(int, int, int), TOMkpValueFontMClutRight)(MsGetRamChrHPmax(g_TOBtlStatusWinChrIds[i]), mpValuePos[0], mpValuePos[1] HOST_ONLY(, g_TOBtlStatusWinEnt[i].hpColor)); /* bug of the original: no colour */
                break;
            case STATUS_TARGET_MP:
                if ((toTarget.selectedMask >> g_TOBtlStatusWinChrIds[i]) & 1) {
                    DRAW_ROW_MARK(pos[0], pos[1], width, targetColor);
                }
                DRAW_ROW_NAME(i, namePos[0], namePos[1]);
                TOMkpShapeXY(MENU_SHAPE_A2(MENU_SHAPE_MP), hpIconPos[0], hpIconPos[1]);
                TOMkpValueFontMClutRight(g_TOBtlStatusWinEnt[i].displayedMp, hpValuePos[0], hpValuePos[1], g_TOBtlStatusWinEnt[i].hpColor);
                TOMkpEasyStrFontM(g_TOBtlValueSlashStr, hpValuePos[0] + 8, hpValuePos[1]);
                EE_PROTO(void (*)(int, int, int), TOMkpValueFontMClutRight)(MsGetRamChrMPmax(g_TOBtlStatusWinChrIds[i]), mpValuePos[0], mpValuePos[1] HOST_ONLY(, g_TOBtlStatusWinEnt[i].hpColor)); /* bug of the original: no colour */
                break;
            case STATUS_TARGET_EFFECTS:
                if ((toTarget.selectedMask >> g_TOBtlStatusWinChrIds[i]) & 1) {
                    DRAW_ROW_MARK(pos[0], pos[1], width, targetColor);
                }
                DRAW_ROW_NAME(i, namePos[0], namePos[1]);
                if (g_TOBtlStatusWinEnt[i].statusCount != 0) {
                    if (g_TOBtlStatusWinEnt[i].statusTimer-- <= 0) {
                        g_TOBtlStatusWinEnt[i].statusTimer = INFO_STATUS_DELAY;
                        if (++g_TOBtlStatusWinEnt[i].statusIndex >= g_TOBtlStatusWinEnt[i].statusCount) {
                            g_TOBtlStatusWinEnt[i].statusIndex = 0;
                        }
                    }
                    if (TO_USE_JAPANESE_FONT()) {
                        TOMkpStrFontMCode(MsMenuGetText(MENU_TEXT_MENU1, g_TOBtlStatusWinEnt[i].statusText[g_TOBtlStatusWinEnt[i].statusIndex], 1), hpIconPos[0], hpValuePos[1]);
                    } else {
                        TOMkpBaseMesFontPlain(MsMenuGetText(MENU_TEXT_MENU1, g_TOBtlStatusWinEnt[i].statusText[g_TOBtlStatusWinEnt[i].statusIndex], 1), hpIconPos[0], hpValuePos[1]);
                    }
                }
                break;
            }
        }
    }
}

void TOBtlSetStatusWinMode(s8 mode)
{
    g_TOBtlStatusWinMode = mode;
}
