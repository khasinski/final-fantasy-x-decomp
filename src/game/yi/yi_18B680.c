/* tu_137 0x18b680-0x18d0f8: low; unk_18B680 (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/yi_snd_req.h"
#include "ffx/field_particle.h"
#include "ffx/yi_image.h"

/* DEBT(TYPE): Map mode 4 passes promoted doubles to an integer entry.
 * Hue reaches mtc1 as a word and blend is spilled with sw/lw. The other
 * two registers pass through intact to 64-bit stores in op_hsv_to_rgba. */
void op_map_hsv(void *, const void *, int, double, double, double, double);
void yiPalette_TransformAll(Sys597F00 *sys);
int yiColor_TransformMulAdd(u32 *dst, u32 *src, const float *mul, const float *add, int n);

void yiPalette_Update(void *arg)
{
    Sys597F00 *ctx = arg;

    switch (ctx->paletteMode) {
    case 4: {
        /* DEBT(ORDER): form the upper address once and use signed load displacements. */
        enum { paletteOffset = offsetof(Sys597F00, palette), page = paletteOffset & ~0x7FFF };
        u8 *base = (u8 *)ctx + page;
#define HSV_PARAMS ((YiPaletteTransform *)(base + (paletteOffset - page)))->hsv
        u8 *dst = (u8 *)ctx + offsetof(Sys597F00, output[0].colors);
        u8 *src = (u8 *)ctx + offsetof(Sys597F00, source[0].colors);
        s32 i = YI_PALETTE_COUNT - 1;

        do {
            i--;
            op_map_hsv(dst, src, YI_PALETTE_COLORS,
                HSV_PARAMS[0], HSV_PARAMS[1], HSV_PARAMS[2], HSV_PARAMS[3]);
            src += sizeof(YiPaletteRow);
            dst += sizeof(YiPaletteRow);
        } while (i >= 0);
#undef HSV_PARAMS
        break;
    }
    case 8:
        yiPalette_TransformAll(ctx);
        break;
    }
}

void yiPalette_ApplyMulAddAll(Sys597F00 *sys, const float *mul, const float *add)
{
    s32 i;
    u8 *row = (u8 *)sys + offsetof(Sys597F00, source[0].colors);

    for (i = 0; i < YI_PALETTE_COUNT; i++) {
        yiColor_TransformMulAdd((u32 *)row, (u32 *)row, mul, add, YI_PALETTE_COLORS);
        row += sizeof(YiPaletteRow);
    }
}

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

