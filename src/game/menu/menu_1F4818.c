/* tu_220 0x1f4818-0x1f5060: low; unk_1F4818 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_panel.h"
#include "ffx/menu_track.h"
#include "ffx/menu_layout.h"

void *TOAdpShapeDaDb(void *list, int x, int y, int w, int c, int d)
{
    MenuShapePart *t;

    list = TOAdpEasyShapeXYWHC2(list, 0xDA, x, y, 0, 0, c, c);
    t = TOGetWindowLayoutBank0(0x12)->parts;
    return TOAdpEasyShapeXYWHC2(list, 0xDB, x + t->w, y, w - t->w, 0, c, d);
}

void *TOAdpShapeDaDbIconD7(void *list, int x, int y, int w, int c0, int c1)
{
    MenuShapePart *t;

    list = TOAdpEasyShapeXYWHC2(list, 0xDA, x, y, 0, 0, c0, c0);
    t = TOGetWindowLayoutBank0(0x12)->parts;
    list = TOAdpEasyShapeXYWHC2(list, 0xDB, x + t->w, y, w - t->w, 0, c0, c1);
    c0 = 0x80000000;
    return TOAdpEasyShapeXYWHC2(list, 0xD7, x + 0x61, y, 0, 0, c0, c0);
}

void *TOAdpShapeDaDbIcon10b(void *list, int x, int y, int w, int c0, int c1)
{
    MenuShapePart *t;

    list = TOAdpEasyShapeXYWHC2(list, 0xDA, x, y, 0, 0, c0, c0);
    t = TOGetWindowLayoutBank0(0x12)->parts;
    list = TOAdpEasyShapeXYWHC2(list, 0xDB, x + t->w, y, w - t->w, 0, c0, c1);
    c0 = 0x80000000;
    return TOAdpEasyShapeXYWHC2(list, 0x10B, x + 0x61, y, 0, 0, c0, c0);
}

void *TOAdpShapeDaDbIcon10a(void *list, int x, int y, int w, int c0, int c1)
{
    MenuShapePart *t;

    list = TOAdpEasyShapeXYWHC2(list, 0xDA, x, y, 0, 0, c0, c0);
    t = TOGetWindowLayoutBank0(0x12)->parts;
    list = TOAdpEasyShapeXYWHC2(list, 0xDB, x + t->w, y, w - t->w, 0, c0, c1);
    c0 = 0x80000000;
    return TOAdpEasyShapeXYWHC2(list, 0x10A, x + 0x61, y, 0, 0, c0, c0);
}

void TOMkpShapeDaDb(int a, int b, int c, int d)
{
    g_TOPktCursor = TOAdpShapeDaDb(g_TOPktCursor, a, b, 0xd1, c, d);
    TOCtrlPkt();
}

void TOMkpShapeDaDbIconD7(int a, int b, int c, int d)
{
    g_TOPktCursor = TOAdpShapeDaDbIconD7(g_TOPktCursor, a, b, 0xd1, c, d);
    TOCtrlPkt();
}

void TOMkpShapeDaDbIcon10b(int a, int b, int c, int d)
{
    g_TOPktCursor = TOAdpShapeDaDbIcon10b(g_TOPktCursor, a, b, 0xd1, c, d);
    TOCtrlPkt();
}

void TOMkpShapeDaDbIcon10a(int a, int b, int c, int d)
{
    g_TOPktCursor = TOAdpShapeDaDbIcon10a(g_TOPktCursor, a, b, 0xd1, c, d);
    TOCtrlPkt();
}

void *TOAdpShapeByKind(void *list, int a, int b, int sel)
{
    switch (sel) {
    case 0:
        list = TOAdpShapeDaDb(list, a, b, 0xD1, g_TOSeqShapeKindGroup0ColorA, g_TOSeqShapeKindGroup0ColorB);
        break;
    case 1:
        list = TOAdpShapeDaDbIconD7(list, a, b, 0xD1, g_TOSeqShapeKindGroup0ColorA, g_TOSeqShapeKindGroup0ColorB);
        break;
    case 2:
        list = TOAdpShapeDaDbIcon10b(list, a, b, 0xD1, g_TOSeqShapeKindGroup0ColorA, g_TOSeqShapeKindGroup0ColorB);
        break;
    case 3:
        list = TOAdpShapeDaDbIcon10a(list, a, b, 0xD1, g_TOSeqShapeKindGroup0ColorA, g_TOSeqShapeKindGroup0ColorB);
        break;
    case 8:
        list = TOAdpShapeDaDb(list, a, b, 0xD1, g_TOSeqShapeKindGroup1ColorA, g_TOSeqShapeKindGroup1ColorB);
        break;
    case 9:
        list = TOAdpShapeDaDbIconD7(list, a, b, 0xD1, g_TOSeqShapeKindGroup1ColorA, g_TOSeqShapeKindGroup1ColorB);
        break;
    case 10:
        list = TOAdpShapeDaDbIcon10b(list, a, b, 0xD1, g_TOSeqShapeKindGroup1ColorA, g_TOSeqShapeKindGroup1ColorB);
        break;
    case 11:
        list = TOAdpShapeDaDbIcon10a(list, a, b, 0xD1, g_TOSeqShapeKindGroup1ColorA, g_TOSeqShapeKindGroup1ColorB);
        break;
    case 16:
        list = TOAdpShapeDaDb(list, a, b, 0xD1, g_TOSeqShapeKindGroup2ColorA, g_TOSeqShapeKindGroup2ColorB);
        break;
    case 17:
        list = TOAdpShapeDaDbIconD7(list, a, b, 0xD1, g_TOSeqShapeKindGroup2ColorA, g_TOSeqShapeKindGroup2ColorB);
        break;
    case 18:
        list = TOAdpShapeDaDbIcon10b(list, a, b, 0xD1, g_TOSeqShapeKindGroup2ColorA, g_TOSeqShapeKindGroup2ColorB);
        break;
    case 19:
        list = TOAdpShapeDaDbIcon10a(list, a, b, 0xD1, g_TOSeqShapeKindGroup2ColorA, g_TOSeqShapeKindGroup2ColorB);
        break;
    case 24:
        list = TOAdpShapeDaDb(list, a, b, 0xD1, g_TOSeqShapeKindGroup3ColorA, g_TOSeqShapeKindGroup3ColorB);
        break;
    case 25:
        list = TOAdpShapeDaDbIconD7(list, a, b, 0xD1, g_TOSeqShapeKindGroup3ColorA, g_TOSeqShapeKindGroup3ColorB);
        break;
    case 26:
        list = TOAdpShapeDaDbIcon10b(list, a, b, 0xD1, g_TOSeqShapeKindGroup3ColorA, g_TOSeqShapeKindGroup3ColorB);
        break;
    case 27:
        list = TOAdpShapeDaDbIcon10a(list, a, b, 0xD1, g_TOSeqShapeKindGroup3ColorA, g_TOSeqShapeKindGroup3ColorB);
        break;
    }
    return list;
}

int TOMkpShapeByKind(int a, int b, int sel)
{
    switch (sel) {
    case 0:
        TOMkpShapeDaDb(a, b, g_TOSeqShapeKindGroup0ColorA, g_TOSeqShapeKindGroup0ColorB);
        break;
    case 1:
        TOMkpShapeDaDbIconD7(a, b, g_TOSeqShapeKindGroup0ColorA, g_TOSeqShapeKindGroup0ColorB);
        break;
    case 2:
        TOMkpShapeDaDbIcon10b(a, b, g_TOSeqShapeKindGroup0ColorA, g_TOSeqShapeKindGroup0ColorB);
        break;
    case 3:
        TOMkpShapeDaDbIcon10a(a, b, g_TOSeqShapeKindGroup0ColorA, g_TOSeqShapeKindGroup0ColorB);
        break;
    case 8:
        TOMkpShapeDaDb(a, b, g_TOSeqShapeKindGroup1ColorA, g_TOSeqShapeKindGroup1ColorB);
        break;
    case 9:
        TOMkpShapeDaDbIconD7(a, b, g_TOSeqShapeKindGroup1ColorA, g_TOSeqShapeKindGroup1ColorB);
        break;
    case 10:
        TOMkpShapeDaDbIcon10b(a, b, g_TOSeqShapeKindGroup1ColorA, g_TOSeqShapeKindGroup1ColorB);
        break;
    case 11:
        TOMkpShapeDaDbIcon10a(a, b, g_TOSeqShapeKindGroup1ColorA, g_TOSeqShapeKindGroup1ColorB);
        break;
    case 16:
        TOMkpShapeDaDb(a, b, g_TOSeqShapeKindGroup2ColorA, g_TOSeqShapeKindGroup2ColorB);
        break;
    case 17:
        TOMkpShapeDaDbIconD7(a, b, g_TOSeqShapeKindGroup2ColorA, g_TOSeqShapeKindGroup2ColorB);
        break;
    case 18:
        TOMkpShapeDaDbIcon10b(a, b, g_TOSeqShapeKindGroup2ColorA, g_TOSeqShapeKindGroup2ColorB);
        break;
    case 19:
        TOMkpShapeDaDbIcon10a(a, b, g_TOSeqShapeKindGroup2ColorA, g_TOSeqShapeKindGroup2ColorB);
        break;
    case 24:
        TOMkpShapeDaDb(a, b, g_TOSeqShapeKindGroup3ColorA, g_TOSeqShapeKindGroup3ColorB);
        break;
    case 25:
        TOMkpShapeDaDbIconD7(a, b, g_TOSeqShapeKindGroup3ColorA, g_TOSeqShapeKindGroup3ColorB);
        break;
    case 26:
        TOMkpShapeDaDbIcon10b(a, b, g_TOSeqShapeKindGroup3ColorA, g_TOSeqShapeKindGroup3ColorB);
        break;
    case 27:
        TOMkpShapeDaDbIcon10a(a, b, g_TOSeqShapeKindGroup3ColorA, g_TOSeqShapeKindGroup3ColorB);
        break;
    }
    NO_RESULT;
}
