/* tu_220 0x1f4818-0x1f5060: low; unk_1F4818 (config/tu_map.tsv) */
/* Draws the plate behind one row of a menu list: a left end, a bar that fills the width, and for some kinds a small
 * icon on it. A kind number chooses one of four color pairs and the icon. One set of functions adds to a given
 * packet, for the lists of the main menu and the shops (through tk_mn2_draw.c); the other adds to the common menu
 * packet, for the item, weapon and ability lists of the battle result screen (tk_result.c). */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_panel.h"
#include "ffx/menu_track.h"
#include "ffx/menu_layout.h"

void *TOAdpShapeDaDb(void *list, int x, int y, int w, int color0, int color1)
{
    MenuShapePart *part;

    list = TOAdpEasyShapeXYWHC2(list, 0xDA, x, y, 0, 0, color0, color0);
    part = TOGetWindowLayoutBank0(0x12)->parts;
    return TOAdpEasyShapeXYWHC2(list, 0xDB, x + part->w, y, w - part->w, 0, color0, color1);
}

void *TOAdpShapeDaDbIconD7(void *list, int x, int y, int w, int color0, int color1)
{
    MenuShapePart *part;
    int iconColor;

    list = TOAdpEasyShapeXYWHC2(list, 0xDA, x, y, 0, 0, color0, color0);
    part = TOGetWindowLayoutBank0(0x12)->parts;
    list = TOAdpEasyShapeXYWHC2(list, 0xDB, x + part->w, y, w - part->w, 0, color0, color1);
    iconColor = 0x80000000;
    return TOAdpEasyShapeXYWHC2(list, 0xD7, x + 0x61, y, 0, 0, iconColor, iconColor);
}

void *TOAdpShapeDaDbIcon10b(void *list, int x, int y, int w, int color0, int color1)
{
    MenuShapePart *part;
    int iconColor;

    list = TOAdpEasyShapeXYWHC2(list, 0xDA, x, y, 0, 0, color0, color0);
    part = TOGetWindowLayoutBank0(0x12)->parts;
    list = TOAdpEasyShapeXYWHC2(list, 0xDB, x + part->w, y, w - part->w, 0, color0, color1);
    iconColor = 0x80000000;
    return TOAdpEasyShapeXYWHC2(list, 0x10B, x + 0x61, y, 0, 0, iconColor, iconColor);
}

void *TOAdpShapeDaDbIcon10a(void *list, int x, int y, int w, int color0, int color1)
{
    MenuShapePart *part;
    int iconColor;

    list = TOAdpEasyShapeXYWHC2(list, 0xDA, x, y, 0, 0, color0, color0);
    part = TOGetWindowLayoutBank0(0x12)->parts;
    list = TOAdpEasyShapeXYWHC2(list, 0xDB, x + part->w, y, w - part->w, 0, color0, color1);
    iconColor = 0x80000000;
    return TOAdpEasyShapeXYWHC2(list, 0x10A, x + 0x61, y, 0, 0, iconColor, iconColor);
}

void TOMkpShapeDaDb(int x, int y, int color0, int color1)
{
    g_TOPktCursor = TOAdpShapeDaDb(g_TOPktCursor, x, y, 0xD1, color0, color1);
    TOCtrlPkt();
}

void TOMkpShapeDaDbIconD7(int x, int y, int color0, int color1)
{
    g_TOPktCursor = TOAdpShapeDaDbIconD7(g_TOPktCursor, x, y, 0xD1, color0, color1);
    TOCtrlPkt();
}

void TOMkpShapeDaDbIcon10b(int x, int y, int color0, int color1)
{
    g_TOPktCursor = TOAdpShapeDaDbIcon10b(g_TOPktCursor, x, y, 0xD1, color0, color1);
    TOCtrlPkt();
}

void TOMkpShapeDaDbIcon10a(int x, int y, int color0, int color1)
{
    g_TOPktCursor = TOAdpShapeDaDbIcon10a(g_TOPktCursor, x, y, 0xD1, color0, color1);
    TOCtrlPkt();
}

