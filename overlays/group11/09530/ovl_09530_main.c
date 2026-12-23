#include "particle_step.h"
#include "p8_particle_setup.h"
/* Battle-effect overlay 09530: 0x01B00BB8..0x01B015E0 (17 functions) */
#include "particle_runtime.h"

#include "ovl_resident.h"
extern void *g_pppPacketPtr;

extern T6_PrOps D_01B00040[];
extern u8 D_01B00428[];
extern u8 D_01B00440[];
extern int D_01B00470;
extern int D_01B00474;
extern int D_01B00478;
extern void *D_01B0047C;
extern void *D_01B00480;
extern void *D_01B00484;
extern void *D_01B00488;
extern int D_01B0048C;
extern void *D_01B00490;
extern HeapCfg *D_01B00494;
extern HeapMgr D_01B00498;
extern Slot80 D_01B004D0;
extern Slot80 D_01B00550;
extern Slot80 D_01B005D0;
extern struct Chr *D_01B00950;
extern int D_01B00954;
extern u8 D_01B00958[];
extern u8 D_01B00A68[];
extern float D_01B00B80[4];
extern float D_01B00B90[4];
extern float D_01B00BA0[4];
extern char D_01B01A10[];
extern char D_01B01A20[];
extern char D_01B01A38[];
extern char D_01B01A50[];
extern char D_01B01A68[];
extern char D_01B01A78[];
extern char D_01B01A88[];
extern char D_01B01A98[];
extern char D_01B01AA8[];
extern u8 D_01B01B00[];
extern u8 D_01B3C7A0[];

int func_01B016A0(char *, ...);
void func_01B016D0(char *);
void timed_effect_ring_init(void *, void *, int);
void timed_effect_ring_update(void *);
int timed_effect_ring_end_quiet(void *);
struct Chr;
void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
struct Chr *AtelGetCharHandleFromBindPC(int id);
int func_01B00BB8(void)
{
    return 1;
}

#define SHARED_FN oasis_splash_part0_start
#define SHARED_S1 func_01B016A0
#define SHARED_S2 D_01B01A10
#define SHARED_S3 D_01B00498
#define SHARED_S4 D_01B004D0
#define SHARED_S5 D_01B00494
#include "shared/func_01B18BE0_09521.inc.c"
#include "ovl_globals.h"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5

int oasis_splash_part0_update(void)
{
    Ch_ElemGetPos((struct Chr *)D_01B00950, 0x66, 0, (struct Vec4 *)D_01B00B80);
    D_01B00B80[1] -= 0.2f;
    g_PppCurrentHeapMgr = &D_01B00498;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    D_01B004D0.pose.position.x = D_01B00B80[0];
    D_01B004D0.pose.position.y = D_01B00B80[1];
    D_01B004D0.pose.position.z = D_01B00B80[2];
    pppSetMatrix(&D_01B004D0);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00498;
    _pppRunPart(&D_01B004D0, PARTICLE_STEP_CALLBACKS);
    return 1;
}

int oasis_splash_part0_end(void)
{
    g_PppCurrentHeapMgr = &D_01B00498;
    _pppAllFreePObject(&D_01B004D0);
    func_01B016A0(D_01B01A20, D_01B00954);
    return 1;
}

int oasis_splash_part1_start(void)
{
    func_01B016A0(D_01B01A38, D_01B00954);
    g_PppCurrentHeapMgr = &D_01B00498;
    _pppStartPart(&D_01B00550, 0x1000, PARTICLE_PART(D_01B00494->parts, 1), 1);
    D_01B00550.pose.position.x = 0.0f;
    D_01B00550.pose.position.y = 0.0f;
    D_01B00550.pose.position.z = 0.0f;
    D_01B00550.pose.position.w = 1.0f;
    D_01B00550.pose.angles[0] = 0;
    D_01B00550.pose.angles[1] = 0;
    D_01B00550.pose.angles[2] = 0;
    D_01B00550.pose.angles[3] = 1;
    D_01B00550.pose.scale[2] = D_01B00550.pose.scale[1] = D_01B00550.pose.scale[0] = 0.03125f;
    D_01B00550.pose.scale[3] = 1.0f;
    Ch_OptposGet(D_01B00950, 6, D_01B00B90);
    return 1;
}

int oasis_splash_part1_update(void)
{
    g_PppCurrentHeapMgr = &D_01B00498;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    D_01B00550.pose.position.x = D_01B00B90[0];
    D_01B00550.pose.position.y = D_01B00B90[1] - 0.5f + 0.2f;
    D_01B00550.pose.position.z = D_01B00B90[2] + 1.0f;
    pppSetMatrix(&D_01B00550);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00498;
    _pppRunPart(&D_01B00550, PARTICLE_STEP_CALLBACKS);
    return 1;
}

int oasis_splash_part1_end(void)
{
    g_PppCurrentHeapMgr = &D_01B00498;
    _pppAllFreePObject(&D_01B00550);
    func_01B016A0(D_01B01A50);
    return 0;
}

