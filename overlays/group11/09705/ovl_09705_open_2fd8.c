#include "p8_particle_setup.h"
/* Battle-effect overlay 09705: 0x01B02FD8..0x01B032A0 */
#include "particle_runtime.h"

#include "ovl_resident.h"
typedef struct TtTask_09705_open_2fd8 {
    u8 pad[0x110];
} TtTask_09705_open_2fd8;

extern void *g_pppPacketPtr;

extern T6_PrOps D_01B00040[];
extern int D_01B006B0[14];
extern void *D_01B01010[14];
extern int D_01B01048;
extern int D_01B0104C;
extern int D_01B01050;
extern void *D_01B01054;
extern void *D_01B01058;
extern int D_01B0105C;
extern void *D_01B01060;
extern HeapCfg *D_01B01064;
extern HeapMgr D_01B01068;
extern int D_01B012A0;
extern TtTask_09705_open_2fd8 D_01B01358[14];
extern char D_01B03C40[];
extern char D_01B03C50[];
extern u8 D_01B03CB0[];
extern u8 D_01B2FE50[];

void celestial_mirror_update_weapon_rings(void);
int func_01B03748(char *, ...);
void timed_effect_ring_init(void *, void *, int);
int celestial_mirror_effect_init(int a0)
{
    int arg0 = a0;
    u8 *mem;
    int i;

    func_01B03748(D_01B03C40);
    mem = D_01B2FE50;
    D_01B01054 = mem;
    D_01B01058 = mem + 0x80000;
    D_01B01060 = D_01B03CB0;
    D_01B0105C = arg0;
    op_oef2_set2(D_01B03CB0);
    op_oef2_tex_clut_cue_multi(D_01B01060, 0, 1000, 0x2000);
    D_01B01064 = P8ParticleConfig(D_01B01060, 0);
    _pppInitData(D_01B01064, D_01B00040);
    pppInitEnv(&D_01B01068, D_01B01064, D_01B01054, 0x80000);
    BindParticleResources(&D_01B01068, D_01B01064);
    for (i = 0; i < 14; i++) {
        timed_effect_ring_init(&D_01B01358[i], D_01B01010[i], D_01B006B0[i]);
    }
    return 1;
}

int func_01B03120(void)
{
    return 1;
}

int func_01B03128(void)
{
    return 1;
}

#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 D_01B01048
#define SHARED_S2 D_01B0104C
#define SHARED_S3 D_01B0105C
#define SHARED_S4 D_01B01050
#include "shared/func_01B01A08_09089.inc.c"
#include "ovl_globals.h"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

int celestial_mirror_effect_update(void)
{
    if (D_01B01050 == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &D_01B01068;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = D_01B01058;
    celestial_mirror_update_weapon_rings();
    if (AtelGetEffectFlag(0x1C) != 0) {
        func_01B03748(D_01B03C50, D_01B012A0);
        MsEffectTerminate(D_01B0105C);
        return 1;
    }
    D_01B012A0++;
    return 1;
}

int func_01B03290(void)
{
    return 1;
}

int func_01B03298(void)
{
    return 1;
}
