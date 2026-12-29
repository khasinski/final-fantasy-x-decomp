/* tu_006 0x106440-0x106dc8: medium; ~Sg (config/tu_map.tsv) */
/* The main light of the scene: three directional lights and one ambient color, kept as a direction matrix and a color
 * matrix for VU0. Event scripts set them through atel_cmd_light.c, and atel_light.c saves and restores them. For each
 * character drawn, Sg_LightSetChr replaces the lights named in the character's mask with its own light values, which
 * Ch_PLightCalc in ch_draw_light.c computes from the point lights. */
#include "common.h"
#include "../chr/ch_func_check.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

Vec4 *Sg_LightGetColorMatrixPtr(void)
{
    return &g_SgLightColorMatrix[0].vec;
}

Vec4 *Sg_LightGetNormalMatrixPtr(void)
{
    return &g_SgLightDirMatrix[0].vec;
}

Vec4 *Sg_GetLightColorMatrix(void)
{
    return &g_SgLightColorMatrix[0].vec;
}

Vec4 *Sg_GetLightDirMatrix(void)
{
    return &g_SgLightDirMatrix[0].vec;
}

ChrVector *Sg_GetLightPos(s32 unused, ChrVector *dst)
{
    if (dst != 0) {
        *dst = g_SgLightDir0;
    }
    return &g_SgLightDir0;
}

void Sg_InitLight(void)
{
    sceVu0LightColorMatrix(&g_SgLightColorMatrix[0].vec, &g_SgLightColor0, &g_SgLightColor1, &g_SgLightColor2, &g_SgLightAmbientColor);
    sceVu0NormalLightMatrix(g_SgLightDirMatrix[0].f, &g_SgLightDir0, &g_SgLightDir1, &g_SgLightDir2);
}

void Sg_LightSetDir(int i, void *v)
{
    ChrVector *in = (ChrVector *)v;

    switch (i) {
    case 0:
        g_SgLightDir0 = *in;
        break;
    case 1:
        g_SgLightDir1 = *in;
        break;
    case 2:
        g_SgLightDir2 = *in;
        break;
    }
    sceVu0NormalLightMatrix(g_SgLightDirMatrix[0].f, &g_SgLightDir0, &g_SgLightDir1, &g_SgLightDir2);
}

void Sg_LightGetDir(int i, void *v)
{
    switch (i) {
    case 0:
        *(ChrVector *)v = g_SgLightDir0;
        break;
    case 1:
        *(ChrVector *)v = g_SgLightDir1;
        break;
    case 2:
        *(ChrVector *)v = g_SgLightDir2;
        break;
    }
}

void Sg_LightSetColor(int i, void *v)
{
    ChrVector unused[4];
    ChrVector *in = (ChrVector *)v;

    switch (i) {
    case 0:
        g_SgLightColor0 = *in;
        break;
    case 1:
        g_SgLightColor1 = *in;
        break;
    case 2:
        g_SgLightColor2 = *in;
        break;
    case 3:
        g_SgLightAmbientColor = *in;
        break;
    }
    sceVu0LightColorMatrix(&g_SgLightColorMatrix[0].vec, &g_SgLightColor0, &g_SgLightColor1, &g_SgLightColor2, &g_SgLightAmbientColor);
}

void Sg_LightGetColor(int i, void *v)
{
    ChrVector *out = (ChrVector *)v;
    switch (i) {
    case 0: *out = g_SgLightColor0; break;
    case 1: *out = g_SgLightColor1; break;
    case 2: *out = g_SgLightColor2; break;
    case 3: *out = g_SgLightAmbientColor; break;
    }
}

void Sg_LightSetColorRGB(s32 a, float x, float y, float z)
{
    float v[4];

    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = 0;
    Sg_LightSetColor(a, v);
}

void Sg_LightSetDirXYZ(s32 a, float x, float y, float z)
{
    float v[4];

    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = 0;
    Sg_LightSetDir(a, v);
}

void Sg_LightSetDirXYZ2(s32 a, float x, float y, float z)
{
    float v[4];

    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = 0;
    Sg_LightSetDir(a, v);
}

