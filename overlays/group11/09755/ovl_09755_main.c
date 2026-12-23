#include "particle_step.h"
#include "p8_particle_setup.h"
/* EE Battle-Effect Overlay: group 0x11, file 09755
 * .text: 0x01B00630..0x01B00D88 (13 functions: GS tex-transfer + ppp part + tt_scene main + matrix norm).
 */
#include "particle_runtime.h"
#include "ffx/op_timed.h"

#include "ovl_resident.h"
extern u8 g_pppWorldMatrix[];
extern u8 g_pppCameraMatrix[];
extern u8 g_pppWorldViewMatrix[];
extern u8 g_pppScreenMatrix[];
extern u8 g_pppWorldScreenMatrix[];
extern int g_pppUpdatePaused;
extern void *g_pppPacketPtr;

extern T6_PrOps D_01B00040[];
extern int D_01B003B0;
extern u8 D_01B003B8[];
extern int D_01B003D0;
extern int D_01B003D4;
extern int D_01B003D8;
extern u8 *D_01B003DC;
extern u8 *D_01B003E0;
extern u8 *D_01B003E4;
extern u8 *D_01B003E8;
extern u8 *D_01B003EC;
extern u8 *D_01B003F0;
extern void *D_01B003F4;
extern int D_01B003F8;
extern int D_01B003FC;
extern HeapCfg *D_01B00404;
extern HeapMgr D_01B00408;
extern int D_01B004C0;
extern float D_01B004D0[16];
extern int D_01B00518;
extern u8 D_01B01510[];
extern u8 D_01B016D0[];
extern u8 D_01B01870[];
extern u8 D_01BB9DC0[];

extern void mtx_make_scale_uniform(float *, float);
extern void timed_effect_ring_init_quiet(void *, void *, int);
extern void timed_effect_ring_update(void *);
extern int timed_effect_ring_end_quiet(void *);

extern void op_oef2_tex_clut_cue_trans(int);
extern int TkGetControlerHist(int, int, int);
extern int sceGsSetDefLoadImage(void *, short, short, short, short, short, short, short);
extern int sceGsSetDefStoreImage(void *, short, short, short, short, short, short, short);
extern int sceGsExecLoadImage(void *, void *);
extern int sceGsExecStoreImage(void *, void *);
extern void FlushCache(int);

void vram_swap_draw_cb(void *arg0, void *arg1)
{
    sceGsSetDefStoreImage(D_01B01510, 0x2E00, 4, 0, 0, 0, 0x100, 0x100);
    FlushCache(0);
    sceGsExecStoreImage(D_01B01510, D_01B003E4);
    sceGsSetDefStoreImage(D_01B01510 + 0x70, 0x3200, 4, 0, 0, 0, 0x100, 0x100);
    FlushCache(0);
    sceGsExecStoreImage(D_01B01510 + 0x70, D_01B003E8);
    op_oef2_tex_clut_cue_multi(D_01B003F4, 0, 0x3E8, 0x2000);
    op_oef2_tex_clut_cue_trans(0x2000);
    op_oef2_tex_clut_ovl_trans(0x2000);
    op_oef2_tex_clut_ovl_clear(0x2000);
    op_zbuf_fill(0);
    g_pppPacketPtr = D_01B003E0;
    timed_effect_ring_update(&D_01B00518);
    sceGsSetDefLoadImage(D_01B016D0, 0x2E00, 4, 0, 0, 0, 0x100, 0x100);
    FlushCache(0);
    sceGsExecLoadImage(D_01B016D0, D_01B003E4);
    sceGsSetDefLoadImage(D_01B016D0 + 0x60, 0x3200, 4, 0, 0, 0, 0x100, 0x100);
    FlushCache(0);
    sceGsExecLoadImage(D_01B016D0 + 0x60, D_01B003E8);
}

int billboard_event_part0_start(Slot80 *o)
{
    g_PppCurrentHeapMgr = &D_01B00408;
    _pppStartPart(o, 0x1000, PARTICLE_PART(D_01B00404->parts, 0), 1);
    o->pose.position.x = -16.0f;
    o->pose.position.y = -13.0f;
    o->pose.position.z = 259.0f;
    o->pose.position.w = 1.0f;
    o->pose.angles[0] = 0;
    o->pose.angles[1] = 0;
    o->pose.angles[2] = 0;
    o->pose.angles[3] = 1;
    o->pose.scale[0] = 0.091646f;
    o->pose.scale[1] = 0.091646f;
    o->pose.scale[2] = 0.091646f;
    o->pose.scale[3] = 1.0f;
    return 1;
}

