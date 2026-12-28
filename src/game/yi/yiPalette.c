/* tu_137 0x18b680-0x18d0f8: low; unk_18B680 (config/tu_map.tsv) */
/* Color changes of the 72 map palettes. While the palette flag is set, yiRender_draw calls this file in every pass to
 * make changed copies of the palettes: mode 4 shifts them in HSV, mode 8 multiplies and adds in YIQ. Another function
 * changes the original palettes for good, for the opu script command that colors the map. The rest are helpers on VU0
 * or in C (RGB to HSL and HSV, HSV to RGB, gamma, contrast, blue tint) that no running code uses. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/yi_snd_req.h"
#include "ffx/field_particle.h"
#include "ffx/yi_image.h"
#include "ffx/yi_vu0.h"

/* DEBT(TYPE): Map mode 4 passes promoted doubles to an integer entry.
 * Hue reaches mtc1 as a word and blend is spilled with sw/lw. The other
 * two registers pass through intact to 64-bit stores in op_hsv_to_rgba. */
void yiPalette_TransformAll(YiRenderWork *sys);
void yiColor_TransformMulAdd(u32 *dst, u32 *src, const float *mul, const float *add, int n);

#ifdef FFX_TARGET_INTL
/* Mode 16 dispatches to a no-op in the Korean release. */
void op_map_mode16(YiRenderWork *ctx);
#endif

int yiPalette_Update(void *arg)
{
    YiRenderWork *ctx = arg;
    int i;

    switch ((u32)ctx->paletteMode) {
    case 4:
        for (i = 0; i < YI_PALETTE_COUNT; i++) {
            EE_PROTO(void (*)(void *, const void *, int, double, double, double, double), op_map_hsv)(ctx->output[i].colors, ctx->source[i].colors, YI_PALETTE_COLORS,
                ctx->palette.hsv[0], ctx->palette.hsv[1], ctx->palette.hsv[2], ctx->palette.hsv[3]);
        }
        break;
    case 8:
        yiPalette_TransformAll(ctx);
        break;
#ifdef FFX_TARGET_INTL
    case 16:
        op_map_mode16(ctx);
        break;
#endif
    }
    NO_RESULT;
}

#ifndef FFX_MSG_LEGACY
void yiPalette_ApplyMulAddAll(YiRenderWork *sys, const float *mul, const float *add)
{
    s32 i;
    u8 *row = (u8 *)sys + offsetof(YiRenderWork, source[0].colors);

    for (i = 0; i < YI_PALETTE_COUNT; i++) {
        yiColor_TransformMulAdd((u32 *)row, (u32 *)row, mul, add, YI_PALETTE_COLORS);
        row += sizeof(YiPaletteRow);
    }
}
#endif

typedef struct {
    int a[8];
} YiTbl8;

extern YiTbl8 g_YiColorHsvTestColors;
void yiColor_RgbToHsvVu(void *, void *, int);
void yiColor_RgbToHsv(void *, void *, int);
void yiColor_HsvToRgb(void *, void *, int);

void yiColor_TestHsvRoundTrip(void)
{
    YiTbl8 tbl = g_YiColorHsvTestColors;
    u8 buf1[0x80];
    u8 buf2[0x20];
    int i;
    int j;

    yiColor_RgbToHsvVu(buf1, &tbl, 8);
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 4; j++) {
        }
    }
    yiColor_RgbToHsv(buf1, &tbl, 8);
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 4; j++) {
        }
    }
    yiColor_HsvToRgb(buf2, buf1, 8);
    for (i = 0; i < 8; i++) {
    }
}

void yiPalette_AddBlueBias(YiRenderWork *p)
{
    u8 unused[0x1000];
    float mul[4] = { 1.0f, 0.0f, 0.0f, 0.0f };
    float add[4] = { 0.0f, 0.0f, 64.0f, 0.0f };
    int i;

    *(volatile int *)0x10000000 = 0; /* EE T0_COUNT: the function measures its own time */
    for (i = 0; i < YI_PALETTE_COUNT; i++) {
        yiColor_TransformMulAdd(p->source[i].colors, p->source[i].colors, mul, add, YI_PALETTE_COLORS);
    }
    *(volatile int *)0x10000000;
}

extern float g_YiColorHslVuConstVec[4];
extern u64 g_YiColorHslVuConstI;