/* The light fields of Chr, with vectors that can be copied whole. */
typedef struct {
    u8 pad0[0x194];
    s8 pointLightEnable; /* bit per light, bit 3 the ambient colour */
    u8 pad195[0x1EB];
    ChrVector lightColors[4];
    ChrVector lightDirections[3];
} ChrLightView;

void Sg_LightSetChr(ChrLightView *p)
{
    ChrVector v0;
    ChrVector v1;
    ChrVector v2;
    ChrVector v3;
    int f = p->pointLightEnable;

    sceVu0NormalLightMatrix(
        g_SgLightDirMatrix[0].f,
        (v0 = (f & 1) ? p->lightDirections[0] : g_SgLightDir0, &v0),
        (v1 = (f & 2) ? p->lightDirections[1] : g_SgLightDir1, &v1),
        (v2 = (f & 4) ? p->lightDirections[2] : g_SgLightDir2, &v2)
    );
    sceVu0LightColorMatrix(
        &g_SgLightColorMatrix[0].vec,
        (v0 = (f & 1) ? p->lightColors[0] : g_SgLightColor0, &v0),
        (v1 = (f & 2) ? p->lightColors[1] : g_SgLightColor1, &v1),
        (v2 = (f & 4) ? p->lightColors[2] : g_SgLightColor2, &v2),
        (v3 = (f & 8) ? p->lightColors[3] : g_SgLightAmbientColor, &v3)
    );
}

void func_20271A0(s32, s32, s32, s32, s32, s32);

static inline float sg_106440_deg2rad(float deg)
{
    float rad = deg * 3.141592f / 180.0f;
    CH_RETURN_IF_INVALID_ANGLE(rad);
    while (rad > 3.141592f) {
        rad -= 3.141592f * 2.0f;
    }
    while (rad < -3.141592f) {
        rad += 3.141592f * 2.0f;
    }
    return rad;
}

void Light_Set(s32 idx, s32 r, s32 g, s32 b, s32 a, s32 e)
{
    float v[4];
    float fa;
    float fe;

    v[0] = (float)r / 255.0f;
    v[1] = (float)g / 255.0f;
    v[2] = (float)b / 255.0f;
    Sg_LightSetColor(idx, v);
    fe = (float)e;
    fa = (float)a;
    v[1] = sinf(sg_106440_deg2rad(fe));
    v[0] = sinf(sg_106440_deg2rad(fa)) * cosf(sg_106440_deg2rad(fe));
    v[2] = cosf(sg_106440_deg2rad(fa)) * cosf(sg_106440_deg2rad(fe));
    Sg_LightSetDir(idx, v);
#if defined(FFX_TARGET_OPM) && VU0_ASM
    /* DEBT(REG): keep the azimuth live through the last lighting call. */
    __asm__("" : : "r"(a));
#endif
    if (ffx_debugmode != 0) {
        func_20271A0(idx, r, g, b, a, e);
    }
}

#ifndef FFX_PARTIAL_EE
/* Sg_InitLight builds the normal and color matrices from these vectors. */
ChrVector g_SgLightDir0 PAL_DATA("sg_light_dir0") = { 1.0f, 1.0f, 0.0f, 0.0f };
ChrVector g_SgLightDir1 PAL_DATA("sg_light_dir1") = { -1.0f, 1.0f, 0.0f, 0.0f };
ChrVector g_SgLightDir2 PAL_DATA("sg_light_dir2") = { 0 };
ChrVector g_SgLightColor0 PAL_DATA("sg_light_color0") = { 1.0f, 1.0f, 1.0f, 1.0f };
ChrVector g_SgLightColor1 PAL_DATA("sg_light_color1") = { 1.0f, 1.0f, 1.0f, 1.0f };
ChrVector g_SgLightColor2 PAL_DATA("sg_light_color2") = { 0.0f, 0.0f, 0.0f, 1.0f };
ChrVector g_SgLightAmbientColor PAL_DATA("sg_light_ambient") = { 0.2f, 0.2f, 0.2f, 1.0f };
V2Vec4 g_SgLightColorMatrix[4] PAL_DATA("sg_light_color_matrix") = { 0 };
#endif
