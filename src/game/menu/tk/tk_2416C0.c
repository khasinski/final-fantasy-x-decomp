/* tu_268 0x2416c0-0x242040: low; ~Tk (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"

float acosf(float a);

void Math_SemicircleTable(s16 *arr, int n, int scale)
{
    int i;
    s16 *base = arr;

    for (i = 0; i < n; i++, arr++) {
        float x = ((float)i * 2.0f - ((float)n - 1.0f)) / ((float)n - 1.0f);
        if (x > 1.0f) {
            x = 1.0f;
        }
        if (x < -1.0f) {
            x = -1.0f;
        }
        *arr = (s16)(sinf(acosf(x)) * (float)scale * 16.0f);
    }
    base[0] = 0;
    base[n - 1] = 0;
}

typedef struct TkBoxParam {
    u32 c0;
    u32 c1;
    u32 c2;
    u32 c3;
    int x;
    int y;
    int w;
    int h;
    s16 *arr;
} TkBoxParam;

static inline u64 *draw_hline(u64 *p, int x, int y, int w, u32 c0, u32 c1)
{
    int x1 = x + w;
    p[0] = 0x6400000000000001ULL;
    p[1] = 0xF51510ULL;
    p[2] = 0x1C9;
    p[3] = c0;
    p[4] = x | ((long)y << 16);
    p[5] = c1;
    p[6] = x1 | ((long)y << 16);
    p[7] = 0;
    return p + 8;
}

static inline u64 *draw_strip_r(u64 *p, int x, int y, int h, u16 *arr, u32 col, int ofs)
{
    u64 *q;
    int i;

    p[0] = 0x2400000000000001ULL;
    p[1] = 0x10;
    p[2] = 0x1CA;
    p[3] = col;
    p[4] = 0x1400000000008000ULL | h;
    p[5] = 5;
    q = p + 6;
    for (i = 0; i < h; arr++, y += 16, i++) {
        *q++ = (x + *arr + ofs) | ((long)y << 16);
    }
    if (h & 1) {
        *q++ = 0;
    }
    return q;
}

static inline u64 *draw_strip_l(u64 *p, int x, int y, int h, u16 *arr, u32 col, int ofs)
{
    u64 *q;
    int i;

    p[0] = 0x2400000000000001ULL;
    p[1] = 0x10;
    p[2] = 0x1CA;
    p[3] = col;
    p[4] = 0x1400000000008000ULL | h;
    p[5] = 5;
    q = p + 6;
    for (i = 0; i < h; arr++, y += 16, i++) {
        *q++ = (x - *arr + ofs) | ((long)y << 16);
    }
    if (h & 1) {
        *q++ = 0;
    }
    return q;
}

GsAdPacket *MenuDraw_CurvedBox(GsAdPacket *p_in, int flags, TkBoxParam *s)
{
    u64 *p = (u64 *)p_in;
    u32 c0 = s->c0;
    int new_var;
    int x0 = s->x;
    int x1 = (x0 + s->w) * 16;
    int h = s->h;
    int yy = s->y;
    u32 c3;
    u32 c2;
    s16 *arr;
    u32 c1;
    int y1;
    int i;
    int y0;
    s16 *ap;
    u64 *last;

    yy *= 16;
    yy += 0x7300;
    c3 = s->c3;
    c2 = s->c2;
    arr = s->arr;
    c1 = s->c1;
    ap = arr;
    y1 = yy + (h - 1) * 16;
    x1 += 0x6FF0;
    x0 *= 16;
    c2++;
    c2--;
    x0 += 0x7000;

    p[0] = 0x8400000000000001ULL;
    p[1] = 0xF5515510ULL;
    p[2] = 0x14C;
    p[3] = c3;
    p[4] = x0 | ((long)yy << 16);
    p[5] = x0 | ((long)(y1 + 16) << 16);
    p[6] = c2;
    p[7] = (x1 + 16) | ((long)yy << 16);
    p[8] = (x1 + 16) | ((long)(y1 + 16) << 16);
    new_var = h;
    p[9] = 0;
    p += 10;
    y0 = yy;

    if (flags & 1) {
        for (i = 0; i < new_var; i++, ap++, yy += 16) {
            p = draw_hline(p, x1, yy, *ap + 16, c2, c2);
        }
        yy = y0;
        ap = arr;
        p = draw_strip_r(p, x1, yy, new_var, (u16 *)arr, c0, -7);
        p = draw_strip_r(p, x1, yy, new_var, (u16 *)arr, c0, 0);
        p = draw_strip_r(p, x1, yy, new_var, (u16 *)arr, c0, 7);
    }

    if (flags & 2) {
        for (i = 0; i < h; i++, ap++, yy += 16) {
            p = draw_hline(p, x0, yy, -*ap - 16, c3, c3);
        }
        p = draw_strip_l(p, x0, y0, new_var, (u16 *)arr, c1, -7);
        p = draw_strip_l(p, x0, y0, new_var, (u16 *)arr, c1, 0);
        p = draw_strip_l(p, x0, y0, new_var, (u16 *)arr, c1, 7);
    }

    yy = y0;
    p = draw_hline(p, x0, yy, (x1 - x0) + 16, c1, c0);
    last = p;
    p = draw_hline(p, x0, y1, (x1 - x0) + 16, c1, c0);
    *last |= 0x8000;
    return (GsAdPacket *)p;
}

u64 *MenuDraw_Line(u64 *p, int x, int y, int w, u32 c0, u32 c1)
{
    int x1;

    x = x * 16 + 0x7000;
    x1 = x + w * 16;
    y = y * 16 + 0x7300;
    p[0] = 0x6400000000008001;
    p[1] = 0xF51510;
    p[2] = 0x1C9;
    p[3] = c0;
    p[4] = x | ((long)y << 16);
    p[5] = c1;
    p[6] = x1 | ((long)y << 16);
    p[7] = 0;
    return p + 8;
}

void *TkMenuGetBuildDateStringA(void) {
    return g_TkMenuBuildDateStringA;
}

void TkMenuSetScreenX2Flag(int v) {
    g_TkMenuScreenX2Flag = v;
}

int TkMn2GetMenuMode(void) {
    return g_TkMenuMainMode;
}

int TkMenuGetDrawShadeRatio(void) {
    return g_TkMenuDrawShadeRatio;
}

void TkMenuDrawShadeRatioDiff(int v) {
    g_TkMenuDrawShadeRatio = v;
}

int TkMenuSetDrawShadeRatioStep(int v) {
    g_TkMenuDrawShadeRatioStep = v;
    NO_RESULT;
}

SaTaskGroup *MenuMain_GetTask(void) {
    return g_TkMenuMainSaTask;
}

int TkMenuMainSetIgnoreJoinFlag(int v) {
    g_TkMenuMainIgnoreJoinFlag = v;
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
