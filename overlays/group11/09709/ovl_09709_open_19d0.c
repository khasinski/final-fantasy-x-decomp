#include "p8_particle_setup.h"
/* Battle-effect overlay 09709: 0x01B019D0..0x01B01CC8 */
#include "particle_runtime.h"

#include "ovl_resident.h"
extern void *g_pppPacketPtr;

extern T6_PrOps D_01B00040[];
extern u8 D_01B00540[];
extern int D_01B00638;
extern int D_01B0063C;
extern int D_01B00640;
extern void *D_01B00644;
extern void *D_01B00648;
extern int D_01B0064C;
extern void *D_01B00650;
extern HeapCfg *D_01B00654;
extern HeapMgr D_01B00658;
extern int D_01B00A90;
extern struct Chr *D_01B00A94;
extern struct Chr *D_01B00A98;
extern u8 D_01B00AA0[];
extern char D_01B02650[];
extern char D_01B02660[];
extern char D_01B02670[];
extern char D_01B02678[];
extern u8 D_01B026E0[];
extern u8 D_01B57840[];

int func_01B02170(char *, ...);
void func_01B021A0(char *);
void timed_effect_ring_init(void *, void *, int);
void timed_effect_ring_update(void *);
int timed_effect_ring_end(void *);
struct Chr;
struct Chr *AtelGetCharHandleFromBindPC2(int id);
int macalania_spring2_effect_init(int a0)
{
    u8 *mem;

    func_01B02170(D_01B02650);
    mem = D_01B57840;
    D_01B00644 = mem;
    D_01B00648 = mem + 0x80000;
    D_01B00650 = D_01B026E0;
    D_01B0064C = a0;
    op_oef2_set2(D_01B026E0);
    op_oef2_tex_clut_cue_multi(D_01B00650, 0, 1000, 0x2000);
    D_01B00654 = P8ParticleConfig(D_01B00650, 0);
    _pppInitData(D_01B00654, D_01B00040);
    pppInitEnv(&D_01B00658, D_01B00654, D_01B00644, 0x80000);
    BindParticleResources(&D_01B00658, D_01B00654);
    timed_effect_ring_init(D_01B00AA0, D_01B00540, 9);
    D_01B00A94 = AtelGetCharHandleFromBindPC2(0);
    if (D_01B00A94 == 0) {
        func_01B021A0(D_01B02660);
    }
    D_01B00A98 = AtelGetCharHandleFromBindPC2(1);
    if (D_01B00A98 == 0) {
        func_01B021A0(D_01B02670);
    }
    return 1;
}

int func_01B01B28(void)
{
    return 1;
}

int func_01B01B30(void)
{
    return 1;
}

#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 D_01B00638
#define SHARED_S2 D_01B0063C
#define SHARED_S3 D_01B0064C
#define SHARED_S4 D_01B00640
#include "shared/func_01B01A08_09089.inc.c"
#include "ovl_globals.h"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

int macalania_spring2_effect_update(void)
{
    if (D_01B00640 == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &D_01B00658;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = D_01B00648;
    if (AtelGetEffectFlag(0) != 0) {
        timed_effect_ring_update(D_01B00AA0);
    }
    if (AtelGetEffectFlag(1) != 0) {
        timed_effect_ring_end(D_01B00AA0);
        func_01B02170(D_01B02678, D_01B00A90);
        MsEffectTerminate(D_01B0064C);
        return 1;
    }
    D_01B00A90++;
    return 1;
}

int func_01B01CB8(void)
{
    return 1;
}

int func_01B01CC0(void)
{
    return 1;
}
