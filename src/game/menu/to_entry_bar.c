/* tu_226 0x201760-0x2021e8: medium; unk_201760 (config/tu_map.tsv) */
/* Small drawing helpers of the menus, in two groups. The first draws captions: one 170 x 14 cell of a texture sheet,
 * alone or on a plate, and also a three-part bar used by the overdrive windows of Tidus and Lulu. The second keeps 16
 * bars that mark a chosen menu entry; a bar can grow from the left to the width of its text. The bars are used by the
 * choice windows of to_2362B8.c and by the name entry and config screens. */
#include "common.h"
#include "ffx/menu_vram.h"
#include "ffx/gs_psm.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_panel.h"
#include "ffx/menu_track.h"
#include "ffx/menu_layout.h"

void *TOAdpMenuSheetCell(void *list, int cell, int x, int y, u32 color)
{
    Qword *packet = (Qword *)list;
    Quad32 *cur;

    packet[0].ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE, 0, 9);
    packet[0].ul64[1] = 0x43431EEEEUL;
    packet[1].ul64[0] = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80);
    packet[1].ul64[1] = GS_REG_ALPHA_1;
    packet[2].ul64[0] = SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 1, 1);
    packet[2].ul64[1] = GS_REG_TEST_1;
    packet[3].ul64[0] = SCE_GS_SET_TEX0(TO_VRAM_STR, 8, SCE_GS_PSMT8, 9, 7, 1, 0, TO_CLUT_ICON, SCE_GS_PSMCT32, 0, 0, 1);
    packet[3].ul64[1] = GS_REG_TEX0_1;
    packet[4].ul64[0] = SCE_GS_SET_TEX0(TO_VRAM_STR, 8, SCE_GS_PSMT4, 9, 7, 1, 0, TO_CLUT_ICON, SCE_GS_PSMCT32, 0, 7, 0);
    packet[4].ul64[1] = GS_REG_TEX0_1;
    cur = TOAdpWords4((Quad32 *)&packet[5], 0x80, 0x80, 0x80, color >> 24);
    cur = TOAdpXY2(cur, (cell / 9) * 0xAA, (cell % 9) * 0xE);
    cur = TOAdpXYZ2Offset(cur, x, y);
    cur = TOAdpXY2(cur, (cell / 9) * 0xAA + 0xAA, (cell % 9) * 0xE + 0xE);
    return TOAdpXYZ2Offset(cur, x + 0xAA, y + 0xE);
}

void TOMkpMenuSheetCell(int cell, int x, int y)
{
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE, 0, 9);
    GIF_CUR()->ul64[1] = 0x43431EEEEUL;
    GIF_NEXT();
    GIF_CUR()->ul64[0] = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80);
    GIF_CUR()->ul64[1] = GS_REG_ALPHA_1;
    GIF_NEXT();
    GIF_CUR()->ul64[0] = SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 1, 1);
    GIF_CUR()->ul64[1] = GS_REG_TEST_1;
    GIF_NEXT();
    GIF_CUR()->ul64[0] = SCE_GS_SET_TEX0(TO_VRAM_STR, 8, SCE_GS_PSMT8, 9, 7, 1, 0, TO_CLUT_ICON, SCE_GS_PSMCT32, 0, 0, 1);
    GIF_CUR()->ul64[1] = GS_REG_TEX0_1;
    GIF_NEXT();
    GIF_CUR()->ul64[0] = SCE_GS_SET_TEX0(TO_VRAM_STR, 8, SCE_GS_PSMT4, 9, 7, 1, 0, TO_CLUT_ICON, SCE_GS_PSMCT32, 0, 7, 0);
    GIF_CUR()->ul64[1] = GS_REG_TEX0_1;
    GIF_NEXT();
    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2((cell / 9) * 0xAA, (cell % 9) * 0xE);
    TOGsXYZ2Offset(x, y);
    TOGsXY2((cell / 9) * 0xAA + 0xAA, (cell % 9) * 0xE + 0xE);
    TOGsXYZ2Offset(x + 0xAA, y + 0xE);
    TOCtrlPkt();
}

void *TOAddPktSheetCellPlate(void *list, int cell, int x, int y)
{
    list = TOAdpShapePair(list, 0xDA, 0xDB, x, y, 0xD5, 0x80000000, 0x80000000);
    return TOAdpMenuSheetCell(list, cell, x + 0x15, y + 5, 0x80808080);
}

void *TOAddPktSheetCellPlateRGBA(void *list, int cell, int x, int y, u32 color0, u32 color1)
{
    list = TOAdpShapePair(list, 0xDA, 0xDB, x, y, 0xD5, color0 & 0xFF000000, color1 & 0xFF000000);
    return TOAdpMenuSheetCell(list, cell, x + 0x15, y + 5, color0 & 0xFF000000);
}

void TOMkpShapeThreePartBar(int x, int y, int w)
{
    int top = y - 4;

    TOMkpShapeXY(0x1F4, x - 7, top);
    TOMkpShapeXY(0x1F6, x + w - 8, top);
    TOMkpShapeXYWHC2(0x1F5, x, top, w, 0, 0x80808080, 0x80808080);
}

