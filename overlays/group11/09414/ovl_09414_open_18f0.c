#include "p8_particle_setup.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
typedef struct {
    int unk00;
} TtArg;

typedef struct {
    int unk00;
} TtMem;

typedef struct {
    int unk00;
} PartBuf;

extern T6_PrOps D_01B00040;
extern u8 D_01B003B0;
extern u8 D_01B003C8;
extern u8 D_01B00410;
extern TtArg *D_01B0044C;
extern struct Chr *D_01B00450;
extern struct Chr *D_01B00454;
extern TtMem *D_01B0045C;
extern u8 *D_01B00460;
extern u8 *D_01B00464;
extern u8 *D_01B00468;
extern u8 *D_01B00470;
extern HeapCfg *D_01B00474;
extern HeapMgr D_01B00478;
extern u8 D_01B00730;
extern u8 D_01B00840;
extern u8 D_01B00950;
extern PartBuf *D_01B00AD0[2];
extern char D_01B02B90[];
extern char D_01B02BA0[];
extern char D_01B02BB0[];
extern TtMem D_01B02D50;
extern u8 D_01B41C80;

extern int func_01B01EB0(char *, ...);
extern void func_01B01EE0(char *, ...);
extern void timed_effect_ring_init(void *, void *, int);
struct Chr;
extern struct Chr *AtelGetCharHandleFromBindPC2(int id);

int sahagin_eaten_effect_init(TtArg *a0)
{
    func_01B01EB0(D_01B02B90);
    D_01B0044C = a0;
    D_01B00460 = &D_01B41C80;
    D_01B00464 = D_01B00460 + 0x80000;
    D_01B00468 = D_01B00464 + 0x80000;
    D_01B00470 = D_01B00468 + 0x80000;
    D_01B00AD0[0] = (PartBuf *)D_01B00470;
    D_01B00AD0[1] = (PartBuf *)(D_01B00470 + 0x17700);
    D_01B0045C = &D_01B02D50;
    op_oef2_set2(D_01B0045C);
    op_oef2_tex_clut_cue_multi(D_01B0045C, 0, 1000, 0x2000);
    D_01B00474 = P8ParticleConfig(D_01B0045C, 0);
    _pppInitData(D_01B00474, &D_01B00040);
    pppInitEnv(&D_01B00478, D_01B00474, D_01B00460, 0x80000);
    BindParticleResources(&D_01B00478, D_01B00474);
    timed_effect_ring_init(&D_01B00730, &D_01B003B0, 1);
    timed_effect_ring_init(&D_01B00840, &D_01B003C8, 3);
    timed_effect_ring_init(&D_01B00950, &D_01B00410, 2);
    D_01B00450 = AtelGetCharHandleFromBindPC2(0x17);
    if (D_01B00450 == 0) {
        func_01B01EE0(D_01B02BA0);
    }
    D_01B00454 = AtelGetCharHandleFromBindPC2(0x14);
    if (D_01B00454 == 0) {
        func_01B01EE0(D_01B02BB0);
    }
    return 1;
}
