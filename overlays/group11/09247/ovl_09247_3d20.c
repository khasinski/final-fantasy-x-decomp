#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x1B];
    u8 b1B;
} NodeC38;

extern void *D_01B0004C;
extern T6_PrOps D_01B00050;
extern void *D_01B00848;
extern u8 D_01B00C20[];
extern NodeC38 D_01B00C38;
extern u8 D_01B00C58[];
extern u8 D_01B01A40[];
extern HeapMgr D_01B0F750;
extern HeapCfg *D_01B0F77C;
extern void *D_01B0F780;
extern u8 D_01C05DC0[];
extern u8 D_01D05DC0[];

extern void ego_targets_init_battle(void);
extern void ego_effect_start_task(void *);
extern void func_01B05840(void *);
extern void EgoTaskTag_init(void **);

int func_01B03D20(void)
{
    void *args[2];
    void *p;
    u8 *base;

    ego_targets_init_battle();
    base = D_01D05DC0;
    D_01B0F780 = base;
    D_01B0004C = base + 0x40000;

    p = D_01B00C20;
    EgoTaskTag_init(&p);

    args[0] = &D_01B00C38;
    args[1] = 0;
    func_01B05840(args);
    D_01B00C38.b1B = 1;

    args[0] = D_01B00C58;
    args[1] = 0;
    func_01B05840(args);

    op_oef2_set2(D_01B00848);
    D_01B0F77C = P8ParticleConfig(D_01B00848, 0);
    _pppInitData(D_01B0F77C, &D_01B00050);
    pppInitEnv(&D_01B0F750, D_01B0F77C, D_01C05DC0, 0x100000);
    op_oef2_tex_clut_cue_multi(D_01B00848, 0, 0x10, 2);
    op_oef2_sound_cue_multi(D_01B00848, 0, 1000, 2);
    ego_effect_start_task(D_01B01A40);
    return 0;
}
