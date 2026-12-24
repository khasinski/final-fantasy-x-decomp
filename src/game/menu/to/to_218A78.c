/* tu_243 0x218a78-0x21d048: low; ~TOBtlDrawInfoWin (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_work_addr.h"
#include "ffx/battle_menu_ext.h"
#include "ffx/menu_queue.h"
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

void TOMkpBtlRatioNumber(float value, int x, int y, u32 color);
void TOBtlSetInfoWinMes(int chr);

extern u16 g_TOBtlInfoWinMesLastTarget;

extern char g_TOBtlValueSlashStr[];
void TOBtlDrawGradientBarThreePart(int x, int y, int w, int h, int bar);
void TOBtlDrawInfoWinElementLamp(int chr, int kind, int x, int y);
void TOBtlDrawInfoWinStatus(int unusedChr, int x, int y);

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
        weak = TOBtlElementLampFlags(chr, 0);
        absorbed = TOBtlElementLampFlags(chr, 1);
        immune = TOBtlElementLampFlags(chr, 2);
        halved = TOBtlElementLampFlags(chr, 3);
        h = 0x16;
        if (weak != 0) {
            h = 0x26;
        }
        if (absorbed != 0) {
            h += 0x10;
        }
        if (immune != 0) {
            h += 0x10;
        }
        if (halved != 0) {
            h += 0x10;
        }
        if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
            if (g_TOBtlInfoWinParam.statusCount > 0) {
                h += 0x12;
            }
        } else {
            if (g_TOBtlInfoWinParam.statusCount > 0) {
                h += 0x18;
            }
        }
        TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
        TOMkpBtlWindowFrame(x, y, 0xA9, h);
        TOMkpShapeXY(0x1AA, x + 0x24, y);
        rowY = y + 3;
        rowX = x + 3;
        hpY = rowY + 2;
        TOMkpShapeXY(0xE9, rowX + 2, hpY);
        TOMkpValueFont3d80(MsGetRamChrHP(chr), rowX + 0x54, hpY, 0);
        TOMkpFont3d80String(g_TOBtlValueSlashStr, rowX + 0x5A, hpY);
        TOMkpValueFont3d80(MsGetRamChrHPmax(chr), rowX + 0xA0, hpY, 0);
        rowY += 0x10;
        if (weak != 0) {
            TOBtlDrawGradientBarThreePart(rowX, rowY, 0xA3, 0x10, 0);
            TOBtlDrawGradientBarThreePart(rowX, rowY, 0xA3, 1, 6);
            TOBtlDrawInfoWinElementLamp(chr, 0, rowX, rowY);
            rowY += 0x10;
        }
        if (absorbed != 0) {
            TOBtlDrawGradientBarThreePart(rowX, rowY, 0xA3, 0x10, 1);
            TOBtlDrawGradientBarThreePart(rowX, rowY, 0xA3, 1, 6);
            TOBtlDrawInfoWinElementLamp(chr, 1, rowX, rowY);
            rowY += 0x10;
        }
        if (immune != 0) {
            TOBtlDrawGradientBarThreePart(rowX, rowY, 0xA3, 0x10, 2);
            TOBtlDrawGradientBarThreePart(rowX, rowY, 0xA3, 1, 6);
            TOBtlDrawInfoWinElementLamp(chr, 2, rowX, rowY);
            rowY += 0x10;
        }
        if (halved != 0) {
            TOBtlDrawGradientBarThreePart(rowX, rowY, 0xA3, 0x10, 3);
            TOBtlDrawGradientBarThreePart(rowX, rowY, 0xA3, 1, 6);
            TOBtlDrawInfoWinElementLamp(chr, 3, rowX, rowY);
            rowY += 0x10;
        }
        if (g_TOBtlInfoWinParam.statusCount > 0) {
            rowY += 2;
            if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
                TOBtlDrawGradientBarThreePart(rowX, rowY, 0xA3, 0x10, 5);
            } else {
                TOBtlDrawGradientBarThreePart(rowX, rowY, 0xA3, 0x16, 5);
            }
            TOBtlDrawInfoWinStatus(chr, rowX, rowY + 2);
            rowY += 0x10; /* as after each part; without it the call becomes a jump */
        }
    }
}

