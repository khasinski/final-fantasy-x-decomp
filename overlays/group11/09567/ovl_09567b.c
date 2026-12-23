#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09567
 * Load base: 0x01B00000, .text: 0x01B01148..0x01B01D04
 *
 * Particle scene shell ("tt_scene"): ppp part start/run/free, a small timed-callback ring
 * (24-byte entries, 8-byte slots) and debug-print stubs.
 */
#include "ffx/oef2.h"
#include "timed_effect.h"
#include "particle_runtime.h"

#include "ovl_vec_helpers.h"
#include "ovl_resident.h"
extern int D_01B0078C;
extern int D_01B00790;
extern int D_01B00794;
extern u8 *D_01B00798;
extern u8 *D_01B0079C;
extern int D_01B007A0;
extern Oef2Hdr *D_01B007A4;
extern HeapCfg *D_01B007A8;
extern HeapMgr D_01B007B0;
extern void *D_01B00DE4;
extern void *D_01B00DE0;
extern char D_01B01D68[];
extern float D_01B00478[];
extern char D_01B01D28[];
void Sg_PLightDefine(int idx, float x, float y, float z, float w, int a, int b, int c, int d);
extern char D_01B01D58[];
void *AtelGetCharHandleFromBindPC2(int);
extern int D_01B00DE8;
extern TtRing D_01B00DF0;
extern TtEnt D_01B00610[];
extern T6_PrOps D_01B00040[];
extern u8 D_01B01DD0[];
extern u8 D_01B240D0[];
extern char D_01B01D30[];
extern char D_01B01D48[];
extern char D_01B01D78[];
extern char D_01B01D80[];
extern char D_01B01DA0[];
extern char D_01B01DB0[];

extern u8 g_pppWorldMatrix[];
extern u8 g_pppCameraMatrix[];
extern u8 g_pppWorldViewMatrix[];
extern u8 g_pppScreenMatrix[];
extern u8 g_pppWorldScreenMatrix[];
extern void *g_pppPacketPtr;

int func_01B019A0(char *fmt, ...);
void func_01B019D0(char *fmt, ...);
int func_01B019F8(char *fmt, ...);
void func_01B01A38(int a, int b);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);
int timed_effect_ring_update(TtRing *r);
int timed_effect_ring_end_quiet(TtRing *r);

int home_outside_part1_update(Slot80 *p)
{
    float k = 0.1f;
    Sg_PLightDefine(0, 19.899818420410156f, -12.199919700622559f, 49.399810791015625f, (float)(int)(D_01B00478[D_01B00DF0.frame] * k), 200, 128, 128, 0);
    Ch_PLightSetEnable(D_01B00DE0, 1);
    func_01B01A38(32, 27);
    func_01B019F8(D_01B01D28, (int)(D_01B00478[D_01B00DF0.frame] * k));
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B007B0;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &D_01B007B0;
        _pppAllFreePObject(p);
        g_PppCurrentHeapMgr = &D_01B007B0;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B007A8->parts, 1), 1);
    }
    return 1;
}
int home_outside_part1_end(Slot80 *p)
{
    func_01B019A0(D_01B01D30, D_01B00DE8);
    Sg_PLightDispose();
    g_PppCurrentHeapMgr = &D_01B007B0;
    _pppAllFreePObject(p);
    return 1;
}

int home_outside_init(int a)
{
    u8 *base;
    HeapCfg *c;

    func_01B019A0(D_01B01D48);
    base = D_01B240D0;
    D_01B00798 = base;
    D_01B0079C = base + 0x80000;
    D_01B007A0 = a;
    D_01B007A4 = (Oef2Hdr *)D_01B01DD0;
    op_oef2_set2(D_01B007A4);
    op_oef2_tex_clut_cue_multi(D_01B007A4, 0, 1000, 0x2000);
    D_01B007A8 = op_oef2_a_get(D_01B007A4, 8, 0);
    _pppInitData(D_01B007A8, D_01B00040);
    pppInitEnv(&D_01B007B0, D_01B007A8, D_01B00798, 0x80000);
    c = D_01B007A8;
    BindParticleResources(&D_01B007B0, c);
    timed_effect_ring_init(&D_01B00DF0, D_01B00610, 12);
    D_01B00DE4 = AtelGetCharHandleFromBindPC2(20);
    if (D_01B00DE4 == 0) {
        func_01B019D0(D_01B01D58);
    }
    D_01B00DE0 = AtelGetCharHandleFromBindPC2(21);
    if (D_01B00DE0 == 0) {
        func_01B019D0(D_01B01D68);
    }
    return 1;
}

int func_01B01718(void)
{
    return 1;
}

int func_01B01720(void)
{
    return 1;
}

#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 D_01B0078C
#define SHARED_S2 D_01B00790
#define SHARED_S3 D_01B007A0
#define SHARED_S4 D_01B00794
#include "shared/func_01B010A0_09299.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

#define SHARED_FN timed_effect_atel_main_update
#define SHARED_S1 D_01B00794
#define SHARED_S2 D_01B007B0
#define SHARED_S3 D_01B0079C
#define SHARED_S4 func_01B01A38
#define SHARED_S5 func_01B019F8
#define SHARED_S6 D_01B01D78
#define SHARED_S7 D_01B00DF0
#define SHARED_S8 timed_effect_ring_update
#define SHARED_S9 timed_effect_ring_end_quiet
#define SHARED_S10 func_01B019A0
#define SHARED_S11 D_01B01D80
#define SHARED_S12 D_01B00DE8
#define SHARED_S13 D_01B007A0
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

int func_01B018D0(void)
{
    return 1;
}

int func_01B018D8(void)
{
    return 1;
}

float vec3_normalize_len(float *v)
{
    OVL_VEC3_NORMALIZE_LEN_BODY(v);
}

int func_01B019A0(char *fmt, ...)
{
    return 0;
}

void func_01B019D0(char *fmt, ...)
{
}

int func_01B019F8(char *fmt, ...)
{
    return 0;
}

void func_01B01A28(void)
{
}

void func_01B01A30(void)
{
}

void func_01B01A38(int a, int b)
{
}

#define SHARED_FN timed_effect_ring_init
#define SHARED_S1 func_01B019A0
#define SHARED_S2 D_01B01DA0
#define SHARED_S3 func_01B019D0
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
#define SHARED_S1 func_01B019D0
#define SHARED_S2 D_01B01DB0
#include "shared/func_01B01098_09336.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
