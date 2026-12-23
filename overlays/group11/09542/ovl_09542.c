#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09542
 * Load base: 0x01B00000, .text: 0x01B008D0..0x01B016B4
 *
 * Particle scene shell ("tt_scene"): ppp part start/run/free, a small timed-callback ring
 * (24-byte entries, 8-byte slots) and debug-print stubs.
 */
#include "ffx/oef2.h"
#include "timed_effect.h"
#include "particle_runtime.h"
#include "ovl_vec_helpers.h"
#include "ovl_resident.h"
extern char D_01B016F0[];
extern char D_01B01708[];

extern int D_01B00660;
extern int D_01B00664;
extern int D_01B00668;
extern u8 *D_01B0066C;
extern u8 *D_01B00670;
extern int D_01B00674;
extern Oef2Hdr *D_01B00678;
extern HeapCfg *D_01B0067C;
extern HeapMgr D_01B00680;
extern char D_01B016C0[];
extern float D_01B01760[4];
extern int D_01B007B0;
extern TtRing D_01B007B8;
extern TtEnt D_01B00630[];
extern T6_PrOps D_01B00040[];
extern u8 D_01B017A0[];
extern u8 D_01B2EB90[];
extern char D_01B016D8[];
extern char D_01B01720[];
extern char D_01B01730[];
extern char D_01B01740[];
extern char D_01B01770[];
extern char D_01B01780[];

extern u8 g_pppWorldMatrix[];
extern u8 g_pppCameraMatrix[];
extern u8 g_pppWorldViewMatrix[];
extern u8 g_pppScreenMatrix[];
extern u8 g_pppWorldScreenMatrix[];
extern void *g_pppPacketPtr;

int func_01B01338(char *fmt, ...);
int func_01B01390(char *fmt, ...);
void func_01B013D0(int a, int b);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);
int timed_effect_ring_update(TtRing *r);
int timed_effect_ring_end(TtRing *r);

int bevelle_fayth_recoil_init(Slot80 *p)
{
    func_01B01338(D_01B016C0, D_01B007B0);
    g_PppCurrentHeapMgr = &D_01B00680;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B0067C->parts, 1), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = -7.999999046325684f;
    p->pose.position.z = -26.20008087158203f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.011297999881207943f;
    p->pose.scale[1] = 0.011297999881207943f;
    p->pose.scale[2] = 0.011297999881207943f;
    p->pose.scale[3] = 1.0f;
}

int bevelle_fayth_recoil_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00680;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int bevelle_fayth_recoil_close(Slot80 *p)
{
    func_01B01338(D_01B016D8, D_01B007B0);
    g_PppCurrentHeapMgr = &D_01B00680;
    _pppAllFreePObject(p);
    return 1;
}

int bevelle_fayth_ripple_init(Slot80 *p)
{
    func_01B01338(D_01B016F0, D_01B007B0);
    g_PppCurrentHeapMgr = &D_01B00680;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B0067C->parts, 0), 1);
    p->pose.position.x = 1.7999980449676514f;
    p->pose.position.y = -7.799980163574219f;
    p->pose.position.z = -24.099462509155273f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.091498002409935f;
    p->pose.scale[1] = 0.091498002409935f;
    p->pose.scale[2] = 0.091498002409935f;
    p->pose.scale[3] = 1.0f;
}

int bevelle_fayth_ripple_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00680;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int bevelle_fayth_ripple_close(Slot80 *p)
{
    func_01B01338(D_01B01708, D_01B007B0);
    g_PppCurrentHeapMgr = &D_01B00680;
    _pppAllFreePObject(p);
    return 1;
}

