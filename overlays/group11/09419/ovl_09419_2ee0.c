#include "p8_particle_setup.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    s16 s00;
    s16 s02;
    u8 pad04[0x2C];
} PtHeader;

extern T6_PrOps D_01B00040;
extern u8 D_01B005B8;
extern u8 D_01B00600;
extern u8 D_01B00630;
extern u8 D_01B00708;
extern u8 *D_01B007C4;
extern u8 *D_01B007C8;
extern u8 *D_01B007CC;
extern u8 *D_01B007D4;
extern HeapCfg *D_01B007E0;
extern HeapMgr D_01B007E8;
extern PtHeader D_01B00FA0;
extern u8 *D_01B00FD4;
extern void *D_01B01054;
extern u8 D_01B01060;
extern u8 D_01B01170;
extern u8 D_01B01280;
extern u8 D_01B01390;
extern char D_01B04228[];
extern char D_01B04238[];
extern u8 D_01B043E0;
extern u8 D_01B5FB10;

extern int func_01B03408(char *, ...);
extern void timed_effect_ring_init(void *, void *, int);
extern void *AtelGetCharHandleFromBindPC2(int);

int geosgano_escape_effect_init(int a0)
{
    func_01B03408(D_01B04228);
    D_01B007C4 = &D_01B5FB10;
    D_01B007C8 = D_01B007C4 + 0x80000;
    D_01B007CC = D_01B007C8 + 0x80000;
    D_01B007D4 = D_01B007CC + 0x80000;
    D_01B00FD4 = D_01B007D4;
    D_01B007D8 = a0;
    D_01B007DC = &D_01B043E0;
    op_oef2_set2(D_01B007DC);
    op_oef2_tex_clut_cue_multi(D_01B007DC, 0, 1000, 0x2000);
    D_01B007E0 = P8ParticleConfig(D_01B007DC, 0);
    _pppInitData(D_01B007E0, &D_01B00040);
    pppInitEnv(&D_01B007E8, D_01B007E0, D_01B007C4, 0x80000);
    BindParticleResources(&D_01B007E8, D_01B007E0);
    func_002EF0D0(&D_01B00FA0, 0, 0x30);
    D_01B00FA0.s02 = 0x80;
    timed_effect_ring_init(&D_01B01060, &D_01B005B8, 3);
    timed_effect_ring_init(&D_01B01170, &D_01B00600, 2);
    timed_effect_ring_init(&D_01B01280, &D_01B00630, 9);
    timed_effect_ring_init(&D_01B01390, &D_01B00708, 2);
    D_01B01054 = AtelGetCharHandleFromBindPC2(0);
    if (D_01B01054 == 0) {
        func_01B03438(D_01B04238);
    }
    return 1;
}
