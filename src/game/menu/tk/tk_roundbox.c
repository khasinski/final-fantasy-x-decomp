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
#include "ffx/menu_packet.h"
#include "ffx/gs_values.h"
#include "ffx/gs_prim.h"
#include "ffx/menu_screens.h"

enum {
    PRIM_ANTIALIASED = 0x80,
    PRIM_LINE_SMOOTH = GS_PRIM_LINE | GS_PRIM_GOURAUD | GS_PRIM_BLEND | PRIM_ANTIALIASED | GS_PRIM_UV,
    PRIM_LINE_STRIP_SMOOTH = GS_PRIM_LINE_STRIP | GS_PRIM_GOURAUD | GS_PRIM_BLEND | PRIM_ANTIALIASED | GS_PRIM_UV,
    PRIM_QUAD = GS_PRIM_TRIANGLE_STRIP | GS_PRIM_GOURAUD | GS_PRIM_BLEND | GS_PRIM_UV
};

float acosf(float a);

void Math_SemicircleTable(s16 *out, int count, int scale)
{
    int i;
    s16 *first = out;

    for (i = 0; i < count; i++, out++) {
        float cosine = ((float)i * 2.0f - ((float)count - 1.0f)) / ((float)count - 1.0f);
        if (cosine > 1.0f) {
            cosine = 1.0f;
        }
        if (cosine < -1.0f) {
            cosine = -1.0f;
        }
        *out = (s16)(sinf(acosf(cosine)) * (float)scale * 16.0f);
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

static inline u64 *draw_hline(u64 *packet, int x, int y, int w, u32 color0, u32 color1)
{
    int right = x + w;
    packet[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 1, 6);
    packet[1] = MENU_REGS_LINE;
    packet[2] = PRIM_LINE_SMOOTH;
    packet[3] = color0;
    packet[4] = x | ((long)y << 16);
    packet[5] = color1;
    packet[6] = right | ((long)y << 16);
    packet[7] = 0;
    return packet + 8;
}

static inline u64 *draw_strip_r(u64 *packet, int x, int y, int rows, u16 *curve, u32 color, int offset)
{
    u64 *out;
    int i;

    packet[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 1, 2);
    packet[1] = GIF_REGS2(GIF_REG_PRIM, GIF_REG_RGBAQ);
    packet[2] = PRIM_LINE_STRIP_SMOOTH;
    packet[3] = color;
    packet[4] = SCE_GIF_SET_TAG(0, 1, 0, 0, 1, 1) | rows;
    packet[5] = GIF_REG_XYZ2;
    out = packet + 6;
    for (i = 0; i < rows; curve++, y += 16, i++) {
        *out++ = (x + *curve + offset) | ((long)y << 16);
    }
    if (rows & 1) {
        *out++ = 0;
    }
    return out;
}

static inline u64 *draw_strip_l(u64 *packet, int x, int y, int rows, u16 *curve, u32 color, int offset)
{
    u64 *out;
    int i;

    packet[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 1, 2);
    packet[1] = GIF_REGS2(GIF_REG_PRIM, GIF_REG_RGBAQ);
    packet[2] = PRIM_LINE_STRIP_SMOOTH;
    packet[3] = color;
    packet[4] = SCE_GIF_SET_TAG(0, 1, 0, 0, 1, 1) | rows;
    packet[5] = GIF_REG_XYZ2;
    out = packet + 6;
    for (i = 0; i < rows; curve++, y += 16, i++) {
        *out++ = (x - *curve + offset) | ((long)y << 16);
    }
    if (rows & 1) {
        *out++ = 0;
    }
    return out;
}

static inline u64 *draw_box(u64 *packet, int x0, int y0, int x1, int y1, u32 colorLeft, u32 colorRight)
{
    packet[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 1, 8);
    packet[1] = MENU_REGS_BOX;
    packet[2] = PRIM_QUAD;
    packet[3] = colorLeft;
    packet[4] = x0 | ((long)y0 << 16);
    packet[5] = x0 | ((long)y1 << 16);
    packet[6] = colorRight;
    packet[7] = x1 | ((long)y0 << 16);
    packet[8] = x1 | ((long)y1 << 16);
    packet[9] = 0;
    return packet + 10;
}

#define CURVED_BOX_RIGHT 1
#define CURVED_BOX_LEFT 2

GsAdPacket *MenuDraw_CurvedBox(GsAdPacket *packet, int flags, TkBoxParam *box)
{
    u64 *cur = (u64 *)packet;
    int x0 = box->x;
    int x1 = (x0 + box->w) * 16;
    int rows = box->h;
    int lineY = box->y;
    u32 edgeLeft = box->edgeLeft;
    u32 fillLeft = box->fillLeft;
    u32 edgeRight = box->edgeRight;
    s16 *curve = box->curve;
    u32 fillRight = box->fillRight;
    int y1;
    int i;
    int y0;
    s16 *bulge;
    u64 *last;

    lineY *= 16;
    lineY += MENU_ORIGIN_Y * 16;
    bulge = curve;
    y1 = lineY + (rows - 1) * 16;
    x1 += MENU_ORIGIN_X * 16 - 16;
    x0 *= 16;
    x0 += MENU_ORIGIN_X * 16;

    cur = draw_box(cur, x0, lineY, x1 + 16, y1 + 16, fillLeft, fillRight);
    y0 = lineY;

    if (flags & CURVED_BOX_RIGHT) {
        for (i = 0; i < rows; i++, bulge++, lineY += 16) {
            cur = draw_hline(cur, x1, lineY, *bulge + 16, fillRight, fillRight);
        }
        lineY = y0;
        bulge = curve;
        cur = draw_strip_r(cur, x1, lineY, rows, (u16 *)curve, edgeRight, -7);
        cur = draw_strip_r(cur, x1, lineY, rows, (u16 *)curve, edgeRight, 0);
        cur = draw_strip_r(cur, x1, lineY, rows, (u16 *)curve, edgeRight, 7);
    }

    if (flags & CURVED_BOX_LEFT) {
        for (i = 0; i < rows; i++, bulge++, lineY += 16) {
            cur = draw_hline(cur, x0, lineY, -*bulge - 16, fillLeft, fillLeft);
        }
        cur = draw_strip_l(cur, x0, y0, rows, (u16 *)curve, edgeLeft, -7);
        cur = draw_strip_l(cur, x0, y0, rows, (u16 *)curve, edgeLeft, 0);
        cur = draw_strip_l(cur, x0, y0, rows, (u16 *)curve, edgeLeft, 7);
    }

    lineY = y0;
    cur = draw_hline(cur, x0, lineY, (x1 - x0) + 16, edgeLeft, edgeRight);
    last = cur;
    cur = draw_hline(cur, x0, y1, (x1 - x0) + 16, edgeLeft, edgeRight);
    *last |= 0x8000;
    return (GsAdPacket *)cur;
}
u64 *MenuDraw_Line(u64 *packet, int x, int y, int w, u32 color0, u32 color1)
{
    int right;

    x = x * 16 + MENU_ORIGIN_X * 16;
    right = x + w * 16;
    y = y * 16 + MENU_ORIGIN_Y * 16;
    packet[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 6);
    packet[1] = MENU_REGS_LINE;
    packet[2] = PRIM_LINE_SMOOTH;
    packet[3] = color0;
    packet[4] = x | ((long)y << 16);
    packet[5] = color1;
    packet[6] = right | ((long)y << 16);
    packet[7] = 0;
    return packet + 8;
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