int bevelle_fayth_effect_init(int a)
{
    u8 *base;
    HeapCfg *c;

    func_01B01338(D_01B01720);
    base = D_01B2EB90;
    D_01B0066C = base;
    D_01B00670 = base + 0x80000;
    D_01B00674 = a;
    D_01B00678 = (Oef2Hdr *)D_01B017A0;
    op_oef2_set2(D_01B00678);
    op_oef2_tex_clut_cue_multi(D_01B00678, 0, 1000, 0x2000);
    D_01B0067C = op_oef2_a_get(D_01B00678, 8, 0);
    _pppInitData(D_01B0067C, D_01B00040);
    pppInitEnv(&D_01B00680, D_01B0067C, D_01B0066C, 0x80000);
    c = D_01B0067C;
    BindParticleResources(&D_01B00680, c);
    timed_effect_ring_init(&D_01B007B8, D_01B00630, 2);
    return 1;
}

int func_01B00D30(void)
{
    return 1;
}

int func_01B00D38(void)
{
    return 1;
}

#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 D_01B00660
#define SHARED_S2 D_01B00664
#define SHARED_S3 D_01B00674
#define SHARED_S4 D_01B00668
#include "shared/func_01B010A0_09299.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

#define SHARED_FN timed_effect_atel_main_update
#define SHARED_S1 D_01B00668
#define SHARED_S2 D_01B00680
#define SHARED_S3 D_01B00670
#define SHARED_S4 func_01B013D0
#define SHARED_S5 func_01B01390
#define SHARED_S6 D_01B01730
#define SHARED_S7 D_01B007B8
#define SHARED_S8 timed_effect_ring_update
#define SHARED_S9 timed_effect_ring_end
#define SHARED_S10 func_01B01338
#define SHARED_S11 D_01B01740
#define SHARED_S12 D_01B007B0
#define SHARED_S13 D_01B00674
#include "shared/func_01B00990_09337.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5
#undef SHARED_S6
#undef SHARED_S7
#undef SHARED_S8
#undef SHARED_S9
#undef SHARED_S10
#undef SHARED_S11
#undef SHARED_S12
#undef SHARED_S13

int func_01B00EE8(void)
{
    return 1;
}

int func_01B00EF0(void)
{
    return 1;
}

#include "../../types/TtVec.h"

void mtx_copy_z_axis(float *dst, float *src)
{
    sceVu0CopyVector(dst, src + 8);
}

void vec3_random_unit(float *v)
{
    OVL_VEC3_RANDOM_UNIT_BODY(v);
}

void mtx_make_scale_uniform(float *m, float scale)
{
    sceVu0UnitMatrix(m);
    m[10] = scale;
    m[5] = scale;
    m[0] = scale;
}

void vec4_swap(float *a, float *b)
{
    float tmp[4];

    sceVu0CopyVector(tmp, a);
    sceVu0CopyVector(a, b);
    sceVu0CopyVector(b, tmp);
}

#define SHARED_FN mtx_look_dir
#define SHARED_S1 D_01B01760
#include "shared/func_01B01DC8_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN mtx_look_at
#define SHARED_S1 D_01B01760
#include "shared/func_01B01EC0_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1

float vec3_normalize_len(float *v)
{
    OVL_VEC3_NORMALIZE_LEN_BODY(v);
}

int func_01B01338(char *fmt, ...)
{
    return 0;
}

void func_01B01368(char *fmt, ...)
{
}

int func_01B01390(char *fmt, ...)
{
    return 0;
}

void func_01B013C0(void)
{
}

void func_01B013C8(void)
{
}

void func_01B013D0(int a, int b)
{
}

void func_01B013D8(void)
{
}

#define SHARED_FN timed_effect_ring_init
#define SHARED_S1 func_01B01338
#define SHARED_S2 D_01B01770
#define SHARED_S3 func_01B01368
#include "shared/func_01B02158_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

int timed_effect_ring_update(TtRing *r)
{
#include "timed_effect_update.inc"
}

#define SHARED_FN timed_effect_ring_end
#define SHARED_S1 func_01B01338
#define SHARED_S2 D_01B01780
#define SHARED_S3 func_01B01368
#include "shared/func_01B02360_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
