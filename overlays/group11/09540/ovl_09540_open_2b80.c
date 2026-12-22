#include "p8_particle_setup.h"
/* Battle-effect overlay 09540: 0x01B02B80..0x01B02F20 */
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
extern void *g_pppPacketPtr;

extern int D_01B00AD8;
extern int D_01B00ADC;
extern int D_01B00AE0;
extern void *D_01B00AE4;
extern void *D_01B00AE8;
extern int D_01B00AEC;
extern void *D_01B00AF0;
extern HeapCfg *D_01B00AF4;
extern HeapMgr D_01B00AF8;
extern T6_PrOps D_01B00040[];
extern u8 D_01B00730[];
extern u8 D_01B007D8[];
extern u8 D_01B008B0[];
extern struct Chr *D_01B01EB0;
extern int D_01B01EB4;
extern int D_01B01EB8[];
extern int D_01B01FC8[];
extern int D_01B020D8[];
extern char D_01B03440[];
extern char D_01B03450[];
extern char D_01B03460[];
extern char D_01B03470[];
extern char D_01B03480[];
extern char D_01B03490[];
extern u8 D_01B034E0[];
extern u8 D_01B55500[];

int func_01B02FE0(char *, ...);
void func_01B03010(char *);
void func_01B03038(char *, int);
void func_01B03078(int, int);
void func_01B03080(void *, void *, int);
void func_01B03130(void *);
int func_01B03288(void *);
struct Chr;
struct Chr *AtelGetCharHandleFromBindPC2(int id);
void func_001CDC58(int, int);
int func_001CDAF8(int);
void func_001CDDD8(int);

int func_01B02B80(int a0)
{
    HeapCfg *cfg;
    u8 *mem;

    func_01B02FE0(D_01B03440);
    mem = D_01B55500;
    D_01B00AE4 = mem;
    D_01B00AE8 = mem + 0x80000;
    D_01B00AF0 = D_01B034E0;
    D_01B00AEC = a0;
    op_oef2_set2(D_01B034E0);
    op_oef2_tex_clut_cue_multi(D_01B00AF0, 0, 1000, 0x2000);
    D_01B00AF4 = P8ParticleConfig(D_01B00AF0, 0);
    _pppInitData(D_01B00AF4, D_01B00040);
    pppInitEnv(&D_01B00AF8, D_01B00AF4, D_01B00AE4, 0x80000);
    BindParticleResources(&D_01B00AF8, D_01B00AF4);
    func_01B03080(D_01B01EB8, D_01B008B0, 0x17);
    func_01B03080(D_01B01FC8, D_01B007D8, 9);
    func_01B03080(D_01B020D8, D_01B00730, 7);
    D_01B01EB0 = AtelGetCharHandleFromBindPC2(0);
    if (D_01B01EB0 == 0) {
        func_01B03010(D_01B03450);
    }
    return 1;
}

int func_01B02CE8(void)
{
    return 1;
}

int func_01B02CF0(void)
{
    return 1;
}

int func_01B02CF8(void)
{
    if (D_01B00AD8 == 0) {
        if (op_et_cue_busy_check(0x2000) != 0) {
            return 1;
        }
        D_01B00AD8++;
    }
    if (D_01B00ADC == 0) {
        D_01B00ADC = 1;
        func_001CDC58(D_01B00AEC, 0);
    }
    if (D_01B00AE0 == 0) {
        if (func_001CDAF8(D_01B00AEC) > 0) {
            return ++D_01B00AE0;
        }
        return 1;
    }
    return D_01B00AE0;
}

int func_01B02DA0(void)
{
    if (D_01B00AE0 == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &D_01B00AF8;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = D_01B00AE8;
    if (AtelGetEffectFlag(0) != 0) {
        func_01B03078(0x20, 0x1A);
        func_01B03038(D_01B03460, D_01B01EB8[0]);
        func_01B03078(0x20, 0x1B);
        func_01B03038(D_01B03470, D_01B01FC8[0]);
        func_01B03078(0x20, 0x1C);
        func_01B03038(D_01B03480, D_01B020D8[0]);
        func_01B03130(D_01B01EB8);
        func_01B03130(D_01B01FC8);
        func_01B03130(D_01B020D8);
    }
    if (AtelGetEffectFlag(1) != 0) {
        func_01B03288(D_01B01EB8);
        func_01B03288(D_01B01FC8);
        func_01B03288(D_01B020D8);
        func_01B02FE0(D_01B03490, D_01B01EB4);
        func_001CDDD8(D_01B00AEC);
        return 1;
    }
    D_01B01EB4++;
    return 1;
}

int func_01B02F10(void)
{
    return 1;
}

int func_01B02F18(void)
{
    return 1;
}
