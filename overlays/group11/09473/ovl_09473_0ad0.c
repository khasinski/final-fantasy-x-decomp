#include "p8_particle_setup.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern u8 D_01B6E300[];
extern struct Oef2Hdr D_01B01CD0;
extern T6_PrOps D_01B00040[];
extern u8 D_01B00658[];
extern u8 D_01B00770[];

extern u8 *D_01B00694;
extern u8 *D_01B00698;
extern int D_01B0069C;
extern struct Oef2Hdr *D_01B006A0;
extern void *D_01B006A4;
extern HeapCfg *D_01B006AC;
extern HeapMgr D_01B006B0;
extern int D_01B00764;
extern struct Chr *D_01B00760;

extern void timed_effect_ring_init_quiet(void *, void *, int);

static __inline__ void load_se(void **dst, void *res, int idx)
{
    *dst = op_oef2_a_get(res, 6, idx);
}

static __inline__ void init_resources(u8 **work, int id, u8 **end, u8 *arena, int *id_slot)
{
    *end = arena + 0x80000;
    D_01B006A0 = &D_01B01CD0;
    *work = arena;
    *id_slot = id;
}

int instant_death_init(int a0)
{
    int target_count;
    u8 *targets;

    init_resources(&D_01B00694, a0, &D_01B00698, D_01B6E300, &D_01B0069C);
    op_oef2_set2((char *)D_01B006A0);
    op_oef2_tex_clut_cue_multi(D_01B006A0, 0, 1000, 0x2000);
    op_oef2_sound_cue_multi(D_01B006A0, 0, 1000, 0x2000);
    load_se(&D_01B006A4, D_01B006A0, 0);
    D_01B006AC = P8ParticleConfig(D_01B006A0, 0);
    _pppInitData(D_01B006AC, D_01B00040);
    pppInitEnv(&D_01B006B0, D_01B006AC, D_01B00694, 0x80000);
    BindParticleResources(&D_01B006B0, D_01B006AC);
    timed_effect_ring_init_quiet(D_01B00770, D_01B00658, 2);
    targets = MsGetTargetList(D_01B0069C, &target_count);
    D_01B00764 = *targets;
    D_01B00760 = MsGetChrHandle(D_01B00764);
    return 1;
}