float TOEaseOutSquare(int step, int count)
{
    float rest = 1.0f - (float)step / (float)count;

    return 1.0f - rest * rest;
}

float RatioSquared(s32 step, s32 count)
{
    float ratio = (float)step / (float)count;
    return ratio * ratio;
}

float TOEaseCosine(s32 step, s32 count)
{
    float angle;

    angle = (float)step / (float)count;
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

void TOMenuSet(int entry, int keepWidth)
{
    if (entry < 0x10) {
        g_TOWindowEntries[entry].keepWidth = keepWidth;
    }
}

void TOMoveEntry(int entry, int x, int y, int width)
{
    if (entry < 16) {
        if (x == g_TOWindowEntries[entry].x && y == g_TOWindowEntries[entry].y) {
            return;
        }
        g_TOWindowEntries[entry].active = 1;
        g_TOWindowEntries[entry].x = x;
        g_TOWindowEntries[entry].y = y;
        if (g_TOWindowEntries[entry].keepWidth != 1) {
            g_TOWindowEntries[entry].width = width;
            g_TOWindowEntries[entry].drawWidth = 0;
            g_TOWindowEntries[entry].frameCount = width / 14 + 2;
            g_TOWindowEntries[entry].frame = 0;
        }
    }
}

void TOMoveWindowEntry(int entry, int x, int y, int width)
{
    if (entry < 16) {
        if (x == g_TOWindowEntries[entry].x && y == g_TOWindowEntries[entry].y) {
            return;
        }
        g_TOWindowEntries[entry].active = 1;
        g_TOWindowEntries[entry].x = x;
        g_TOWindowEntries[entry].y = y;
        if (g_TOWindowEntries[entry].keepWidth != 1) {
            g_TOWindowEntries[entry].width = width;
            g_TOWindowEntries[entry].drawWidth = width;
            g_TOWindowEntries[entry].frameCount = 10;
            g_TOWindowEntries[entry].frame = 10;
        }
    }
}

void TOStartWindowEntry(int entry, int x, int y, int width)
{
    if (entry < 16) {
        if (x == g_TOWindowEntries[entry].x && y == g_TOWindowEntries[entry].y) {
            return;
        }
        g_TOWindowEntries[entry].active = 1;
        g_TOWindowEntries[entry].x = x;
        g_TOWindowEntries[entry].y = y;
        if (g_TOWindowEntries[entry].keepWidth == 0) {
            g_TOWindowEntries[entry].width = width;
            g_TOWindowEntries[entry].drawWidth = 0;
            g_TOWindowEntries[entry].frameCount = width / 14 + 2;
            g_TOWindowEntries[entry].frame = 0;
            g_TOWindowEntries[entry].keepWidth = 1;
        }
    }
}

void TOClearEntry(int entry)
{
    if (entry < 16) {
        memset(&g_TOWindowEntries[entry], 0, 0x10);
    }
}

void *TOAddPktWindowEntryBar(int entry, void *list)
{
    if (g_TOWindowEntries[entry].active == 0) {
        return list;
    }
    if (g_TOWindowEntries[entry].frame < g_TOWindowEntries[entry].frameCount) {
        g_TOWindowEntries[entry].frame++;
    }
    g_TOWindowEntries[entry].drawWidth = g_TOWindowEntries[entry].width * RatioSquared(g_TOWindowEntries[entry].frame, g_TOWindowEntries[entry].frameCount);
    list = TOAddPktShapeXY(list, 0xE2, g_TOWindowEntries[entry].x - 5, g_TOWindowEntries[entry].y);
    list = TOAddPktShapeXYWHC2(list, 0xE3, g_TOWindowEntries[entry].x + 11, g_TOWindowEntries[entry].y, g_TOWindowEntries[entry].drawWidth - 11, 0, 0x80808080, 0x80808080);
    list = TOAddPktShapeXY(list, 0xE4, g_TOWindowEntries[entry].x + g_TOWindowEntries[entry].drawWidth, g_TOWindowEntries[entry].y);
    return list;
}

void TOMkpWindowEntryBar(int entry)
{
    if (g_TOWindowEntries[entry].active != 0) {
        if (g_TOWindowEntries[entry].frame < g_TOWindowEntries[entry].frameCount) {
            g_TOWindowEntries[entry].frame++;
        }
        g_TOWindowEntries[entry].drawWidth = g_TOWindowEntries[entry].width * RatioSquared(g_TOWindowEntries[entry].frame, g_TOWindowEntries[entry].frameCount);
        TOMkpShapeXY(0xE2, g_TOWindowEntries[entry].x - 5, g_TOWindowEntries[entry].y);
        TOMkpShapeXYWHC2(0xE3, g_TOWindowEntries[entry].x + 11, g_TOWindowEntries[entry].y, g_TOWindowEntries[entry].drawWidth - 11, 0, 0x80808080, 0x80808080);
        TOMkpShapeXY(0xE4, g_TOWindowEntries[entry].x + g_TOWindowEntries[entry].drawWidth, g_TOWindowEntries[entry].y);
    }
}