void yiPalette_AddBlueBias(Sys597F00 *p)
{
    u8 unused[0x1000];
    float a[4];
    float b[4];
    u8 *q;
    int i;

    func_002EF0D0(a, 0, 0x10);
    q = (u8 *)p + offsetof(Sys597F00, source[0].colors);
    i = YI_PALETTE_COUNT - 1;
    a[0] = 1.0f;
    func_002EF0D0(b, 0, 0x10);
    {
        register volatile int *reg __asm__("$2") = (volatile int *)0x10000000; /* DEBT(REG): issue the timer reset via v0. */
        __asm__("" : "+r"(reg)); /* DEBT(ORDER): load the timer address before setting the blue bias. */
        b[2] = 64.0f;
        *reg = 0;
    }
    do {
        yiColor_TransformMulAdd((u32 *)q, (u32 *)q, a, b, YI_PALETTE_COLORS);
        q += sizeof(YiPaletteRow);
        i--;
    } while (i >= 0);
    *(volatile int *)0x10000000; /* volatile: EE T0_COUNT (HW MMIO) */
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
        __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                         "vitof12.xyz $vf4, $vf4\n"
                         "vmaxy.x  $vf8, $vf4, $vf4y\n"
                         "vminiy.x $vf9, $vf4, $vf4y\n"
                         "vmaxz.x  $vf8, $vf8, $vf4z\n"
                         "vminiz.x $vf9, $vf9, $vf4z\n"
                         "vadd.x   $vf16, $vf8, $vf9\n"
                         "vmuly.x  $vf16, $vf16, $vf1y\n"
                         "sqc2     $vf16, 0(%1)\n"
                         "vsub.x   $vf11, $vf8, $vf9\n"
                         "vadd.x   $vf12, $vf8, $vf9\n"
                         "vdiv     Q, $vf11x, $vf12x\n"
                         "vmulx.xyz $vf13, $vf4, $vf1x\n"
                         "vaddx.xyz $vf13, $vf13, $vf8x\n"
                         "vwaitq\n"
                         "vaddq.xyzw $vf14, $vf0, Q\n"
                         "sqc2     $vf14, 0(%2)\n"
                         "vdiv     Q, $vf0w, $vf11x\n"
                         "vsubx.x  $vf0, $vf8, $vf4x\n"
                         "vsuby.x  $vf0, $vf8, $vf4y\n"
                         "vnop\n"
                         "vnop\n"
                         "vnop\n"
                         "vnop\n"
                         "cfc2.ni  $8, $vi16\n"
                         "cfc2.ni  $9, $vi16\n"
                         "vmulq.xyz $vf13, $vf13, Q\n"
                         "andi     $8, $8, 0x1\n"
                         "bne      $0, $8, 1f\n"
                         "andi     $9, $9, 0x1\n"
                         "bne      $0, $9, 2f\n"
                         "nop\n"
                         "vsubx.y  $vf15, $vf13, $vf13x\n"
                         "vaddz.y  $vf15, $vf13, $vf0z\n"
                         "vaddy.x  $vf15, $vf0, $vf15y\n"
                         "b        3f\n"
                         "nop\n"
                         "1:\n"
                         "vsuby.z  $vf15, $vf13, $vf13y\n"
                         "vaddz.x  $vf15, $vf0, $vf15z\n"
                         "b        3f\n"
                         "nop\n"
                         "2:\n"
                         "vsubz.x  $vf15, $vf13, $vf13z\n"
                         "vaddz.x  $vf15, $vf13, $vf0z\n"
                         "3:\n"
                         "vmuli.x  $vf15, $vf15, I\n"
                         "sqc2     $vf15, 0(%3)"
                         :
                         : "r"(v), "r"(l), "r"(s), "r"(h)
                         : "$8", "$9", "memory");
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
        __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                         "vitof12.xyz $vf4, $vf4\n"
                         "vmaxy.x  $vf8, $vf4, $vf4y\n"
                         "vminiy.x $vf9, $vf4, $vf4y\n"
                         "vmaxz.x  $vf8, $vf8, $vf4z\n"
                         "vminiz.x $vf9, $vf9, $vf4z\n"
                         "sqc2     $vf8, 0(%1)\n"
                         "vsub.x   $vf10, $vf8, $vf9\n"
                         "vdiv     Q, $vf10x, $vf8x\n"
                         "vwaitq\n"
                         "vaddq.x  $vf11, $vf0, Q\n"
                         "sqc2     $vf11, 0(%2)\n"
                         "vdiv     Q, $vf0w, $vf10x\n"
                         "vsubx.x  $vf0, $vf8, $vf4x\n"
                         "vsuby.x  $vf0, $vf8, $vf4y\n"
                         "vsubz.x  $vf0, $vf8, $vf4z\n"
                         "vnop\n"
                         "vnop\n"
                         "cfc2.ni  $8, $vi17\n"
                         "cfc2.ni  $9, $vi17\n"
                         "cfc2.ni  $10, $vi17\n"
                         "andi     $8, $8, 0x8\n"
                         "andi     $9, $9, 0x8\n"
                         ".set noreorder\n"
                         "bne      $0, $8, 1f\n"
                         "andi     $10, $9, 0x8\n"
                         ".set reorder\n"
                         "bne      $0, $9, 2f\n"
                         "nop\n"
                         "vsuby.x  $vf12, $vf4, $vf4y\n"
                         "vmulq.x  $vf12, $vf12, Q\n"
                         "vaddw.x  $vf12, $vf12, $vf1w\n"
                         "b        3f\n"
                         "nop\n"
                         "1:\n"
                         "vsubz.y  $vf12, $vf4, $vf4z\n"
                         "vaddy.x  $vf12, $vf0, $vf12y\n"
                         "vmulq.x  $vf12, $vf12, Q\n"
                         "b        3f\n"
                         "nop\n"
                         "2:\n"
                         "vsubx.z  $vf12, $vf4, $vf4x\n"
                         "vaddz.x  $vf12, $vf0, $vf12z\n"
                         "vmulq.x  $vf12, $vf12, Q\n"
                         "vaddz.x  $vf12, $vf12, $vf1z\n"
                         "3:\n"
                         "vmulx.x  $vf12, $vf12, $vf1x\n"
                         "sqc2     $vf12, 0(%3)"
                         :
                         : "r"(v), "r"(m), "r"(s), "r"(h), "r"(&f0), "r"(&f1), "r"(&f2)
                         : "$8", "$9", "$10", "memory");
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

