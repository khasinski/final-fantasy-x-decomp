/* tu_268 0x2416c0-0x242040: low; ~Tk (config/tu_map.tsv) */
/* Loosely related menu helpers. The first group makes the half circle width table for the battle result screen
 * (tk_220F30.c) and builds the GS packets of a box with curved left and right ends and of a horizontal line. The
 * second group reads and sets small menu states: open mode, dark shade over the screen, SA task group, and the flag
 * that lets the player list include members who joined once but are not in the party now. */
#include "common.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"

float acosf(float a);

void Math_SemicircleTable(s16 *out, int count, int scale)
{
    int i;
    s16 *first = out;

    for (i = 0; i < count; i++, out++) {
        float x = ((float)i * 2.0f - ((float)count - 1.0f)) / ((float)count - 1.0f);
        if (x > 1.0f) {
            x = 1.0f;
        }
        if (x < -1.0f) {
            x = -1.0f;
        }
        *out = (s16)(sinf(acosf(x)) * (float)scale * 16.0f);
    }
    first[0] = 0;
    first[count - 1] = 0;
}

typedef struct TkBoxParam {
    u32 edgeRight; /* colours */
    u32 edgeLeft;
    u32 fillRight;
    u32 fillLeft;
    int x;
    int y;
    int w;
    int h;
    s16 *curve; /* width of the bulge in every line, in 1/16 pixel */
} TkBoxParam;

static inline u64 *draw_hline(u64 *p, int x, int y, int w, u32 color0, u32 color1)
{
    int right = x + w;
    p[0] = 0x6400000000000001ULL;
    p[1] = 0xF51510ULL;
    p[2] = 0x1C9;
    p[3] = color0;
    p[4] = x | ((long)y << 16);
    p[5] = color1;
    p[6] = right | ((long)y << 16);
    p[7] = 0;
    return p + 8;
}

static inline u64 *draw_strip_r(u64 *p, int x, int y, int h, u16 *curve, u32 color, int offset)
{
    u64 *q;
    int i;

    p[0] = 0x2400000000000001ULL;
    p[1] = 0x10;
    p[2] = 0x1CA;
    p[3] = color;
    p[4] = 0x1400000000008000ULL | h;
    p[5] = 5;
    q = p + 6;
    for (i = 0; i < h; curve++, y += 16, i++) {
        *q++ = (x + *curve + offset) | ((long)y << 16);
    }
    if (h & 1) {
        *q++ = 0;
    }
    return q;
}

static inline u64 *draw_strip_l(u64 *p, int x, int y, int h, u16 *curve, u32 color, int offset)
{
    u64 *q;
    int i;

    p[0] = 0x2400000000000001ULL;
    p[1] = 0x10;
    p[2] = 0x1CA;
    p[3] = color;
    p[4] = 0x1400000000008000ULL | h;
    p[5] = 5;
    q = p + 6;
    for (i = 0; i < h; curve++, y += 16, i++) {
        *q++ = (x - *curve + offset) | ((long)y << 16);
    }
    if (h & 1) {
        *q++ = 0;
    }
    return q;
}

static inline u64 *draw_box(u64 *p, int x0, int y0, int x1, int y1, u32 colorLeft, u32 colorRight)
{
    p[0] = 0x8400000000000001ULL;
    p[1] = 0xF5515510ULL;
    p[2] = 0x14C;
    p[3] = colorLeft;
    p[4] = x0 | ((long)y0 << 16);
    p[5] = x0 | ((long)y1 << 16);
    p[6] = colorRight;
    p[7] = x1 | ((long)y0 << 16);
    p[8] = x1 | ((long)y1 << 16);
    p[9] = 0;
    return p + 10;
}

#define CURVED_BOX_RIGHT 1
#define CURVED_BOX_LEFT 2

