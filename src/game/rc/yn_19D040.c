/* tu_163 0x19d040-0x19d3c0: low; ~Yn (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/rc_bg_ext.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"

sptr Yn_PSimGetHandle_Inner(int a)
{
    YnSeaWork *obj = rcbgFpGetWork(a + 0x5B, 6, 2);

    return obj->w00;
}

int func_0019D068(void)
{
    return 1;
}

sptr Yn_PSimGetHandle(int a)
{
    return Yn_PSimGetHandle_Inner(a);
}

void Yn_PSimSetPos(void *p, int a, float *v)
{
    if (p != 0 && a < 2) {
        rcbgPSimSetPos(p, a, v);
    }
}

void func_0019D0B0(void) {
}

void func_0019D0B8(void) {
}

YnSeaWork *Yn_SeaGetWork(void)
{
    return rcbgFpGetWork(0x5A, 6, 2);
}

void Yn_SeaSetAng(float *a)
{
    YnSeaWork *obj;

    obj = Yn_SeaGetWork();
    if (obj != 0) {
        sceVu0CopyVectorXYZ(obj->angles, a);
    }
}

float *Yn_SeaGetAng(void)
{
    YnSeaWork *obj;

    obj = Yn_SeaGetWork();
    if (obj != 0) {
        return obj->angles;
    }
    return 0;
}

void Yn_SeaSetPos(float *a)
{
    YnSeaWork *obj;

    obj = Yn_SeaGetWork();
    if (obj != 0) {
        sceVu0CopyVectorXYZ(obj->position, a);
    }
}

float *Yn_SeaGetPos(void)
{
    YnSeaWork *obj;

    obj = Yn_SeaGetWork();
    if (obj != 0) {
        return obj->position;
    }
    return 0;
}

void Yn_SeaSetMatrix(void *a)
{
    sceVu0CopyMatrix(&g_YnSeaMatrix, a);
}

void Yn_SeaResetMatrix(void)
{
    sceVu0UnitMatrix(&g_YnSeaMatrix);
}

struct W3Whole *Yn_SeaGetMatrix(void)
{
    return &g_YnSeaMatrix;
}

void Yn_SeaSetUvSpd(float x, float y)
{
    YnSeaWork *obj;

    obj = Yn_SeaGetWork();
    if (obj != 0) {
        obj->f60 = x;
        obj->f64 = y;
        obj->enableE4 = 1;
    }
}

float *Yn_SeaGetUvSpd(void)
{
    YnSeaWork *obj;

    obj = Yn_SeaGetWork();
    if (obj != 0) {
        return &obj->f60;
    }
    return 0;
}

void func_0019D258(void)
{
    YnSeaWork *obj;

    obj = Yn_SeaGetWork();
    if (obj != 0) {
        obj->flagsE3 &= ~4;
    }
}

void func_0019D288(void)
{
    YnSeaWork *obj;

    obj = Yn_SeaGetWork();
    if (obj != 0) {
        obj->flagsE3 |= 4;
    }
}

void func_0019D2B8(void)
{
}

void func_0019D2C0(void)
{
}

void func_0019D2C8(void)
{
}

void func_0019D2D0(void)
{
}

void Yn_FPm173Start(int a, int b, int c, int unused)
{
    void *p;

    p = Yn_SceneGetObject(0x20008, 0);
    if (p != 0) {
        rcbgFPm173Start(p, a, b, c);
    }
}

void Yn_FPm173End(void)
{
    void *p;

    p = Yn_SceneGetObject(0x20008, 0);
    if (p != 0) {
        rcbgFPm173End(p);
    }
}

void Yn_BattleBegin(void)
{
    if (g_pMainWork != 0) {
        rcbgGuideBattleBegin(g_pMainWork->guide);
    }
}

void Yn_Dummy(void)
{
    if (g_pMainWork != 0) {
        rcbgGuideBattleEnd(g_pMainWork->guide);
    }
}
