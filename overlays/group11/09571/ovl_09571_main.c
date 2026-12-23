#include "particle_step.h"
#include "p8_particle_setup.h"
/* EE Battle-Effect Overlay: group 0x11, file 09571
 * .text: 0x01B007E0..0x01B00D60 (12 functions: tt_scene main + ppp part + delay loop).
 */
#include "particle_runtime.h"

#include "ovl_resident.h"
extern u8 g_pppWorldMatrix[];
extern u8 g_pppCameraMatrix[];
extern u8 g_pppWorldViewMatrix[];
extern u8 g_pppScreenMatrix[];
extern u8 g_pppWorldScreenMatrix[];
extern void *g_pppPacketPtr;

extern T6_PrOps D_01B00040[];
extern u8 D_01B005B8[];
extern int D_01B005E8;
extern int D_01B005EC;
extern int D_01B005F0;
extern int D_01B005F4;
extern int D_01B005F8;
extern void *D_01B005FC;
extern u8 *D_01B00600;
extern u8 *D_01B00604;
extern HeapCfg *D_01B00608;
extern HeapMgr D_01B00610;
extern Slot80 D_01B00640;
extern void *D_01B006C0;
extern u8 D_01B006C8[];
extern char D_01B011A0[];
extern char D_01B011B8[];
extern char D_01B011C8[];
extern char D_01B011D8[];
extern u8 D_01B01220[];
extern u8 D_01B3C510[];

extern int func_01B00E20(char *, ...);
extern int func_01B00E50(char *, ...);
extern void timed_effect_ring_init(void *, void *, int);
extern void timed_effect_ring_update(void *);
extern void timed_effect_ring_end_quiet(void *);

struct Chr;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
extern void *AtelGetCharHandleFromBindPC2(int);
void celestial_sphere_busy_wait(void)
{
    int i;
    /* Five separate busy waits. EE GCC emits the loop delay slots. */
    i = 100000;
    do { i--; } while (i != 0);
    i = 100000;
    do { i--; } while (i != 0);
    i = 100000;
    do { i--; } while (i != 0);
    i = 100000;
    do { i--; } while (i != 0);
    i = 100000;
    do { i--; } while (i != 0);
}

int celestial_sphere_part0_update(void)
{
    float pos[4];

    g_PppCurrentHeapMgr = &D_01B00610;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    Ch_ElemGetPos(D_01B006C0, 0x2B, 0, (struct Vec4 *)pos);
    D_01B00640.pose.position.x = pos[0];
    D_01B00640.pose.position.y = pos[1];
    D_01B00640.pose.position.z = pos[2];
    pppSetMatrix(&D_01B00640);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00610;
    return _pppRunPart(&D_01B00640, PARTICLE_STEP_CALLBACKS) == 0;
}

int celestial_sphere_part0_end(void)
{
    g_PppCurrentHeapMgr = &D_01B00610;
    _pppAllFreePObject(&D_01B00640);
    func_01B00E20(D_01B011A0, D_01B005F8);
    return 1;
}

int func_01B00AA8(void)
{
    return 1;
}

int celestial_sphere_init(int arg)
{
    HeapCfg *c;

    func_01B00E20(D_01B011B8);
    D_01B005F4 = arg;
    D_01B00600 = D_01B3C510;
    D_01B00604 = D_01B00600 + 0x100000;
    D_01B005FC = D_01B01220;
    op_oef2_set2(D_01B005FC);
    op_oef2_tex_clut_cue_multi(D_01B005FC, 0, 0x3E8, 0x2000);
    D_01B00608 = P8ParticleConfig(D_01B005FC, 0);
    _pppInitData(D_01B00608, D_01B00040);
    pppInitEnv(&D_01B00610, D_01B00608, D_01B00600, 0x100000);
    c = D_01B00608;
    BindParticleResources(&D_01B00610, c);
    timed_effect_ring_init(D_01B006C8, D_01B005B8, 1);
    D_01B006C0 = AtelGetCharHandleFromBindPC2(0);
    if (D_01B006C0 == 0) {
        func_01B00E50(D_01B011C8);
    }
    return 1;
}

int func_01B00BE0(void)
{
    return 1;
}

int func_01B00BE8(void)
{
    return 1;
}

#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 D_01B005E8
#define SHARED_S2 D_01B005EC
#define SHARED_S3 D_01B005F4
#define SHARED_S4 D_01B005F0
#include "shared/func_01B01A08_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

int celestial_sphere_update(void)
{
    if (Sg_GetCurExecFrames() == 0 || D_01B005F0 == 0) {
        return 0;
    }
    g_pppPacketPtr = D_01B00604;
    if (AtelGetEffectFlag(0) != 0) {
        timed_effect_ring_update(D_01B006C8);
    }
    if (AtelGetEffectFlag(1) != 0) {
        timed_effect_ring_end_quiet(D_01B006C8);
        func_01B00E20(D_01B011D8);
        MsEffectTerminate(D_01B005F4);
        return 1;
    }
    D_01B005F8++;
    return 1;
}

int func_01B00D50(void)
{
    return 1;
}

int func_01B00D58(void)
{
    return 1;
}
