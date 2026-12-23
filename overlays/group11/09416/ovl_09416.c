#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09416
 * Load base: 0x01B00000, .text: 0x01B00700..0x01B0114C
 *
 * Particle scene shell ("tt_scene"): ppp part start/run/free, a small timed-callback ring
 * (24-byte entries, 8-byte slots) and debug-print stubs.
 */
#include "ffx/oef2.h"
#include "timed_effect.h"
#include "particle_runtime.h"

#include "ovl_vec_helpers.h"
#include "ovl_resident.h"
extern int D_01B00480;
extern int D_01B00484;
extern int D_01B00488;
extern u8 *D_01B0048C;
extern u8 *D_01B00490;
extern int D_01B00494;
extern Oef2Hdr *D_01B00498;
extern HeapCfg *D_01B0049C;
extern HeapMgr D_01B004A0;
extern void *D_01B005D0;
extern void *D_01B005D4;
extern char D_01B01158[];
extern char D_01B011A8[];
struct Chr;
void Ch_OptposGetBase(struct Chr *chr, void *dst);
extern char D_01B01198[];
void *AtelGetCharHandleFromBindPC2(int);
extern int D_01B005D8;
extern TtRing D_01B005E0;
extern TtEnt D_01B00450[];
extern T6_PrOps D_01B00040[];
extern u8 D_01B01210[];
extern u8 D_01B3D390[];
extern char D_01B01170[];
extern char D_01B01188[];
extern char D_01B011B8[];
extern char D_01B011C0[];
extern char D_01B011E0[];
extern char D_01B011F0[];

extern u8 g_pppWorldMatrix[];
extern u8 g_pppCameraMatrix[];
extern u8 g_pppWorldViewMatrix[];
extern u8 g_pppScreenMatrix[];
extern u8 g_pppWorldScreenMatrix[];
extern void *g_pppPacketPtr;

int func_01B00DE8(char *fmt, ...);
void func_01B00E18(char *fmt, ...);
int func_01B00E40(char *fmt, ...);
void func_01B00E80(int a, int b);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);
int timed_effect_ring_update(TtRing *r);

int func_01B006F8(void)
{
    return 1;
}

int besaid_wakka_ripple_init(Slot80 *p)
{
    g_PppCurrentHeapMgr = &D_01B004A0;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B0049C->parts, 1), 1);
    Ch_OptposGetBase(D_01B005D4, &p->pose.position.x);
    p->pose.position.y -= 0.1f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.075f;
    p->pose.scale[1] = 0.075f;
    p->pose.scale[2] = 0.075f;
    p->pose.scale[3] = 1.0f;
}

int besaid_wakka_ripple_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B004A0;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int besaid_wakka_ripple_close(Slot80 *p)
{
    func_01B00DE8(D_01B01158, D_01B005D8);
    g_PppCurrentHeapMgr = &D_01B004A0;
    _pppAllFreePObject(p);
    return 1;
}

int besaid_wakka_splash_init(Slot80 *p)
{
    g_PppCurrentHeapMgr = &D_01B004A0;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B0049C->parts, 0), 1);
    p->pose.position.x = -398.3934631347656f;
    p->pose.position.y = 54.521873474121094f;
    p->pose.position.z = -412.9638671875f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.075f;
    p->pose.scale[1] = 0.075f;
    p->pose.scale[2] = 0.075f;
    p->pose.scale[3] = 1.0f;
}

int besaid_wakka_splash_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B004A0;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int besaid_wakka_splash_close(Slot80 *p)
{
    func_01B00DE8(D_01B01170, D_01B005D8);
    g_PppCurrentHeapMgr = &D_01B004A0;
    _pppAllFreePObject(p);
    return 1;
}

int besaid_wakka_effect_init(int a)
{
    u8 *base;
    HeapCfg *c;

    func_01B00DE8(D_01B01188);
    base = D_01B3D390;
    D_01B0048C = base;
    D_01B00490 = base + 0x80000;
    D_01B00494 = a;
    D_01B00498 = (Oef2Hdr *)D_01B01210;
    op_oef2_set2(D_01B00498);
    op_oef2_tex_clut_cue_multi(D_01B00498, 0, 1000, 0x2000);
    D_01B0049C = op_oef2_a_get(D_01B00498, 8, 0);
    _pppInitData(D_01B0049C, D_01B00040);
    pppInitEnv(&D_01B004A0, D_01B0049C, D_01B0048C, 0x80000);
    c = D_01B0049C;
    BindParticleResources(&D_01B004A0, c);
    timed_effect_ring_init(&D_01B005E0, D_01B00450, 2);
    D_01B005D0 = AtelGetCharHandleFromBindPC2(4);
    if (D_01B005D0 == 0) {
        func_01B00E18(D_01B01198);
    }
    D_01B005D4 = AtelGetCharHandleFromBindPC2(0);
    if (D_01B005D4 == 0) {
        func_01B00E18(D_01B011A8);
    }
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
#define SHARED_S1 D_01B00480
#define SHARED_S2 D_01B00484
#define SHARED_S3 D_01B00494
#define SHARED_S4 D_01B00488
#include "shared/func_01B010A0_09299.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

int besaid_wakka_effect_update(void)
{
    if (D_01B00488 == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &D_01B004A0;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = D_01B00490;
    if (AtelGetEffectFlag(0) != 0) {
        func_01B00E80(0x20, 0x1A);
        func_01B00E40(D_01B011B8, D_01B005E0.frame);
        if (timed_effect_ring_update(&D_01B005E0) == 0) {
            func_01B00DE8(D_01B011C0, D_01B005D8);
            MsEffectTerminate(D_01B00494);
            return 1;
        }
    }
    D_01B005D8 = D_01B005D8 + 1;
    return 1;
}

int func_01B00D18(void)
{
    return 1;
}

int func_01B00D20(void)
{
    return 1;
}

float vec3_normalize_len(float *v)
{
    OVL_VEC3_NORMALIZE_LEN_BODY(v);
}

int func_01B00DE8(char *fmt, ...)
{
    return 0;
}

void func_01B00E18(char *fmt, ...)
{
}

int func_01B00E40(char *fmt, ...)
{
    return 0;
}

void func_01B00E70(void)
{
}

void func_01B00E78(void)
{
}

void func_01B00E80(int a, int b)
{
}

#define SHARED_FN timed_effect_ring_init
#define SHARED_S1 func_01B00DE8
#define SHARED_S2 D_01B011E0
#define SHARED_S3 func_01B00E18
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
#define SHARED_S1 func_01B00E18
#define SHARED_S2 D_01B011F0
#include "shared/func_01B01098_09336.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