int billboard_event_part0_update(Slot80 *o)
{
    float m0[16];
    float m1[16];
    float m2[16];
    float m3[16];
    float v[4];

    MsCopyCameraMatrix(m0);
    sceVu0InversMatrix(m1, m0);
    sceVu0CopyMatrix(D_01B004D0, m1);
    sceVu0ApplyMatrix(v, m1, &o->pose.position.x);
    sceVu0CopyVector(&D_01B004D0[12], v);
    mtx_make_scale_uniform(m3, o->pose.scale[0]);
    sceVu0MulMatrix(D_01B004D0, D_01B004D0, m3);
    sceVu0CopyMatrix(g_pppWorldMatrix, D_01B004D0);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    if (D_01B00518 >= 0x321) {
        g_pppUpdatePaused = 1;
    }
    g_PppCurrentHeapMgr = &D_01B00408;
    if (_pppRunPart(o, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &D_01B00408;
        _pppAllFreePObject(o);
        g_PppCurrentHeapMgr = &D_01B00408;
        _pppStartPart(o, 0x1000, PARTICLE_PART(D_01B00404->parts, 0), 1);
    }
    return 1;
}

int billboard_event_part0_end(Slot80 *o)
{
    g_PppCurrentHeapMgr = &D_01B00408;
    _pppAllFreePObject(o);
    return 1;
}

int billboard_event_init(int arg)
{
    HeapCfg *c;

    D_01B003F8 = arg;
    D_01B003DC = D_01BB9DC0;
    D_01B003E0 = D_01B003DC + 0x80000;
    D_01B003E4 = D_01B003E0 + 0x80000;
    D_01B003E8 = D_01B003E4 + 0x40000;
    D_01B003EC = D_01B003E8 + 0x40000;
    D_01B003F0 = D_01B003EC + 0x40000;
    D_01B003F4 = D_01B01870;
    op_oef2_set2(D_01B003F4);
    D_01B00404 = P8ParticleConfig(D_01B003F4, 0);
    _pppInitData(D_01B00404, D_01B00040);
    pppInitEnv(&D_01B00408, D_01B00404, D_01B003DC, 0x80000);
    c = D_01B00404;
    BindParticleResources(&D_01B00408, c);
    timed_effect_ring_init_quiet(&D_01B00518, D_01B003B8, 1);
    return 1;
}

int func_01B00B28(void)
{
    return 1;
}

int func_01B00B30(void)
{
    return 1;
}

#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 D_01B003D0
#define SHARED_S2 D_01B003D4
#define SHARED_S3 D_01B003F8
#define SHARED_S4 D_01B003D8
#include "shared/func_01B01A08_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

int billboard_event_update(void)
{
    if (D_01B003D8 == 0) {
        return 0;
    }
    {
        u8 *base = (u8 *)0x01B00000;
        *(volatile int *)(base + 0x510) = TkGetControlerHist(0, 0, 0);
    }
    g_PppCurrentHeapMgr = &D_01B00408;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = D_01B003E0;
    if (AtelGetEffectFlag(0) != 0) {
        if (D_01B003B0 == 0) {
            D_01B003FC = op_func_before_wot_set(vram_swap_draw_cb, 0, 0, 0);
            op_wot_triger(1);
            D_01B003B0++;
        }
    }
    if (AtelGetEffectFlag(1) != 0) {
        op_func_before_wot_free(D_01B003FC);
        op_wot_triger(0);
        timed_effect_ring_end_quiet(&D_01B00518);
        MsEffectTerminate(D_01B003F8);
        return 1;
    }
    D_01B004C0++;
    return 1;
}

int func_01B00D10(void)
{
    return 1;
}

int func_01B00D18(void)
{
    return 1;
}

void mtx_normalize_3x3(float *m)
{
    sceVu0Normalize(m, m);
    sceVu0Normalize(m + 4, m + 4);
    sceVu0Normalize(m + 8, m + 8);
}

void chr_get_elem_mtx_normalized(void *a, int b, float *m)
{
    Ch_ElemGetMatrix(a, b, m);
    mtx_normalize_3x3(m);
}