int yiColor_TransformMulAdd(u32 *dst_p, u32 *src_p, const float *mul_p, const float *add_p, int n)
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

    func_002EF0D0(v, 0, 0x10);
    v[1] = 255.0f;
    __asm__ volatile("lqc2 $vf4, 0(%0)" : : "r"(&m1) : "memory");
    __asm__ volatile("lqc2 $vf5, 0x10(%0)" : : "r"(&m1) : "memory");
    __asm__ volatile("lqc2 $vf6, 0x20(%0)" : : "r"(&m1) : "memory");
    __asm__ volatile("lqc2 $vf8, 0(%0)" : : "r"(&m2) : "memory");
    __asm__ volatile("lqc2 $vf9, 0x10(%0)" : : "r"(&m2) : "memory");
    __asm__ volatile("lqc2 $vf10, 0x20(%0)" : : "r"(&m2) : "memory");
    __asm__ volatile("lqc2 $vf12, 0(%0)" : : "r"(v) : "memory");
    __asm__ volatile("lqc2 $vf13, 0(%0)" : : "r"(mul_p) : "memory");
    __asm__ volatile("lqc2 $vf14, 0(%0)" : : "r"(add_p) : "memory");
    src = (u32 *)src_p;
    dst = (u32 *)dst_p;
    for (i = 0; i < n; i++) {
        tmp[0] = *src & 0xFF;
        tmp[1] = (*src >> 8) & 0xFF;
        tmp[2] = (*src >> 16) & 0xFF;
        tmp[3] = 0;
        __asm__ volatile("lqc2     $vf16, 0(%0)\n"
                         "vitof0.xyz $vf16, $vf16\n"
                         "vmulax.xyz ACC, $vf4, $vf16x\n"
                         "vmadday.xyz ACC, $vf5, $vf16y\n"
                         "vmaddz.xyz $vf16, $vf6, $vf16z\n"
                         "vmul.xyz $vf16, $vf16, $vf13\n"
                         "vadd.xyz $vf16, $vf16, $vf14\n"
                         "vmulax.xyz ACC, $vf8, $vf16x\n"
                         "vmadday.xyz ACC, $vf9, $vf16y\n"
                         "vmaddz.xyz $vf16, $vf10, $vf16z\n"
                         "vmaxx.xyz $vf16, $vf16, $vf0x\n"
                         "vminiy.xyz $vf16, $vf16, $vf12y\n"
                         "vftoi0.xyzw $vf16, $vf16\n"
                         "sqc2     $vf16, 0(%0)"
                         :
                         : "r"(tmp)
                         : "memory");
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

    func_002EF0D0(v, 0, 0x10);
    v[1] = 255.0f;
    p1 = &m1;
    lut = (float *)0x11004000;
    p2 = &m2;
    for (i = 0; i < 0x100; i++) {
        float f = (float)i;
        *lut = f + (sqrtf(f) - f) * (-gamma);
        lut += 4;
    }
    FlushCache(0);
    SYNC();
    SYNC_P();
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "lqc2     $vf5, 0x10(%0)\n"
                     "lqc2     $vf6, 0x20(%0)\n"
                     "lqc2     $vf8, 0(%1)\n"
                     "lqc2     $vf9, 0x10(%1)\n"
                     "lqc2     $vf10, 0x20(%1)\n"
                     "lqc2     $vf12, 0(%2)"
                     :
                     : "r"(p1), "r"(p2), "r"(v)
                     : "memory");
    src = (u32 *)src_p;
    dst = (u32 *)dst_p;
    for (i = 0; i < n; i++) {
        tmp[0] = *src & 0xFF;
        tmp[1] = (*src >> 8) & 0xFF;
        tmp[2] = (*src >> 16) & 0xFF;
        tmp[3] = 0;
        __asm__ volatile("lqc2     $vf16, 0(%0)\n"
                         "vitof0.xyz $vf16, $vf16\n"
                         "vmulax.xyz ACC, $vf4, $vf16x\n"
                         "vmadday.xyz ACC, $vf5, $vf16y\n"
                         "vmaddz.xyz $vf16, $vf6, $vf16z\n"
                         "vftoi0.x $vf17, $vf16\n"
                         "vmtir    $vi1, $vf17x\n"
                         "vlqi.x   $vf16, ($vi1++)\n"
                         "vmulax.xyz ACC, $vf8, $vf16x\n"
                         "vmadday.xyz ACC, $vf9, $vf16y\n"
                         "vmaddz.xyz $vf16, $vf10, $vf16z\n"
                         "vmaxx.xyz $vf16, $vf16, $vf0x\n"
                         "vminiy.xyz $vf16, $vf16, $vf12y\n"
                         "vftoi0.xyzw $vf16, $vf16\n"
                         "sqc2     $vf16, 0(%0)"
                         :
                         : "r"(tmp)
                         : "memory");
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
        __asm__ volatile("lqc2 $vf12, 0(%0)" : : "r"(cp) : "memory");
    }
    {
        register int cnt __asm__("$2") = n / 4;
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
        __asm__ volatile("lqc2     $vf16, 0(%0)\n"
                         "lqc2     $vf17, 0x10(%0)\n"
                         "lqc2     $vf18, 0x20(%0)\n"
                         "lqc2     $vf19, 0x30(%0)\n"
                         "vitof0.xyz $vf16, $vf16\n"
                         "vitof0.xyz $vf17, $vf17\n"
                         "vitof0.xyz $vf18, $vf18\n"
                         "vitof0.xyz $vf19, $vf19\n"
                         "vsubz.xyz $vf16, $vf16, $vf12z\n"
                         "vsubz.xyz $vf17, $vf17, $vf12z\n"
                         "vsubz.xyz $vf18, $vf18, $vf12z\n"
                         "vsubz.xyz $vf19, $vf19, $vf12z\n"
                         "vmulx.xyz $vf16, $vf16, $vf12x\n"
                         "vmulx.xyz $vf17, $vf17, $vf12x\n"
                         "vmulx.xyz $vf18, $vf18, $vf12x\n"
                         "vmulx.xyz $vf19, $vf19, $vf12x\n"
                         "vaddz.xyz $vf16, $vf16, $vf12z\n"
                         "vaddz.xyz $vf17, $vf17, $vf12z\n"
                         "vaddz.xyz $vf18, $vf18, $vf12z\n"
                         "vaddz.xyz $vf19, $vf19, $vf12z\n"
                         "vmaxx.xyz $vf16, $vf16, $vf0x\n"
                         "vmaxx.xyz $vf17, $vf17, $vf0x\n"
                         "vmaxx.xyz $vf18, $vf18, $vf0x\n"
                         "vmaxx.xyz $vf19, $vf19, $vf0x\n"
                         "vminiy.xyz $vf16, $vf16, $vf12y\n"
                         "vminiy.xyz $vf17, $vf17, $vf12y\n"
                         "vminiy.xyz $vf18, $vf18, $vf12y\n"
                         "vminiy.xyz $vf19, $vf19, $vf12y\n"
                         "vftoi0.xyz $vf16, $vf16\n"
                         "vftoi0.xyz $vf17, $vf17\n"
                         "vftoi0.xyz $vf18, $vf18\n"
                         "vftoi0.xyz $vf19, $vf19\n"
                         "sqc2     $vf16, 0(%0)\n"
                         "sqc2     $vf17, 0x10(%0)\n"
                         "sqc2     $vf18, 0x20(%0)\n"
                         "sqc2     $vf19, 0x30(%0)"
                         :
                         : "r"(tmp)
                         : "memory");
        for (j = 0; j < 4; j++) {
            volatile s32 *q = tmp[j]; /* DEBT(FAKE): keeps the stores in place */
            *dst++ = (q[0] & 0xFF) | ((q[3] << 24) & 0xFF000000) | (((q[2] << 16) & 0xFF0000) | ((q[1] << 8) & 0xFF00));
        }
            } while (++i < limit);
        }
    }
}

