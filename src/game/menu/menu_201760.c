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
    angle = cosf(angle);
    angle += 1.0f;
    return angle * 0.5f;
}

void TOClearAllEntries(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        memset(&g_TOWindowEntries[i], 0, 0x10);
    }
}

void TOMenuSet(int i, int v)
{
    if (i < 0x10) {
        g_TOWindowEntries[i].keepWidth = v;
    }
}

void TOMoveEntry(int i, int x, int y, int v)
{
    if (i < 16) {
        if (x == g_TOWindowEntries[i].x && y == g_TOWindowEntries[i].y) {
            return;
        }
        g_TOWindowEntries[i].active = 1;
        g_TOWindowEntries[i].x = x;
        g_TOWindowEntries[i].y = y;
        if (g_TOWindowEntries[i].keepWidth != 1) {
            g_TOWindowEntries[i].width = v;
            g_TOWindowEntries[i].drawWidth = 0;
            g_TOWindowEntries[i].frameCount = v / 14 + 2;
            g_TOWindowEntries[i].frame = 0;
        }
    }
}

void TOMoveWindowEntry(int i, int x, int y, int v)
{
    if (i < 16) {
        if (x == g_TOWindowEntries[i].x && y == g_TOWindowEntries[i].y) {
            return;
        }
        g_TOWindowEntries[i].active = 1;
        g_TOWindowEntries[i].x = x;
        g_TOWindowEntries[i].y = y;
        if (g_TOWindowEntries[i].keepWidth != 1) {
            g_TOWindowEntries[i].width = v;
            g_TOWindowEntries[i].drawWidth = v;
            g_TOWindowEntries[i].frameCount = 10;
            g_TOWindowEntries[i].frame = 10;
        }
    }
}

void TOStartWindowEntry(int i, int x, int y, int v)
{
    if (i < 16) {
        if (x == g_TOWindowEntries[i].x && y == g_TOWindowEntries[i].y) {
            return;
        }
        g_TOWindowEntries[i].active = 1;
        g_TOWindowEntries[i].x = x;
        g_TOWindowEntries[i].y = y;
        if (g_TOWindowEntries[i].keepWidth == 0) {
            g_TOWindowEntries[i].width = v;
            g_TOWindowEntries[i].drawWidth = 0;
            g_TOWindowEntries[i].frameCount = v / 14 + 2;
            g_TOWindowEntries[i].frame = 0;
            g_TOWindowEntries[i].keepWidth = 1;
        }
    }
}

void TOClearEntry(int i)
{
    if (i < 16) {
        memset(&g_TOWindowEntries[i], 0, 0x10);
    }
}

void *TOAddPktWindowEntryBar(int i, void *list)
{
    if (g_TOWindowEntries[i].active == 0) return list;
    {
        if (g_TOWindowEntries[i].frame < g_TOWindowEntries[i].frameCount) {
            g_TOWindowEntries[i].frame++;
        }
        g_TOWindowEntries[i].drawWidth = g_TOWindowEntries[i].width * RatioSquared(g_TOWindowEntries[i].frame, g_TOWindowEntries[i].frameCount);
        list = TOAddPktShapeXY(list, 0xE2, g_TOWindowEntries[i].x - 5, g_TOWindowEntries[i].y);
        list = TOAddPktShapeXYWHC2(list, 0xE3, g_TOWindowEntries[i].x + 11, g_TOWindowEntries[i].y, g_TOWindowEntries[i].drawWidth - 11, 0, 0x80808080, 0x80808080);
        list = TOAddPktShapeXY(list, 0xE4, g_TOWindowEntries[i].x + g_TOWindowEntries[i].drawWidth, g_TOWindowEntries[i].y);
    }
    return list;
}

/* Text window measuring helpers (TextWin). Module guess: meswin.c-like. */

void TOMkpWindowEntryBar(int i)
{
    if (g_TOWindowEntries[i].active != 0) {
        if (g_TOWindowEntries[i].frame < g_TOWindowEntries[i].frameCount) {
            g_TOWindowEntries[i].frame++;
        }
        g_TOWindowEntries[i].drawWidth = g_TOWindowEntries[i].width * RatioSquared(g_TOWindowEntries[i].frame, g_TOWindowEntries[i].frameCount);
        TOMkpShapeXY(0xE2, g_TOWindowEntries[i].x - 5, g_TOWindowEntries[i].y);
        TOMkpShapeXYWHC2(0xE3, g_TOWindowEntries[i].x + 11, g_TOWindowEntries[i].y, g_TOWindowEntries[i].drawWidth - 11, 0, 0x80808080, 0x80808080);
        TOMkpShapeXY(0xE4, g_TOWindowEntries[i].x + g_TOWindowEntries[i].drawWidth, g_TOWindowEntries[i].y);
    }
}
