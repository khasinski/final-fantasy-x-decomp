#include "common.h"
#include "shared/particle/particle_resource_bindings.h"
#include "ffx/oef2.h"

extern u8 arena_base[], effect_set_data[];
extern u8 *arena_start;
extern u8 *arena_second;
extern u8 *arena_third;
extern u8 *arena_fourth;
extern void *effect_set;
extern int effect_id;
extern void *sound_resource_0, *sound_resource_1;
extern T6_PrOps particle_data_header[];
extern HeapCfg *particle_data;
extern HeapMgr particle_environment;
extern int character_id, target_count;
struct Chr;
extern struct Chr *character_handle;
extern void *targets;
extern u8 effect_transform[], effect_group[], effect_group_data[];
extern void op_oef2_set2(char *);
extern int op_oef2_tex_clut_cue_multi(void *, u16, u16, int);
struct Oef2Hdr;
extern int op_oef2_sound_cue_multi(struct Oef2Hdr *, u16, u16, int);
extern void *op_oef2_a_get(struct Oef2Hdr *, int, int);
extern int Ch_DataRead(int);
extern void ChN_ReadSystemMGRPstart(int, int);
extern int MsGetEff2Chr(int);
extern struct Chr *MsGetChrHandle(int);
extern void *MsGetTargetRandomList(int, int *, int);
extern void init_transform(void *, void *);
extern void timed_effect_ring_init_quiet(void *, void *, int);

static __inline__ void get_targets(void **out, int id, int *count)
{
    *out = MsGetTargetRandomList(id, count, 0);
}

static __inline__ void load_se(void **dst, void *res, int idx)
{
    *dst = op_oef2_a_get(res, OEF2_TABLE_SOUNDS, idx);
}

static __inline__ void init_resources(u8 **work, int id, u8 **middle, u8 *arena, void **set, int *id_slot, u8 **end, u8 **last)
{
    *work = arena;
    *middle = arena + 0x80000;
    *end = arena + 0x100000;
    *last = arena + 0x180000;
    *set = effect_set_data;
    *id_slot = id;
}

int EFFECT_SETUP(int id)
{
    int n;
#ifdef FFX_EFFECT_JP
    effect_id = id;
    arena_start = arena_base;
    arena_second = arena_start + 0x80000;
    arena_third = arena_second + 0x80000;
    arena_fourth = arena_third + 0x80000;
    effect_set = effect_set_data;
#else
    init_resources(&arena_start, id, &arena_second, arena_base, &effect_set, &effect_id, &arena_third, &arena_fourth);
#endif
    op_oef2_set2((char *)effect_set_data);
    op_oef2_tex_clut_cue_multi(effect_set, 0, 1000, 0x2000);
    op_oef2_sound_cue_multi(effect_set, 0, 1000, 0x2000);
    load_se(&sound_resource_0, effect_set, 0);
    load_se(&sound_resource_1, effect_set, 1);
    particle_data = op_oef2_a_get(effect_set, OEF2_TABLE_PARTICLES, 0);
    _pppInitData(particle_data, particle_data_header);
    pppInitEnv(&particle_environment, particle_data, arena_start, 0x80000);
    BindParticleResources(&particle_environment, particle_data);
    Ch_DataRead(0x3015);
    ChN_ReadSystemMGRPstart(0x3015, 1);
    character_id = MsGetEff2Chr(effect_id);
    character_handle = MsGetChrHandle(character_id);
    get_targets(&targets, effect_id, &target_count);
#ifdef FFX_EFFECT_JP
    for (n = 0; n < target_count; n++) {
    }
#else
    n = target_count;
    if (n > 0) {
        do {
            n--;
        } while (n != 0);
    }
#endif
    init_transform(effect_transform, character_handle);
    timed_effect_ring_init_quiet(effect_group, effect_group_data, EFFECT_COUNT);
    return 1;
}
