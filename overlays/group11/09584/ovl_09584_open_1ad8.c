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

void func_01B01190(void *arg0, void *arg1);
int func_01B023F0(char *, ...);
void func_01B02420(char *);
void func_01B024A8(void *, void *, int);
void func_01B02558(void *);
int func_01B026B0(void *);
struct Chr;
struct Chr *AtelGetCharHandleFromBindPC2(int id);
void func_001CDC58(int, int);
int func_001CDAF8(int);
void func_001CDDD8(int);

int func_01B01AD8(int a0)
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
    func_01B024A8(D_01B00DA0, D_01B007C8, 2);
    func_01B024A8(D_01B00EB0, D_01B007F8, 1);
    func_01B024A8(D_01B00FC0, D_01B00810, 10);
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

#define SHARED_FN func_01B01D30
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

int func_01B01DE8(void)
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
            D_01B00918 = op_func_before_ot_set(func_01B01190, 0, 0, 0);
            D_01B007C0++;
        }
    }
    if (AtelGetEffectFlag(3) != 0) {
        func_01B02558(D_01B00EB0);
    }
    if (AtelGetEffectFlag(2) != 0) {
        func_01B02558(D_01B00FC0);
    }
    if (AtelGetEffectFlag(1) != 0) {
        op_func_before_ot_free(D_01B00918);
        func_01B026B0(D_01B00DA0);
        func_01B026B0(D_01B00EB0);
        func_01B026B0(D_01B00FC0);
        func_01B023F0(D_01B02908, D_01B00D60);
        func_001CDDD8(D_01B00914);
        return 1;
    }
    D_01B00D60++;
    return 1;
}