void yiPalette_TransformAll(Sys597F00 *sys)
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

    func_002EF0D0(clamp, 0, 0x10);
    clamp[1] = 255.0f;

    mul[0] = sys->palette.mul[0];
    mul[1] = sys->palette.mul[1];
    mul[2] = sys->palette.mul[2];
    add[0] = sys->palette.add[0];
    add[1] = sys->palette.add[1];
    add[2] = sys->palette.add[2];

    __asm__ volatile("lqc2 $vf4, 0x0(%0)" : : "r"(&m1) : "memory");
    __asm__ volatile("lqc2 $vf5, 0x10(%0)" : : "r"(&m1) : "memory");
    __asm__ volatile("lqc2 $vf6, 0x20(%0)" : : "r"(&m1) : "memory");
    __asm__ volatile("lqc2 $vf8, 0x0(%0)" : : "r"(&m2) : "memory");
    __asm__ volatile("lqc2 $vf9, 0x10(%0)" : : "r"(&m2) : "memory");
    __asm__ volatile("lqc2 $vf10, 0x20(%0)" : : "r"(&m2) : "memory");
    __asm__ volatile("lqc2 $vf12, 0x0(%0)" : : "r"(clamp) : "memory");
    __asm__ volatile("lqc2 $vf13, 0x0(%0)" : : "r"(mul) : "memory");
    __asm__ volatile("lqc2 $vf14, 0x0(%0)" : : "r"(add) : "memory");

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
            __asm__ volatile("lqc2     $vf16, 0x0(%0)\n"
                             "lqc2     $vf17, 0x10(%0)\n"
                             "lqc2     $vf18, 0x20(%0)\n"
                             "lqc2     $vf19, 0x30(%0)\n"
                             "vitof0.xyz $vf16, $vf16\n"
                             "vitof0.xyz $vf17, $vf17\n"
                             "vitof0.xyz $vf18, $vf18\n"
                             "vitof0.xyz $vf19, $vf19\n"
                             "vmulax.xyz ACC, $vf4, $vf16x\n"
                             "vmadday.xyz ACC, $vf5, $vf16y\n"
                             "vmaddz.xyz $vf16, $vf6, $vf16z\n"
                             "vmulax.xyz ACC, $vf4, $vf17x\n"
                             "vmadday.xyz ACC, $vf5, $vf17y\n"
                             "vmaddz.xyz $vf17, $vf6, $vf17z\n"
                             "vmulax.xyz ACC, $vf4, $vf18x\n"
                             "vmadday.xyz ACC, $vf5, $vf18y\n"
                             "vmaddz.xyz $vf18, $vf6, $vf18z\n"
                             "vmulax.xyz ACC, $vf4, $vf19x\n"
                             "vmadday.xyz ACC, $vf5, $vf19y\n"
                             "vmaddz.xyz $vf19, $vf6, $vf19z\n"
                             "vmul.xyz $vf16, $vf16, $vf13\n"
                             "vmul.xyz $vf17, $vf17, $vf13\n"
                             "vmul.xyz $vf18, $vf18, $vf13\n"
                             "vmul.xyz $vf19, $vf19, $vf13\n"
                             "vadd.xyz $vf16, $vf16, $vf14\n"
                             "vadd.xyz $vf17, $vf17, $vf14\n"
                             "vadd.xyz $vf18, $vf18, $vf14\n"
                             "vadd.xyz $vf19, $vf19, $vf14\n"
                             "vmulax.xyz ACC, $vf8, $vf16x\n"
                             "vmadday.xyz ACC, $vf9, $vf16y\n"
                             "vmaddz.xyz $vf16, $vf10, $vf16z\n"
                             "vmulax.xyz ACC, $vf8, $vf17x\n"
                             "vmadday.xyz ACC, $vf9, $vf17y\n"
                             "vmaddz.xyz $vf17, $vf10, $vf17z\n"
                             "vmulax.xyz ACC, $vf8, $vf18x\n"
                             "vmadday.xyz ACC, $vf9, $vf18y\n"
                             "vmaddz.xyz $vf18, $vf10, $vf18z\n"
                             "vmulax.xyz ACC, $vf8, $vf19x\n"
                             "vmadday.xyz ACC, $vf9, $vf19y\n"
                             "vmaddz.xyz $vf19, $vf10, $vf19z\n"
                             "vmaxx.xyz $vf16, $vf16, $vf0x\n"
                             "vmaxx.xyz $vf17, $vf17, $vf0x\n"
                             "vmaxx.xyz $vf18, $vf18, $vf0x\n"
                             "vmaxx.xyz $vf19, $vf19, $vf0x\n"
                             "vminiy.xyz $vf16, $vf16, $vf12y\n"
                             "vminiy.xyz $vf17, $vf17, $vf12y\n"
                             "vminiy.xyz $vf18, $vf18, $vf12y\n"
                             "vminiy.xyz $vf19, $vf19, $vf12y\n"
                             "vftoi0.xyz $vf16, $vf16\n"
                             "vftoi0.xyz $vf17, $vf17\n"
                             "vftoi0.xyz $vf18, $vf18\n"
                             "vftoi0.xyz $vf19, $vf19\n"
                             "sqc2     $vf16, 0x0(%0)\n"
                             "sqc2     $vf17, 0x10(%0)\n"
                             "sqc2     $vf18, 0x20(%0)\n"
                             "sqc2     $vf19, 0x30(%0)"
                             :
                             : "r"(buf)
                             : "memory");
            for (k = 0; k < 4; k++) {
                volatile s32 *q = buf[k]; /* DEBT(FAKE): keeps the stores in place */
                *dst++ = (q[0] & 0xFF) | ((q[3] << 24) & 0xFF000000) | (((q[2] << 16) & 0xFF0000) | ((q[1] << 8) & 0xFF00));
            }
        }
    }
}

int yiColor_ScaleContrast(void *dst, void *src, int n, float scale);

int yiPalette_ApplyFadeContrast(Sys597F00 *ctx) /* DEBT(TYPE): declared int with no return so $v0 is live across loop exit (emits bnezl) */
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
        case 0x14:
        case 0x24:
        case 0x2C:
            cnt = 0x10;
            break;
        case 0x13:
        case 0x1B:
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
            case 0x14:
            case 0x24:
            case 0x2C:
                yiClutAlloc_copy16((struct R2Sys460 *)ctx, (struct R2Quad *)buf, ctx->images[i].clutIndex, ctx->images[i].csa);
                break;
            case 0x13:
            case 0x1B:
                yiClutAlloc_copy256((struct R2Sys460 *)ctx, (struct R2Quad *)buf, ctx->images[i].clutIndex);
                break;
            }
        }
    }
}