/* RGBA8 -> (hue, saturation, lightness, alpha) floats, n pixels. */
void yiColor_RgbToHslVu(float *dst, u32 *src, int n)
{
    float v[4];
    float s[4];
    float l[4];
    float h[4];
    int i;

    VU0_LOAD_VF1_I(g_YiColorHslVuConstVec, &g_YiColorHslVuConstI);
    for (i = 0; i < n; i++) {
        u32 w = *src;
        u32 c = w;

        v[0] = (c << 4) & 0xFF0;
        v[1] = (c >> 4) & 0xFF0;
        v[2] = (c >> 12) & 0xFF0;
        YI_RGB_TO_HSL(v, l, s, h);
        dst[0] = h[0];
        dst[1] = s[0];
        dst[2] = l[0];
        /* DEBT(FAKE): redundant re-copy; it makes the compiler keep both w ($v1) and c ($a3) and split the
         * alpha conversion's two shifts between them like the original */
        c = w;
        dst[3] = c >> 24;
        src++;
        dst += 4;
    }
}


extern float g_YiColorHsvVuConstVec[4];
extern u64 g_YiColorHsvVuConstI;

/* RGBA8 -> (hue, saturation, value, alpha) floats, n pixels. */
void yiColor_RgbToHsvVu(void *dst_p, void *src_p, int n)
{
    float *dst;
    u32 *src;
    volatile int v[4]; /* DEBT(FAKE): read by the VU0 block only; volatile keeps the stores */
    float s[4];
    float m[4];
    float h[4];
    int f0;
    int f1;
    int f2;
    int i;

    VU0_LOAD_VF1_I(g_YiColorHsvVuConstVec, &g_YiColorHsvVuConstI);
    dst = (float *)dst_p;
    src = (u32 *)src_p;
    for (i = 0; i < n; i++) {
        u32 c = *src;

        v[0] = (c << 4) & 0xFF0;
        v[1] = (c >> 4) & 0xFF0;
        v[2] = (c >> 12) & 0xFF0;
        YI_RGB_TO_HSV(v, m, s, h, &f0, &f1, &f2);
        dst[0] = h[0];
        dst[1] = s[0];
        dst[2] = m[0];
        dst[3] = c >> 24;
        src++;
        dst += 4;
    }
}


void yiColor_RgbToHsl(void *dst_p, void *src_p, int n)
{
    float *dst = (float *)dst_p;
    u32 *src = (u32 *)src_p;
    int i;

    for (i = 0; i < n; i++, dst += 4) {
        float r = (float)(*src & 0xFF);
        float g = (float)((*src >> 8) & 0xFF);
        float b = (float)((*src >> 16) & 0xFF);
        float min;
        float max;
        float l;
        float s;
        float h;
        float rc;
        float gc;
        float bc;

        r /= 255.0f;
        g /= 255.0f;
        b /= 255.0f;

        if (r < g && r < b) {
            min = r;
        } else if (g < b) {
            min = g;
        } else {
            min = b;
        }
        if (r > g && r > b) {
            max = r;
        } else if (g > b) {
            max = g;
        } else {
            max = b;
        }
        l = (max + min) * 0.5f;
        if (max == min) {
            s = 0.0f;
            h = -1.0f;
        } else {
            s = (max - min) / (max + min);
        }
        rc = (max - r) / (max - min);
        gc = (max - g) / (max - min);
        bc = (max - b) / (max - min);
        if (r == max) {
            h = bc - gc;
        }
        if (g == max) {
            h = (rc + 2.0f) - bc;
        }
        if (b == max) {
            h = (gc + 4.0f) - rc;
        }
        h *= 60.0f;
        if (h < 0.0f) {
            h += 360.0f;
        }
        dst[0] = h;
        dst[1] = s;
        dst[2] = l;
        dst[3] = (float)(*src >> 24);
        src++;
    }
}

