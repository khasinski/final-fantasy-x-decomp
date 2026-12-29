/* tu_011 0x10d6d0-0x10de98: medium; ~Sg (config/tu_map.tsv) */
/* The list of point lights: each has a position, a color, a radius and a falloff. Event scripts (atel_cmd_light.c) and
 * particle effects (pppField.c, pppFpLight.c) allocate the list and set the lights. Ch_PLightCalc adds up, for
 * one character, the lights that reach it into four color and direction pairs; ch_draw.c calls it, and
 * Sg_LightSetChr in sg_light.c uses the result when the character is drawn. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/atel_actor_table.h"

void Sg_PLightResetList(void)
{
    g_SgPLightList = 0;
    g_SgPLightCount = 0;
}

void Sg_PLightFreeAll(void)
{
    user_free(g_SgPLightList, MEM_OWNER_SUGI);
    g_SgPLightList = 0;
    g_SgPLightCount = 0;
    Ch_MemMoveSetTrigger();
}

void Sg_PLightDispose(void)
{
    Sg_PLightFreeAll();
}

extern char g_SgPLightSrcFileName[];

void Sg_PLightAllocate(s32 n)
{
    s32 i;

    Sg_PLightDispose();
    g_SgPLightList = user_malloc(n * sizeof(SgPointLight), MEM_OWNER_SUGI, g_SgPLightSrcFileName, 0x56F);
    g_SgPLightCount = n;
    for (i = 0; i < n; i++) {
        g_SgPLightList[i].enabled = 0;
        g_SgPLightList[i].positionW = 1.0f;
        g_SgPLightList[i].colorW = 1.0f;
    }
}

void Sg_PLightSetPos(s32 idx, s32 mask, float x, float y, float z)
{
    SgPointLight *e = &g_SgPLightList[idx];

    if (g_SgPLightCount >= idx) {
        if (mask & 1) {
            e->x = x;
        }
        if (mask & 2) {
            e->y = y;
        }
        if (mask & 4) {
            e->z = z;
        }
    }
}

void Sg_PLightSetColor(s32 idx, s32 r, s32 g, s32 b)
{
    SgPointLight *e = &g_SgPLightList[idx];

    if (g_SgPLightCount >= idx) {
        e->color[0] = r / 255.0f;
        e->color[1] = g / 255.0f;
        e->color[2] = b / 255.0f;
    }
}

void Sg_PLightGetPos(s32 idx, float *x, float *y, float *z)
{
    SgPointLight *e = &g_SgPLightList[idx];

    if (g_SgPLightCount >= idx) {
        if (x) {
            *x = e->x;
        }
        if (y) {
            *y = e->y;
        }
        if (z) {
            *z = e->z;
        }
    }
}

void Sg_PLightGetColor(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3) {
    SgPointLight *temp_10;

    temp_10 = &g_SgPLightList[arg0];
    if (g_SgPLightCount >= arg0) {
        if (arg1 != 0) {
            *arg1 = (s32) (temp_10->color[0] * 255.0f);
        }
        if (arg2 != 0) {
            *arg2 = (s32) (temp_10->color[1] * 255.0f);
        }
        if (arg3 != 0) {
            *arg3 = (s32) (temp_10->color[2] * 255.0f);
        }
    }
}

void Sg_PLightSetEnable(s32 idx, s32 flag) {
    if (g_SgPLightCount >= idx) {
        g_SgPLightList[idx].enabled = flag;
    }
}

s32 Sg_PLightGetEnable(s32 idx)
{
    if (g_SgPLightCount < idx) {
        return 0;
    }
    return g_SgPLightList[idx].enabled;
}

void Sg_PLightSetRadius(s32 idx, float v)
{
    if (g_SgPLightCount >= idx) {
        g_SgPLightList[idx].radius = v;
    }
}

float Sg_PLightGetRadius(s32 idx)
{
    if (g_SgPLightCount < idx) {
        return 0.0f;
    }
    return g_SgPLightList[idx].radius;
}

void Sg_PLightSetAttenuation(s32 idx, float v)
{
    if (g_SgPLightCount >= idx) {
        g_SgPLightList[idx].attenuation = v;
    }
}

float Sg_PLightGetAttenuation(s32 idx)
{
    if (g_SgPLightCount < idx) {
        return 0.0f;
    }
    return g_SgPLightList[idx].attenuation;
}

void Sg_PLightSetLight(s32 idx, s32 v)
{
    if (g_SgPLightCount >= idx) {
        g_SgPLightList[idx].light = v;
    }
}

s32 Sg_PLightGetLight(s32 idx)
{
    if (g_SgPLightCount < idx) {
        return 0;
    }
    return g_SgPLightList[idx].light;
}

void Sg_PLightDefine(s32 idx, float x, float y, float z, float w, s32 a, s32 b, s32 c, s32 d)
{
    if (g_SgPLightCount >= idx)
    {
        Sg_PLightSetPos(idx, 7, x, y, z);
        Sg_PLightSetColor(idx, a, b, c);
        Sg_PLightSetRadius(idx, w);
        Sg_PLightSetLight(idx, d);
        Sg_PLightSetAttenuation(idx, 2.0f);
        Sg_PLightSetEnable(idx, 1);
    }
}

void Ch_PLightSetEnable(Chr *chr, int v)
{
    chr->pointLightEnable = v;
}

s8 Ch_PLightGetEnable(Chr *chr)
{
    return chr->pointLightEnable;
}

void Ch_PLightSetEnableMask(Chr *chr, s32 val, s32 mask)
{
    chr->pointLightEnable = ((u8)chr->pointLightEnable & ~mask) | val;
}

float sqrtf(float);
double pow(double, double);

#ifdef FFX_TARGET_OPM
void Sg_DbSphere(float *v, float r);
void Sg_DbNull(float *v, float r);
void Sg_DbColor8(s32 color);
void Sg_DbVertex(float *v);
#endif

void Ch_PLightCalc(Chr *chr)
{
    SgPointLight *pl = g_SgPLightList;
    Chr *row = chr;
    s32 i;

    for (i = 0; i < 4; i++, row = (Chr *)((u8 *)row + sizeof(chr->lightColors[0]))) {
        row->lightColors[0][0] = row->lightColors[0][1] = row->lightColors[0][2] = 0.0f;
        row->lightColors[0][3] = 1.0f;
        row->lightDirections[0][0] = row->lightDirections[0][1] = row->lightDirections[0][2] = 0.0f;
        row->lightDirections[0][3] = 1.0f;
    }
    for (i = 0; i < g_SgPLightCount; i++, pl++) {
        if (pl->enabled != 0) {
            float v[4];
            float d;
            float att;
            s32 idx;
            float *c;
            float *dr;

            v[0] = chr->v6D0.x - pl->x;
            v[1] = chr->v6D0.y - pl->y;
            v[2] = chr->v6D0.z - pl->z;
            d = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
            att = pl->radius - d;
#ifdef FFX_TARGET_OPM
            /* OPM calls this with an implicit int result. */
            EE_PROTO(int (*)(s32, s32, s32), Sg_DbColor)(
                (s32)(pl->color[0] * 255.0f), (s32)(pl->color[1] * 255.0f), (s32)(pl->color[2] * 255.0f));
            if (g_ChrDrawIcon) {
                Sg_DbSphere(&pl->x, pl->radius);
            }
            if (g_ChrDrawIcon2) {
                Sg_DbNull(&pl->x, pl->radius * 0.1f);
            }
#endif
            if (att < 0.0f) {
                continue;
            }
            if (pl->attenuation != 0.0f) {
                att = (float)(1.0 - pow((double)(1.0f - att / pl->radius), (double)pl->attenuation));
            } else {
                att = 1.0f;
            }
            idx = pl->light;
            c = chr->lightColors[idx];
            dr = chr->lightDirections[idx];
            c[0] += pl->color[0] * att;
            c[1] += pl->color[1] * att;
            c[2] += pl->color[2] * att;
            dr[0] += v[0] * att;
            dr[1] += v[1] * att;
            dr[2] += v[2] * att;
#ifdef FFX_TARGET_OPM
            if (g_ChrDrawIcon) {
                v[0] += pl->x;
                v[1] += pl->y;
                v[2] += pl->z;
                Sg_DbColor8(4);
                Sg_DbLine();
                Sg_DbVertex(&pl->x);
                Sg_DbVertex(v);
            }
#endif
        }
    }
}