void *TOAdpShapeByKind(void *list, int x, int y, int kind)
{
    switch (kind) {
    case 0:
        list = TOAdpShapeDaDb(list, x, y, 0xD1, g_TOSeqShapeKindGroup0ColorA, g_TOSeqShapeKindGroup0ColorB);
        break;
    case 1:
        list = TOAdpShapeDaDbIconD7(list, x, y, 0xD1, g_TOSeqShapeKindGroup0ColorA, g_TOSeqShapeKindGroup0ColorB);
        break;
    case 2:
        list = TOAdpShapeDaDbIcon10b(list, x, y, 0xD1, g_TOSeqShapeKindGroup0ColorA, g_TOSeqShapeKindGroup0ColorB);
        break;
    case 3:
        list = TOAdpShapeDaDbIcon10a(list, x, y, 0xD1, g_TOSeqShapeKindGroup0ColorA, g_TOSeqShapeKindGroup0ColorB);
        break;
    case 8:
        list = TOAdpShapeDaDb(list, x, y, 0xD1, g_TOSeqShapeKindGroup1ColorA, g_TOSeqShapeKindGroup1ColorB);
        break;
    case 9:
        list = TOAdpShapeDaDbIconD7(list, x, y, 0xD1, g_TOSeqShapeKindGroup1ColorA, g_TOSeqShapeKindGroup1ColorB);
        break;
    case 10:
        list = TOAdpShapeDaDbIcon10b(list, x, y, 0xD1, g_TOSeqShapeKindGroup1ColorA, g_TOSeqShapeKindGroup1ColorB);
        break;
    case 11:
        list = TOAdpShapeDaDbIcon10a(list, x, y, 0xD1, g_TOSeqShapeKindGroup1ColorA, g_TOSeqShapeKindGroup1ColorB);
        break;
    case 16:
        list = TOAdpShapeDaDb(list, x, y, 0xD1, g_TOSeqShapeKindGroup2ColorA, g_TOSeqShapeKindGroup2ColorB);
        break;
    case 17:
        list = TOAdpShapeDaDbIconD7(list, x, y, 0xD1, g_TOSeqShapeKindGroup2ColorA, g_TOSeqShapeKindGroup2ColorB);
        break;
    case 18:
        list = TOAdpShapeDaDbIcon10b(list, x, y, 0xD1, g_TOSeqShapeKindGroup2ColorA, g_TOSeqShapeKindGroup2ColorB);
        break;
    case 19:
        list = TOAdpShapeDaDbIcon10a(list, x, y, 0xD1, g_TOSeqShapeKindGroup2ColorA, g_TOSeqShapeKindGroup2ColorB);
        break;
    case 24:
        list = TOAdpShapeDaDb(list, x, y, 0xD1, g_TOSeqShapeKindGroup3ColorA, g_TOSeqShapeKindGroup3ColorB);
        break;
    case 25:
        list = TOAdpShapeDaDbIconD7(list, x, y, 0xD1, g_TOSeqShapeKindGroup3ColorA, g_TOSeqShapeKindGroup3ColorB);
        break;
    case 26:
        list = TOAdpShapeDaDbIcon10b(list, x, y, 0xD1, g_TOSeqShapeKindGroup3ColorA, g_TOSeqShapeKindGroup3ColorB);
        break;
    case 27:
        list = TOAdpShapeDaDbIcon10a(list, x, y, 0xD1, g_TOSeqShapeKindGroup3ColorA, g_TOSeqShapeKindGroup3ColorB);
        break;
    }
    return list;
}

int TOMkpShapeByKind(int x, int y, int kind)
{
    switch (kind) {
    case 0:
        TOMkpShapeDaDb(x, y, g_TOSeqShapeKindGroup0ColorA, g_TOSeqShapeKindGroup0ColorB);
        break;
    case 1:
        TOMkpShapeDaDbIconD7(x, y, g_TOSeqShapeKindGroup0ColorA, g_TOSeqShapeKindGroup0ColorB);
        break;
    case 2:
        TOMkpShapeDaDbIcon10b(x, y, g_TOSeqShapeKindGroup0ColorA, g_TOSeqShapeKindGroup0ColorB);
        break;
    case 3:
        TOMkpShapeDaDbIcon10a(x, y, g_TOSeqShapeKindGroup0ColorA, g_TOSeqShapeKindGroup0ColorB);
        break;
    case 8:
        TOMkpShapeDaDb(x, y, g_TOSeqShapeKindGroup1ColorA, g_TOSeqShapeKindGroup1ColorB);
        break;
    case 9:
        TOMkpShapeDaDbIconD7(x, y, g_TOSeqShapeKindGroup1ColorA, g_TOSeqShapeKindGroup1ColorB);
        break;
    case 10:
        TOMkpShapeDaDbIcon10b(x, y, g_TOSeqShapeKindGroup1ColorA, g_TOSeqShapeKindGroup1ColorB);
        break;
    case 11:
        TOMkpShapeDaDbIcon10a(x, y, g_TOSeqShapeKindGroup1ColorA, g_TOSeqShapeKindGroup1ColorB);
        break;
    case 16:
        TOMkpShapeDaDb(x, y, g_TOSeqShapeKindGroup2ColorA, g_TOSeqShapeKindGroup2ColorB);
        break;
    case 17:
        TOMkpShapeDaDbIconD7(x, y, g_TOSeqShapeKindGroup2ColorA, g_TOSeqShapeKindGroup2ColorB);
        break;
    case 18:
        TOMkpShapeDaDbIcon10b(x, y, g_TOSeqShapeKindGroup2ColorA, g_TOSeqShapeKindGroup2ColorB);
        break;
    case 19:
        TOMkpShapeDaDbIcon10a(x, y, g_TOSeqShapeKindGroup2ColorA, g_TOSeqShapeKindGroup2ColorB);
        break;
    case 24:
        TOMkpShapeDaDb(x, y, g_TOSeqShapeKindGroup3ColorA, g_TOSeqShapeKindGroup3ColorB);
        break;
    case 25:
        TOMkpShapeDaDbIconD7(x, y, g_TOSeqShapeKindGroup3ColorA, g_TOSeqShapeKindGroup3ColorB);
        break;
    case 26:
        TOMkpShapeDaDbIcon10b(x, y, g_TOSeqShapeKindGroup3ColorA, g_TOSeqShapeKindGroup3ColorB);
        break;
    case 27:
        TOMkpShapeDaDbIcon10a(x, y, g_TOSeqShapeKindGroup3ColorA, g_TOSeqShapeKindGroup3ColorB);
        break;
    }
    NO_RESULT;
}
