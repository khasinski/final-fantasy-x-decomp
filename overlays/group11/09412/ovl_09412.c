#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09412
 * Load base: 0x01B00000, .text: 0x01B005C0..0x01B00E5C
 *
 * Particle scene shell ("tt_scene"): ppp part start/run/free, a small timed-callback ring
 * (24-byte entries, 8-byte slots) and debug-print stubs.
 */
#include "ffx/oef2.h"
#include "timed_effect.h"
#include "particle_runtime.h"

#include "ovl_vec_helpers.h"
#include "ovl_resident.h"
extern int D_01B003C8;
extern int D_01B003CC;
extern int D_01B003D0;
extern u8 *D_01B003D4;
extern u8 *D_01B003D8;
extern int D_01B003DC;
extern Oef2Hdr *D_01B003E0;
extern HeapCfg *D_01B003E4;
extern HeapMgr D_01B003E8;
extern Slot80 D_01B00420;
extern int D_01B004A4;
extern TtRing D_01B004A8;
extern TtEnt D_01B003B0[];
extern T6_PrOps D_01B00040[];
extern u8 D_01B00EF0[];
extern u8 D_01B2B0B0[];
extern char D_01B00E68[];
extern char D_01B00E80[];
extern char D_01B00E90[];
extern char D_01B00E98[];
extern char D_01B00EB8[];
extern char D_01B00EC8[];

extern u8 g_pppWorldMatrix[];
extern u8 g_pppCameraMatrix[];
extern u8 g_pppWorldViewMatrix[];
extern u8 g_pppScreenMatrix[];
extern u8 g_pppWorldScreenMatrix[];
extern void *g_pppPacketPtr;

int func_01B00AF8(char *fmt, ...);
int func_01B00B50(char *fmt, ...);
void func_01B00B90(int a, int b);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);
int timed_effect_ring_update(TtRing *r);
int timed_effect_ring_end_quiet(TtRing *r);

int func_01B005C0(void)
{
    return 1;
}

int extractor_bubbles_part0_start(void)
{
    Slot80 *p = &D_01B00420;

    g_PppCurrentHeapMgr = &D_01B003E8;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B003E4->parts, 0), 1);
    p->pose.position.x = 13.0f;
    p->pose.position.y = 70.0f;
    p->pose.position.z = -57.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = -0x1600;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.2804970145f;
    p->pose.scale[1] = 0.2804970145f;
    p->pose.scale[2] = 0.2804970145f;
    p->pose.scale[3] = 1.0f;
}

int extractor_bubbles_part0_update(void)
{
    pppSetMatrix(&D_01B00420);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B003E8;
    return _pppRunPart(&D_01B00420, PARTICLE_STEP_CALLBACKS) == 0;
}

int extractor_bubbles_part0_end(void)
{
    func_01B00AF8(D_01B00E68, D_01B004A4);
    g_PppCurrentHeapMgr = &D_01B003E8;
    _pppAllFreePObject(&D_01B00420);
    return 1;
}

#define SHARED_FN timed_effect_single_ring_init
#define SHARED_S1 func_01B00AF8
#define SHARED_S2 D_01B00E80
#define SHARED_S3 D_01B2B0B0
#define SHARED_S4 D_01B003D4
#define SHARED_S5 D_01B003D8
#define SHARED_S6 D_01B003DC
#define SHARED_S7 D_01B003E0
#define SHARED_S8 D_01B00EF0
#define SHARED_S9 D_01B003E4
#define SHARED_S10 D_01B003E8
#define SHARED_S11 timed_effect_ring_init
#define SHARED_S12 D_01B004A8
#define SHARED_S13 D_01B003B0
#include "shared/func_01B007B0_09337.inc.c"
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

int func_01B00870(void)
{
    return 1;
}

int func_01B00878(void)
{
    return 1;
}

#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 D_01B003C8
#define SHARED_S2 D_01B003CC
#define SHARED_S3 D_01B003DC
#define SHARED_S4 D_01B003D0
#include "shared/func_01B010A0_09299.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

#define SHARED_FN timed_effect_atel_main_update
#define SHARED_S1 D_01B003D0
#define SHARED_S2 D_01B003E8
#define SHARED_S3 D_01B003D8
#define SHARED_S4 func_01B00B90
#define SHARED_S5 func_01B00B50
#define SHARED_S6 D_01B00E90
#define SHARED_S7 D_01B004A8
#define SHARED_S8 timed_effect_ring_update
#define SHARED_S9 timed_effect_ring_end_quiet
#define SHARED_S10 func_01B00AF8
#define SHARED_S11 D_01B00E98
#define SHARED_S12 D_01B004A4
#define SHARED_S13 D_01B003DC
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

int func_01B00A28(void)
{
    return 1;
}

int func_01B00A30(void)
{
    return 1;
}

float vec3_normalize_len(float *v)
{
    OVL_VEC3_NORMALIZE_LEN_BODY(v);
}

int func_01B00AF8(char *fmt, ...)
{
    return 0;
}

void func_01B00B28(char *fmt, ...)
{
}

int func_01B00B50(char *fmt, ...)
{
    return 0;
}

void func_01B00B80(void)
{
}

void func_01B00B88(void)
{
}

void func_01B00B90(int a, int b)
{
}

#define SHARED_FN timed_effect_ring_init
#define SHARED_S1 func_01B00AF8
#define SHARED_S2 D_01B00EB8
#define SHARED_S3 func_01B00B28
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
#define SHARED_S1 func_01B00B28
#define SHARED_S2 D_01B00EC8
#include "shared/func_01B01098_09336.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
