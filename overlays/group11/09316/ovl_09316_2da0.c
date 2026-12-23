#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_msg_types.h"
#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x1B];
    u8 b1B;
} Ovl908;

typedef struct {
    void *p00;
    void *p04;
} Arg8_09316_2da0;

extern T6_PrOps D_01B00050;
extern u8 D_01B008F0[];
extern Ovl908 D_01B00908;
extern u8 D_01B00928[];
extern u8 D_01B019E0[];
extern void *D_01B0004C;
extern void *D_01B00528;
extern HeapMgr D_01B0E130;
extern HeapCfg *D_01B0E15C;
extern void *D_01B0E160;
extern u8 D_01BB60D0[];
extern u8 D_01DB60D0[];

extern void ego_targets_init_battle(void);
extern void ego_effect_start_task(void *);
extern void func_01B03C08(Arg8_09316_2da0 *);
extern void EgoTaskTag_init(Arg4 *);

int leaping_swing_init(void)
{
    Arg8_09316_2da0 a0;
    Arg4 a1;
    u8 *p;

    ego_targets_init_battle();
    p = D_01DB60D0;
    D_01B0E160 = p;
    D_01B0004C = p + 0x40000;
    a1.p00 = D_01B008F0;
    EgoTaskTag_init(&a1);
    a0.p00 = &D_01B00908;
    a0.p04 = 0;
    func_01B03C08(&a0);
    D_01B00908.b1B = 1;
    a0.p00 = D_01B00928;
    a0.p04 = 0;
    func_01B03C08(&a0);
    op_oef2_set2(D_01B00528);
    D_01B0E15C = P8ParticleConfig(D_01B00528, 0);
    _pppInitData(D_01B0E15C, &D_01B00050);
    pppInitEnv(&D_01B0E130, D_01B0E15C, D_01BB60D0, 0x200000);
    op_oef2_tex_clut_cue_multi(D_01B00528, 0, 1000, 2);
    op_oef2_sound_cue_multi(D_01B00528, 0, 1000, 2);
    ego_effect_start_task(D_01B019E0);
    return 0;
}
