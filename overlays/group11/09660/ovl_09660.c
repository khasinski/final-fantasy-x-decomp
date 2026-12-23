#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09660
 * Load base: 0x01B00000, .text: 0x01B00700..0x01B01364
 *
 * Particle scene shell ("tt_scene"): ppp part start/run/free, a small timed-callback ring
 * (24-byte entries, 8-byte slots) and debug-print stubs.
 */
#include "ffx/oef2.h"
#include "timed_effect.h"
#include "particle_runtime.h"

#include "ovl_vec_helpers.h"
#include "ovl_resident.h"
extern int D_01B00508;
extern int D_01B0050C;
extern int D_01B00510;
extern u8 *D_01B00514;
extern u8 *D_01B00518;
extern int D_01B0051C;
extern Oef2Hdr *D_01B00520;
extern HeapCfg *D_01B00524;
extern HeapMgr D_01B00528;
extern char D_01B01370[];
extern float D_01B013F0[4];
extern void *D_01B005E0;
extern char D_01B013B0[];
void *AtelGetCharHandleFromBindPC2(int);
extern int D_01B005E4;
extern TtRing D_01B005E8;
extern TtEnt D_01B004F0[];
extern T6_PrOps D_01B00040[];
extern u8 D_01B01430[];
extern u8 D_01B7D610[];
extern char D_01B01388[];
extern char D_01B013A0[];
extern char D_01B013B8[];
extern char D_01B013C8[];
extern char D_01B01400[];
extern char D_01B01410[];

extern u8 g_pppWorldMatrix[];
extern u8 g_pppCameraMatrix[];
extern u8 g_pppWorldViewMatrix[];
extern u8 g_pppScreenMatrix[];
extern u8 g_pppWorldScreenMatrix[];
extern void *g_pppPacketPtr;

int func_01B00FE8(char *fmt, ...);
void func_01B01018(char *fmt, ...);
int func_01B01040(char *fmt, ...);
void func_01B01080(int a, int b);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);
int timed_effect_ring_update(TtRing *r);
int timed_effect_ring_end(TtRing *r);

int dome_column_trans_init(Slot80 *p)
{
    func_01B00FE8(D_01B01370, D_01B005E4);
    g_PppCurrentHeapMgr = &D_01B00528;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00524->parts, 0), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 9.999999974752427e-07f;
    p->pose.position.z = 9.799854278564453f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.011300000362098217f;
    p->pose.scale[1] = 0.011300000362098217f;
    p->pose.scale[2] = 0.011300000362098217f;
    p->pose.scale[3] = 1.0f;
}

int dome_column_trans_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00528;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int dome_column_trans_close(Slot80 *p)
{
    func_01B00FE8(D_01B01388, D_01B005E4);
    g_PppCurrentHeapMgr = &D_01B00528;
    _pppAllFreePObject(p);
    return 1;
}

int dome_column_effect_init(int a)
{
    u8 *base;
    HeapCfg *c;

    func_01B00FE8(D_01B013A0);
    base = D_01B7D610;
    D_01B00514 = base;
    D_01B00518 = base + 0x80000;
    D_01B0051C = a;
    D_01B00520 = (Oef2Hdr *)D_01B01430;
    op_oef2_set2(D_01B00520);
    op_oef2_tex_clut_cue_multi(D_01B00520, 0, 1000, 0x2000);
    D_01B00524 = op_oef2_a_get(D_01B00520, 8, 0);
    _pppInitData(D_01B00524, D_01B00040);
    pppInitEnv(&D_01B00528, D_01B00524, D_01B00514, 0x80000);
    c = D_01B00524;
    BindParticleResources(&D_01B00528, c);
    timed_effect_ring_init(&D_01B005E8, D_01B004F0, 1);
    D_01B005E0 = AtelGetCharHandleFromBindPC2(5);
    if (D_01B005E0 == 0) {
        func_01B01018(D_01B013B0);
    }
    return 1;
}

int func_01B009D8(void)
{
    return 1;
}

int func_01B009E0(void)
{
    return 1;
}

#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 D_01B00508
#define SHARED_S2 D_01B0050C
#define SHARED_S3 D_01B0051C
#define SHARED_S4 D_01B00510
#include "shared/func_01B010A0_09299.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

int dome_column_effect_update(void)
{
    int running = 1;

    if (D_01B00510 == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &D_01B00528;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = D_01B00518;
    if (AtelGetEffectFlag(1) != 0) {
        func_01B01080(0x20, 0x1A);
        func_01B01040(D_01B013B8, D_01B005E8.frame);
        running = timed_effect_ring_update(&D_01B005E8);
    }
    if (running == 0) {
        timed_effect_ring_end(&D_01B005E8);
        func_01B00FE8(D_01B013C8, D_01B005E4);
        MsEffectTerminate(D_01B0051C);
        return 1;
    }
    D_01B005E4 = D_01B005E4 + 1;
    return 1;
}

int func_01B00B98(void)
{
    return 1;
}

int func_01B00BA0(void)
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
#define SHARED_S1 D_01B013F0
#include "shared/func_01B01DC8_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN mtx_look_at
#define SHARED_S1 D_01B013F0
#include "shared/func_01B01EC0_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1

float vec3_normalize_len(float *v)
{
    OVL_VEC3_NORMALIZE_LEN_BODY(v);
}

int func_01B00FE8(char *fmt, ...)
{
    return 0;
}

void func_01B01018(char *fmt, ...)
{
}

int func_01B01040(char *fmt, ...)
{
    return 0;
}

void func_01B01070(void)
{
}

void func_01B01078(void)
{
}

void func_01B01080(int a, int b)
{
}

void func_01B01088(void)
{
}

#define SHARED_FN timed_effect_ring_init
#define SHARED_S1 func_01B00FE8
#define SHARED_S2 D_01B01400
#define SHARED_S3 func_01B01018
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
#define SHARED_S1 func_01B00FE8
#define SHARED_S2 D_01B01410
#define SHARED_S3 func_01B01018
#include "shared/func_01B02360_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
