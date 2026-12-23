#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09337
 * Load base: 0x01B00000, .text: 0x01B00618..0x01B00EB4
 *
 * Particle scene shell ("tt_scene"): ppp part start/run/free, a small timed-callback ring
 * (24-byte entries, 8-byte slots) and debug-print stubs.
 */
#include "ffx/oef2.h"
#include "timed_effect.h"
#include "particle_runtime.h"

#include "ovl_vec_helpers.h"
#include "ovl_resident.h"
extern int D_01B00418;
extern int D_01B0041C;
extern int D_01B00420;
extern u8 *D_01B00424;
extern u8 *D_01B00428;
extern int D_01B0042C;
extern Oef2Hdr *D_01B00430;
extern HeapCfg *D_01B00434;
extern HeapMgr D_01B00438;
extern Slot80 D_01B00470;
extern int D_01B004F4;
extern TtRing D_01B004F8;
extern TtEnt D_01B00400[];
extern T6_PrOps D_01B00040[];
extern u8 D_01B00F40[];
extern u8 D_01B3A2F0[];
extern char D_01B00EC0[];
extern char D_01B00ED8[];
extern char D_01B00EE8[];
extern char D_01B00EF0[];
extern char D_01B00F10[];
extern char D_01B00F20[];

extern u8 g_pppWorldMatrix[];
extern u8 g_pppCameraMatrix[];
extern u8 g_pppWorldViewMatrix[];
extern u8 g_pppScreenMatrix[];
extern u8 g_pppWorldScreenMatrix[];
extern void *g_pppPacketPtr;

int func_01B00B50(char *fmt, ...);
int func_01B00BA8(char *fmt, ...);
void func_01B00BE8(int a, int b);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);
int timed_effect_ring_update(TtRing *r);
int timed_effect_ring_end_quiet(TtRing *r);

int func_01B00610(void)
{
    return 1;
}

int landing_part0_start(void)
{
    Slot80 *p = &D_01B00470;

    g_PppCurrentHeapMgr = &D_01B00438;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00434->parts, 0), 1);
    p->pose.position.x = 393.8070068359375f;
    p->pose.position.y = -300.0f;
    p->pose.position.z = 3130.027099609375f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.26499900221824646f;
    p->pose.scale[1] = 0.26499900221824646f;
    p->pose.scale[2] = 0.26499900221824646f;
    p->pose.scale[3] = 1.0f;
}

int landing_part0_update(void)
{
    pppSetMatrix(&D_01B00470);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00438;
    return _pppRunPart(&D_01B00470, PARTICLE_STEP_CALLBACKS) == 0;
}

int landing_part0_end(void)
{
    func_01B00B50(D_01B00EC0, D_01B004F4);
    g_PppCurrentHeapMgr = &D_01B00438;
    _pppAllFreePObject(&D_01B00470);
    return 1;
}

#define SHARED_FN timed_effect_single_ring_init
#define SHARED_S1 func_01B00B50
#define SHARED_S2 D_01B00ED8
#define SHARED_S3 D_01B3A2F0
#define SHARED_S4 D_01B00424
#define SHARED_S5 D_01B00428
#define SHARED_S6 D_01B0042C
#define SHARED_S7 D_01B00430
#define SHARED_S8 D_01B00F40
#define SHARED_S9 D_01B00434
#define SHARED_S10 D_01B00438
#define SHARED_S11 timed_effect_ring_init
#define SHARED_S12 D_01B004F8
#define SHARED_S13 D_01B00400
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

int func_01B008C8(void)
{
    return 1;
}

int func_01B008D0(void)
{
    return 1;
}

#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 D_01B00418
#define SHARED_S2 D_01B0041C
#define SHARED_S3 D_01B0042C
#define SHARED_S4 D_01B00420
#include "shared/func_01B010A0_09299.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

#define SHARED_FN timed_effect_atel_main_update
#define SHARED_S1 D_01B00420
#define SHARED_S2 D_01B00438
#define SHARED_S3 D_01B00428
#define SHARED_S4 func_01B00BE8
#define SHARED_S5 func_01B00BA8
#define SHARED_S6 D_01B00EE8
#define SHARED_S7 D_01B004F8
#define SHARED_S8 timed_effect_ring_update
#define SHARED_S9 timed_effect_ring_end_quiet
#define SHARED_S10 func_01B00B50
#define SHARED_S11 D_01B00EF0
#define SHARED_S12 D_01B004F4
#define SHARED_S13 D_01B0042C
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

int func_01B00A80(void)
{
    return 1;
}

int func_01B00A88(void)
{
    return 1;
}

float vec3_normalize_len(float *v)
{
    OVL_VEC3_NORMALIZE_LEN_BODY(v);
}

int func_01B00B50(char *fmt, ...)
{
    return 0;
}

void func_01B00B80(char *fmt, ...)
{
}

int func_01B00BA8(char *fmt, ...)
{
    return 0;
}

void func_01B00BD8(void)
{
}

void func_01B00BE0(void)
{
}

void func_01B00BE8(int a, int b)
{
}

#define SHARED_FN timed_effect_ring_init
#define SHARED_S1 func_01B00B50
#define SHARED_S2 D_01B00F10
#define SHARED_S3 func_01B00B80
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
#define SHARED_S1 func_01B00B80
#define SHARED_S2 D_01B00F20
#include "shared/func_01B01098_09336.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
