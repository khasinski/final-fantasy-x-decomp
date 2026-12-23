#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_msg_types.h"
#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x1B];
    u8 b1B;
} Ovl9A8;

typedef struct {
    void *p00;
    void *p04;
} Arg8_09317_4498;

extern T6_PrOps D_01B00050;
extern u8 D_01B00990[];
extern Ovl9A8 D_01B009A8;
extern u8 D_01B009C8[];
extern u8 D_01B02270[];
extern void *D_01B0004C;
extern void *D_01B005C8;
extern HeapMgr D_01B0EE70;
extern HeapCfg *D_01B0EE9C;
extern void *D_01B0EEA0;
extern u8 D_01BC4920[];
extern u8 D_01DC4920[];

extern void ego_targets_init_battle(void);
extern void ego_effect_start_task(void *);
extern void func_01B05C18(Arg8_09317_4498 *);
extern void EgoTaskTag_init(Arg4 *);

int double_reaper_init(void)
{
    Arg8_09317_4498 a0;
    Arg4 a1;
    u8 *p;

    ego_targets_init_battle();
    p = D_01DC4920;
    D_01B0EEA0 = p;
    D_01B0004C = p + 0x40000;
    a1.p00 = D_01B00990;
    EgoTaskTag_init(&a1);
    a0.p00 = &D_01B009A8;
    a0.p04 = 0;
    func_01B05C18(&a0);
    D_01B009A8.b1B = 1;
    a0.p00 = D_01B009C8;
    a0.p04 = 0;
    func_01B05C18(&a0);
    op_oef2_set2(D_01B005C8);
    D_01B0EE9C = P8ParticleConfig(D_01B005C8, 0);
    _pppInitData(D_01B0EE9C, &D_01B00050);
    pppInitEnv(&D_01B0EE70, D_01B0EE9C, D_01BC4920, 0x200000);
    op_oef2_tex_clut_cue_multi(D_01B005C8, 0, 1000, 2);
    op_oef2_sound_cue_multi(D_01B005C8, 0, 1000, 2);
    ego_effect_start_task(D_01B02270);
    return 0;
}
