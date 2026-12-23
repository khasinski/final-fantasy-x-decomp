#include "common.h"

#include "ovl_resident.h"
extern int D_01B00498;
extern int D_01B0049C;
extern int D_01B004A0;
extern void *D_01B004A8;
extern void *D_01B004AC;
extern void *D_01B004B0;
extern int D_01B004B4;
extern void *D_01B004B8;
extern int D_01B051A4;
extern u8 D_01B051A8;
extern u8 D_01B052B8;
extern char D_01B07098[];
extern char D_01B070B0[];
extern u8 D_01B29170;

extern void *g_pppPacketPtr;

extern int func_01B063F0(char *, ...);
extern void timed_effect_ring_update(void *);
extern int timed_effect_ring_end(void *);
extern void op_oef2_tex_clut_cue_trans(int);

#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 D_01B00498
#define SHARED_S2 D_01B0049C
#define SHARED_S3 D_01B004B4
#define SHARED_S4 D_01B004A0
#include "shared/func_01B01A08_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

int blitzoff_effect_update(void)
{
    if (Sg_GetCurExecFrames() == 0 || D_01B004A0 == 0) {
        return 0;
    }
    g_pppPacketPtr = D_01B004A8;
    D_01B004B0 = D_01B004AC;
    if (AtelGetEffectFlag(0) != 0) {
        timed_effect_ring_update(&D_01B051A8);
    }
    if (AtelGetEffectFlag(1) != 0) {
        timed_effect_ring_update(&D_01B052B8);
    }
    if (AtelGetEffectFlag(2) != 0) {
        timed_effect_ring_end(&D_01B051A8);
        timed_effect_ring_end(&D_01B052B8);
        func_01B063F0(D_01B07098, D_01B051A4);
        D_01B004B8 = &D_01B29170;
        op_oef2_set2(D_01B004B8);
        op_oef2_tex_clut_cue_multi(D_01B004B8, 0, 1000, 0x2000);
        op_oef2_tex_clut_cue_trans(0x2000);
        func_01B063F0(D_01B070B0, D_01B051A4);
        MsEffectTerminate(D_01B004B4);
        return 1;
    }
    D_01B051A4++;
    return 1;
}