void yiColor_RgbToHsv(void *dst_p, void *src_p, int n)
{
    float *dst = (float *)dst_p;
    u32 *src = (u32 *)src_p;
    int i;

    for (i = 0; i < n; i++, src++, dst += 4) {
        float r = (float)(*src & 0xFF);
        float g = (float)((*src >> 8) & 0xFF);
        float b = (float)((*src >> 16) & 0xFF);
        float max;
        float min;
        float delta;
        float h;
        float s;

        r /= 255.0f;
        g /= 255.0f;
        b /= 255.0f;

        if (r < g && r < b) {
            min = r;
        } else if (g < b) {
            min = g;
        } else {
            min = b;
        }
        if (r > g && r > b) {
            max = r;
        } else if (g > b) {
            max = g;
        } else {
            max = b;
        }
        delta = max - min;
        if (max == 0.0f) {
            return;
        }
        s = delta / max;
        if (r == max) {
            h = (g - b) / delta;
        } else if (g == max) {
            h = (b - r) / delta + 2.0f;
        } else {
            h = (r - g) / delta + 4.0f;
        }
        h *= 60.0f;
        if (h < 0.0f) {
            h += 360.0f;
        }
        dst[0] = h;
        dst[1] = s;
        dst[2] = max;
        dst[3] = (float)(*src >> 24);
    }
}

void yiColor_HsvToRgb(void *dst_p, void *src_p, int n)
{
    u32 *dst = (u32 *)dst_p;
    float *src = (float *)src_p;
    int i;

    for (i = 0; i < n; i++, dst++) {
        float h = src[0];
        float s = src[1];
        float v = src[2];
        u32 a = (u32)src[3];
        u32 ri, gi, bi;

        if (s == 0.0f) {
            gi = (u32)v;
            ri = gi;
            bi = gi;
            src += 4;
            *dst = (ri & 0xFF) | ((gi << 8) & 0xFF00) | ((bi << 16) & 0xFF0000) | (a << 24);
        } else {
            int hi;
            float f, p, q, t;
            float r, g, b;

            h /= 60.0f;
            hi = (int)h;
            f = h - (float)hi;
            p = v * (1.0f - s);
            q = v * (1.0f - s * f);
            t = v * (1.0f - s * (1.0f - f));
            switch (hi) {
            case 0:
                r = v;
                g = t;
                b = p;
                break;
            case 1:
                r = q;
                g = v;
                b = p;
                break;
            case 2:
                r = p;
                g = v;
                b = t;
                break;
            case 3:
                r = p;
                g = q;
                b = v;
                break;
            case 4:
                r = t;
                g = p;
                b = v;
                break;
            default:
                r = v;
                g = p;
                b = q;
                break;
            }
            src += 4;
            ri = (u32)(r * 255.0f);
            gi = (u32)(g * 255.0f);
            bi = (u32)(b * 255.0f);
            *dst = (ri & 0xFF) | ((gi << 8) & 0xFF00) | ((bi << 16) & 0xFF0000) | (a << 24);
        }
    }
}

typedef struct {
    float m[3][4];
} __attribute__((aligned(16))) YiMat48;

extern const YiMat48 g_YiColorRgbToYiqMatrix;
extern const YiMat48 g_YiColorYiqToRgbMatrix;
extern const YiMat48 g_YiColorRgbToYiqMatrixTransposed;
extern const YiMat48 g_YiColorYiqToRgbMatrixTransposed;

void yiColor_TransformMulAdd(u32 *dst_p, u32 *src_p, const float *mul_p, const float *add_p, int n)
{
    volatile s32 tmp[4]; /* DEBT(FAKE): stack buffer for the VU0 block */
    u8 pad10[0x10];
    YiMat48 m1 = g_YiColorRgbToYiqMatrix;
    YiMat48 m2 = g_YiColorYiqToRgbMatrix;
    YiMat48 m3 = g_YiColorRgbToYiqMatrixTransposed;
    YiMat48 m4 = g_YiColorYiqToRgbMatrixTransposed;
    float v[4];
    u32 *dst;
    volatile u32 *src; /* DEBT(FAKE): keeps the loads in place */
    int i;

    memset(v, 0, 0x10);
    v[1] = 255.0f;
    YI_COLOR_LOAD_MUL_ADD(&m1, &m2, v, mul_p, add_p);
    src = (u32 *)src_p;
    dst = (u32 *)dst_p;
    for (i = 0; i < n; i++) {
        tmp[0] = *src & 0xFF;
        tmp[1] = (*src >> 8) & 0xFF;
        tmp[2] = (*src >> 16) & 0xFF;
        tmp[3] = 0;
        YI_COLOR_MUL_ADD(tmp);
        *dst = (tmp[0] & 0xFF) | (*src & 0xFF000000) | (((tmp[2] << 16) & 0xFF0000) | ((tmp[1] << 8) & 0xFF00));
        src++;
        dst++;
    }
}

