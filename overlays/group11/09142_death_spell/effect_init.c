/* Effect 09142 (Death; also Farplane Shadow): setup. It loads character model 0x3015, called the reaper in this code,
 * places it close to the first target and hands its position to the battle camera. If the command will inflict Death
 * on the target, a timeline of 8 steps runs, else one of 6: a particle part, then the model on a darkened map,
 * particles on one of its bones, the damage and the fade of the model. The long one adds two particle parts. */
#include "ffx/oef2.h"
#include "shared/particle/particle_resource_bindings.h"

#include "shared/battle/resident_api.h"

#ifdef FFX_EFFECT_JP
extern struct Chr *g_target_chr;
#define DEATH_TARGET_HANDLE g_target_chr
#else
typedef struct {
    struct Chr *handle;
} DeathTarget;

extern DeathTarget g_target_chr;
#define DEATH_TARGET_HANDLE g_target_chr.handle

#if defined(__R5900__)
typedef char DeathTargetLayout[
    sizeof(DeathTarget) == 4 && offsetof(DeathTarget, handle) == 0 ? 1 : -1];
#endif
#endif

extern u8 g_work_mem[], g_effect_oef2_data[];
extern T6_PrOps g_particle_prop_ops[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 *g_model_draw_work_buf;
extern u8 *g_reaper_mdc_buf;
extern void *g_effect_oef2;
extern int g_effect_id;
extern void *g_sound_cue_0, *g_sound_cue_1;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern int g_caster_id, D_01B00A98;
extern void *D_01B00A9C;
extern float g_target_optpos16[4];
extern u8 g_target_dies_tt_scene[], g_target_dies_effect_timeline[];
extern int MsGetEff2Chr(int);
extern void timed_effect_ring_init_quiet(void *, void *, int);

extern void *g_sound_cue_2, *g_sound_cue_3;
extern int g_target_id, g_target_dies;
extern float g_target_thickness, g_target_height, g_reaper_tilt_supplement_deg;
extern float g_reaper_pos[4], g_reaper_scale[4], g_target_root_pos[4], g_target_neg_z_axis[4], g_camera_point_neg_z[4], g_camera_point_pos_z[4], g_camera_point_neg_x[4], g_camera_point_pos_x[4];
extern u8 g_reaper_org_mtx[], g_target_survives_tt_scene[], g_target_survives_effect_timeline[];
extern float Ch_GetThicknessBtl(void *);
extern int effect_chr_get_team_side(int);
extern void death_compute_target_front_pos(void *, void *);
extern void death_compute_caster_to_target_pos(void *, void *);
extern void death_build_reaper_mtx(void *, void *);
extern void death_compute_cardinal_offsets(void *);
#ifdef FFX_EFFECT_JP
extern void death_debug_vector(char *name, float *vec);
#endif

static __inline__ void load_se(void **dst, void *res, int idx)
{
    *dst = op_oef2_a_get(res, OEF2_TABLE_SOUNDS, idx);
}

static __inline__ void init_resources(u8 **work, int id, u8 **middle, u8 *arena, int *id_slot, u8 **end, u8 **last, void **oef2)
{
    *work = arena;
    *id_slot = id;
    *middle = arena + 0x80000;
#ifdef FFX_EFFECT_JP
    *end = *middle + 0x80000;
    *last = *end + 0x80000;
#else
    *end = arena + 0x100000;
    *last = arena + 0x180000;
#endif
    *oef2 = g_effect_oef2_data;
}

int death_effect_setup(int id)
{
    float transform[4][4] __attribute__((aligned(16)));
    float scale[4] __attribute__((aligned(16)));
    struct { int source, target; } sides;
    struct { int count; int flags; } info __attribute__((aligned(16)));
    u8 *targets;
    init_resources(&g_particle_heap_buf, id, &g_ppp_packet_buf, g_work_mem, &g_effect_id, &g_model_draw_work_buf, &g_reaper_mdc_buf, &g_effect_oef2);
    op_oef2_set2((char *)g_effect_oef2_data);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    load_se(&g_sound_cue_0, g_effect_oef2, 0);
    load_se(&g_sound_cue_1, g_effect_oef2, 1);
    load_se(&g_sound_cue_2, g_effect_oef2, 2);
    load_se(&g_sound_cue_3, g_effect_oef2, 3);
    g_particle_cfg = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_PARTICLES, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
    ChN_ReadSystemMGRPstart(0x3015, 1);
    Ch_DataRead(0x3015);
    g_caster_id = MsGetEff2Chr(g_effect_id);
    targets = MsGetTargetList(g_effect_id, &info.count);
    g_target_id = *targets;
    DEATH_TARGET_HANDLE = MsGetChrHandle(g_target_id);
    Ch_GetRootGlobalMatrix(DEATH_TARGET_HANDLE, transform);
    sceVu0CopyVector(g_target_neg_z_axis, transform[2]);
    sceVu0Normalize(g_target_neg_z_axis, g_target_neg_z_axis);
    sceVu0ScaleVectorXYZ(g_target_neg_z_axis, g_target_neg_z_axis, -1.0f);
    sceVu0CopyVector(g_target_root_pos, transform[3]);
    g_target_thickness = Ch_GetThicknessBtl(DEATH_TARGET_HANDLE);
    g_target_height = Ch_GetFixHeight(DEATH_TARGET_HANDLE);
    sides.source = effect_chr_get_team_side(g_caster_id);
    sides.target = effect_chr_get_team_side(g_target_id);
    if (sides.source == 1 && sides.target == 1) {
        death_compute_target_front_pos(g_reaper_pos, DEATH_TARGET_HANDLE);
    } else if (sides.source == 0 && sides.target == 0) {
        death_compute_target_front_pos(g_reaper_pos, DEATH_TARGET_HANDLE);
    } else {
        death_compute_caster_to_target_pos(g_reaper_pos, DEATH_TARGET_HANDLE);
    }
    g_reaper_scale[0] = 1.0f;
    g_reaper_scale[1] = 1.0f;
    g_reaper_scale[2] = 1.0f;
    g_reaper_scale[3] = 1.0f;
    scale[0] = 0.0010000001f;
    scale[1] = 0.0010000001f;
    scale[2] = 0.0010000001f;
    scale[3] = 1.0f;
    Ch_OptposGet(DEATH_TARGET_HANDLE, 0x10, g_target_optpos16);
    death_build_reaper_mtx(g_reaper_org_mtx, scale);
    death_compute_cardinal_offsets(g_reaper_org_mtx);
    MsEffectSetCameraBufFloat(0, g_reaper_pos[0]);
    MsEffectSetCameraBufFloat(1, g_reaper_pos[1]);
    MsEffectSetCameraBufFloat(2, g_reaper_pos[2]);
    MsEffectSetCameraBufFloat(3, g_target_optpos16[0]);
    MsEffectSetCameraBufFloat(4, g_target_optpos16[1]);
    MsEffectSetCameraBufFloat(5, g_target_optpos16[2]);
    MsEffectSetCameraBufFloat(6, g_camera_point_neg_z[0]);
    MsEffectSetCameraBufFloat(7, g_camera_point_neg_z[2]);
    MsEffectSetCameraBufFloat(8, g_camera_point_pos_z[0]);
    MsEffectSetCameraBufFloat(9, g_camera_point_pos_z[2]);
    MsEffectSetCameraBufFloat(10, g_camera_point_pos_x[0]);
    MsEffectSetCameraBufFloat(11, g_camera_point_pos_x[2]);
    MsEffectSetCameraBufFloat(12, g_camera_point_neg_x[0]);
    MsEffectSetCameraBufFloat(13, g_camera_point_neg_x[2]);
    MsEffectSetCameraBufFloat(14, g_reaper_tilt_supplement_deg);
#ifdef FFX_EFFECT_JP
    death_debug_vector("send cam chr_pos", g_reaper_pos);
    death_debug_vector("send cam targhit_pos", g_target_optpos16);
    death_debug_vector("send cam cam_front", g_camera_point_neg_z);
    death_debug_vector("send cam cam_back", g_camera_point_pos_z);
    death_debug_vector("send cam cam_left", g_camera_point_pos_x);
    death_debug_vector("send cam cam_right", g_camera_point_neg_x);
#endif
    MsGetDamageStatus(g_effect_id, g_target_id, &info.flags, 0, 0, 0, 0, 0);
    g_target_dies = info.flags & 1;
    if (g_target_dies != 0) {
        timed_effect_ring_init_quiet(g_target_dies_tt_scene, g_target_dies_effect_timeline, 8);
    } else {
        timed_effect_ring_init_quiet(g_target_survives_tt_scene, g_target_survives_effect_timeline, 6);
    }
    return 1;
}
