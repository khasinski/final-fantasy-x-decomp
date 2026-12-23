/* Overlay 09299: scene lifecycle. */
#include "ffx/oef2.h"
#include "timed_effect.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern int D_01B00728;
extern int D_01B0072C;
extern int D_01B00730;
extern u8 *D_01B00734;
extern u8 *D_01B00738;
extern int D_01B0073C;
extern Oef2Hdr *D_01B00740;
extern HeapCfg *D_01B00744;
extern HeapMgr D_01B00748;
extern void *D_01B00904;
extern char D_01B01B08[];
void *AtelGetCharHandleFromBindPC2(int);
extern int D_01B00900;
extern TtRing D_01B00908;
extern TtEnt D_01B006F8[];
extern T6_PrOps D_01B00040[];
extern u8 D_01B01B80[];
extern u8 D_01B5D360[];
extern char D_01B01AF8[];
extern char D_01B01B18[];

extern u8 g_pppCameraMatrix[];
extern u8 g_pppScreenMatrix[];
extern void *g_pppPacketPtr;

int func_01B016D8(char *fmt, ...);
void func_01B01708(char *fmt, ...);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);
int timed_effect_ring_update(TtRing *r);
int timed_effect_ring_end(TtRing *r);

int event_death_effect_init(int a)
{
    u8 *base;
    HeapCfg *c;

    func_01B016D8(D_01B01AF8);
    base = D_01B5D360;
    D_01B00734 = base;
    D_01B00738 = base + 0x80000;
    D_01B0073C = a;
    D_01B00740 = (Oef2Hdr *)D_01B01B80;
    op_oef2_set2(D_01B00740);
    op_oef2_tex_clut_cue_multi(D_01B00740, 0, 1000, 0x2000);
    D_01B00744 = op_oef2_a_get(D_01B00740, 8, 0);
    _pppInitData(D_01B00744, D_01B00040);
    pppInitEnv(&D_01B00748, D_01B00744, D_01B00734, 0x80000);
    c = D_01B00744;
    BindParticleResources(&D_01B00748, c);
    timed_effect_ring_init(&D_01B00908, D_01B006F8, 2);
    D_01B00904 = AtelGetCharHandleFromBindPC2(23);
    if (D_01B00904 == 0) {
        func_01B01708(D_01B01B08);
    }
    return 1;
}

int func_01B01090(void)
{
    return 1;
}

int func_01B01098(void)
{
    return 1;
}

#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 D_01B00728
#define SHARED_S2 D_01B0072C
#define SHARED_S3 D_01B0073C
#define SHARED_S4 D_01B00730
#include "shared/func_01B010A0_09299.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

#define SHARED_FN timed_effect_flag_update
#define SHARED_S1 D_01B00730
#define SHARED_S2 D_01B00748
#define SHARED_S3 D_01B00738
#define SHARED_S4 timed_effect_ring_update
#define SHARED_S5 D_01B00908
#define SHARED_S6 timed_effect_ring_end
#define SHARED_S7 func_01B016D8
#define SHARED_S8 D_01B01B18
#define SHARED_S9 D_01B00900
#define SHARED_S10 D_01B0073C
#include "shared/func_01B01158_09299.inc.c"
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

int func_01B01220(void)
{
    return 1;
}

int func_01B01228(void)
{
    return 1;
}