float sqrtf(float x);

void yiColor_TransformGamma(void *dst_p, void *src_p, int n, float gamma)
{
    volatile s32 tmp[4]; /* DEBT(FAKE): stack buffer for the VU0 block */
    u8 pad10[0x10];
    YiMat48 m1 = g_YiColorRgbToYiqMatrix;
    YiMat48 m2 = g_YiColorYiqToRgbMatrix;
    YiMat48 m3 = g_YiColorRgbToYiqMatrixTransposed;
    YiMat48 m4 = g_YiColorYiqToRgbMatrixTransposed;
    float v[4];
    u32 *dst;
    volatile u32 *src; /* DEBT(FAKE): keeps the loads in place */
    int i;
    float *lut;

    YiMat48 *p1;
    YiMat48 *p2;

    memset(v, 0, 0x10);
    v[1] = 255.0f;
    p1 = &m1;
    lut = (float *)VU0_DATA_MEM;
    p2 = &m2;
    for (i = 0; i < 0x100; i++) {
        float f = (float)i;
        *lut = f + (sqrtf(f) - f) * (-gamma);
        lut += 4;
    }
    FlushCache(0);
    SYNC();
    SYNC_P();
    YI_COLOR_LOAD_MATRICES(p1, p2, v);
    src = (u32 *)src_p;
    dst = (u32 *)dst_p;
    for (i = 0; i < n; i++) {
        tmp[0] = *src & 0xFF;
        tmp[1] = (*src >> 8) & 0xFF;
        tmp[2] = (*src >> 16) & 0xFF;
        tmp[3] = 0;
        YI_COLOR_LUT(tmp);
        *dst = (tmp[0] & 0xFF) | (*src & 0xFF000000) | (((tmp[2] << 16) & 0xFF0000) | ((tmp[1] << 8) & 0xFF00));
        src++;
        dst++;
    }
}

typedef struct {
    u64 a;
    u64 b;
} YiConst16;

extern YiConst16 g_YiColorContrastVuConsts;

int yiColor_ScaleContrast(void *dst_p, void *src_p, int n, float scale)
{
    s32 tmp[4][4];
    u8 pad[0x10];
    YiConst16 c = g_YiColorContrastVuConsts;
    u32 *dst;
    register volatile u32 *src __asm__("$8"); /* DEBT(FAKE): keeps the loads in place */
    int i;
    int j;

    {
        void *cp = &c;
        *(float *)&c = scale;
        VU0_LQC2(12, 0, cp);
    }
    {
        register int cnt __asm__("$2") = n / 4; /* DEBT(REG): 15 without the pin */
        int limit;
        src = (u32 *)src_p;
        dst = (u32 *)dst_p;
        i = 0;
        if (cnt > 0) {
            limit = cnt;
            do {
                for (j = 0; j < 4; j++) {
                    s32 *p = tmp[j];
                    p[0] = *src & 0xFF;
                    p[1] = (*src >> 8) & 0xFF;
                    p[2] = (*src >> 16) & 0xFF;
                    p[3] = *src >> 24;
                    src++;
                }
        YI_COLOR_CONTRAST_X4(tmp);
        for (j = 0; j < 4; j++) {
            volatile s32 *q = tmp[j]; /* DEBT(FAKE): keeps the stores in place */
            *dst++ = (q[0] & 0xFF) | ((q[3] << 24) & 0xFF000000) | (((q[2] << 16) & 0xFF0000) | ((q[1] << 8) & 0xFF00));
        }
            } while (++i < limit);
        }
    }
    NO_RESULT;
}