int oasis_splash_part2_start(void)
{
    func_01B016A0(D_01B01A68);
    g_PppCurrentHeapMgr = &D_01B00498;
    _pppStartPart(&D_01B005D0, 0x1000, PARTICLE_PART(D_01B00494->parts, 2), 1);
    D_01B005D0.pose.position.x = 0.0f;
    D_01B005D0.pose.position.y = 0.0f;
    D_01B005D0.pose.position.z = 0.0f;
    D_01B005D0.pose.position.w = 1.0f;
    D_01B005D0.pose.angles[0] = 0;
    D_01B005D0.pose.angles[1] = 0;
    D_01B005D0.pose.angles[2] = 0;
    D_01B005D0.pose.angles[3] = 1;
    D_01B005D0.pose.scale[2] = D_01B005D0.pose.scale[1] = D_01B005D0.pose.scale[0] = 0.0234375f;
    D_01B005D0.pose.scale[3] = 1.0f;
    Ch_OptposGet(D_01B00950, 6, D_01B00BA0);
    return 1;
}

int oasis_splash_part2_update(void)
{
    g_PppCurrentHeapMgr = &D_01B00498;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    D_01B005D0.pose.position.x = D_01B00BA0[0];
    D_01B005D0.pose.position.y = D_01B00BA0[1] - 0.2f - 0.1f;
    D_01B005D0.pose.position.z = D_01B00BA0[2] + 1.0f;
    pppSetMatrix(&D_01B005D0);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00498;
    _pppRunPart(&D_01B005D0, PARTICLE_STEP_CALLBACKS);
    return 1;
}

int oasis_splash_part2_end(void)
{
    g_PppCurrentHeapMgr = &D_01B00498;
    _pppAllFreePObject(&D_01B005D0);
    func_01B016A0(D_01B01A78);
    return 0;
}

int oasis_splash_init(int a0)
{
    u8 *mem = D_01B3C7A0;

    D_01B0047C = mem;
    D_01B00480 = mem + 0x80000;
    D_01B00484 = (u8 *)D_01B00480 + 0x80000;
    func_01B016A0(D_01B01A88);
    D_01B0048C = a0;
    D_01B00490 = D_01B01B00;
    op_oef2_set2(D_01B01B00);
    op_oef2_tex_clut_cue_multi(D_01B00490, 0, 1000, 0x2000);
    D_01B00494 = P8ParticleConfig(D_01B00490, 0);
    _pppInitData(D_01B00494, D_01B00040);
    pppInitEnv(&D_01B00498, D_01B00494, D_01B0047C, 0x80000);
    BindParticleResources(&D_01B00498, D_01B00494);
    timed_effect_ring_init(D_01B00958, D_01B00428, 1);
    timed_effect_ring_init(D_01B00A68, D_01B00440, 2);
    D_01B00950 = AtelGetCharHandleFromBindPC(0);
    if (D_01B00950 == 0) {
        func_01B016D0(D_01B01A98);
    }
    return 1;
}

int func_01B01360(void)
{
    return 1;
}

int func_01B01368(void)
{
    return 1;
}

int oasis_splash_ready_check(void)
{
    if (D_01B00470 == 0) {
        if (op_et_cue_busy_check(0x2000) != 0) {
            return 1;
        }
        D_01B00470++;
    }
    if (D_01B00474 == 0) {
        D_01B00474 = 1;
        MsEffectReady(D_01B0048C, 0);
    }
    if (D_01B00478 == 0) {
        if (MsEffectMotionLevel(D_01B0048C) > 0) {
            return ++D_01B00478;
        }
        return 1;
    }
    return D_01B00478;
}

void oasis_splash_busy_wait(void)
{
    int i;

    /* Five separate busy waits. EE GCC emits the loop delay slots. */
    i = 1000000;
    do { i--; } while (i != 0);
    i = 1000000;
    do { i--; } while (i != 0);
    i = 1000000;
    do { i--; } while (i != 0);
    i = 1000000;
    do { i--; } while (i != 0);
    i = 1000000;
    do { i--; } while (i != 0);
}

int oasis_splash_update(void)
{
    int pad[4]; /* DEBT(PADDING): match 0x20 stack frame */
    if (Sg_GetCurExecFrames() == 0 || D_01B00478 == 0) {
        return 0;
    }
    g_pppPacketPtr = D_01B00480;
    D_01B00488 = D_01B00484;
    if (AtelGetEffectFlag(1) != 0) {
        timed_effect_ring_update(D_01B00958);
    }
    if (AtelGetEffectFlag(2) != 0) {
        timed_effect_ring_update(D_01B00A68);
    }
    if (AtelGetEffectFlag(3) != 0) {
        timed_effect_ring_end_quiet(D_01B00958);
        timed_effect_ring_end_quiet(D_01B00A68);
        func_01B016A0(D_01B01AA8, D_01B00954);
        MsEffectTerminate(D_01B0048C);
        return 1;
    }
    D_01B00954++;
    return 1;
}

int func_01B015D0(void)
{
    return 1;
}

int func_01B015D8(void)
{
    return 1;
}
