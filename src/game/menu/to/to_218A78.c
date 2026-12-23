/* tu_243 0x218a78-0x21d048: low; ~TOBtlDrawInfoWin (config/tu_map.tsv) */
#include "common.h"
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

void TOMkpBtlRatioNumber(float f, int x, int y, u32 c);
void TOBtlSetInfoWinMes(int id);

extern u16 g_TOBtlInfoWinMesLastTarget;

extern char g_TOBtlValueSlashStr[];
extern void TOBtlDrawGradientBarThreePart(int x, int y, int w, int h, int c);
void TOBtlDrawInfoWinElementLamp(int id, int kind, int x, int y);
void TOBtlDrawInfoWinStatus(int a, int x, int y);

void TOBtlDrawInfoWin(int id, int x, int y)
{
    s16 h;
    s16 y1;
    s16 x1;
    int y2;
    int f0;
    int f1;
    int f2;
    int f3;

    if (g_TOBtlInfoWinOpen != 0) {
        f0 = TOBtlElementLampFlags(id, 0);
        f1 = TOBtlElementLampFlags(id, 1);
        f2 = TOBtlElementLampFlags(id, 2);
        f3 = TOBtlElementLampFlags(id, 3);
        h = 0x16;
        if (f0 != 0) {
            h = 0x26;
        }
        if (f1 != 0) {
            h += 0x10;
        }
        if (f2 != 0) {
            h += 0x10;
        }
        if (f3 != 0) {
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
        y1 = y + 3;
        x1 = x + 3;
        y2 = y1 + 2;
        TOMkpShapeXY(0xE9, x1 + 2, y2);
        TOMkpValueFont3d80(MsGetRamChrHP(id), x1 + 0x54, y2, 0);
        TOMkpFont3d80String(g_TOBtlValueSlashStr, x1 + 0x5A, y2);
        TOMkpValueFont3d80(MsGetRamChrHPmax(id), x1 + 0xA0, y2, 0);
        {
            int tmp = y1 + 0x10;
            y1 = tmp;
        }
        if (f0 != 0) {
            TOBtlDrawGradientBarThreePart(x1, y1, 0xA3, 0x10, 0);
            TOBtlDrawGradientBarThreePart(x1, y1, 0xA3, 1, 6);
            TOBtlDrawInfoWinElementLamp(id, 0, x1, y1);
            y1 += 0x10;
        }
        if (f1 != 0) {
            TOBtlDrawGradientBarThreePart(x1, y1, 0xA3, 0x10, 1);
            TOBtlDrawGradientBarThreePart(x1, y1, 0xA3, 1, 6);
            TOBtlDrawInfoWinElementLamp(id, 1, x1, y1);
            y1 += 0x10;
        }
        if (f2 != 0) {
            TOBtlDrawGradientBarThreePart(x1, y1, 0xA3, 0x10, 2);
            TOBtlDrawGradientBarThreePart(x1, y1, 0xA3, 1, 6);
            TOBtlDrawInfoWinElementLamp(id, 2, x1, y1);
            y1 += 0x10;
        }
        if (f3 != 0) {
            TOBtlDrawGradientBarThreePart(x1, y1, 0xA3, 0x10, 3);
            TOBtlDrawGradientBarThreePart(x1, y1, 0xA3, 1, 6);
            TOBtlDrawInfoWinElementLamp(id, 3, x1, y1);
            y1 += 0x10;
        }
        if (g_TOBtlInfoWinParam.statusCount > 0) {
            y1 += 2;
            if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
                TOBtlDrawGradientBarThreePart(x1, y1, 0xA3, 0x10, 5);
            } else {
                TOBtlDrawGradientBarThreePart(x1, y1, 0xA3, 0x16, 5);
            }
            EE_PROTO(int (*)(int, int, int), TOBtlDrawInfoWinStatus)(id, x1, y1 + 2);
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
    BattleMessagePopup tmp[4];
    int i;
    int n;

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
    func_002EF0D0(tmp, 0, sizeof(tmp));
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
    n = 0;
    for (i = 0; i < 4; i++) {
        if (g_TOBtlInfoWinMesPopups[i].state != 0) {
            tmp[n] = g_TOBtlInfoWinMesPopups[i];
            n++;
        }
    }
    __builtin_memcpy(g_TOBtlInfoWinMesPopups, tmp, sizeof(tmp));
    g_TOBtlInfoWinMesCount = n;
}

extern R4Fx _to_limit_timer __asm__("g_TOBtlLimitTimer");

void TOBtlDrawInfoWinMes(int id)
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

void TOBtlSetInfoWinParam(int id)
{
    s16 w;
    s16 h;
    int bits;
    int i;
    u8 *cnt;
    u8 *info;

    func_002EF0D0(&g_TOBtlInfoWinParam, 0, sizeof(InfoWinParam));
    g_TOBtlInfoWinParam.character = id;
    g_TOBtlInfoWinParam.framesLeft = 0x14;
    g_TOBtlInfoWinParam.statusIndex = 0;
    g_TOBtlInfoWinParam.statusCount = 0;
    g_TOBtlInfoWinParam.hp = MsGetRamChrHP(id);
    g_TOBtlInfoWinParam.maxHp = MsGetRamChrHPmax(id);
    bits = MsMenuBitStatus(g_TOBtlInfoWinParam.character);
    for (i = 0; i < 0xC; i++) {
        if ((bits >> i) & 1) {
            g_TOBtlInfoWinParam.statusText[g_TOBtlInfoWinParam.statusCount++] = i + 0x1006;
        }
    }
    cnt = MsMenuCountStatus(g_TOBtlInfoWinParam.character);
    for (i = 0; i < 0xD; i++) {
        if (cnt[i] != 0) {
            g_TOBtlInfoWinParam.statusText[g_TOBtlInfoWinParam.statusCount++] = i + 0x1012;
        }
    }
    bits = MsMenuBitStatus2(g_TOBtlInfoWinParam.character);
    for (i = 0; i < 0xF; i++) {
        if ((bits >> i) & 1) {
            g_TOBtlInfoWinParam.statusText[g_TOBtlInfoWinParam.statusCount++] = i + 0x1020;
        }
    }
    info = MsGetMenuChrInfo(id, 1);
    _TOGetMessageWH(0, info, &w, &h, 0, 0);
    g_TOBtlInfoWinMesPopups[0].state = 2;
    g_TOBtlInfoWinMesPopups[0].textWidth = w;
    g_TOBtlInfoWinMesPopups[0].text = info;
    g_TOBtlInfoWinMesCount = 1;
}

void TOBtlSetInfoWinMes(int a)
{
    s16 size[2];
    u8 *text;

    TOBtlInitInfoWinMes();
    text = MsGetMenuChrInfo(a, 1);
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

int TOBtlElementLampFlags(int id, int kind)
{
    int r;

    switch (kind) {
    case 0:
        r = MsMenuWeakElement(id);
        break;
    case 1:
        r = MsMenuAbsElement(id);
        break;
    case 2:
        r = MsMenuInvElement(id);
        break;
    case 3:
        r = MsMenuHalfElement(id);
        break;
    }
    return r;
}

void TOBtlDrawInfoWinElementLamp(int id, int kind, int x, int y)
{
    V4Rect4 icon = g_TOBtlElementLampIconShapeIds;
    V4Rect4 mark = g_TOBtlElementLampOffShapeIds;
    u32 f = TOBtlElementLampFlags(id, kind);

    TOMkpShapeXY(icon.v[kind], x + 0x18, y);
    if (!(f & 1)) {
        TOMkpShapeXY(mark.v[0], x + 0x18, y);
    }
    if (!((f >> 2) & 1)) {
        TOMkpShapeXY(mark.v[1], x + 0x18, y);
    }
    if (!((f >> 3) & 1)) {
        TOMkpShapeXY(mark.v[2], x + 0x18, y);
    }
    if (!((f >> 1) & 1)) {
        TOMkpShapeXY(mark.v[3], x + 0x18, y);
    }
}

void TOBtlDrawInfoWinStatus(int a, int x, int y)
{
    int w[2];
    u8 *text;

    if (--g_TOBtlInfoWinParam.framesLeft == -1) {
        g_TOBtlInfoWinParam.framesLeft = 0x14;
        if (++g_TOBtlInfoWinParam.statusIndex == g_TOBtlInfoWinParam.statusCount) {
            g_TOBtlInfoWinParam.statusIndex = 0;
        }
    }
    text = MsMenuGetText(1, g_TOBtlInfoWinParam.statusText[g_TOBtlInfoWinParam.statusIndex], 1);
    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
        TOTextWidth12Out(text, &w[0]);
        TOMkpStrFontMCode(text, x + (0xA9 - w[0]) / 2, y);
    } else {
        _TOGetMessageWH(0, text, (s16 *)&w[0], (s16 *)&w[1], 0, 0);
        TOMkpBaseMesFontPlain(text, x + (0xA9 - w[0]) / 2, y);
    }
}

typedef struct {
    u8 c[7][4][4];
} LibraBarPal;

extern LibraBarPal g_TOBtlThreePartBarPal;

void TOBtlDrawGradientBarThreePart(int x, int y, int w, int h, int col)
{
    R4Quad q;
    LibraBarPal pal = g_TOBtlThreePartBarPal;
    s16 mid = w - 0x50;
    int x2;

    TOSetPolyG4A_XYWH(&q, x, y, 0x28, h);
    TOSetPolyG4A_RGBA(&q, 0, pal.c[col][0][0], pal.c[col][0][1], pal.c[col][0][2], pal.c[col][0][3]);
    TOSetPolyG4A_RGBA(&q, 1, pal.c[col][1][0], pal.c[col][1][1], pal.c[col][1][2], pal.c[col][1][3]);
    TOSetPolyG4A_RGBA(&q, 2, pal.c[col][0][0], pal.c[col][0][1], pal.c[col][0][2], pal.c[col][0][3]);
    TOSetPolyG4A_RGBA(&q, 3, pal.c[col][1][0], pal.c[col][1][1], pal.c[col][1][2], pal.c[col][1][3]);
    TODrawPolyG4A(&q);

    x2 = x + 0x28;
    TOSetPolyG4A_XYWH(&q, x2, y, mid, h);
    TOSetPolyG4A_RGBA(&q, 0, pal.c[col][1][0], pal.c[col][1][1], pal.c[col][1][2], pal.c[col][1][3]);
    TOSetPolyG4A_RGBA(&q, 1, pal.c[col][2][0], pal.c[col][2][1], pal.c[col][2][2], pal.c[col][2][3]);
    TOSetPolyG4A_RGBA(&q, 2, pal.c[col][1][0], pal.c[col][1][1], pal.c[col][1][2], pal.c[col][1][3]);
    TOSetPolyG4A_RGBA(&q, 3, pal.c[col][2][0], pal.c[col][2][1], pal.c[col][2][2], pal.c[col][2][3]);
    TODrawPolyG4A(&q);

    TOSetPolyG4A_XYWH(&q, x2 + mid, y, 0x28, h);
    TOSetPolyG4A_RGBA(&q, 0, pal.c[col][2][0], pal.c[col][2][1], pal.c[col][2][2], pal.c[col][2][3]);
    TOSetPolyG4A_RGBA(&q, 1, pal.c[col][3][0], pal.c[col][3][1], pal.c[col][3][2], pal.c[col][3][3]);
    TOSetPolyG4A_RGBA(&q, 2, pal.c[col][2][0], pal.c[col][2][1], pal.c[col][2][2], pal.c[col][2][3]);
    TOSetPolyG4A_RGBA(&q, 3, pal.c[col][3][0], pal.c[col][3][1], pal.c[col][3][2], pal.c[col][3][3]);
    TODrawPolyG4A(&q);
}

void TOBtlSetLibraWindowParam(int v)
{
    int i;
    u8 *p;
    u16 b;

    g_TOBtlLibraState.info.framesLeft = 20;
    g_TOBtlLibraState.info.character = v;
    g_TOBtlLibraState.info.statusIndex = 0;
    g_TOBtlLibraState.info.statusCount = 0;
    g_TOBtlLibraState.info.hp = MsGetRamChrHP(v);
    g_TOBtlLibraState.info.maxHp = MsGetRamChrHPmax(v);
    p = MsMenuDefBitStatus(v);
    for (i = 0; i < 12; i++) {
        if (i == 11) {
            if (p[11] == 0) {
                g_TOBtlLibraState.info.statusText[g_TOBtlLibraState.info.statusCount++] = 0x1011;
            }
        } else {
            if (p[i] == 0xFF) {
                g_TOBtlLibraState.info.statusText[g_TOBtlLibraState.info.statusCount++] = i + 0x1006;
            }
        }
    }
    p = MsMenuDefCountStatus(v);
    for (i = 0; i < 13; i++) {
        if (p[i] == 0xFF) {
            g_TOBtlLibraState.info.statusText[g_TOBtlLibraState.info.statusCount++] = i + 0x1012;
        }
    }
    b = MsMenuDefBitStatus2(v);
    for (i = 0; i < 15; i++) {
        if (i != 9 && ((b >> i) & 1)) {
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
extern s16 D_0069261E __asm__("g_TOBtlLibraWinRectY+2");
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
    TOSeqGetRect(2, g_TOBtlLibraSeqDum28, &g_TOBtlLibraWinRectX, &g_TOBtlLibraWinRectY, &D_0069261E, &g_TOBtlLibraWinRectH);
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
    func_002EF0D0(&g_TOBtlLibraState, 0, sizeof(LibraState));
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
        if (!(g_TOMenuPadTrigger & 0x20)) {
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

void TOBtlOpenLibraWindow(int v)
{
    g_TOBtlLibraState.phase = 1;
    g_TOBtlLibraState.info.character = v;
    TOBtlSetLibraWindowParam(v);
}

void TOBtlLibraSetState6(void)
{
    g_TOBtlLibraState.phase = 6;
}

void _TOBtlDrawLibraLeft(s32 x, s32 y)
{
    s16 dim[2];
    int px;
    int py;
    int py1;
    int i;

    _TOGetMessageWH(0, MsGetRamChrName(g_TOBtlLibraState.info.character), &dim[0], &dim[1], 0, 0);
    TOMkpBaseMesFont(MsGetRamChrName(g_TOBtlLibraState.info.character), x + g_TOBtlLibraNameRectX + (g_TOBtlLibraNameRectW - dim[0]) / 2, y + g_TOBtlLibraNameRectY, 0);
    px = x + g_TOBtlLibraHpX;
    py = y + g_TOBtlLibraHpY;
    TODrawBoxXYWHC2(px, py, 0x9D, 0xE, 0x42000000, 0x42000000);
    TOMkpShapeXY(0xE9, px, py);
    py1 = py + 1;
    TOMkpValueFont3d80(MsGetRamChrHP(g_TOBtlLibraState.info.character), px + 0x50, py1, 0);
    TOMkpFont3d80String(g_TOBtlValueSlashStr, px + 0x55, py1);
    TOMkpValueFont3d80(MsGetRamChrHPmax(g_TOBtlLibraState.info.character), px + 0x9B, py1, 0);
    TOMkpShapeXY(0x1F8, g_TOBtlLibraWinRectX + g_TOBtlLibraShape1F8X, g_TOBtlLibraWinRectY + g_TOBtlLibraShape1F8Y);
    TOMkpValueFontMClutRight(MsGetRamChrStr(g_TOBtlLibraState.info.character), x + g_TOBtlLibraStrValueX, y + g_TOBtlLibraStrValueY, 0);
    TOMkpShapeXY(0x1F9, g_TOBtlLibraWinRectX + g_TOBtlLibraShape1F9X, g_TOBtlLibraWinRectY + g_TOBtlLibraShape1F9Y);
    EE_PROTO(int (*)(int, int, int, int), TOMkpValueFontMClutRight)(MsGetRamChrMag(g_TOBtlLibraState.info.character), x + g_TOBtlLibraMagValueX, y + g_TOBtlLibraMagValueY, 0);
    px = x + g_TOBtlLibraElementX;
    py = y + g_TOBtlLibraElementY;
    for (i = 0; i < 4; i++) {
        TOBtlDrawGradientBarThreePart(px, py, 0xA3, 0x10, i);
        TOBtlDrawGradientBarThreePart(px, py, 0xA3, 1, 6);
        TOBtlDrawInfoWinElementLamp(g_TOBtlLibraState.info.character, i, px, py);
        py += 0x10;
    }
    TOBtlDrawGradientBarThreePart(px, py, 0xA3, 1, 6);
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
        _TOGetMessageWH(0, text, &dim[0], &dim[1], 0, 0);
        TOMkpBaseMesFont(text, x + g_TOBtlLibraTextRectX + (g_TOBtlLibraTextRectW - dim[0]) / 2, y + g_TOBtlLibraTextRectY, 0);
    }
}

void _TOBtlDrawLibraRight(s32 a, s32 b)
{
    s16 dimensions[2];
    s32 widthDiff;
    s32 heightDiff;
    u8 *text;

    text = MsGetMenuChrInfo((s32) g_TOBtlLibraChr, 2);
    _TOGetMessageWH(0, text, &dimensions[0], &dimensions[1], 0, 0);
    widthDiff = g_TOBtlLibraRightRectW - dimensions[0];
    /* DEBT(CAST): unsigned halfword read followed by signed height conversion. */
    heightDiff = g_TOBtlLibraRightRectH - (s16) (u16) dimensions[1];
    TOMkpBaseMesFontPlain(text, a + g_TOBtlLibraRightRectX + widthDiff / 2, b + g_TOBtlLibraRightRectY + heightDiff / 2);
}

void TOBtlInitLimitTimer(void)
{
    R4Fx *fx = &_to_limit_timer;

    fx->w8 = 0;
    fx->wC = 0;
    fx->f10 = 0;
    fx->f14 = 0;
    fx->f18 = 0;
    TOSeqGetPoint(2, g_TOBtlLimitTimerSeqDum201, &fx->x4, &fx->x6);
    fx->on = 0;
    if (SndIsSepPlay(0x8000004E) != 0) {
        SndSepStop(0x8000004E);
    }
}

void TOBtlSetLimitTimerPos(s16 a, s16 b)
{
    g_TOBtlLimitTimer.x = a;
    g_TOBtlLimitTimer.y = b;
}

void TOBtlSetLimitTimerDuration(float f)
{
    g_TOBtlLimitTimer.duration = f;
    g_TOBtlLimitTimer.remaining = f;
    g_TOBtlLimitTimer.displayed = f;
    g_TOBtlLimitTimer.state = 1;
}

void TOBtlCtrlLimitTimer(void)
{
    int r;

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
            r = MsRnd() % 10;
            g_TOBtlLimitTimer.displayed = (float)((int)(g_TOBtlLimitTimer.remaining * 10.0f) * 10 + r) / 100.0f;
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
    func_002EF0D0(&g_TOBtlAuronLimitWin, 0, sizeof(g_TOBtlAuronLimitWin));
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
    int sel = 0;

    switch (kind) {
    case 0x22:
        sel = 0;
        break;
    case 0x32:
        sel = 1;
        break;
    case 0x42:
        sel = 2;
        break;
    case 0x52:
        sel = 3;
        break;
    }
    TOBtlSetLimitTimerDuration(NkzGetAuronLimitTime(sel));
    g_TOBtlAuronLimitWin.buttons = (u16 *)NkzGetAuronLimitButtonData(sel);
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
    func_002EF0D0(&g_TOBtlTidusLimitWin, 0, sizeof(g_TOBtlTidusLimitWin));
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
        int t1;
        int t0;

        TOBtlStartLimitTimer();
        t1 = TkGetControlerTrigHist(0, 0, -1);
        t0 = TkGetControlerTrigHist(0, 0, 0);
        if (TOBtlGetLimitTimerNowTime() <= 0.0f) {
            g_TOBtlTidusLimitWin.state = 7;
            break;
        }
        {
            register TidusLimitWindow *p __asm__("$4") = &g_TOBtlTidusLimitWin; /* DEBT(REG): pass the panel address in a0 */
            if (t1 & 0x20) {
                if (p->cursorX >= p->targetLeft && p->cursorX <= p->targetRight) {
                    g_TOBtlTidusLimitWin.state = 5;
                    break;
                }
                SndPlayClick(3);
                g_TOBtlTidusLimitWin.cursorSpeed = (g_TOBtlTidusLimitWin.cursorSpeed < 0) ? -g_TOBtlTidusLimitWin.cursorSpeed : g_TOBtlTidusLimitWin.cursorSpeed;
                g_TOBtlTidusLimitWin.cursorX = g_TOBtlTidusLimitWin.x;
            } else if (t0 & 0x20) {
                if (p->cursorX >= p->targetLeft && p->cursorX <= p->targetRight) {
                    g_TOBtlTidusLimitWin.state = 5;
                    break;
                }
                SndPlayClick(3);
                g_TOBtlTidusLimitWin.cursorSpeed = (g_TOBtlTidusLimitWin.cursorSpeed < 0) ? -g_TOBtlTidusLimitWin.cursorSpeed : g_TOBtlTidusLimitWin.cursorSpeed;
                g_TOBtlTidusLimitWin.cursorX = g_TOBtlTidusLimitWin.x;
            }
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
    int sel = 0;

    switch (kind) {
    case 0x20:
        sel = 0;
        break;
    case 0x30:
        sel = 1;
        break;
    case 0x40:
        sel = 2;
        break;
    case 0x50:
        sel = 3;
        break;
    }
    TOBtlSetLimitTimerDuration(NkzGetTidusLimitTime(sel));
    g_TOBtlTidusLimitWin.cursorSpeed = NkzGetTidusLimitCursorSpeed(sel);
    g_TOBtlTidusLimitWin.cursorX = g_TOBtlTidusLimitWin.x;
    g_TOBtlTidusLimitWin.targetWidth = NkzGetTidusLimitTargetWidth(sel);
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
    func_002EF0D0(&g_TOBtlLuluLimitWin, 0, sizeof(g_TOBtlLuluLimitWin));
    g_TOBtlLuluLimitWin.state = 0;
    TOSeqGetPoint(2, g_TOBtlLuluLimitSeqDum209, &g_TOBtlLuluLimitWin.x, &g_TOBtlLuluLimitWin.y);
    g_TOBtlLuluLimitWin.width = 0xC0;
    TOSeqGetColor(2, g_TOBtlLuluLimitSeqDum210, &g_TOBtlLuluLimitWin.color0);
    TOSeqGetColor(2, g_TOBtlLuluLimitSeqDum211, &g_TOBtlLuluLimitWin.color1);
    TOSeqGetPoint(2, g_TOBtlLuluLimitSeqDum212, &g_TOBtlLuluLimitWin.countX, &g_TOBtlLuluLimitWin.countY);
}

void TOBtlCtrlLuluLimitWindow(void)
{
    DirSeq8 cw = g_TOBtlLuluLimitClockwiseSeq;
    DirSeq8 ccw = g_TOBtlLuluLimitCounterClockwiseSeq;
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
            u8 ax;
            u8 ay;

            if (i == 0) {
                ax = TkGetControlerAnalogHist(0, 0, 0, -1);
                ay = TkGetControlerAnalogHist(0, 0, 1, -1);
            } else {
                ax = TkGetControlerAnalogHist(0, 0, 0, 0);
                ay = TkGetControlerAnalogHist(0, 0, 1, 0);
            }
            if (ax >= 0xA0 && ay < 0x60) {
                dir = 4;
            } else if (ax >= 0xA0 && ay >= 0xA0) {
                dir = 5;
            } else if (ax < 0x60 && ay >= 0xA0) {
                dir = 6;
            } else if (ax < 0x60 && ay < 0x60) {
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

            if (func_002EEE88(g_TOBtlLuluLimitWin.seq, &cw.d[first - 4], 5) == 0
                || func_002EEE88(g_TOBtlLuluLimitWin.seq, &ccw.d[7 - first], 5) == 0) {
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
            func_002EEFCC(g_TOBtlLuluLimitWin.seq, &g_TOBtlLuluLimitWin.seq[4], 0xC);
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

void TOBtlOpenLuluLimitWindow(s32 id)
{
    s32 kind = id - 0x3078;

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

void TOBtlSetLuluLimitTbl(u8 *s)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (i == 0) {
            g_TOBtlLuluLimitThresholdTbl[0] = s[0] - '0';
        } else {
            int n = s[i] - '0';

            g_TOBtlLuluLimitThresholdTbl[i] = g_TOBtlLuluLimitThresholdTbl[i - 1] + n;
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
        TOTransImageHL(TOGetBtlMenuTexAdrs(), 0x3F00, 0x13, 0, 0, 0x100, 0x100);
        TOSetPktBuffAdrs(0x1F00000, 0x100000, 0xF0000);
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

void TOBtlPadScrollNop(BattleMenuWindow *wk) {
}

void TOBtlPadScrollUp(BattleMenuWindow *o)
{
    R4Rgb3 t = D_00571140;

    o->h3C -= TOGetLineFeedHeight();
    o->draw = TOBtlPadScrollNop;
}

void TOBtlPadScrollDown(BattleMenuWindow *o)
{
    R4Rgb3 t = D_00571140;

    if (D_003249B4 == 0) {
        g_TOBtlPadScrollStart = o->h3C;
    }
    o->h3C += TOGetLineFeedHeight();
    o->draw = TOBtlPadScrollNop;
}

void TODrawCommandValue(int owner, int id, int kind, int x, int y, int c)
{
    u8 *base;
    int text;
    BattleActionData *t = MsGetComData(id, &base);

    switch (kind) {
    case 0x100:
        text = MsGetCommandMP(owner, t);
        break;
    case 0x200:
        text = MsGetSaveItemNum(id);
        break;
    }
    if (text != 0) {
        TOMkpValueFontLClutRightType(2, text, x, y, c);
    }
}

typedef struct {
    u8 pad00[0xC];
    s32 hp;
    s32 hp_disp;
    s32 hp_step;
    u8 hp_flag;
    u8 pad19[0xB];
    s32 mp;
    s32 mp_disp;
    s32 mp_step;
    u8 mp_flag;
    u8 pad31[3];
    s32 lim;
    s32 lim_disp;
    s16 timer;
    s16 pad3E;
    s16 st_cnt;
    u16 st_buf[0x27];
} BtlStatusWinEnt;

extern u16 g_TOBtlStatusWinChrIds[3];
extern BtlStatusWinEnt g_TOBtlStatusWinEnt[3];
int TOBtlMakeStatusBuff(int id, u16 *buf);

void TOBtlInitStatusWin(void)
{
    s32 count;
    u16 *ids;
    int i;

    func_002EF0D0(g_TOBtlStatusWinEnt, 0, sizeof(g_TOBtlStatusWinEnt));
    ids = TOGetSaveWindow(0, 0x12, &count);
    for (i = 0; i < 3; i++) {
        g_TOBtlStatusWinChrIds[i] = ids[i];
    }
    for (i = 0; i < 3; i++) {
        if (g_TOBtlStatusWinChrIds[i] != 0xFF) {
            int v;
            int g;
            int gmax;

            g_TOBtlStatusWinEnt[i].hp_disp = g_TOBtlStatusWinEnt[i].hp = MsGetRamChrHP(g_TOBtlStatusWinChrIds[i]);
            g_TOBtlStatusWinEnt[i].hp_step = 0;
            g_TOBtlStatusWinEnt[i].hp_flag = 0;

            g_TOBtlStatusWinEnt[i].mp_disp = g_TOBtlStatusWinEnt[i].mp = MsGetRamChrMP(g_TOBtlStatusWinChrIds[i]);
            g_TOBtlStatusWinEnt[i].mp_step = 0;
            g_TOBtlStatusWinEnt[i].mp_flag = 0;

            g = MsGetChrLimitGauge(g_TOBtlStatusWinChrIds[i]);
            gmax = MsGetChrLimitGaugeMax(g_TOBtlStatusWinChrIds[i]);
            g_TOBtlStatusWinEnt[i].lim_disp = g_TOBtlStatusWinEnt[i].lim = (g * g_TOBtlGaugeFillW) / gmax;
            g_TOBtlStatusWinEnt[i].st_cnt = TOBtlMakeStatusBuff(g_TOBtlStatusWinChrIds[i], g_TOBtlStatusWinEnt[i].st_buf);
            g_TOBtlStatusWinEnt[i].timer = 0x14;
        }
    }
}

void TOBtlSetStatusWinMode(s8 v);

void TOBtlCtrlStatusWin(void)
{
    u8 *dummy;
    s32 count;
    u16 *ids;
    int i;

    if (g_TOBtlActiveChrIdx == 0xFF) {
        TOBtlSetStatusWinMode(3);
    } else {
        BattleActionData *com = MsGetComData(g_TOBtlMenuWindowStack[g_BtlActionDepth].commandId, &dummy);
        u8 b = com->menuTargetFlags;
        if (b & 1) {
            int mode = (b >> 1) & 3;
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
    if (func_002EEE88(ids, g_TOBtlStatusWinChrIds, 6) != 0) {
        TOBtlInitStatusWin();
    }

    for (i = 0; i < 3; i++) {
        if (g_TOBtlStatusWinChrIds[i] != 0xFF) {
            int hp = MsGetRamChrHP(g_TOBtlStatusWinChrIds[i]);
            int mp = MsGetRamChrMP(g_TOBtlStatusWinChrIds[i]);
            int hp_max = MsGetRamChrHPmax(g_TOBtlStatusWinChrIds[i]);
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
            g_TOBtlStatusWinEnt[i].pad19[0] = TOBtlGetChrParamFontColor(g_TOBtlStatusWinEnt[i].hp_disp, hp_max);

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
            g_TOBtlStatusWinEnt[i].pad31[0] = 0;

            if (MsGetChrLimitGaugeMax(g_TOBtlStatusWinChrIds[i]) > 0) {
                int g = MsGetChrLimitGauge(g_TOBtlStatusWinChrIds[i]);
                int gmax = MsGetChrLimitGaugeMax(g_TOBtlStatusWinChrIds[i]);
                g_TOBtlStatusWinEnt[i].lim = (g * g_TOBtlGaugeFillW) / gmax;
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
void TOBtlDrawStatusLimitGauge(int val, int x, int y);

void TOBtlDrawStatusWin(void)
{
    s16 p00[2];
    s32 c10[2];
    s32 c20[2];
    s16 p30[2];
    s16 p40[4];
    u8 col[4];
    s16 p60[2];
    s16 p70[2];
    s16 p80[2];
    s16 p90[2];
    s16 pA0[4];
    s16 pB0[4];
    s16 w;
    s16 h;
    s16 width;
    int i;

    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    for (i = 0; i < 3; i++) {
        if (g_TOBtlStatusWinChrIds[i] != 0xFF) {
            p00[0] = g_TOBtlStatusWinX;
            p00[1] = g_TOBtlStatusWinY + i * g_TOBtlStatusWinRowStep;
            width = g_TOBtlStatusWinWidth;
            c10[0] = g_TOBtlStatusWinColorA0;
            c10[1] = g_TOBtlStatusWinColorA1;
            c20[0] = g_TOBtlStatusWinColorB0;
            c20[1] = g_TOBtlStatusWinColorB1;
            p30[0] = p00[0] + g_TOBtlStatusWinPartOfsX;
            p30[1] = p00[1] + g_TOBtlStatusWinPartOfsY;
            p40[0] = p00[0] + g_TOBtlStatusWinParamOfsX;
            p40[1] = p00[1] + g_TOBtlStatusWinParamOfsY;
            p40[2] = g_TOBtlParamPlateW;
            p40[3] = g_TOBtlStatusWinParamOfsY;
            col[0] = g_TOBtlParamPlateColorR;
            col[1] = g_TOBtlParamPlateColorG;
            col[2] = g_TOBtlParamPlateColorB;
            col[3] = g_TOBtlParamPlateColorA;
            p60[0] = g_TOBtlParamPlateHpIconOfsX + p40[0];
            p60[1] = g_TOBtlParamPlateHpIconOfsY + p40[1];
            p70[0] = g_TOBtlParamPlateHpValueOfsX + p40[0];
            p70[1] = g_TOBtlParamPlateHpValueOfsY + p40[1];
            p80[0] = g_TOBtlParamPlateMpIconOfsX + p40[0];
            p80[1] = g_TOBtlParamPlateMpIconOfsY + p40[1];
            p90[0] = g_TOBtlParamPlateMpValueOfsX + p40[0];
            p90[1] = g_TOBtlParamPlateMpValueOfsY + p40[1];
            pA0[0] = g_TOBtlGaugeFrameX + p40[0];
            pA0[1] = g_TOBtlGaugeFrameY + p40[1];
            pA0[2] = g_TOBtlGaugeFrameW;
            pA0[3] = g_TOBtlGaugeFrameH;
            pB0[0] = g_TOBtlGaugeFillOfsX + pA0[0];
            pB0[1] = g_TOBtlGaugeFillOfsY + pA0[1];
            pB0[2] = g_TOBtlGaugeFillW;
            pB0[3] = g_TOBtlGaugeFillH;

            switch (g_TOBtlStatusWinMode) {
            case 3:
                if (g_TOBtlActiveChrIdx == g_TOBtlStatusWinChrIds[i]) {
                    TOMkpShapePair(0x199, 0x19A, p00[0], p00[1], width, c10[0], c10[1]);
                    ToMakeBtlEasyEdgeFontChrName(p00[0], p00[1], p00[0] + 0x32, p00[1], 0x00808080, 0x80A0A0A0);
                    ToMakeBtlEasyEdgeFontChrName(p00[0] + 0x32, p00[1], p00[0] + 0x32 + width, p00[1], 0x80A0A0A0, 0x80A0A0A0);
                    ToMakeBtlEasyEdgeFontChrName(p00[0], p00[1] + 0x13, p00[0] + 0x32, p00[1] + 0x13, 0x00808080, 0x80000000);
                    ToMakeBtlEasyEdgeFontChrName(p00[0] + 0x32, p00[1] + 0x13, p00[0] + 0x32 + width, p00[1] + 0x13, 0x80000000, 0x80000000);
                }
                if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
                    w = TOGetTextWidth(MsGetSaveChrName(g_TOBtlStatusWinChrIds[i]), 1);
                    TOMkpMesFont1612Grey(MsGetSaveChrName(g_TOBtlStatusWinChrIds[i]), p30[0] - w, p30[1], g_TOBtlStatusWinEnt[i].pad19[0], 1);
                } else {
                    _TOGetMessageWH(0, MsGetRamChrName(g_TOBtlStatusWinChrIds[i]), &w, &h, 0, 0);
                    TOMkpBaseMesFont(MsGetRamChrName(g_TOBtlStatusWinChrIds[i]), p30[0] - w, p30[1], g_TOBtlStatusWinEnt[i].pad19[0]);
                }
                TOMkpShapeXY(0xE9, p60[0], p60[1]);
                TOMkpValueFontMClutRight(g_TOBtlStatusWinEnt[i].hp_disp, p70[0], p70[1], g_TOBtlStatusWinEnt[i].pad19[0]);
                TOMkpShapeXY(0xEA, p80[0], p80[1]);
                TOMkpValueFontMClutRight(g_TOBtlStatusWinEnt[i].mp_disp, p90[0], p90[1], g_TOBtlStatusWinEnt[i].pad31[0]);
                TOBtlDrawStatusLimitGauge(g_TOBtlStatusWinEnt[i].lim_disp, pA0[0], pA0[1]);
                break;
            case 0:
                if ((toTarget.selectedMask >> g_TOBtlStatusWinChrIds[i]) & 1) {
                    TOMkpShapePair(0x199, 0x19A, p00[0], p00[1], width, c20[0], c20[1]);
                    ToMakeBtlEasyEdgeFontChrName(p00[0], p00[1], p00[0] + 0x32, p00[1], 0x00808080, 0x80A0A0A0);
                    ToMakeBtlEasyEdgeFontChrName(p00[0] + 0x32, p00[1], p00[0] + 0x32 + width, p00[1], 0x80A0A0A0, 0x80A0A0A0);
                    ToMakeBtlEasyEdgeFontChrName(p00[0], p00[1] + 0x13, p00[0] + 0x32, p00[1] + 0x13, 0x00808080, 0x80000000);
                    ToMakeBtlEasyEdgeFontChrName(p00[0] + 0x32, p00[1] + 0x13, p00[0] + 0x32 + width, p00[1] + 0x13, 0x80000000, 0x80000000);
                }
                if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
                    w = TOGetTextWidth(MsGetSaveChrName(g_TOBtlStatusWinChrIds[i]), 1);
                    TOMkpMesFont1612Grey(MsGetSaveChrName(g_TOBtlStatusWinChrIds[i]), p30[0] - w, p30[1], g_TOBtlStatusWinEnt[i].pad19[0], 1);
                } else {
                    _TOGetMessageWH(0, MsGetRamChrName(g_TOBtlStatusWinChrIds[i]), &w, &h, 0, 0);
                    TOMkpBaseMesFont(MsGetRamChrName(g_TOBtlStatusWinChrIds[i]), p30[0] - w, p30[1], g_TOBtlStatusWinEnt[i].pad19[0]);
                }
                TOMkpShapeXY(0xE9, p60[0], p60[1]);
                TOMkpValueFontMClutRight(g_TOBtlStatusWinEnt[i].hp_disp, p70[0], p70[1], g_TOBtlStatusWinEnt[i].pad19[0]);
                TOMkpEasyStrFontM(g_TOBtlValueSlashStr, p70[0] + 8, p70[1]);
                EE_PROTO(void (*)(int, int, int), TOMkpValueFontMClutRight)(MsGetRamChrHPmax(g_TOBtlStatusWinChrIds[i]), p90[0], p90[1] HOST_ONLY(, g_TOBtlStatusWinEnt[i].pad19[0])); /* bug of the original: no colour */
                break;
            case 1:
                if ((toTarget.selectedMask >> g_TOBtlStatusWinChrIds[i]) & 1) {
                    TOMkpShapePair(0x199, 0x19A, p00[0], p00[1], width, c20[0], c20[1]);
                    ToMakeBtlEasyEdgeFontChrName(p00[0], p00[1], p00[0] + 0x32, p00[1], 0x00808080, 0x80A0A0A0);
                    ToMakeBtlEasyEdgeFontChrName(p00[0] + 0x32, p00[1], p00[0] + 0x32 + width, p00[1], 0x80A0A0A0, 0x80A0A0A0);
                    ToMakeBtlEasyEdgeFontChrName(p00[0], p00[1] + 0x13, p00[0] + 0x32, p00[1] + 0x13, 0x00808080, 0x80000000);
                    ToMakeBtlEasyEdgeFontChrName(p00[0] + 0x32, p00[1] + 0x13, p00[0] + 0x32 + width, p00[1] + 0x13, 0x80000000, 0x80000000);
                }
                if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
                    w = TOGetTextWidth(MsGetSaveChrName(g_TOBtlStatusWinChrIds[i]), 1);
                    TOMkpMesFont1612Grey(MsGetSaveChrName(g_TOBtlStatusWinChrIds[i]), p30[0] - w, p30[1], g_TOBtlStatusWinEnt[i].pad19[0], 1);
                } else {
                    _TOGetMessageWH(0, MsGetRamChrName(g_TOBtlStatusWinChrIds[i]), &w, &h, 0, 0);
                    TOMkpBaseMesFont(MsGetRamChrName(g_TOBtlStatusWinChrIds[i]), p30[0] - w, p30[1], g_TOBtlStatusWinEnt[i].pad19[0]);
                }
                TOMkpShapeXY(0xEA, p60[0], p60[1]);
                TOMkpValueFontMClutRight(g_TOBtlStatusWinEnt[i].mp_disp, p70[0], p70[1], g_TOBtlStatusWinEnt[i].pad19[0]);
                TOMkpEasyStrFontM(g_TOBtlValueSlashStr, p70[0] + 8, p70[1]);
                EE_PROTO(void (*)(int, int, int), TOMkpValueFontMClutRight)(MsGetRamChrMPmax(g_TOBtlStatusWinChrIds[i]), p90[0], p90[1] HOST_ONLY(, g_TOBtlStatusWinEnt[i].pad19[0])); /* bug of the original: no colour */
                break;
            case 2:
                if ((toTarget.selectedMask >> g_TOBtlStatusWinChrIds[i]) & 1) {
                    TOMkpShapePair(0x199, 0x19A, p00[0], p00[1], width, c20[0], c20[1]);
                    ToMakeBtlEasyEdgeFontChrName(p00[0], p00[1], p00[0] + 0x32, p00[1], 0x00808080, 0x80A0A0A0);
                    ToMakeBtlEasyEdgeFontChrName(p00[0] + 0x32, p00[1], p00[0] + 0x32 + width, p00[1], 0x80A0A0A0, 0x80A0A0A0);
                    ToMakeBtlEasyEdgeFontChrName(p00[0], p00[1] + 0x13, p00[0] + 0x32, p00[1] + 0x13, 0x00808080, 0x80000000);
                    ToMakeBtlEasyEdgeFontChrName(p00[0] + 0x32, p00[1] + 0x13, p00[0] + 0x32 + width, p00[1] + 0x13, 0x80000000, 0x80000000);
                }
                if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
                    w = TOGetTextWidth(MsGetSaveChrName(g_TOBtlStatusWinChrIds[i]), 1);
                    TOMkpMesFont1612Grey(MsGetSaveChrName(g_TOBtlStatusWinChrIds[i]), p30[0] - w, p30[1], g_TOBtlStatusWinEnt[i].pad19[0], 1);
                } else {
                    _TOGetMessageWH(0, MsGetRamChrName(g_TOBtlStatusWinChrIds[i]), &w, &h, 0, 0);
                    TOMkpBaseMesFont(MsGetRamChrName(g_TOBtlStatusWinChrIds[i]), p30[0] - w, p30[1], g_TOBtlStatusWinEnt[i].pad19[0]);
                }
                if (g_TOBtlStatusWinEnt[i].st_cnt != 0) {
                    if (g_TOBtlStatusWinEnt[i].timer-- <= 0) {
                        g_TOBtlStatusWinEnt[i].timer = 0x14;
                        if (++g_TOBtlStatusWinEnt[i].pad3E >= g_TOBtlStatusWinEnt[i].st_cnt) {
                            g_TOBtlStatusWinEnt[i].pad3E = 0;
                        }
                    }
                    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
                        TOMkpStrFontMCode(MsMenuGetText(1, g_TOBtlStatusWinEnt[i].st_buf[g_TOBtlStatusWinEnt[i].pad3E], 1), p60[0], p70[1]);
                    } else {
                        TOMkpBaseMesFontPlain(MsMenuGetText(1, g_TOBtlStatusWinEnt[i].st_buf[g_TOBtlStatusWinEnt[i].pad3E], 1), p60[0], p70[1]);
                    }
                }
                break;
            }
        }
    }
}

void TOBtlSetStatusWinMode(s8 v)
{
    g_TOBtlStatusWinMode = v;
}
