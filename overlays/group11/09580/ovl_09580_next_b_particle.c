#include "ffx/particle_step.h"
/* Battle-effect overlay 09580: byte-exact C helpers and callbacks. */
#include "ffx/oef2.h"
#include "timed_effect.h"
#include "particle_runtime.h"
#include "ffx/chr_shade.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
extern T6_PrOps D_01B00040[];
extern TtEnt D_01B004F0[];
extern u8 *D_01B005A4;
extern u8 *D_01B005A8;
extern int D_01B005AC;
extern void *D_01B005B0;
extern HeapMgr D_01B005B8;
extern HeapCfg *D_01B005E4;
extern void *D_01B008F0;
extern int D_01B008F4;
extern TtRing D_01B008F8;
extern float D_01B00A08;
extern char D_01B018F8[];
extern char D_01B01910[];
extern char D_01B01928[];
extern char D_01B01940[];
extern char D_01B01958[];
extern char D_01B01968[];
extern u8 D_01B019E0[];
extern u8 D_01B2EF90[];


struct Chr;
void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
void *AtelGetCharHandleFromBindPC2(int);

int func_01B01570(char *fmt, ...);
void func_01B015A0(char *fmt, ...);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);

int func_01B00A18(void)
{
    return 1;
}

void home_pyrefly_mini_init(Slot80 *p)
{
    int r;
    float s;
    func_01B01570(D_01B018F8, D_01B008F4);
    g_PppCurrentHeapMgr = &D_01B005B8;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B005E4->parts, 1), 1);
    r = func_002EFD78() % 0xB8;
    Ch_ElemGetPos(D_01B008F0, r, 0, (struct Vec4 *)&p->pose.position.x);
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    s = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 0.039f + 0.091f;
    p->pose.scale[0] = s;
    p->pose.scale[1] = s;
    p->pose.scale[2] = s;
    p->pose.scale[3] = 1.0f;
}

int home_pyrefly_mini_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B005B8;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int home_pyrefly_mini_close(Slot80 *p)
{
    func_01B01570(D_01B01910, D_01B008F4);
    g_PppCurrentHeapMgr = &D_01B005B8;
    _pppAllFreePObject(p);
    return 1;
}

int home_pyrefly_fade_init(void)
{
    D_01B00A08 = 0.0f;
    return 1;
}

int home_pyrefly_fade_update(void)
{
    D_01B00A08 += 1.0f / 120.0f;
    if (D_01B00A08 >= 1.0f) {
        D_01B00A08 = 1.0f;
    }
    Ch_SetTransparent(D_01B008F0, D_01B00A08, 0);
    return 1;
}

void home_pyrefly_spinball_init(Slot80 *p)
{
    func_01B01570(D_01B01928, D_01B008F4);
    g_PppCurrentHeapMgr = &D_01B005B8;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B005E4->parts, 0), 1);
    p->pose.position.x = -105.355476f;
    p->pose.position.y = -24.529911f;
    p->pose.position.z = 90.249176f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.15f;
    p->pose.scale[1] = 0.15f;
    p->pose.scale[2] = 0.15f;
    p->pose.scale[3] = 1.0f;
    Ch_DrawSetSituation(D_01B008F0, 1);
}

int home_pyrefly_spinball_update(Slot80 *p)
{
    Ch_DrawMainSituation(1);
    op_zbuf_fill(0);
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B005B8;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int home_pyrefly_spinball_close(Slot80 *p)
{
    func_01B01570(D_01B01940, D_01B008F4);
    Ch_DrawSetSituation(D_01B008F0, 0);
    g_PppCurrentHeapMgr = &D_01B005B8;
    _pppAllFreePObject(p);
    return 1;
}

int home_pyrefly_effect_init(int a0)
{
    func_01B01570(D_01B01958);
    D_01B005A4 = D_01B2EF90;
    D_01B005A8 = D_01B005A4 + 0x100000;
    D_01B005AC = a0;
    D_01B005B0 = D_01B019E0;
    op_oef2_set2(D_01B019E0);
    op_oef2_tex_clut_cue_multi(D_01B005B0, 0, 0x3E8, 0x2000);
    D_01B005E4 = op_oef2_a_get(D_01B005B0, 8, 0);
    _pppInitData(D_01B005E4, D_01B00040);
    pppInitEnv(&D_01B005B8, D_01B005E4, D_01B005A4, 0x100000);
    BindParticleResources(&D_01B005B8, D_01B005E4);
    timed_effect_ring_init(&D_01B008F8, D_01B004F0, 7);
    D_01B008F0 = AtelGetCharHandleFromBindPC2(0x14);
    if (D_01B008F0 == 0) {
        func_01B015A0(D_01B01968);
    }
    Ch_SetTransparent(D_01B008F0, 0.0f, 0);
    return 1;
}