void yiPalette_TransformAll(YiRenderWork *sys)
{
    s32 buf[4][4];
    u8 pad_sp[0x10];
    volatile float mul[4]; /* DEBT(FAKE): stack buffer for the VU0 block */
    volatile float add[4]; /* DEBT(FAKE): stack buffer for the VU0 block */
    YiMat48 m1 = g_YiColorRgbToYiqMatrix;
    YiMat48 m2 = g_YiColorYiqToRgbMatrix;
    float clamp[4];
    int y;
    int x;
    int k;

    memset(clamp, 0, 0x10);
    clamp[1] = 255.0f;

    mul[0] = sys->palette.mul[0];
    mul[1] = sys->palette.mul[1];
    mul[2] = sys->palette.mul[2];
    add[0] = sys->palette.add[0];
    add[1] = sys->palette.add[1];
    add[2] = sys->palette.add[2];

    YI_COLOR_LOAD_MUL_ADD(&m1, &m2, clamp, mul, add);

    for (y = 0; y < YI_PALETTE_COUNT; y++) {
        volatile u32 *src = sys->source[y].colors; /* DEBT(FAKE): keeps the loads in place */
        u32 *dst = sys->output[y].colors;
        for (x = 0; x < 0x40; x++) {
            volatile s32 *q = buf[0]; /* DEBT(FAKE): keeps the stores in place */
            for (k = 0; k < 4; k++, q += 4) {
                q[0] = *src & 0xFF;
                q[1] = (*src >> 8) & 0xFF;
                q[2] = (*src >> 16) & 0xFF;
                q[3] = *src++ >> 24;
            }
            /* DEBT(REG): boost src priority over k for t0/t1 global-alloc tie */
            YI_COLOR_MUL_ADD_X4(buf);
            for (k = 0; k < 4; k++) {
                volatile s32 *q = buf[k]; /* DEBT(FAKE): keeps the stores in place */
                *dst++ = (q[0] & 0xFF) | ((q[3] << 24) & 0xFF000000) | (((q[2] << 16) & 0xFF0000) | ((q[1] << 8) & 0xFF00));
            }
        }
    }
}

/* int, but it returns nothing: with void the branch at the end of the loop is bne, in the original it is bnel. */
int yiPalette_ApplyFadeContrast(YiRenderWork *ctx)
{
    u8 buf[0x400];
    float a[4];
    int b[4];
    int i;
    int cnt;

    for (i = 0; i < 4; i++) {
        a[i] = 1.0f;
        b[i] = 0;
    }

    for (i = 0; (u32)i < ctx->imageCount; i++) {
        if (ctx->images[i].fadeIndex == 0xFFFFFFFFu) {
            continue;
        }
        if (ctx->ent[ctx->images[i].fadeIndex].fadeScale == 1.0f) {
            continue;
        }
        switch (ctx->images[i].psm) {
        case SCE_GS_PSMT4:
        case SCE_GS_PSMT4HL:
        case SCE_GS_PSMT4HH:
            cnt = 0x10;
            break;
        case SCE_GS_PSMT8:
        case SCE_GS_PSMT8H:
            cnt = 0x100;
            break;
        default:
            cnt = 0;
            break;
        }
        if (cnt > 0) {
            a[0] = ctx->ent[ctx->images[i].fadeIndex].fadeScale;
            yiColor_ScaleContrast(buf, ctx->images[i].clutData, cnt, a[0]);
            switch (ctx->images[i].psm) {
            case SCE_GS_PSMT4:
            case SCE_GS_PSMT4HL:
            case SCE_GS_PSMT4HH:
                yiClutAlloc_copy16(ctx, (struct R2Quad *)buf, ctx->images[i].clutIndex, ctx->images[i].csa);
                break;
            case SCE_GS_PSMT8:
            case SCE_GS_PSMT8H:
                yiClutAlloc_copy256(ctx, (struct R2Quad *)buf, ctx->images[i].clutIndex);
                break;
            }
        }
    }
    NO_RESULT;
}

#ifndef FFX_PARTIAL_EE
/* VU0_LOAD_VF1_I loads VF1 as four floats, then reads a doubleword
 * whose low word supplies the VU0 immediate register (60.0f). */
float g_YiColorHslVuConstVec[4] PAL_DATA("yi_hsl_vf1") = { -1.0f, 0.5f, 2.0f, 4.0f };
u64 g_YiColorHslVuConstI PAL_DATA("yi_hsl_i") = 0x42700000;
float g_YiColorHsvVuConstVec[4] PAL_DATA("yi_hsv_vf1") = { 60.0f, 0.5f, 2.0f, 4.0f };
u64 g_YiColorHsvVuConstI PAL_DATA("yi_hsv_i") = 0x42700000;
#endif