void TOBtlInitInfoWinMes(void)
{
    int i;

    g_TOBtlInfoWinMesOpen = 0;
    g_TOBtlInfoWinMesLastTarget = 0xFF;
    g_TOBtlInfoWinMesOriginX = (u16)g_TOBtlHelpMesWH[0] + 0x50;
    g_TOBtlInfoWinMesOriginY = 0xC;
    g_TOBtlInfoWinMesScissorX1 = (u16)g_TOBtlHelpMesWH[0] + 0x50;
    g_TOBtlInfoWinMesScissorY1 = 0xC;
    g_TOBtlInfoWinMesScissorX2 = 0x1AE;
    g_TOBtlInfoWinMesScissorY2 = 0x24;
    g_TOBtlInfoWinMesCount = 0;
    for (i = 0; i < 4; i++) {
        g_TOBtlInfoWinMesPopups[i].state = 0;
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
    BattleMessagePopup popups[4];
    int i;
    int count;

    if (g_TOBtlMenuWindowStack[g_BtlActionDepth].isTarget != 1) {
        g_TOBtlInfoWinMesOpen = 0;
        return;
    }
    if (MsMenuCheckLook() == -1 && (u16)(toTarget.selectedId - 0x14) < 8) {
        if (g_TOBtlInfoWinMesLastTarget != (u16)toTarget.selectedId) {
            TOBtlSetInfoWinMes((u16)toTarget.selectedId);
            g_TOBtlInfoWinMesLastTarget = (u16)toTarget.selectedId;
        }
        g_TOBtlInfoWinMesOpen = 1;
    } else {
        g_TOBtlInfoWinMesOpen = 0;
    }
    if (MsMenuCheckChrLive((u16)toTarget.selectedId) == 1 && (u16)(toTarget.selectedId - 0x14) < 8) {
        if (g_TOBtlInfoWinMesLastTarget != (u16)toTarget.selectedId) {
            TOBtlSetInfoWinMes((u16)toTarget.selectedId);
            g_TOBtlInfoWinMesLastTarget = (u16)toTarget.selectedId;
        }
        g_TOBtlInfoWinMesOpen = 1;
    }
    if (g_TOBtlInfoWinMesPopups[0].state == 8) {
        return;
    }
    memset(popups, 0, sizeof(popups));
    for (i = 0; i < 4; i++) {
        if (g_TOBtlInfoWinMesPopups[i].state != 0) {
            g_TOBtlInfoWinMesPopups[i].x -= 2;
        }
    }
    for (i = 0; i < 3; i++) {
        if (g_TOBtlInfoWinMesPopups[i].state == 2 && g_TOBtlInfoWinMesPopups[i].x + g_TOBtlInfoWinMesPopups[i].textWidth < g_TOBtlInfoWinMesScissorX2 - 0x14) {
            g_TOBtlInfoWinMesPopups[i + 1].state = 2;
            g_TOBtlInfoWinMesPopups[i + 1].x = g_TOBtlInfoWinMesScissorX2;
            g_TOBtlInfoWinMesPopups[i + 1].text = g_TOBtlInfoWinMesPopups[i].text;
            g_TOBtlInfoWinMesPopups[i + 1].y = g_TOBtlInfoWinMesPopups[i].y;
            g_TOBtlInfoWinMesPopups[i + 1].textWidth = g_TOBtlInfoWinMesPopups[i].textWidth;
            g_TOBtlInfoWinMesPopups[i].state = 3;
        }
    }
    for (i = 0; i < 4; i++) {
        if (g_TOBtlInfoWinMesPopups[i].state == 3 && g_TOBtlInfoWinMesPopups[i].x + g_TOBtlInfoWinMesPopups[i].textWidth < g_TOBtlInfoWinMesScissorX1) {
            g_TOBtlInfoWinMesPopups[i].state = 0;
        }
    }
    count = 0;
    for (i = 0; i < 4; i++) {
        if (g_TOBtlInfoWinMesPopups[i].state != 0) {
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
        for (i = 0; i < 4; i++) {
            if (g_TOBtlInfoWinMesPopups[i].state != 0) {
                TOMkpBaseMesFontPlain(g_TOBtlInfoWinMesPopups[i].text, g_TOBtlInfoWinMesPopups[i].x, g_TOBtlInfoWinMesPopups[i].y);
            }
        }
        TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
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
    g_TOBtlInfoWinParam.framesLeft = 0x14;
    g_TOBtlInfoWinParam.statusIndex = 0;
    g_TOBtlInfoWinParam.statusCount = 0;
    g_TOBtlInfoWinParam.hp = MsGetRamChrHP(chr);
    g_TOBtlInfoWinParam.maxHp = MsGetRamChrHPmax(chr);
    bits = MsMenuBitStatus(g_TOBtlInfoWinParam.character);
    for (i = 0; i < 0xC; i++) {
        if ((bits >> i) & 1) {
            g_TOBtlInfoWinParam.statusText[g_TOBtlInfoWinParam.statusCount++] = i + 0x1006;
        }
    }
    turns = MsMenuCountStatus(g_TOBtlInfoWinParam.character);
    for (i = 0; i < BTL_TIMED_COUNT; i++) {
        if (turns[i] != 0) {
            g_TOBtlInfoWinParam.statusText[g_TOBtlInfoWinParam.statusCount++] = i + 0x1012;
        }
    }
    bits = MsMenuBitStatus2(g_TOBtlInfoWinParam.character);
    for (i = 0; i < 0xF; i++) {
        if ((bits >> i) & 1) {
            g_TOBtlInfoWinParam.statusText[g_TOBtlInfoWinParam.statusCount++] = i + 0x1020;
        }
    }
    text = MsGetMenuChrInfo(chr, 1);
    _TOGetMessageWH(0, text, &w, &h, 0, 0);
    g_TOBtlInfoWinMesPopups[0].state = 2;
    g_TOBtlInfoWinMesPopups[0].textWidth = w;
    g_TOBtlInfoWinMesPopups[0].text = text;
    g_TOBtlInfoWinMesCount = 1;
}

void TOBtlSetInfoWinMes(int chr)
{
    s16 size[2];
    u8 *text;

    TOBtlInitInfoWinMes();
    text = MsGetMenuChrInfo(chr, 1);
    _TOGetMessageWH(0, text, &size[0], &size[1], 0, 0);
    if (size[0] < g_TOBtlInfoWinMesPopups[0].windowWidth) {
        g_TOBtlInfoWinMesPopups[0].state = 8;
    } else {
        g_TOBtlInfoWinMesPopups[0].state = 2;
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
    case 0:
        elements = MsMenuWeakElement(chr);
        break;
    case 1:
        elements = MsMenuAbsElement(chr);
        break;
    case 2:
        elements = MsMenuInvElement(chr);
        break;
    case 3:
        elements = MsMenuHalfElement(chr);
        break;
    }
    return elements;
}

void TOBtlDrawInfoWinElementLamp(int chr, int kind, int x, int y)
{
    V4Rect4 icon = g_TOBtlElementLampIconShapeIds;
    V4Rect4 off = g_TOBtlElementLampOffShapeIds;
    u32 elements = TOBtlElementLampFlags(chr, kind);

    TOMkpShapeXY(icon.v[kind], x + 0x18, y);
    if (!(elements & BTL_ELEM_FIRE)) {
        TOMkpShapeXY(off.v[0], x + 0x18, y);
    }
    if (!((elements >> 2) & 1)) {
        TOMkpShapeXY(off.v[1], x + 0x18, y);
    }
    if (!((elements >> 3) & 1)) {
        TOMkpShapeXY(off.v[2], x + 0x18, y);
    }
    if (!((elements >> 1) & 1)) {
        TOMkpShapeXY(off.v[3], x + 0x18, y);
    }
}

void TOBtlDrawInfoWinStatus(int unusedChr, int x, int y)
{
    int size[2];
    u8 *text;

    if (--g_TOBtlInfoWinParam.framesLeft == -1) {
        g_TOBtlInfoWinParam.framesLeft = 0x14;
        if (++g_TOBtlInfoWinParam.statusIndex == g_TOBtlInfoWinParam.statusCount) {
            g_TOBtlInfoWinParam.statusIndex = 0;
        }
    }
    text = MsMenuGetText(1, g_TOBtlInfoWinParam.statusText[g_TOBtlInfoWinParam.statusIndex], 1);
    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
        TOTextWidth12Out(text, &size[0]);
        TOMkpStrFontMCode(text, x + (0xA9 - size[0]) / 2, y);
    } else {
        _TOGetMessageWH(0, text, (s16 *)&size[0], (s16 *)&size[1], 0, 0);
        TOMkpBaseMesFontPlain(text, x + (0xA9 - size[0]) / 2, y);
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
    s16 middleW = w - 0x50;
    int middleX;

    TOSetPolyG4A_XYWH(&quad, x, y, 0x28, h);
    TOSetPolyG4A_RGBA(&quad, 0, palette.c[bar][0][0], palette.c[bar][0][1], palette.c[bar][0][2], palette.c[bar][0][3]);
    TOSetPolyG4A_RGBA(&quad, 1, palette.c[bar][1][0], palette.c[bar][1][1], palette.c[bar][1][2], palette.c[bar][1][3]);
    TOSetPolyG4A_RGBA(&quad, 2, palette.c[bar][0][0], palette.c[bar][0][1], palette.c[bar][0][2], palette.c[bar][0][3]);
    TOSetPolyG4A_RGBA(&quad, 3, palette.c[bar][1][0], palette.c[bar][1][1], palette.c[bar][1][2], palette.c[bar][1][3]);
    TODrawPolyG4A(&quad);

    middleX = x + 0x28;
    TOSetPolyG4A_XYWH(&quad, middleX, y, middleW, h);
    TOSetPolyG4A_RGBA(&quad, 0, palette.c[bar][1][0], palette.c[bar][1][1], palette.c[bar][1][2], palette.c[bar][1][3]);
    TOSetPolyG4A_RGBA(&quad, 1, palette.c[bar][2][0], palette.c[bar][2][1], palette.c[bar][2][2], palette.c[bar][2][3]);
    TOSetPolyG4A_RGBA(&quad, 2, palette.c[bar][1][0], palette.c[bar][1][1], palette.c[bar][1][2], palette.c[bar][1][3]);
    TOSetPolyG4A_RGBA(&quad, 3, palette.c[bar][2][0], palette.c[bar][2][1], palette.c[bar][2][2], palette.c[bar][2][3]);
    TODrawPolyG4A(&quad);

    TOSetPolyG4A_XYWH(&quad, middleX + middleW, y, 0x28, h);
    TOSetPolyG4A_RGBA(&quad, 0, palette.c[bar][2][0], palette.c[bar][2][1], palette.c[bar][2][2], palette.c[bar][2][3]);
    TOSetPolyG4A_RGBA(&quad, 1, palette.c[bar][3][0], palette.c[bar][3][1], palette.c[bar][3][2], palette.c[bar][3][3]);
    TOSetPolyG4A_RGBA(&quad, 2, palette.c[bar][2][0], palette.c[bar][2][1], palette.c[bar][2][2], palette.c[bar][2][3]);
    TOSetPolyG4A_RGBA(&quad, 3, palette.c[bar][3][0], palette.c[bar][3][1], palette.c[bar][3][2], palette.c[bar][3][3]);
    TODrawPolyG4A(&quad);
}

void TOBtlSetLibraWindowParam(int chr)
{
    int i;
    u8 *resist;
    u16 flags;

    g_TOBtlLibraState.info.framesLeft = 20;
    g_TOBtlLibraState.info.character = chr;
    g_TOBtlLibraState.info.statusIndex = 0;
    g_TOBtlLibraState.info.statusCount = 0;
    g_TOBtlLibraState.info.hp = MsGetRamChrHP(chr);
    g_TOBtlLibraState.info.maxHp = MsGetRamChrHPmax(chr);
    resist = MsMenuDefBitStatus(chr);
    for (i = 0; i < 12; i++) {
        if (i == BTL_ST_THREATEN) {
            if (resist[BTL_ST_THREATEN] == 0) {
                g_TOBtlLibraState.info.statusText[g_TOBtlLibraState.info.statusCount++] = 0x1011;
            }
        } else {
            if (resist[i] == 0xFF) {
                g_TOBtlLibraState.info.statusText[g_TOBtlLibraState.info.statusCount++] = i + 0x1006;
            }
        }
    }
    resist = MsMenuDefCountStatus(chr);
    for (i = 0; i < BTL_TIMED_COUNT; i++) {
        if (resist[i] == 0xFF) {
            g_TOBtlLibraState.info.statusText[g_TOBtlLibraState.info.statusCount++] = i + 0x1012;
        }
    }
    flags = MsMenuDefBitStatus2(chr);
    for (i = 0; i < 15; i++) {
        if (i != BTL_ST2_AUTO_LIFE && ((flags >> i) & 1)) {
            g_TOBtlLibraState.info.statusText[g_TOBtlLibraState.info.statusCount++] = i + 0x1020;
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
    TOSeqGetRect(2, g_TOBtlLibraSeqDum28, &g_TOBtlLibraWinRectX, &g_TOBtlLibraWinRectY, &g_TOBtlLibraWinRectW, &g_TOBtlLibraWinRectH);
    TOSeqGetRect(2, g_TOBtlLibraSeqDum29, &g_TOBtlLibraNameRectX, &g_TOBtlLibraNameRectY, &g_TOBtlLibraNameRectW, &g_TOBtlLibraNameRectH);
    TOSeqGetPoint(2, g_TOBtlLibraSeqDumm2, &g_TOBtlLibraHpX, &g_TOBtlLibraHpY);
    TOSeqGetPoint(2, g_TOBtlLibraSeqDum37, &g_TOBtlLibraShape1F8X, &g_TOBtlLibraShape1F8Y);
    TOSeqGetPoint(2, g_TOBtlLibraSeqDumm37, &g_TOBtlLibraStrValueX, &g_TOBtlLibraStrValueY);
    TOSeqGetPoint(2, g_TOBtlLibraSeqDum38, &g_TOBtlLibraShape1F9X, &g_TOBtlLibraShape1F9Y);
    TOSeqGetPoint(2, g_TOBtlLibraSeqDumm38, &g_TOBtlLibraMagValueX, &g_TOBtlLibraMagValueY);
    TOSeqGetPoint(2, g_TOBtlLibraSeqDumm3, &g_TOBtlLibraElementX, &g_TOBtlLibraElementY);
    TOSeqGetPoint(2, g_TOBtlLibraSeqDumm1, &g_TOBtlLibraShape1FAX, &g_TOBtlLibraShape1FAY);
    TOSeqGetRect(2, g_TOBtlLibraSeqDum39, &g_TOBtlLibraTextRectX, &g_TOBtlLibraTextRectY, &g_TOBtlLibraTextRectW, &g_TOBtlLibraTextRectH);
    TOSeqGetRect(2, g_TOBtlLibraSeqDum30, &g_TOBtlLibraRightRectX, &g_TOBtlLibraRightRectY, &g_TOBtlLibraRightRectW, &g_TOBtlLibraRightRectH);
    memset(&g_TOBtlLibraState, 0, sizeof(LibraState));
    g_TOBtlLibraState.phase = 0;
}

void TOBtlCtrlLibraWindow(void)
{
    switch (g_TOBtlLibraState.phase) {
    case 0:
        break;
    case 1:
        TOSeqStartSceneDrawContinue(2, g_TOBtlLibraSeqBlib);
        g_TOBtlLibraState.phase++;
        break;
    case 2:
        if (TOSeqCheckTermScene(2, g_TOBtlLibraSeqBlib) == 1) {
            g_TOBtlLibraState.phase++;
        }
        break;
    case 4:
        if (!(g_TOMenuPadTrigger & OP_PAD_CIRCLE)) {
            break;
        }
        SndPlayClick(1);
        /* fallthrough */
    case 3:
    case 6:
        g_TOBtlLibraState.phase++;
        break;
    case 7:
        TOSeqStopScene(2, g_TOBtlLibraSeqBlib);
        g_TOBtlLibraState.phase++;
        break;
    case 8:
        g_TOBtlLibraState.phase = 0;
        break;
    }
}

void TOBtlDrawLibraWindow(void)
{
    switch (g_TOBtlLibraState.phase) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        _TOBtlDrawLibraLeft(g_TOBtlLibraWinRectX, g_TOBtlLibraWinRectY);
        _TOBtlDrawLibraRight(g_TOBtlLibraWinRectX, g_TOBtlLibraWinRectY);
        break;
    case 7:
    case 8:
        break;
    }
}

void TOBtlOpenLibraWindow(int chr)
{
    g_TOBtlLibraState.phase = 1;
    g_TOBtlLibraState.info.character = chr;
    TOBtlSetLibraWindowParam(chr);
}

void TOBtlLibraSetState6(void)
{
    g_TOBtlLibraState.phase = 6;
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
    TOMkpShapeXY(0xE9, partX, partY);
    valueY = partY + 1;
    TOMkpValueFont3d80(MsGetRamChrHP(g_TOBtlLibraState.info.character), partX + 0x50, valueY, 0);
    TOMkpFont3d80String(g_TOBtlValueSlashStr, partX + 0x55, valueY);
    TOMkpValueFont3d80(MsGetRamChrHPmax(g_TOBtlLibraState.info.character), partX + 0x9B, valueY, 0);
    TOMkpShapeXY(0x1F8, g_TOBtlLibraWinRectX + g_TOBtlLibraShape1F8X, g_TOBtlLibraWinRectY + g_TOBtlLibraShape1F8Y);
    TOMkpValueFontMClutRight(MsGetRamChrStr(g_TOBtlLibraState.info.character), x + g_TOBtlLibraStrValueX, y + g_TOBtlLibraStrValueY, 0);
    TOMkpShapeXY(0x1F9, g_TOBtlLibraWinRectX + g_TOBtlLibraShape1F9X, g_TOBtlLibraWinRectY + g_TOBtlLibraShape1F9Y);
    TOMkpValueFontMClutRight(MsGetRamChrMag(g_TOBtlLibraState.info.character), x + g_TOBtlLibraMagValueX, y + g_TOBtlLibraMagValueY, 0);
    partX = x + g_TOBtlLibraElementX;
    partY = y + g_TOBtlLibraElementY;
    for (i = 0; i < 4; i++) {
        TOBtlDrawGradientBarThreePart(partX, partY, 0xA3, 0x10, i);
        TOBtlDrawGradientBarThreePart(partX, partY, 0xA3, 1, 6);
        TOBtlDrawInfoWinElementLamp(g_TOBtlLibraState.info.character, i, partX, partY);
        partY += 0x10;
    }
    TOBtlDrawGradientBarThreePart(partX, partY, 0xA3, 1, 6);
    TOMkpShapeXY(0x1FA, x + g_TOBtlLibraShape1FAX, y + g_TOBtlLibraShape1FAY);
    if (g_TOBtlLibraState.info.statusCount > 0) {
        u8 *text;
        g_TOBtlLibraState.info.framesLeft--;
        if (g_TOBtlLibraState.info.framesLeft == -1) {
            g_TOBtlLibraState.info.framesLeft = 20;
            g_TOBtlLibraState.info.statusIndex++;
            if (g_TOBtlLibraState.info.statusIndex == g_TOBtlLibraState.info.statusCount) {
                g_TOBtlLibraState.info.statusIndex = 0;
            }
        }
        text = MsMenuGetText(1, g_TOBtlLibraState.info.statusText[g_TOBtlLibraState.info.statusIndex], 1);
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

    text = MsGetMenuChrInfo((s32) g_TOBtlLibraChr, 2);
    _TOGetMessageWH(0, text, &size[0], &size[1], 0, 0);
    widthDiff = g_TOBtlLibraRightRectW - size[0];
    heightDiff = g_TOBtlLibraRightRectH - size[1];
    TOMkpBaseMesFontPlain(text, x + g_TOBtlLibraRightRectX + widthDiff / 2, y + g_TOBtlLibraRightRectY + heightDiff / 2);
}

void TOBtlInitLimitTimer(void)
{
    g_TOBtlLimitTimer.unk08 = 0;
    g_TOBtlLimitTimer.elapsedFrames = 0;
    g_TOBtlLimitTimer.duration = 0;
    g_TOBtlLimitTimer.remaining = 0;
    g_TOBtlLimitTimer.displayed = 0;
    TOSeqGetPoint(2, g_TOBtlLimitTimerSeqDum201, &g_TOBtlLimitTimer.x, &g_TOBtlLimitTimer.y);
    g_TOBtlLimitTimer.state = 0;
    if (SndIsSepPlay(0x8000004E) != 0) {
        SndSepStop(0x8000004E);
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
    g_TOBtlLimitTimer.state = 1;
}

void TOBtlCtrlLimitTimer(void)
{
    int hundredths;

    if (g_TOBtlLimitTimer.state == 2) {
        g_TOBtlLimitTimer.elapsedFrames += 1.0f;
        if (TOGetFFXVideoMode() == 0) {
            g_TOBtlLimitTimer.remaining = g_TOBtlLimitTimer.duration - g_TOBtlLimitTimer.elapsedFrames / 30.0f;
        } else {
            g_TOBtlLimitTimer.remaining = g_TOBtlLimitTimer.duration - g_TOBtlLimitTimer.elapsedFrames / 25.0f;
        }
        if (g_TOBtlLimitTimer.remaining <= 0.0) {
            g_TOBtlLimitTimer.remaining = 0.0f;
            g_TOBtlLimitTimer.displayed = 0.0f;
        } else {
            hundredths = MsRnd() % 10;
            g_TOBtlLimitTimer.displayed = (float)((int)(g_TOBtlLimitTimer.remaining * 10.0f) * 10 + hundredths) / 100.0f;
        }
    }
}

void TOBtlDrawLimitTimer(void)
{
    if (g_TOBtlLimitTimer.state == 0) {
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
    if (g_TOBtlLimitTimer.state != 2) {
        g_TOBtlLimitTimer.state = 2;
        if (SndIsSepPlay(0x8000004E) != 0) {
            return;
        }
        SndSepPlaySimple(0x8000004E);
    }
}

void TOBtlStopLimitTimer(void)
{
    g_TOBtlLimitTimer.state = 1;
    if (SndIsSepPlay(0x8000004E)) {
        SndSepStop(0x8000004E);
    }
}

void TOBtlStandbyLimitTimer(void)
{
    g_TOBtlLimitTimer.state = 1;
    if (SndIsSepPlay(0x8000004E)) {
        SndSepStop(0x8000004E);
    }
}

void TOBtlClearLimitTimer(void)
{
    g_TOBtlLimitTimer.state = 0;
    if (SndIsSepPlay(0x8000004E)) {
        SndSepStop(0x8000004E);
    }
}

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
    TOSeqGetNum(2, g_TOBtlLimitWinSeqDum225, &g_TOBtlLimitWinTextY);
    TOInitPadData();
    TOBtlInitLimitTimer();
    memset(&g_TOBtlAuronLimitWin, 0, sizeof(g_TOBtlAuronLimitWin));
    g_TOBtlAuronLimitWin.state = 0;
    TOSeqGetPoint(2, g_TOBtlAuronLimitSeqDum217, &g_TOBtlAuronLimitWin.x, &g_TOBtlAuronLimitWin.y);
    g_TOBtlAuronLimitWin.position = 0;
    g_TOBtlAuronLimitWin.h6 = 4;
}

void TOBtlCtrlAuronLimitWindow(void)
{
    switch (g_TOBtlAuronLimitWin.state) {
    case 0:
        break;
    case 1:
        g_TOBtlAuronLimitSuccess = 0;
        TOSeqStartSceneDrawContinue(2, g_TOBtlAuronLimitSeqBauro);
        g_TOBtlAuronLimitWin.state++;
        break;
    case 2:
        if (TOSeqCheckTermScene(2, g_TOBtlAuronLimitSeqBauro) == 1) {
            TOSeqStartScene(2, g_TOBtlAuronLimitSeqBauro2);
            g_TOBtlAuronLimitWin.state++;
        }
        break;
    case 3:
        TOBtlStandbyLimitTimer();
        g_TOBtlAuronLimitWin.state++;
        break;
    case 4:
        TOBtlStartLimitTimer();
        if (TOBtlGetLimitTimerNowTime() <= 0.0f) {
            g_TOBtlAuronLimitWin.state = 7;
            break;
        }
        if (g_TOMenuPadTrigger != 0) {
            if (g_TOMenuPadTrigger == g_TOBtlAuronLimitWin.buttons[g_TOBtlAuronLimitWin.position]) {
                g_TOBtlAuronLimitWin.position++;
            } else {
                SndPlayClick(0x69);
                g_TOBtlAuronLimitWin.position = 0;
            }
            if (g_TOBtlAuronLimitWin.position >= g_TOBtlAuronLimitWin.buttonCount) {
                g_TOBtlAuronLimitWin.state = 5;
            }
        }
        break;
    case 5:
        TOBtlStopLimitTimer();
        g_TOBtlAuronLimitSuccess = 1;
        TOSeqStartScene(2, g_TOBtlAuronLimitSeqBgood);
        SndPlayClick(0x68);
        g_TOBtlAuronLimitWin.state = 6;
        break;
    case 6:
        if (TOSeqCheckTermScene(2, g_TOBtlAuronLimitSeqBgood) == 1) {
            TOSeqStopScene(2, g_TOBtlAuronLimitSeqBauro);
            TOSeqStopScene(2, g_TOBtlAuronLimitSeqBauro2);
            g_TOBtlAuronLimitWin.state = 9;
        }
        break;
    case 7:
        TOBtlStopLimitTimer();
        g_TOBtlAuronLimitSuccess = 0;
        g_TOBtlAuronLimitWin.state = 8;
        break;
    case 8:
        TOSeqStopScene(2, g_TOBtlAuronLimitSeqBauro);
        TOSeqStopScene(2, g_TOBtlAuronLimitSeqBauro2);
        g_TOBtlAuronLimitWin.state = 9;
        break;
    case 9:
        g_TOBtlAuronLimitWin.state++;
        break;
    case 10:
        MsMenuLimitSetRequest(2, g_TOBtlAuronLimitSuccess, TOBtlGetLimitTimerNowTime(), TOBtlGetLimitTimerStartTime());
        TOBtlInitLimitTimer();
        g_TOBtlAuronLimitWin.state = 0;
        break;
    }
}

void TOBtlDrawAuronLimitWindow(void)
{
    s16 size[2];
    u8 *text;
    int i;

    switch (g_TOBtlAuronLimitWin.state) {
    case 0:
    case 1:
    case 2:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        break;
    case 3:
    case 4:
        for (i = g_TOBtlAuronLimitWin.position; i < g_TOBtlAuronLimitWin.buttonCount; i++) {
            TOMkpPadButtonData(g_TOBtlAuronLimitWin.buttons[i], g_TOBtlAuronLimitWin.x + i * 30, g_TOBtlAuronLimitWin.y);
        }
        text = MsGetRomBtlText(0x3011, 0);
        _TOGetMessageWH(0, text, &size[0], &size[1], 0, 0);
        TOMkpBaseMesFont(text, (0x200 - size[0]) / 2, g_TOBtlLimitWinTextY, 0);
        break;
    }
}

void TOBtlOpenAuronLimitWindow(int kind)
{
    int level = 0;

    switch (kind) {
    case 0x22:
        level = 0;
        break;
    case 0x32:
        level = 1;
        break;
    case 0x42:
        level = 2;
        break;
    case 0x52:
        level = 3;
        break;
    }
    TOBtlSetLimitTimerDuration(NkzGetAuronLimitTime(level));
    g_TOBtlAuronLimitWin.buttons = (u16 *)NkzGetAuronLimitButtonData(level);
    for (g_TOBtlAuronLimitWin.buttonCount = 0; g_TOBtlAuronLimitWin.buttons[g_TOBtlAuronLimitWin.buttonCount] != 0xFFFF; g_TOBtlAuronLimitWin.buttonCount++) {
    }
    g_TOBtlAuronLimitWin.state = 1;
}

void TOBtlCloseAuronLimitWindow(void)
{
    g_TOBtlAuronLimitWin.state = 9;
}

s16 TOBtlGetTidusLimitWindowStatus(void)
{
    return g_TOBtlTidusLimitWin.state;
}

void TOBtlInitTidusLimitWindow(void)
{
    TOSeqGetNum(2, g_TOBtlLimitWinSeqDum225, &g_TOBtlLimitWinTextY);
    TOInitPadData();
    TOBtlInitLimitTimer();
    memset(&g_TOBtlTidusLimitWin, 0, sizeof(g_TOBtlTidusLimitWin));
    g_TOBtlTidusLimitWin.state = 0;
    TOSeqGetPoint(2, g_TOBtlTidusLimitSeqDum202, &g_TOBtlTidusLimitWin.x, &g_TOBtlTidusLimitWin.y);
    TOSeqGetNum(2, g_TOBtlTidusLimitSeqDum2021, &g_TOBtlTidusLimitWin.width);
    TOSeqGetColor(2, g_TOBtlTidusLimitSeqDum203, &g_TOBtlTidusLimitWin.targetColor);
}

void TOBtlCtrlTidusLimitWindow(void)
{
    switch (g_TOBtlTidusLimitWin.state) {
    case 0:
        break;
    case 1:
        g_TOBtlTidusLimitSuccess = 0;
        TOSeqStartSceneDrawContinue(2, g_TOBtlTidusLimitSeqBtidu);
        g_TOBtlTidusLimitWin.state++;
        break;
    case 2:
        if (TOSeqCheckTermScene(2, g_TOBtlTidusLimitSeqBtidu) == 1) {
            g_TOBtlTidusLimitWin.state++;
        }
        break;
    case 3:
        TOBtlStandbyLimitTimer();
        g_TOBtlTidusLimitWin.state++;
        break;
    case 4: {
        int previousTrigger;
        int trigger;
        int cursorX;

        TOBtlStartLimitTimer();
        previousTrigger = TkGetControlerTrigHist(0, 0, -1);
        trigger = TkGetControlerTrigHist(0, 0, 0);
        if (TOBtlGetLimitTimerNowTime() <= 0.0f) {
            g_TOBtlTidusLimitWin.state = 7;
            break;
        }
        if (previousTrigger & OP_PAD_CIRCLE) {
            cursorX = g_TOBtlTidusLimitWin.cursorX;
            if (cursorX >= g_TOBtlTidusLimitWin.targetLeft && cursorX <= g_TOBtlTidusLimitWin.targetRight) {
                g_TOBtlTidusLimitWin.state = 5;
                break;
            }
            SndPlayClick(3);
            g_TOBtlTidusLimitWin.cursorSpeed = (g_TOBtlTidusLimitWin.cursorSpeed < 0) ? -g_TOBtlTidusLimitWin.cursorSpeed : g_TOBtlTidusLimitWin.cursorSpeed;
            g_TOBtlTidusLimitWin.cursorX = g_TOBtlTidusLimitWin.x;
        } else if (trigger & OP_PAD_CIRCLE) {
            cursorX = g_TOBtlTidusLimitWin.cursorX;
            if (cursorX >= g_TOBtlTidusLimitWin.targetLeft && cursorX <= g_TOBtlTidusLimitWin.targetRight) {
                g_TOBtlTidusLimitWin.state = 5;
                break;
            }
            SndPlayClick(3);
            g_TOBtlTidusLimitWin.cursorSpeed = (g_TOBtlTidusLimitWin.cursorSpeed < 0) ? -g_TOBtlTidusLimitWin.cursorSpeed : g_TOBtlTidusLimitWin.cursorSpeed;
            g_TOBtlTidusLimitWin.cursorX = g_TOBtlTidusLimitWin.x;
        }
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
    case 5:
        TOBtlStopLimitTimer();
        g_TOBtlTidusLimitSuccess = 1;
        TOSeqStartScene(2, g_TOBtlAuronLimitSeqBgood);
        SndPlayClick(0x68);
        g_TOBtlTidusLimitWin.state = 6;
        break;
    case 6:
        if (TOSeqCheckTermScene(2, g_TOBtlAuronLimitSeqBgood) == 1) {
            TOSeqStopScene(2, g_TOBtlTidusLimitSeqBtidu);
            g_TOBtlTidusLimitWin.state = 9;
        }
        break;
    case 7:
        TOBtlStopLimitTimer();
        g_TOBtlTidusLimitSuccess = 0;
        g_TOBtlTidusLimitWin.state = 8;
        break;
    case 8:
        TOSeqStopScene(2, g_TOBtlTidusLimitSeqBtidu);
        g_TOBtlTidusLimitWin.state = 9;
        break;
    case 9:
        g_TOBtlTidusLimitWin.state++;
        break;
    case 10:
        MsMenuLimitSetRequest(0, g_TOBtlTidusLimitSuccess, TOBtlGetLimitTimerNowTime(), TOBtlGetLimitTimerStartTime());
        TOBtlInitLimitTimer();
        g_TOBtlTidusLimitWin.state = 0;
        break;
    }
}

void TOBtlDrawTidusLimitWindow(void)
{
    s16 size[2];
    u8 *text;

    switch (g_TOBtlTidusLimitWin.state) {
    case 0:
    case 1:
    case 2:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        break;
    case 3:
    case 4:
        TOMkpShapeThreePartBar(g_TOBtlTidusLimitWin.x, g_TOBtlTidusLimitWin.y, g_TOBtlTidusLimitWin.width);
        TODrawBoxXYWHC2(g_TOBtlTidusLimitWin.targetLeft, g_TOBtlTidusLimitWin.y, g_TOBtlTidusLimitWin.targetWidth, 9, g_TOBtlTidusLimitWin.targetColor, g_TOBtlTidusLimitWin.targetColor);
        TOMkpShapeXY(0x1DD, g_TOBtlTidusLimitWin.cursorX, g_TOBtlTidusLimitWin.y);
        text = MsGetRomBtlText(0x3010, 0);
        _TOGetMessageWH(0, text, &size[0], &size[1], 0, 0);
        TOMkpBaseMesFont(text, (0x200 - size[0]) / 2, g_TOBtlLimitWinTextY, 0);
        break;
    }
}

void TOBtlOpenTidusLimitWindow(int kind)
{
    int level = 0;

    switch (kind) {
    case 0x20:
        level = 0;
        break;
    case 0x30:
        level = 1;
        break;
    case 0x40:
        level = 2;
        break;
    case 0x50:
        level = 3;
        break;
    }
    TOBtlSetLimitTimerDuration(NkzGetTidusLimitTime(level));
    g_TOBtlTidusLimitWin.cursorSpeed = NkzGetTidusLimitCursorSpeed(level);
    g_TOBtlTidusLimitWin.cursorX = g_TOBtlTidusLimitWin.x;
    g_TOBtlTidusLimitWin.targetWidth = NkzGetTidusLimitTargetWidth(level);
    g_TOBtlTidusLimitWin.targetLeft = g_TOBtlTidusLimitWin.x + g_TOBtlTidusLimitWin.width / 2 - g_TOBtlTidusLimitWin.targetWidth / 2;
    g_TOBtlTidusLimitWin.targetRight = g_TOBtlTidusLimitWin.x + g_TOBtlTidusLimitWin.width / 2 + g_TOBtlTidusLimitWin.targetWidth / 2;
    g_TOBtlTidusLimitWin.state = 1;
}

void TOBtlCloseTidusLimitWindow(void)
{
    g_TOBtlTidusLimitWin.state = 9;
}

s16 TOBtlGetLuluLimitWindowStatus(void)
{
    return g_TOBtlLuluLimitWin.state;
}

void TOBtlInitLuluLimitWindow(void)
{
    TOSeqGetNum(2, g_TOBtlLimitWinSeqDum225, &g_TOBtlLimitWinTextY);
    TOInitPadData();
    TOBtlInitLimitTimer();
    memset(&g_TOBtlLuluLimitWin, 0, sizeof(g_TOBtlLuluLimitWin));
    g_TOBtlLuluLimitWin.state = 0;
    TOSeqGetPoint(2, g_TOBtlLuluLimitSeqDum209, &g_TOBtlLuluLimitWin.x, &g_TOBtlLuluLimitWin.y);
    g_TOBtlLuluLimitWin.width = 0xC0;
    TOSeqGetColor(2, g_TOBtlLuluLimitSeqDum210, &g_TOBtlLuluLimitWin.color0);
    TOSeqGetColor(2, g_TOBtlLuluLimitSeqDum211, &g_TOBtlLuluLimitWin.color1);
    TOSeqGetPoint(2, g_TOBtlLuluLimitSeqDum212, &g_TOBtlLuluLimitWin.countX, &g_TOBtlLuluLimitWin.countY);
}

void TOBtlCtrlLuluLimitWindow(void)
{
    DirSeq8 clockwise = g_TOBtlLuluLimitClockwiseSeq;
    DirSeq8 counterClockwise = g_TOBtlLuluLimitCounterClockwiseSeq;
    int dir = 0xFF;
    int i;

    switch (g_TOBtlLuluLimitWin.state) {
    case 0:
        break;
    case 1:
        TOSeqStartSceneDrawContinue(2, g_TOBtlLuluLimitSeqBlulu);
        g_TOBtlLuluLimitWin.state++;
        break;
    case 2:
        if (TOSeqCheckTermScene(2, g_TOBtlLuluLimitSeqBlulu) == 1) {
            TOSeqStartScene(2, g_TOBtlLuluLimitSeqBlulu2);
            g_TOBtlLuluLimitWin.state++;
        }
        break;
    case 3:
        TOBtlStartLimitTimer();
        g_TOBtlLuluLimitWin.state++;
        break;
    case 4:
        if (TOBtlGetLimitTimerNowTime() <= 0.0f) {
            g_TOBtlLuluLimitWin.state = 6;
            break;
        }
        for (i = 0; i < 2; i++) {
            u8 stickX;
            u8 stickY;

            if (i == 0) {
                stickX = TkGetControlerAnalogHist(0, 0, 0, -1);
                stickY = TkGetControlerAnalogHist(0, 0, 1, -1);
            } else {
                stickX = TkGetControlerAnalogHist(0, 0, 0, 0);
                stickY = TkGetControlerAnalogHist(0, 0, 1, 0);
            }
            if (stickX >= 0xA0 && stickY < 0x60) {
                dir = 4;
            } else if (stickX >= 0xA0 && stickY >= 0xA0) {
                dir = 5;
            } else if (stickX < 0x60 && stickY >= 0xA0) {
                dir = 6;
            } else if (stickX < 0x60 && stickY < 0x60) {
                dir = 7;
            }
            if (dir != 0xFF) {
                if (g_TOBtlLuluLimitWin.seqCount == 0) {
                    g_TOBtlLuluLimitWin.seq[0] = dir;
                    g_TOBtlLuluLimitWin.seqCount++;
                } else if (g_TOBtlLuluLimitWin.seq[g_TOBtlLuluLimitWin.seqCount - 1] != dir) {
                    g_TOBtlLuluLimitWin.seq[g_TOBtlLuluLimitWin.seqCount++] = dir;
                }
            }
        }
        if (g_TOBtlLuluLimitWin.seqCount >= 5) {
            s8 first = g_TOBtlLuluLimitWin.seq[0];

            if (memcmp(g_TOBtlLuluLimitWin.seq, &clockwise.d[first - 4], 5) == 0
                || memcmp(g_TOBtlLuluLimitWin.seq, &counterClockwise.d[7 - first], 5) == 0) {
                TOSeqStartScene(2, g_TOBtlLuluLimitSeqBgoodl);
                if (g_TOBtlLuluLimitWin.casts >= 0x10) {
                    g_TOBtlLuluLimitWin.casts = 0x10;
                } else {
                    g_TOBtlLuluLimitWin.turns++;
                    if (g_TOBtlLuluLimitWin.turns >= g_TOBtlLuluLimitThresholdTbl[g_TOBtlLuluLimitWin.casts]) {
                        g_TOBtlLuluLimitWin.casts++;
                    }
                }
            }
            memmove(g_TOBtlLuluLimitWin.seq, &g_TOBtlLuluLimitWin.seq[4], 0xC);
            g_TOBtlLuluLimitWin.seqCount = 0;
        }
        if (g_TOBtlLuluLimitWin.fill < (g_TOBtlLuluLimitWin.width / 16) * g_TOBtlLuluLimitWin.casts) {
            g_TOBtlLuluLimitWin.fill += 3;
        } else {
            g_TOBtlLuluLimitWin.fill = (g_TOBtlLuluLimitWin.width / 16) * g_TOBtlLuluLimitWin.casts;
        }
        break;
    case 5:
        break;
    case 6:
        TOBtlStopLimitTimer();
        TOBtlInitLimitTimer();
        MsMenuLimitSetRequest(5, g_TOBtlLuluLimitWin.casts, TOBtlGetLimitTimerNowTime(), TOBtlGetLimitTimerStartTime());
        g_TOBtlLuluLimitWin.state = 7;
        break;
    case 7:
        g_TOBtlLuluLimitWin.state++;
        break;
    case 8:
        TOSeqStopScene(2, g_TOBtlLuluLimitSeqBlulu);
        TOSeqStopScene(2, g_TOBtlLuluLimitSeqBlulu2);
        g_TOBtlLuluLimitWin.state++;
        break;
    case 9:
        g_TOBtlLuluLimitWin.state = 0;
        break;
    }
}

void TOBtlDrawLuluLimitWindow(void)
{
    s16 size[2];
    u8 *text;

    switch (g_TOBtlLuluLimitWin.state) {
    case 0:
    case 1:
    case 2:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        break;
    case 3:
    case 4:
        TOMkpBtlLimitLuluMidareCounter(g_TOBtlLuluLimitWin.casts, g_TOBtlLuluLimitWin.countX, g_TOBtlLuluLimitWin.countY, 0x80808080);
        TODrawBoxXYWHC2FW(g_TOBtlLuluLimitWin.x, g_TOBtlLuluLimitWin.y, g_TOBtlLuluLimitWin.fill, 9, g_TOBtlLuluLimitWin.color0, g_TOBtlLuluLimitWin.color1, g_TOBtlLuluLimitWin.width);
        TOMkpShapeThreePartBar(g_TOBtlLuluLimitWin.x, g_TOBtlLuluLimitWin.y, g_TOBtlLuluLimitWin.width);
        text = MsGetRomBtlText(0x3012, 0);
        _TOGetMessageWH(0, text, &size[0], &size[1], 0, 0);
        TOMkpBaseMesFont(text, (0x200 - size[0]) / 2, g_TOBtlLimitWinTextY, 0);
        break;
    }
}

void TOBtlOpenLuluLimitWindow(s32 commandId)
{
    s32 kind = commandId - 0x3078;

    TOBtlSetLimitTimerDuration(NkzGetLuluLimitTime(kind));
    NkzSetLuluLimitTbl(kind);
    g_TOBtlLuluLimitWin.casts = 1;
    g_TOBtlLuluLimitWin.turns = *g_TOBtlLuluLimitThresholdTbl;
    g_TOBtlLuluLimitWin.fill = 3;
    g_TOBtlLuluLimitWin.state = 1;
}

void TOBtlCloseLuluLimitWindow(void)
{
    g_TOBtlLuluLimitWin.state = 7;
}

/* Sixteen digits: the turns of the stick that each further cast needs. */
void TOBtlSetLuluLimitTbl(u8 *digits)
{
    int i;

    for (i = 0; i < 16; i++) {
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
    TOSeqGetNum(2, g_TOBtlLimitWinSeqDum225, &g_TOBtlLimitWinTextY);
    g_TOBtlWakkaLimitWinState = 0;
}

void TOBtlOpenWakkaLimitWindow(void)
{
    TOBtlCloseSignWindow();
    TOSeqStartSceneDrawContinue(2, g_TOBtlWakkaLimitSeqBwakk);
    g_TOBtlWakkaLimitWinState = 1;
}

void TOBtlCloseWakkaLimitWindow(void)
{
    TOSeqStopScene(2, g_TOBtlWakkaLimitSeqBwakk);
    g_TOBtlWakkaLimitWinState = 0;
}

int TOBtlGetWakkaLimitWindowStatus(void)
{
    if (g_TOBtlWakkaLimitWinState == 1) {
        return TOSeqCheckTermScene(2, g_TOBtlWakkaLimitSeqBwakk);
    }
    return 0;
}

void TOBtlStartWakkaSuccessAnm(void)
{
    TOSeqStartScene(2, g_TOBtlAuronLimitSeqBgood);
    SndPlayClick(0x68);
}

int TOBtlGetWakkaSuccessAnmStatus(void)
{
    return TOSeqCheckTermScene(2, g_TOBtlAuronLimitSeqBgood);
}

void TOBtlDrawWakkaLimitWindow(void)
{
    s16 size[2];
    u8 *text;

    if (g_TOBtlWakkaLimitWinState != 0) {
        TOTransTexture();
        TOTransImageHL(TOGetBtlMenuTexAdrs(), 0x3F00, SCE_GS_PSMT8, 0, 0, 0x100, 0x100);
        TOSetPktBuffAdrs(TO_BUF_CMD_REC_ADDR, TO_BUF_CMD_REC_SIZE, 0xF0000);
        TOOpenPktbuff();
        TOSeqDraw(2, 4);
        if (TOSeqGetSceneStatus(2, g_TOBtlWakkaLimitSeqBwakk) == 3) {
            text = MsGetRomBtlText(0x3013, 0);
            _TOGetMessageWH(0, text, &size[0], &size[1], 0, 0);
            TOMkpBaseMesFont(text, (0x200 - size[0]) / 2, g_TOBtlLimitWinTextY, 0);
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
    BtlPadScrollData scroll = D_00571140;

    window->scrollY -= TOGetLineFeedHeight();
    window->draw = TOBtlPadScrollNop;
}

void TOBtlPadScrollDown(BattleMenuWindow *window)
{
    BtlPadScrollData scroll = D_00571140;

    if (D_003249B4 == 0) {
        g_TOBtlPadScrollStart = window->scrollY;
    }
    window->scrollY += TOGetLineFeedHeight();
    window->draw = TOBtlPadScrollNop;
}

void TODrawCommandValue(int owner, int commandId, int kind, int x, int y, int color)
{
    u8 *textBase;
    int value;
    BattleActionData *command = MsGetComData(commandId, &textBase);

    switch (kind) {
    case 0x100:
        value = MsGetCommandMP(owner, command);
        break;
    case 0x200:
        value = MsGetSaveItemNum(commandId);
        break;
    }
    if (value != 0) {
        TOMkpValueFontLClutRightType(2, value, x, y, color);
    }
}

typedef struct {
    u8 pad00[0xC];
    s32 hp;
    s32 hp_disp;
    s32 hp_step;
    u8 hp_flag;
    u8 hp_color;
    u8 pad1A[0xA];
    s32 mp;
    s32 mp_disp;
    s32 mp_step;
    u8 mp_flag;
    u8 mp_color;
    u8 pad32[2];
    s32 lim;
    s32 lim_disp;
    s16 timer;
    s16 st_index;
    s16 st_cnt;
    u16 st_buf[0x27];
} BtlStatusWinEnt;

extern u16 g_TOBtlStatusWinChrIds[3];
extern BtlStatusWinEnt g_TOBtlStatusWinEnt[3];
int TOBtlMakeStatusBuff(int chr, u16 *textIds);

void TOBtlInitStatusWin(void)
{
    s32 count;
    u16 *ids;
    int i;

    memset(g_TOBtlStatusWinEnt, 0, sizeof(g_TOBtlStatusWinEnt));
    ids = TOGetSaveWindow(0, 0x12, &count);
    for (i = 0; i < 3; i++) {
        g_TOBtlStatusWinChrIds[i] = ids[i];
    }
    for (i = 0; i < 3; i++) {
        if (g_TOBtlStatusWinChrIds[i] != 0xFF) {
            int gauge;
            int gaugeMax;

            g_TOBtlStatusWinEnt[i].hp_disp = g_TOBtlStatusWinEnt[i].hp = MsGetRamChrHP(g_TOBtlStatusWinChrIds[i]);
            g_TOBtlStatusWinEnt[i].hp_step = 0;
            g_TOBtlStatusWinEnt[i].hp_flag = 0;

            g_TOBtlStatusWinEnt[i].mp_disp = g_TOBtlStatusWinEnt[i].mp = MsGetRamChrMP(g_TOBtlStatusWinChrIds[i]);
            g_TOBtlStatusWinEnt[i].mp_step = 0;
            g_TOBtlStatusWinEnt[i].mp_flag = 0;

            gauge = MsGetChrLimitGauge(g_TOBtlStatusWinChrIds[i]);
            gaugeMax = MsGetChrLimitGaugeMax(g_TOBtlStatusWinChrIds[i]);
            g_TOBtlStatusWinEnt[i].lim_disp = g_TOBtlStatusWinEnt[i].lim = (gauge * g_TOBtlGaugeFillW) / gaugeMax;
            g_TOBtlStatusWinEnt[i].st_cnt = TOBtlMakeStatusBuff(g_TOBtlStatusWinChrIds[i], g_TOBtlStatusWinEnt[i].st_buf);
            g_TOBtlStatusWinEnt[i].timer = 0x14;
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

    if (g_TOBtlActiveChrIdx == 0xFF) {
        TOBtlSetStatusWinMode(3);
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
            TOBtlSetStatusWinMode(3);
        }
    }

    ids = TOGetSaveWindow(0, 0x12, &count);
    if (memcmp(ids, g_TOBtlStatusWinChrIds, 6) != 0) {
        TOBtlInitStatusWin();
    }

    for (i = 0; i < 3; i++) {
        if (g_TOBtlStatusWinChrIds[i] != 0xFF) {
            int hp = MsGetRamChrHP(g_TOBtlStatusWinChrIds[i]);
            int mp = MsGetRamChrMP(g_TOBtlStatusWinChrIds[i]);
            int maxHp = MsGetRamChrHPmax(g_TOBtlStatusWinChrIds[i]);
            MsGetRamChrMPmax(g_TOBtlStatusWinChrIds[i]);

            if (hp != g_TOBtlStatusWinEnt[i].hp) {
                int diff = hp - g_TOBtlStatusWinEnt[i].hp;
                g_TOBtlStatusWinEnt[i].hp_flag = 10;
                g_TOBtlStatusWinEnt[i].hp_step = diff / 10;
                g_TOBtlStatusWinEnt[i].hp = hp;
            }
            if ((s8)g_TOBtlStatusWinEnt[i].hp_flag > 0) {
                g_TOBtlStatusWinEnt[i].hp_disp += g_TOBtlStatusWinEnt[i].hp_step;
                g_TOBtlStatusWinEnt[i].hp_flag--;
            } else {
                g_TOBtlStatusWinEnt[i].hp_disp = hp;
                g_TOBtlStatusWinEnt[i].hp_step = 0;
                g_TOBtlStatusWinEnt[i].hp_flag = 0;
            }
            g_TOBtlStatusWinEnt[i].hp_color = TOBtlGetChrParamFontColor(g_TOBtlStatusWinEnt[i].hp_disp, maxHp);

            if (mp != g_TOBtlStatusWinEnt[i].mp) {
                int diff = mp - g_TOBtlStatusWinEnt[i].mp;
                g_TOBtlStatusWinEnt[i].mp_flag = 10;
                g_TOBtlStatusWinEnt[i].mp_step = diff / 10;
                g_TOBtlStatusWinEnt[i].mp = mp;
            }
            if ((s8)g_TOBtlStatusWinEnt[i].mp_flag > 0) {
                g_TOBtlStatusWinEnt[i].mp_disp += g_TOBtlStatusWinEnt[i].mp_step;
                g_TOBtlStatusWinEnt[i].mp_flag--;
            } else {
                g_TOBtlStatusWinEnt[i].mp_disp = mp;
                g_TOBtlStatusWinEnt[i].mp_step = 0;
                g_TOBtlStatusWinEnt[i].mp_flag = 0;
            }
            g_TOBtlStatusWinEnt[i].mp_color = 0;

            if (MsGetChrLimitGaugeMax(g_TOBtlStatusWinChrIds[i]) > 0) {
                int gauge = MsGetChrLimitGauge(g_TOBtlStatusWinChrIds[i]);
                int gaugeMax = MsGetChrLimitGaugeMax(g_TOBtlStatusWinChrIds[i]);
                g_TOBtlStatusWinEnt[i].lim = (gauge * g_TOBtlGaugeFillW) / gaugeMax;
            } else {
                g_TOBtlStatusWinEnt[i].lim = 0;
            }
            if (g_TOBtlStatusWinEnt[i].lim_disp < g_TOBtlStatusWinEnt[i].lim) {
                g_TOBtlStatusWinEnt[i].lim_disp += 6;
            }
            if (g_TOBtlStatusWinEnt[i].lim_disp > g_TOBtlStatusWinEnt[i].lim) {
                g_TOBtlStatusWinEnt[i].lim_disp = g_TOBtlStatusWinEnt[i].lim;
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

    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    for (i = 0; i < 3; i++) {
        if (g_TOBtlStatusWinChrIds[i] != 0xFF) {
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
            case 3:
                if (g_TOBtlActiveChrIdx == g_TOBtlStatusWinChrIds[i]) {
                    TOMkpShapePair(0x199, 0x19A, pos[0], pos[1], width, activeColor[0], activeColor[1]);
                    ToMakeBtlEasyEdgeFontChrName(pos[0], pos[1], pos[0] + 0x32, pos[1], 0x00808080, 0x80A0A0A0);
                    ToMakeBtlEasyEdgeFontChrName(pos[0] + 0x32, pos[1], pos[0] + 0x32 + width, pos[1], 0x80A0A0A0, 0x80A0A0A0);
                    ToMakeBtlEasyEdgeFontChrName(pos[0], pos[1] + 0x13, pos[0] + 0x32, pos[1] + 0x13, 0x00808080, 0x80000000);
                    ToMakeBtlEasyEdgeFontChrName(pos[0] + 0x32, pos[1] + 0x13, pos[0] + 0x32 + width, pos[1] + 0x13, 0x80000000, 0x80000000);
                }
                if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
                    w = TOGetTextWidth(MsGetSaveChrName(g_TOBtlStatusWinChrIds[i]), 1);
                    TOMkpMesFont1612Grey(MsGetSaveChrName(g_TOBtlStatusWinChrIds[i]), namePos[0] - w, namePos[1], g_TOBtlStatusWinEnt[i].hp_color, 1);
                } else {
                    _TOGetMessageWH(0, MsGetRamChrName(g_TOBtlStatusWinChrIds[i]), &w, &h, 0, 0);
                    TOMkpBaseMesFont(MsGetRamChrName(g_TOBtlStatusWinChrIds[i]), namePos[0] - w, namePos[1], g_TOBtlStatusWinEnt[i].hp_color);
                }
                TOMkpShapeXY(0xE9, hpIconPos[0], hpIconPos[1]);
                TOMkpValueFontMClutRight(g_TOBtlStatusWinEnt[i].hp_disp, hpValuePos[0], hpValuePos[1], g_TOBtlStatusWinEnt[i].hp_color);
                TOMkpShapeXY(0xEA, mpIconPos[0], mpIconPos[1]);
                TOMkpValueFontMClutRight(g_TOBtlStatusWinEnt[i].mp_disp, mpValuePos[0], mpValuePos[1], g_TOBtlStatusWinEnt[i].mp_color);
                TOBtlDrawStatusLimitGauge(g_TOBtlStatusWinEnt[i].lim_disp, gaugeFrameRect[0], gaugeFrameRect[1]);
                break;
            case 0:
                if ((toTarget.selectedMask >> g_TOBtlStatusWinChrIds[i]) & 1) {
                    TOMkpShapePair(0x199, 0x19A, pos[0], pos[1], width, targetColor[0], targetColor[1]);
                    ToMakeBtlEasyEdgeFontChrName(pos[0], pos[1], pos[0] + 0x32, pos[1], 0x00808080, 0x80A0A0A0);
                    ToMakeBtlEasyEdgeFontChrName(pos[0] + 0x32, pos[1], pos[0] + 0x32 + width, pos[1], 0x80A0A0A0, 0x80A0A0A0);
                    ToMakeBtlEasyEdgeFontChrName(pos[0], pos[1] + 0x13, pos[0] + 0x32, pos[1] + 0x13, 0x00808080, 0x80000000);
                    ToMakeBtlEasyEdgeFontChrName(pos[0] + 0x32, pos[1] + 0x13, pos[0] + 0x32 + width, pos[1] + 0x13, 0x80000000, 0x80000000);
                }
                if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
                    w = TOGetTextWidth(MsGetSaveChrName(g_TOBtlStatusWinChrIds[i]), 1);
                    TOMkpMesFont1612Grey(MsGetSaveChrName(g_TOBtlStatusWinChrIds[i]), namePos[0] - w, namePos[1], g_TOBtlStatusWinEnt[i].hp_color, 1);
                } else {
                    _TOGetMessageWH(0, MsGetRamChrName(g_TOBtlStatusWinChrIds[i]), &w, &h, 0, 0);
                    TOMkpBaseMesFont(MsGetRamChrName(g_TOBtlStatusWinChrIds[i]), namePos[0] - w, namePos[1], g_TOBtlStatusWinEnt[i].hp_color);
                }
                TOMkpShapeXY(0xE9, hpIconPos[0], hpIconPos[1]);
                TOMkpValueFontMClutRight(g_TOBtlStatusWinEnt[i].hp_disp, hpValuePos[0], hpValuePos[1], g_TOBtlStatusWinEnt[i].hp_color);
                TOMkpEasyStrFontM(g_TOBtlValueSlashStr, hpValuePos[0] + 8, hpValuePos[1]);
                EE_PROTO(void (*)(int, int, int), TOMkpValueFontMClutRight)(MsGetRamChrHPmax(g_TOBtlStatusWinChrIds[i]), mpValuePos[0], mpValuePos[1] HOST_ONLY(, g_TOBtlStatusWinEnt[i].hp_color)); /* bug of the original: no colour */
                break;
            case 1:
                if ((toTarget.selectedMask >> g_TOBtlStatusWinChrIds[i]) & 1) {
                    TOMkpShapePair(0x199, 0x19A, pos[0], pos[1], width, targetColor[0], targetColor[1]);
                    ToMakeBtlEasyEdgeFontChrName(pos[0], pos[1], pos[0] + 0x32, pos[1], 0x00808080, 0x80A0A0A0);
                    ToMakeBtlEasyEdgeFontChrName(pos[0] + 0x32, pos[1], pos[0] + 0x32 + width, pos[1], 0x80A0A0A0, 0x80A0A0A0);
                    ToMakeBtlEasyEdgeFontChrName(pos[0], pos[1] + 0x13, pos[0] + 0x32, pos[1] + 0x13, 0x00808080, 0x80000000);
                    ToMakeBtlEasyEdgeFontChrName(pos[0] + 0x32, pos[1] + 0x13, pos[0] + 0x32 + width, pos[1] + 0x13, 0x80000000, 0x80000000);
                }
                if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
                    w = TOGetTextWidth(MsGetSaveChrName(g_TOBtlStatusWinChrIds[i]), 1);
                    TOMkpMesFont1612Grey(MsGetSaveChrName(g_TOBtlStatusWinChrIds[i]), namePos[0] - w, namePos[1], g_TOBtlStatusWinEnt[i].hp_color, 1);
                } else {
                    _TOGetMessageWH(0, MsGetRamChrName(g_TOBtlStatusWinChrIds[i]), &w, &h, 0, 0);
                    TOMkpBaseMesFont(MsGetRamChrName(g_TOBtlStatusWinChrIds[i]), namePos[0] - w, namePos[1], g_TOBtlStatusWinEnt[i].hp_color);
                }
                TOMkpShapeXY(0xEA, hpIconPos[0], hpIconPos[1]);
                TOMkpValueFontMClutRight(g_TOBtlStatusWinEnt[i].mp_disp, hpValuePos[0], hpValuePos[1], g_TOBtlStatusWinEnt[i].hp_color);
                TOMkpEasyStrFontM(g_TOBtlValueSlashStr, hpValuePos[0] + 8, hpValuePos[1]);
                EE_PROTO(void (*)(int, int, int), TOMkpValueFontMClutRight)(MsGetRamChrMPmax(g_TOBtlStatusWinChrIds[i]), mpValuePos[0], mpValuePos[1] HOST_ONLY(, g_TOBtlStatusWinEnt[i].hp_color)); /* bug of the original: no colour */
                break;
            case 2:
                if ((toTarget.selectedMask >> g_TOBtlStatusWinChrIds[i]) & 1) {
                    TOMkpShapePair(0x199, 0x19A, pos[0], pos[1], width, targetColor[0], targetColor[1]);
                    ToMakeBtlEasyEdgeFontChrName(pos[0], pos[1], pos[0] + 0x32, pos[1], 0x00808080, 0x80A0A0A0);
                    ToMakeBtlEasyEdgeFontChrName(pos[0] + 0x32, pos[1], pos[0] + 0x32 + width, pos[1], 0x80A0A0A0, 0x80A0A0A0);
                    ToMakeBtlEasyEdgeFontChrName(pos[0], pos[1] + 0x13, pos[0] + 0x32, pos[1] + 0x13, 0x00808080, 0x80000000);
                    ToMakeBtlEasyEdgeFontChrName(pos[0] + 0x32, pos[1] + 0x13, pos[0] + 0x32 + width, pos[1] + 0x13, 0x80000000, 0x80000000);
                }
                if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
                    w = TOGetTextWidth(MsGetSaveChrName(g_TOBtlStatusWinChrIds[i]), 1);
                    TOMkpMesFont1612Grey(MsGetSaveChrName(g_TOBtlStatusWinChrIds[i]), namePos[0] - w, namePos[1], g_TOBtlStatusWinEnt[i].hp_color, 1);
                } else {
                    _TOGetMessageWH(0, MsGetRamChrName(g_TOBtlStatusWinChrIds[i]), &w, &h, 0, 0);
                    TOMkpBaseMesFont(MsGetRamChrName(g_TOBtlStatusWinChrIds[i]), namePos[0] - w, namePos[1], g_TOBtlStatusWinEnt[i].hp_color);
                }
                if (g_TOBtlStatusWinEnt[i].st_cnt != 0) {
                    if (g_TOBtlStatusWinEnt[i].timer-- <= 0) {
                        g_TOBtlStatusWinEnt[i].timer = 0x14;
                        if (++g_TOBtlStatusWinEnt[i].st_index >= g_TOBtlStatusWinEnt[i].st_cnt) {
                            g_TOBtlStatusWinEnt[i].st_index = 0;
                        }
                    }
                    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
                        TOMkpStrFontMCode(MsMenuGetText(1, g_TOBtlStatusWinEnt[i].st_buf[g_TOBtlStatusWinEnt[i].st_index], 1), hpIconPos[0], hpValuePos[1]);
                    } else {
                        TOMkpBaseMesFontPlain(MsMenuGetText(1, g_TOBtlStatusWinEnt[i].st_buf[g_TOBtlStatusWinEnt[i].st_index], 1), hpIconPos[0], hpValuePos[1]);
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
