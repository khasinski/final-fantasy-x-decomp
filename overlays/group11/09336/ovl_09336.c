#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09336
 * Load base: 0x01B00000, .text: 0x01B007D8..0x01B01154
 *
 * Particle scene shell ("tt_scene"): ppp part start/run/free, a small timed-callback ring
 * (24-byte entries, 8-byte slots) and debug-print stubs.
 */
#include "ffx/oef2.h"
#include "timed_effect.h"
#include "particle_runtime.h"

#include "ovl_vec_helpers.h"
#include "ovl_resident.h"
extern int D_01B005D0;
extern int D_01B005D4;
extern int D_01B005D8;
extern u8 *D_01B005E8;
extern u8 *D_01B005EC;
extern int D_01B005DC;
extern Oef2Hdr *D_01B005E4;
extern HeapCfg *D_01B005F0;
extern HeapMgr D_01B005F8;
extern Slot80 D_01B00630;
extern float D_01B007C0[4];
extern char D_01B01160[];
void *AtelGetEffectParam(int idx);
void yiGetMatrixDObj(void *, void *);
extern int D_01B005E0;
extern TtRing D_01B006B0;
extern TtEnt D_01B005B8[];
extern T6_PrOps D_01B00040[];
extern u8 D_01B011F0[];
extern u8 D_01B233F0[];
extern char D_01B01170[];
extern char D_01B01188[];
extern char D_01B01198[];
extern char D_01B011A8[];
extern char D_01B011C0[];
extern char D_01B011D0[];

extern u8 g_pppWorldMatrix[];
extern u8 g_pppCameraMatrix[];
extern u8 g_pppWorldViewMatrix[];
extern u8 g_pppScreenMatrix[];
extern u8 g_pppWorldScreenMatrix[];
extern void *g_pppPacketPtr;

int func_01B00DF0(char *fmt, ...);
int func_01B00E48(char *fmt, ...);
void func_01B00E88(int a, int b);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);
int timed_effect_ring_update(TtRing *r);
int timed_effect_ring_end_quiet(TtRing *r);

int cage_part0_start(void)
{
    float matrix[16];
    Slot80 *p;
    float one = 1.0f;
    int flag = 1;
    func_01B00DF0(D_01B01160, D_01B005E0);
    g_PppCurrentHeapMgr = &D_01B005F8;
    p = &D_01B00630;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B005F0->parts, 0), 1);
    p->pose.position.x = 0; p->pose.position.y = 0; p->pose.position.z = 0; p->pose.position.w = one;
    p->pose.angles[0] = 0; p->pose.angles[1] = 0; p->pose.angles[2] = 0; p->pose.angles[3] = flag;
    p->pose.scale[0] = 0.25f; p->pose.scale[1] = 0.25f; p->pose.scale[2] = 0.25f; p->pose.scale[3] = one;
    yiGetMatrixDObj(AtelGetEffectParam(0), matrix);
    sceVu0CopyVector(D_01B007C0, matrix + 12);
    D_01B007C0[1] += 20.0f;
    p->pose.position.x = 840.8070068359375f; p->pose.position.y = -330.510986328125f; p->pose.position.z = 2760.027099609375f; p->pose.position.w = one;
    p->pose.angles[0] = 0; p->pose.angles[1] = 0; p->pose.angles[2] = 0; p->pose.angles[3] = flag;
    p->pose.scale[0] = 0.2619990110397339f; p->pose.scale[1] = 0.2619990110397339f; p->pose.scale[2] = 0.2619990110397339f; p->pose.scale[3] = one;
    return 1;
}

int cage_part0_update(void)
{
    float matrix[16];
    pppSetMatrix(&D_01B00630);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B005F8;
    if (_pppRunPart(&D_01B00630, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &D_01B005F8;
        _pppAllFreePObject(&D_01B00630);
        g_PppCurrentHeapMgr = &D_01B005F8;
        _pppStartPart(&D_01B00630, 0x1000, PARTICLE_PART(D_01B005F0->parts, 0), 1);
    }
    return 1;
}

int cage_part0_end(void)
{
    g_PppCurrentHeapMgr = &D_01B005F8;
    _pppAllFreePObject(&D_01B00630);
    func_01B00DF0(D_01B01170, D_01B005E0);
    return 1;
}

int func_01B00A58(void) { return 1; }

int cage_init(int a)
{
    u8 *base;
    HeapCfg *c;

    func_01B00DF0(D_01B01188);
    D_01B005DC = a;
    base = D_01B233F0;
    D_01B005E8 = base;
    D_01B005EC = base + 0x80000;
    D_01B005E4 = (Oef2Hdr *)D_01B011F0;
    op_oef2_set2(D_01B005E4);
    op_oef2_tex_clut_cue_multi(D_01B005E4, 0, 1000, 0x2000);
    D_01B005F0 = op_oef2_a_get(D_01B005E4, 8, 0);
    _pppInitData(D_01B005F0, D_01B00040);
    pppInitEnv(&D_01B005F8, D_01B005F0, D_01B005E8, 0x80000);
    c = D_01B005F0;
    BindParticleResources(&D_01B005F8, c);
    timed_effect_ring_init(&D_01B006B0, D_01B005B8, 1);
    return 1;
}

int func_01B00B70(void)
{
    return 1;
}

int func_01B00B78(void)
{
    return 1;
}

#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 D_01B005D0
#define SHARED_S2 D_01B005D4
#define SHARED_S3 D_01B005DC
#define SHARED_S4 D_01B005D8
#include "shared/func_01B010A0_09299.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

int cage_update(void)
{
    if (D_01B005D8 == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &D_01B005F8;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = D_01B005EC;
    if (AtelGetEffectFlag(0) != 0) {
        func_01B00E88(0x20, 0x1A);
        func_01B00E48(D_01B01198, D_01B006B0.frame);
        timed_effect_ring_update(&D_01B006B0);
    }
    if (AtelGetEffectFlag(1) != 0) {
        func_01B00DF0(D_01B011A8);
        timed_effect_ring_end_quiet(&D_01B006B0);
        MsEffectTerminate(D_01B005DC);
        return 1;
    }
    D_01B005E0 = D_01B005E0 + 1;
    return 1;
}

int func_01B00D20(void)
{
    return 1;
}

int func_01B00D28(void)
{
    return 1;
}

float vec3_normalize_len(float *v)
{
    OVL_VEC3_NORMALIZE_LEN_BODY(v);
}

int func_01B00DF0(char *fmt, ...)
{
    return 0;
}

void func_01B00E20(char *fmt, ...)
{
}

int func_01B00E48(char *fmt, ...)
{
    return 0;
}

void func_01B00E78(void)
{
}

void func_01B00E80(void)
{
}

void func_01B00E88(int a, int b)
{
}

#define SHARED_FN timed_effect_ring_init
#define SHARED_S1 func_01B00DF0
#define SHARED_S2 D_01B011C0
#define SHARED_S3 func_01B00E20
#include "shared/func_01B02158_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

int timed_effect_ring_update(TtRing *r)
{
#include "timed_effect_update.inc"
}

#define SHARED_FN timed_effect_ring_end_quiet
#define SHARED_S1 func_01B00E20
#define SHARED_S2 D_01B011D0
#include "shared/func_01B01098_09336.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
