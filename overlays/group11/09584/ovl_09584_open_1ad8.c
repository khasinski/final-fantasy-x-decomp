#include "p8_particle_setup.h"
/* Battle-effect overlay 09584: 0x01B01AD8..0x01B01F38 */
#include "particle_runtime.h"
#include "ffx/op_timed.h"

#include "ovl_resident.h"
extern void *g_pppPacketPtr;

extern T6_PrOps D_01B00040[];
extern int D_01B007C0;
extern u8 D_01B007C8[];
extern u8 D_01B007F8[];
extern u8 D_01B00810[];
extern int D_01B00900;
extern int D_01B00904;
extern int D_01B00908;
extern void *D_01B0090C;
extern void *D_01B00910;
extern int D_01B00914;
extern int D_01B00918;
extern void *D_01B0091C;
extern HeapCfg *D_01B00920;
extern HeapMgr D_01B00928;
extern int D_01B00D60;
extern void *D_01B00D68[9];
extern u8 D_01B00DA0[];
extern u8 D_01B00EB0[];
extern u8 D_01B00FC0[];
extern char D_01B02868[];
extern char D_01B02878[];
extern char D_01B02888[];
extern char D_01B02898[];
extern char D_01B028A8[];
extern char D_01B028B8[];
extern char D_01B028C8[];
extern char D_01B028D8[];
extern char D_01B028E8[];
extern char D_01B028F8[];
extern char D_01B02908[];
extern u8 D_01B02970[];
extern u8 D_01B8F220[];

void seymour_pyrefly_before_ot_cb(void *arg0, void *arg1);
int func_01B023F0(char *, ...);
void func_01B02420(char *);
void timed_effect_ring_init(void *, void *, int);
void timed_effect_ring_update(void *);
int timed_effect_ring_end(void *);
struct Chr;
struct Chr *AtelGetCharHandleFromBindPC2(int id);
int seymour_pyrefly_effect_init(int a0)
{
    u8 *mem;

    func_01B023F0(D_01B02868);
    mem = D_01B8F220;
    D_01B0090C = mem;
    D_01B00910 = mem + 0x80000;
    D_01B0091C = D_01B02970;
    D_01B00914 = a0;
    op_oef2_set2(D_01B02970);
    op_oef2_tex_clut_cue_multi(D_01B0091C, 0, 1000, 0x2000);
    D_01B00920 = P8ParticleConfig(D_01B0091C, 0);
    _pppInitData(D_01B00920, D_01B00040);
    pppInitEnv(&D_01B00928, D_01B00920, D_01B0090C, 0x80000);
    BindParticleResources(&D_01B00928, D_01B00920);
    timed_effect_ring_init(D_01B00DA0, D_01B007C8, 2);
    timed_effect_ring_init(D_01B00EB0, D_01B007F8, 1);
    timed_effect_ring_init(D_01B00FC0, D_01B00810, 10);
    D_01B00D68[0] = AtelGetCharHandleFromBindPC2(3);
    if (D_01B00D68[0] == 0) func_01B02420(D_01B02878);
    D_01B00D68[1] = AtelGetCharHandleFromBindPC2(0x16);
    if (D_01B00D68[1] == 0) func_01B02420(D_01B02888);
    D_01B00D68[2] = AtelGetCharHandleFromBindPC2(0x17);
    if (D_01B00D68[2] == 0) func_01B02420(D_01B02898);
    D_01B00D68[3] = AtelGetCharHandleFromBindPC2(0x18);
    if (D_01B00D68[3] == 0) func_01B02420(D_01B028A8);
    D_01B00D68[4] = AtelGetCharHandleFromBindPC2(0x19);
    if (D_01B00D68[4] == 0) func_01B02420(D_01B028B8);
    D_01B00D68[5] = AtelGetCharHandleFromBindPC2(0x1A);
    if (D_01B00D68[5] == 0) func_01B02420(D_01B028C8);
    D_01B00D68[6] = AtelGetCharHandleFromBindPC2(0x1B);
    if (D_01B00D68[6] == 0) func_01B02420(D_01B028D8);
    D_01B00D68[7] = AtelGetCharHandleFromBindPC2(7);
    if (D_01B00D68[7] == 0) func_01B02420(D_01B028E8);
    D_01B00D68[8] = AtelGetCharHandleFromBindPC2(0x15);
    if (D_01B00D68[8] == 0) func_01B02420(D_01B028F8);
    return 1;
}

int func_01B01D20(void)
{
    return 1;
}

int func_01B01D28(void)
{
    return 1;
}

#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 D_01B00900
#define SHARED_S2 D_01B00904
#define SHARED_S3 D_01B00914
#define SHARED_S4 D_01B00908
#include "shared/func_01B01A08_09089.inc.c"
#include "ovl_globals.h"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

int seymour_pyrefly_effect_update(void)
{
    if (D_01B00908 == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &D_01B00928;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = D_01B00910;
    if (AtelGetEffectFlag(3) != 0) {
        if (D_01B007C0 == 0) {
            D_01B00918 = op_func_before_ot_set(seymour_pyrefly_before_ot_cb, 0, 0, 0);
            D_01B007C0++;
        }
    }
    if (AtelGetEffectFlag(3) != 0) {
        timed_effect_ring_update(D_01B00EB0);
    }
    if (AtelGetEffectFlag(2) != 0) {
        timed_effect_ring_update(D_01B00FC0);
    }
    if (AtelGetEffectFlag(1) != 0) {
        op_func_before_ot_free(D_01B00918);
        timed_effect_ring_end(D_01B00DA0);
        timed_effect_ring_end(D_01B00EB0);
        timed_effect_ring_end(D_01B00FC0);
        func_01B023F0(D_01B02908, D_01B00D60);
        MsEffectTerminate(D_01B00914);
        return 1;
    }
    D_01B00D60++;
    return 1;
}