GsAdPacket *MenuDraw_CurvedBox(GsAdPacket *packet, int flags, TkBoxParam *box)
{
    u64 *p = (u64 *)packet;
    int x0 = box->x;
    int x1 = (x0 + box->w) * 16;
    int h = box->h;
    int yy = box->y;
    u32 edgeLeft = box->edgeLeft;
    u32 fillLeft = box->fillLeft;
    u32 edgeRight = box->edgeRight;
    s16 *curve = box->curve;
    u32 fillRight = box->fillRight;
    int y1;
    int i;
    int y0;
    s16 *ap;
    u64 *last;

    yy *= 16;
    yy += 0x7300;
    ap = curve;
    y1 = yy + (h - 1) * 16;
    x1 += 0x6FF0;
    x0 *= 16;
    x0 += 0x7000;

    p = draw_box(p, x0, yy, x1 + 16, y1 + 16, fillLeft, fillRight);
    y0 = yy;

    if (flags & CURVED_BOX_RIGHT) {
        for (i = 0; i < h; i++, ap++, yy += 16) {
            p = draw_hline(p, x1, yy, *ap + 16, fillRight, fillRight);
        }
        yy = y0;
        ap = curve;
        p = draw_strip_r(p, x1, yy, h, (u16 *)curve, edgeRight, -7);
        p = draw_strip_r(p, x1, yy, h, (u16 *)curve, edgeRight, 0);
        p = draw_strip_r(p, x1, yy, h, (u16 *)curve, edgeRight, 7);
    }

    if (flags & CURVED_BOX_LEFT) {
        for (i = 0; i < h; i++, ap++, yy += 16) {
            p = draw_hline(p, x0, yy, -*ap - 16, fillLeft, fillLeft);
        }
        p = draw_strip_l(p, x0, y0, h, (u16 *)curve, edgeLeft, -7);
        p = draw_strip_l(p, x0, y0, h, (u16 *)curve, edgeLeft, 0);
        p = draw_strip_l(p, x0, y0, h, (u16 *)curve, edgeLeft, 7);
    }

    yy = y0;
    p = draw_hline(p, x0, yy, (x1 - x0) + 16, edgeLeft, edgeRight);
    last = p;
    p = draw_hline(p, x0, y1, (x1 - x0) + 16, edgeLeft, edgeRight);
    *last |= 0x8000;
    return (GsAdPacket *)p;
}
u64 *MenuDraw_Line(u64 *p, int x, int y, int w, u32 color0, u32 color1)
{
    int right;

    x = x * 16 + 0x7000;
    right = x + w * 16;
    y = y * 16 + 0x7300;
    p[0] = 0x6400000000008001;
    p[1] = 0xF51510;
    p[2] = 0x1C9;
    p[3] = color0;
    p[4] = x | ((long)y << 16);
    p[5] = color1;
    p[6] = right | ((long)y << 16);
    p[7] = 0;
    return p + 8;
}

void *TkMenuGetBuildDateStringA(void) {
    return g_TkMenuBuildDateStringA;
}

void TkMenuSetScreenX2Flag(int flag) {
    g_TkMenuScreenX2Flag = flag;
}

int TkMn2GetMenuMode(void) {
    return g_TkMenuMainMode;
}

int TkMenuGetDrawShadeRatio(void) {
    return g_TkMenuDrawShadeRatio;
}

void TkMenuDrawShadeRatioDiff(int ratio) {
    g_TkMenuDrawShadeRatio = ratio;
}

int TkMenuSetDrawShadeRatioStep(int step) {
    g_TkMenuDrawShadeRatioStep = step;
    NO_RESULT;
}

SaTaskGroup *MenuMain_GetTask(void) {
    return g_TkMenuMainSaTask;
}

int TkMenuMainSetIgnoreJoinFlag(int flag) {
    g_TkMenuMainIgnoreJoinFlag = flag;
    NO_RESULT;
}

int TkMenuMainGetIgnoreJoinFlag(void) {
    return g_TkMenuMainIgnoreJoinFlag;
}

void TkMenuFullDaiji(void) {
    int i;

    for (i = 0; i < TkMenuImportantListMax(); i++) {
        TkMsImportantSet(i + 0xA000);
    }
}
