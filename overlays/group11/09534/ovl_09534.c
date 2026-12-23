#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09534
 * Load base: 0x01B00000, .text: 0x01B00598..0x01B00E4C
 *
 * Particle scene shell ("tt_scene"): ppp part start/run/free, a small timed-callback ring
 * (24-byte entries, 8-byte slots) and debug-print stubs.
 */
#include "ffx/oef2.h"
#include "timed_effect.h"
#include "particle_runtime.h"

#include "ovl_vec_helpers.h"
#include "ovl_resident.h"
extern int D_01B003A0;
extern int D_01B003A4;
extern int D_01B003A8;
extern u8 *D_01B003AC;
extern u8 *D_01B003B0;
extern int D_01B003B4;
extern Oef2Hdr *D_01B003B8;
extern HeapCfg *D_01B003BC;
extern HeapMgr D_01B003C0;
extern Slot80 D_01B003F0;
extern void *D_01B00470;
extern char D_01B00E80[];
void *AtelGetCharHandleFromBindPC2(int);
extern int D_01B00474;
extern TtRing D_01B00478;
extern TtEnt D_01B00388[];
extern T6_PrOps D_01B00040[];
extern u8 D_01B00EF0[];
extern u8 D_01B35A40[];
extern char D_01B00E58[];
extern char D_01B00E70[];
extern char D_01B00E90[];
extern char D_01B00EA0[];
extern char D_01B00EC0[];
extern char D_01B00ED0[];

extern u8 g_pppWorldMatrix[];
extern u8 g_pppCameraMatrix[];
extern u8 g_pppWorldViewMatrix[];
extern u8 g_pppScreenMatrix[];
extern u8 g_pppWorldScreenMatrix[];
extern void *g_pppPacketPtr;

int func_01B00AE8(char *fmt, ...);
void func_01B00B18(char *fmt, ...);
int func_01B00B40(char *fmt, ...);
void func_01B00B80(int a, int b);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);
int timed_effect_ring_update(TtRing *r);
int timed_effect_ring_end_quiet(TtRing *r);

int func_01B00590(void)
{
    return 1;
}

int ss_liki_splash_part0_start(void)
{
    Slot80 *p = &D_01B003F0;

    g_PppCurrentHeapMgr = &D_01B003C0;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B003BC->parts, 0), 1);
    p->pose.position.x = 76.98818969726562f;
    p->pose.position.y = 1.8793909549713135f;
    p->pose.position.z = 289.6595764160156f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = -0x4E00;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.12100200355052948f;
    p->pose.scale[1] = 0.12100200355052948f;
    p->pose.scale[2] = 0.12100200355052948f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

int ss_liki_splash_part0_update(void)
{
    pppSetMatrix(&D_01B003F0);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B003C0;
    return _pppRunPart(&D_01B003F0, PARTICLE_STEP_CALLBACKS) == 0;
}

int ss_liki_splash_part0_end(void)
{
    func_01B00AE8(D_01B00E58, D_01B00474);
    g_PppCurrentHeapMgr = &D_01B003C0;
    _pppAllFreePObject(&D_01B003F0);
    return 1;
}

int ss_liki_splash_init(int a)
{
    u8 *base;
    HeapCfg *c;

    func_01B00AE8(D_01B00E70);
    base = D_01B35A40;
    D_01B003AC = base;
    D_01B003B0 = base + 0x80000;
    D_01B003B4 = a;
    D_01B003B8 = (Oef2Hdr *)D_01B00EF0;
    op_oef2_set2(D_01B003B8);
    op_oef2_tex_clut_cue_multi(D_01B003B8, 0, 1000, 0x2000);
    D_01B003BC = op_oef2_a_get(D_01B003B8, 8, 0);
    _pppInitData(D_01B003BC, D_01B00040);
    pppInitEnv(&D_01B003C0, D_01B003BC, D_01B003AC, 0x80000);
    c = D_01B003BC;
    BindParticleResources(&D_01B003C0, c);
    timed_effect_ring_init(&D_01B00478, D_01B00388, 1);
    D_01B00470 = AtelGetCharHandleFromBindPC2(4);
    if (D_01B00470 == 0) {
        func_01B00B18(D_01B00E80);
    }
    return 1;
}

int func_01B00870(void)
{
    return 1;
}

int func_01B00878(void)
{
    return 1;
}

#define SHARED_FN ss_liki_splash_ready_check
#define SHARED_S1 D_01B003A0
#define SHARED_S2 D_01B003A4
#define SHARED_S3 D_01B003B4
#define SHARED_S4 D_01B003A8
#include "shared/func_01B03510_09420.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

#define SHARED_FN timed_effect_atel_main_update
#define SHARED_S1 D_01B003A8
#define SHARED_S2 D_01B003C0
#define SHARED_S3 D_01B003B0
#define SHARED_S4 func_01B00B80
#define SHARED_S5 func_01B00B40
#define SHARED_S6 D_01B00E90
#define SHARED_S7 D_01B00478
#define SHARED_S8 timed_effect_ring_update
#define SHARED_S9 timed_effect_ring_end_quiet
#define SHARED_S10 func_01B00AE8
#define SHARED_S11 D_01B00EA0
#define SHARED_S12 D_01B00474
#define SHARED_S13 D_01B003B4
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

int func_01B00A18(void)
{
    return 1;
}

int func_01B00A20(void)
{
    return 1;
}

float vec3_normalize_len(float *v)
{
    OVL_VEC3_NORMALIZE_LEN_BODY(v);
}

int func_01B00AE8(char *fmt, ...)
{
    return 0;
}

void func_01B00B18(char *fmt, ...)
{
}

int func_01B00B40(char *fmt, ...)
{
    return 0;
}

void func_01B00B70(void)
{
}

void func_01B00B78(void)
{
}

void func_01B00B80(int a, int b)
{
}

#define SHARED_FN timed_effect_ring_init
#define SHARED_S1 func_01B00AE8
#define SHARED_S2 D_01B00EC0
#define SHARED_S3 func_01B00B18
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
#define SHARED_S1 func_01B00B18
#define SHARED_S2 D_01B00ED0
#include "shared/func_01B01098_09336.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
