#include "common.h"
#include "ffx/oef2.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x14];
    int first;
    void **second;
    char *third;
} ParticleData_09395;

typedef struct {
    u8 pad00[0x20];
    int first;
    void **second;
    char *third;
} ParticleEnvironment_09395;

extern u8 g_work_mem[], g_effect_oef2_data[], g_particle_prop_ops[], g_effect_timeline[];
extern u8 *g_particle_heap_buf, *g_ppp_packet_buf, *g_model_draw_work_buf, *g_reaper_mdc_buf, *g_anim_particle_packet_buf, *g_anim_particle_buf;
extern int g_effect_id;
extern void *g_effect_oef2, *g_sound_cue_0, *g_sound_cue_1, *g_sound_cue_2, *g_wisp_particles;
extern ParticleData_09395 *g_particle_cfg;
extern ParticleEnvironment_09395 g_particle_heap_mgr;
extern u8 *g_target_chr_ids;
extern int g_target_count, g_target_death_flags[3], g_no_target_dies, g_flash_frames, g_tt_scene;
extern float g_reaper_pos[4];
extern void _pppInitData(void *, void *);
extern void pppInitEnv(void *, void *, void *, int);
extern int Ch_DataRead(int);
extern void ChN_ReadSystemMGRPstart(int, int);
extern u8 *MsGetTargetSortList(int, int *, int);
extern void timed_effect_ring_init_quiet(void *, void *, int);

static __inline__ void load_se(void **slot, void *res, int i)
{
    *slot = op_oef2_a_get(res, 6, i);
}

static __inline__ void init_resources(u8 **work, int id, u8 **middle, u8 *arena,
                                     int *id_slot, u8 **third, u8 **fourth, u8 **fifth, u8 **last, void **oef2)
{
    *work = arena;
    *id_slot = id;
    *middle = arena + 0x80000;
    *third = arena + 0x100000;
    *fourth = arena + 0x180000;
    *fifth = arena + 0x200000;
    *last = arena + 0x280000;
    *oef2 = g_effect_oef2_data;
}

static __inline__ void apply_resources(int first, void **slot, void **second, void *arena, char *third)
{
    g_particle_heap_mgr.first = first;
    g_particle_heap_mgr.second = second;
    g_particle_heap_mgr.third = third;
    *slot = arena;
}

int mega_death_effect_setup(int effect)
{
    int i;
    u32 hit;

    init_resources(&g_particle_heap_buf, effect, &g_ppp_packet_buf, g_work_mem,
                   &g_effect_id, &g_model_draw_work_buf, &g_anim_particle_packet_buf, &g_anim_particle_buf, &g_reaper_mdc_buf, &g_effect_oef2);
    op_oef2_set2((char *)g_effect_oef2_data);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    load_se(&g_sound_cue_0, g_effect_oef2, 0);
    load_se(&g_sound_cue_1, g_effect_oef2, 1);
    load_se(&g_sound_cue_2, g_effect_oef2, 2);
    g_particle_cfg = op_oef2_a_get(g_effect_oef2, 8, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    apply_resources(g_particle_cfg->first, &g_wisp_particles, g_particle_cfg->second,
                    g_anim_particle_buf, g_particle_cfg->third);
    Ch_DataRead(0x3015);
    ChN_ReadSystemMGRPstart(0x3015, 1);
    g_target_chr_ids = MsGetTargetSortList(g_effect_id, &g_target_count, 0);
    memset(g_target_death_flags, 0, sizeof(g_target_death_flags));
    for (i = 0; i < g_target_count; i++) {
        MsGetDamageStatus(g_effect_id, g_target_chr_ids[i], &hit, 0, 0, 0, 0, 0);
        g_target_death_flags[i] = hit & 1;
    }
    /* The original performs a separate pass over the target count here. */
    for (i = 0; i < g_target_count; i++) {
    }
    g_no_target_dies = 1;
    for (i = 0; i < g_target_count; i++) {
        if (g_target_death_flags[i]) {
            g_no_target_dies = 0;
        }
    }
    g_flash_frames = 0;
    timed_effect_ring_init_quiet(&g_tt_scene, g_effect_timeline, 16);
    g_reaper_pos[0] = 0.0f;
    g_reaper_pos[1] = -30.0f;
    g_reaper_pos[2] = -54.0f;
    g_reaper_pos[3] = 0.0f;
    MsEffectSetCameraBufFloat(0, g_reaper_pos[0]);
    MsEffectSetCameraBufFloat(1, g_reaper_pos[1]);
    MsEffectSetCameraBufFloat(2, g_reaper_pos[2]);
    return 1;
}
