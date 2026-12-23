#include "ffx/particle_step.h"
/* Overlay 09528: particle scene and timed callback helpers. */
#include "ffx/oef2.h"
#include "timed_effect.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern int D_01B0048C;
extern int D_01B00490;
extern int D_01B00494;
extern u8 *D_01B00498;
extern u8 *D_01B0049C;
extern int D_01B004A0;
extern Oef2Hdr *D_01B004A4;
extern HeapCfg *D_01B004A8;
extern HeapMgr D_01B004B0;
extern void *D_01B005E0;
extern char D_01B01410[];
void *AtelGetCharHandleFromBindPC2(int);
extern int D_01B005E4;
extern TtRing D_01B005E8;
extern TtEnt D_01B00450[];
extern T6_PrOps D_01B00040[];
extern u8 D_01B01490[];
extern u8 D_01B11610[];
extern char D_01B01400[];

extern u8 g_pppWorldMatrix[];
extern u8 g_pppCameraMatrix[];
extern u8 g_pppWorldViewMatrix[];
extern u8 g_pppScreenMatrix[];
extern u8 g_pppWorldScreenMatrix[];
extern void *g_pppPacketPtr;

int func_01B01020(char *fmt, ...);
void func_01B01050(char *fmt, ...);
int func_01B01078(char *fmt, ...);
void func_01B010B8(int a, int b);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);
int timed_effect_ring_update(TtRing *r);
int timed_effect_ring_end_quiet(TtRing *r);

extern int D_01B00488;
extern float D_01B00480;
extern float D_01B00484;
extern float D_01B00700[4];
extern char D_01B01390[], D_01B013A8[], D_01B013B8[], D_01B013D0[], D_01B013E8[], D_01B01418[], D_01B01428[], D_01B01438[];
void Sg_PLightAllocate(int);
void Sg_PLightDefine(int idx, float x, float y, float z, float w, int a, int b, int c, int d);
void Ch_ElemGetPos(void *, int, void *, void *);
int Sg_FilterAdd(int,int,int,int);

int func_01B00718(void)
{
    return 1;
}

void salvage_light_part0_start(Slot80 *p)
{
    func_01B01020(D_01B01390, D_01B005E4);
    g_PppCurrentHeapMgr = &D_01B004B0;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B004A8->parts, 0), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.237697f;
    p->pose.scale[1] = 0.237697f;
    p->pose.scale[2] = 0.237697f;
    p->pose.scale[3] = 1.0f;
    Sg_PLightAllocate(1);
    Sg_PLightDefine(0, 0.0f, 0.0f, 0.0f, 1000.0f, 0xFF, 0, 0, 0);
    Ch_PLightSetEnable(D_01B005E0, 4);
}

int salvage_light_part0_update(Slot80 *p)
{
    if (D_01B005E8.frame < 0x9C) {
        float pos[4];
        pos[0] = 0.0f;
        pos[1] = 0.0f;
        pos[2] = 1500.0f;
        pos[3] = 1.0f;
        Ch_ElemGetPos(D_01B005E0, 0x5D, pos, &p->pose.position.x);
        Sg_PLightDefine(0, p->pose.position.x, p->pose.position.y, p->pose.position.z, D_01B00484, 0xDC, 0xC8, 0xA0, 2);
        D_01B00484 += 2.0f / 7.0f;
        if (D_01B00484 > 10.0f) {
            D_01B00484 = 10.0f;
        }
        func_01B01020(D_01B013A8, (double)D_01B00484);
    } else {
        p->pose.position.y -= D_01B00480;
        D_01B00480 -= 0.3f;
        sceVu0CopyVector(D_01B00700, &p->pose.position.x);
    }
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B004B0;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &D_01B004B0;
        _pppAllFreePObject(p);
        g_PppCurrentHeapMgr = &D_01B004B0;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B004A8->parts, 0), 1);
    }
    return 1;
}

int salvage_light_part0_end(Slot80 *p)
{
    func_01B01020(D_01B013B8, D_01B005E4);
    Sg_PLightDispose();
    g_PppCurrentHeapMgr = &D_01B004B0;
    _pppAllFreePObject(p);
    return 1;
}

int salvage_light_part1_start(Slot80 *p)
{
    func_01B01020(D_01B013D0, D_01B005E4);
    g_PppCurrentHeapMgr = &D_01B004B0;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B004A8->parts, 1), 1);
    sceVu0CopyVector(&p->pose.position.x, D_01B00700);
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 1.3193949460983276f;
    p->pose.scale[1] = 1.3193949460983276f;
    p->pose.scale[2] = 1.3193949460983276f;
    p->pose.scale[3] = 1.0f;
}

int salvage_light_part1_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B004B0;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &D_01B004B0;
        _pppAllFreePObject(p);
        g_PppCurrentHeapMgr = &D_01B004B0;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B004A8->parts, 1), 1);
    }
    Sg_FilterAdd(160, 150, 139, D_01B00488);
    D_01B00488 -= 6;
    if (D_01B00488 < 0) { D_01B00488 = 0; }
    return 1;
}

int salvage_light_part1_end(Slot80 *p)
{
    func_01B01020(D_01B013E8, D_01B005E4);
    Sg_PLightDispose();
    g_PppCurrentHeapMgr = &D_01B004B0;
    _pppAllFreePObject(p);
    return 1;
}

int salvage_light_init(int a)
{
    u8 *base;
    HeapCfg *c;

    func_01B01020(D_01B01400);
    base = D_01B11610;
    D_01B00498 = base;
    D_01B0049C = base + 0x80000;
    D_01B004A0 = a;
    D_01B004A4 = (Oef2Hdr *)D_01B01490;
    op_oef2_set2(D_01B004A4);
    op_oef2_tex_clut_cue_multi(D_01B004A4, 0, 1000, 0x2000);
    D_01B004A8 = op_oef2_a_get(D_01B004A4, 8, 0);
    _pppInitData(D_01B004A8, D_01B00040);
    pppInitEnv(&D_01B004B0, D_01B004A8, D_01B00498, 0x80000);
    c = D_01B004A8;
    BindParticleResources(&D_01B004B0, c);
    timed_effect_ring_init(&D_01B005E8, D_01B00450, 2);
    D_01B005E0 = AtelGetCharHandleFromBindPC2(5);
    if (D_01B005E0 == 0) {
        func_01B01050(D_01B01410);
    }
    return 1;
}

int func_01B00D68(void)
{
    return 1;
}

int func_01B00D70(void)
{
    return 1;
}

#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 D_01B0048C
#define SHARED_S2 D_01B00490
#define SHARED_S3 D_01B004A0
#define SHARED_S4 D_01B00494
#include "shared/func_01B010A0_09299.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

int salvage_light_update(void)
{
    if (D_01B00494 == 0) { return 0; }
    g_PppCurrentHeapMgr = &D_01B004B0;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = D_01B0049C;
    if (AtelGetEffectFlag(0) != 0) {
        func_01B010B8(0x20, 0x1A);
        func_01B01078(D_01B01418, D_01B005E8.frame);
        timed_effect_ring_update(&D_01B005E8);
    }
    if (AtelGetEffectFlag(1) != 0) {
        func_01B010B8(0x20, 0x1A);
        func_01B01078(D_01B01428, D_01B005E8.frame + 1);
    }
    if (AtelGetEffectFlag(2) != 0) {
        timed_effect_ring_end_quiet(&D_01B005E8);
        func_01B01020(D_01B01438, D_01B005E4);
        MsEffectTerminate(D_01B004A0);
        return 1;
    }
    D_01B005E4++;
    return 1;
}
