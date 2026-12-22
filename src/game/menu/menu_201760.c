/* tu_226 0x201760-0x2021e8: medium; unk_201760 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_panel.h"
#include "ffx/menu_track.h"
#include "ffx/menu_layout.h"

void *TOAdpMenuSheetCell(void *list, int idx, int x, int y, u32 col)
{
    Qword *p = (Qword *)list;
    Quad32 *q;

    p[0].ul64[0] = 0x90AB400000008001UL;
    p[0].ul64[1] = 0x43431EEEEUL;
    p[1].ul64[0] = 0x8000000044UL;
    p[1].ul64[1] = 0x42;
    p[2].ul64[0] = 0x3000F;
    p[2].ul64[1] = 0x47;
    p[3].ul64[0] = 0x2005D985E5323F00UL;
    p[3].ul64[1] = 6;
    p[4].ul64[0] = 0x0705D985E5423F00UL;
    p[4].ul64[1] = 6;
    q = TOAdpWords4((Quad32 *)&p[5], 0x80, 0x80, 0x80, col >> 24);
    q = TOAdpXY2(q, (idx / 9) * 0xAA, (idx % 9) * 0xE);
    q = TOAdpXYZ2Offset(q, x, y);
    q = TOAdpXY2(q, (idx / 9) * 0xAA + 0xAA, (idx % 9) * 0xE + 0xE);
    return TOAdpXYZ2Offset(q, x + 0xAA, y + 0xE);
}

void TOMkpMenuSheetCell(int idx, int x, int y)
{
    GIF_CUR()->ul64[0] = 0x90AB400000008001UL;
    GIF_CUR()->ul64[1] = 0x43431EEEEUL;
    GIF_NEXT();
    GIF_CUR()->ul64[0] = 0x8000000044UL;
    GIF_CUR()->ul64[1] = 0x42;
    GIF_NEXT();
    GIF_CUR()->ul64[0] = 0x3000F;
    GIF_CUR()->ul64[1] = 0x47;
    GIF_NEXT();
    GIF_CUR()->ul64[0] = 0x2005D985E5323F00UL;
    GIF_CUR()->ul64[1] = 6;
    GIF_NEXT();
    GIF_CUR()->ul64[0] = 0x0705D985E5423F00UL;
    GIF_CUR()->ul64[1] = 6;
    GIF_NEXT();
    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2((idx / 9) * 0xAA, (idx % 9) * 0xE);
    TOGsXYZ2Offset(x, y);
    TOGsXY2((idx / 9) * 0xAA + 0xAA, (idx % 9) * 0xE + 0xE);
    TOGsXYZ2Offset(x + 0xAA, y + 0xE);
    TOCtrlPkt();
}

void *TOAddPktSheetCellPlate(void *list, int a, int x, int y)
{
    list = TOAdpShapePair(list, 0xDA, 0xDB, x, y, 0xD5, 0x80000000, 0x80000000);
    return TOAdpMenuSheetCell(list, a, x + 0x15, y + 5, 0x80808080);
}

void *TOAddPktSheetCellPlateRGBA(void *list, int a, int x, int y, u32 c0, u32 c1)
{
    list = TOAdpShapePair(list, 0xDA, 0xDB, x, y, 0xD5, c0 & 0xFF000000, c1 & 0xFF000000);
    return TOAdpMenuSheetCell(list, a, x + 0x15, y + 5, c0 & 0xFF000000);
}

void TOMkpShapeThreePartBar(int x, int y, int w)
{
    int y1 = y - 4;

    TOMkpShapeXY(0x1F4, x - 7, y1);
    TOMkpShapeXY(0x1F6, x + w - 8, y1);
    TOMkpShapeXYWHC2(0x1F5, x, y1, w, 0, 0x80808080, 0x80808080);
}

float TOEaseOutSquare(int a, int b)
{
    float r = 1.0f - (float)a / (float)b;

    return 1.0f - r * r;
}

float RatioSquared(s32 a, s32 b)
{
    float r = (float)a / (float)b;
    return r * r;
}

float TOEaseCosine(s32 arg0, s32 arg1)
{
    float angle;

    angle = (float)arg0 / (float)arg1;
    angle = 1.0f - angle;
    angle *= 3.1415927f;
    if (angle > 3.1415927f)
    {
        angle = 3.1415927f;
    }
    if (angle < 0.0f)
    {
        angle = 0.0f;
    }
    angle = func_002E8648(angle);
    angle += 1.0f;
    return angle * 0.5f;
}

void TOClearAllEntries(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        func_002EF0D0(&g_TOWindowEntries[i], 0, 0x10);
    }
}

void TOMenuSet(int i, int v)
{
    if (i < 0x10) {
        g_TOWindowEntries[i].hE = v;
    }
}

void TOMoveEntry(int i, int x, int y, int v)
{
    if (i < 16) {
        if (x == g_TOWindowEntries[i].h2 && y == g_TOWindowEntries[i].h4) {
            return;
        }
        g_TOWindowEntries[i].h0 = 1;
        g_TOWindowEntries[i].h2 = x;
        g_TOWindowEntries[i].h4 = y;
        if (g_TOWindowEntries[i].hE != 1) {
            g_TOWindowEntries[i].h6 = v;
            g_TOWindowEntries[i].h8 = 0;
            g_TOWindowEntries[i].hC = v / 14 + 2;
            g_TOWindowEntries[i].hA = 0;
        }
    }
}

void TOMoveWindowEntry(int i, int x, int y, int v)
{
    if (i < 16) {
        if (x == g_TOWindowEntries[i].h2 && y == g_TOWindowEntries[i].h4) {
            return;
        }
        g_TOWindowEntries[i].h0 = 1;
        g_TOWindowEntries[i].h2 = x;
        g_TOWindowEntries[i].h4 = y;
        if (g_TOWindowEntries[i].hE != 1) {
            g_TOWindowEntries[i].h6 = v;
            g_TOWindowEntries[i].h8 = v;
            g_TOWindowEntries[i].hC = 10;
            g_TOWindowEntries[i].hA = 10;
        }
    }
}

void TOStartWindowEntry(int i, int x, int y, int v)
{
    if (i < 16) {
        if (x == g_TOWindowEntries[i].h2 && y == g_TOWindowEntries[i].h4) {
            return;
        }
        g_TOWindowEntries[i].h0 = 1;
        g_TOWindowEntries[i].h2 = x;
        g_TOWindowEntries[i].h4 = y;
        if (g_TOWindowEntries[i].hE == 0) {
            g_TOWindowEntries[i].h6 = v;
            g_TOWindowEntries[i].h8 = 0;
            g_TOWindowEntries[i].hC = v / 14 + 2;
            g_TOWindowEntries[i].hA = 0;
            g_TOWindowEntries[i].hE = 1;
        }
    }
}

void TOClearEntry(int i)
{
    if (i < 16) {
        func_002EF0D0(&g_TOWindowEntries[i], 0, 0x10);
    }
}

CmdRec *TOAddPktWindowEntryBar(int i, CmdRec *list)
{
    if (g_TOWindowEntries[i].h0 == 0) return list;
    {
        if (g_TOWindowEntries[i].hA < g_TOWindowEntries[i].hC) {
            g_TOWindowEntries[i].hA++;
        }
        g_TOWindowEntries[i].h8 = g_TOWindowEntries[i].h6 * RatioSquared(g_TOWindowEntries[i].hA, g_TOWindowEntries[i].hC);
        list = TOAddPktShapeXY(list, 0xE2, g_TOWindowEntries[i].h2 - 5, g_TOWindowEntries[i].h4);
        list = TOAddPktShapeXYWHC2(list, 0xE3, g_TOWindowEntries[i].h2 + 11, g_TOWindowEntries[i].h4, g_TOWindowEntries[i].h8 - 11, 0, 0x80808080, 0x80808080);
        list = TOAddPktShapeXY(list, 0xE4, g_TOWindowEntries[i].h2 + g_TOWindowEntries[i].h8, g_TOWindowEntries[i].h4);
    }
    return list;
}

/* Text window measuring helpers (TextWin). Module guess: meswin.c-like. */

void TOMkpWindowEntryBar(int i)
{
    if (g_TOWindowEntries[i].h0 != 0) {
        if (g_TOWindowEntries[i].hA < g_TOWindowEntries[i].hC) {
            g_TOWindowEntries[i].hA++;
        }
        g_TOWindowEntries[i].h8 = g_TOWindowEntries[i].h6 * RatioSquared(g_TOWindowEntries[i].hA, g_TOWindowEntries[i].hC);
        TOMkpShapeXY(0xE2, g_TOWindowEntries[i].h2 - 5, g_TOWindowEntries[i].h4);
        TOMkpShapeXYWHC2(0xE3, g_TOWindowEntries[i].h2 + 11, g_TOWindowEntries[i].h4, g_TOWindowEntries[i].h8 - 11, 0, 0x80808080, 0x80808080);
        TOMkpShapeXY(0xE4, g_TOWindowEntries[i].h2 + g_TOWindowEntries[i].h8, g_TOWindowEntries[i].h4);
    }
}
