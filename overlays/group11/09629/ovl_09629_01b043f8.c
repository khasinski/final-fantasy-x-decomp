#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern void *D_01B0004C;
extern u8 D_01CE8030[];
extern u8 D_01BE8030[];
extern HeapCfg *D_01B0E49C;
extern T6_PrOps D_01B00050;
extern HeapMgr D_01B0E470;
extern u8 D_01B00B40[];

extern void ego_targets_init_battle(void);
extern void EgoTaskTag_init(void *);
extern void func_01B051E8(void *);
extern void pppFpIDoff(int);
extern void ego_effect_start_task_clear_frame(void *);

static __inline__ void call_d3a0(void *a) { void *m[1]; m[0] = a; EgoTaskTag_init(m); }
static __inline__ void call_51e8(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; func_01B051E8(m); }

int draws_sword_init(void)
{
    HeapCfg *v0;

    ego_targets_init_battle();
    D_01B0004C = D_01CE8030;
    call_d3a0(D_01B00A20);
    call_51e8(D_01B00A38, 0);
    D_01B00A38[0x1B] = 1;
    call_51e8(D_01B00A58, 0);
    op_oef2_set2(D_01B00618);
    v0 = P8ParticleConfig(D_01B00618, 0);
    D_01B0E49C = v0;
    _pppInitData(v0, &D_01B00050);
    pppInitEnv(&D_01B0E470, D_01B0E49C, D_01BE8030, 0x00100000);
    op_oef2_tex_clut_cue_multi(D_01B00618, 0, 1000, 2);
    op_oef2_sound_cue_multi(D_01B00618, 0, 1000, 2);
    pppFpIDoff(21);
    pppFpIDoff(22);
    pppFpIDoff(31);
    pppFpIDoff(32);
    pppFpIDoff(33);
    pppFpIDoff(34);
    pppFpIDoff(35);
    pppFpIDoff(36);
    pppFpIDoff(37);
    pppFpIDoff(38);
    ego_effect_start_task_clear_frame(D_01B00B40);
    return 0;
}
