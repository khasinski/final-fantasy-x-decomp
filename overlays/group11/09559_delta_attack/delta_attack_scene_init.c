#include "shared/particle/particle_resource_bindings.h"
#include "ffx/oef2.h"
#include "shared/battle/oef_overlay.h"
#include "ffx/op_timed.h"
#include "shared/battle/formation/formation_camera_state.h"
#include "camera_script.h"

extern int g_effect_id;
extern Slot80 g_opening_part;
extern Slot80 g_opening_ground_part;
extern Slot80 g_map_hidden_part;
extern Slot80 g_party_parts[3];
extern Slot80 g_gather_shrink_part;
extern Slot80 g_world_origin_part;
extern Slot80 g_projectile_part;
extern Slot80 g_projectile_target_part;
extern Slot80 g_impact_part;
extern Slot80 g_curve_endpoint_parts[3];
extern Slot80 g_scene_center_part;
extern Slot80 g_finale_party0_part;
extern Slot80 g_finale_party2_part;
extern Slot80 g_after_ot3d_part;

extern void *g_opening_sound;
extern void *g_gather_sound;
extern void *g_climb_sound;
extern void *g_ascent_sound;
extern void *g_projectile_sound;
extern void *g_impact_sound;
extern void *g_beam_triangle_sound;
extern void *g_burst_sound;
extern void *g_finale_sound;
extern void *g_short_burst_sound;
extern void *g_short_finale_sound;
extern void *g_vibrate_bank;
extern void *g_stage_texture_oef2;
extern void *g_sound_oef2;

extern int g_draw_frame_count;
extern int g_scene_state;
extern s16 g_opening_started;
extern s16 g_opening_wait_started;
extern s16 g_gather_started;
extern s16 g_climb_started;
extern s16 g_ascent_started;
extern s16 g_projectile_started;
extern s16 g_party_rays_started;
extern s16 g_beam_triangle_started;
extern s16 g_burst_started;
extern s16 g_sparks_started;
extern s16 g_finale_started;
extern s16 g_opening_frames_left;
extern s16 g_opening_wait_frames_left;
extern s16 g_gather_frames_left;
extern s16 g_climb_frames_left;
extern s16 g_ascent_frames_left;
extern s16 g_projectile_frames_left;
extern s16 g_party_rays_frames_left;
extern s16 g_beam_triangle_frames_left;
extern s16 g_burst_frames_left;
extern s16 g_sparks_frames_left;
extern s16 g_finale_frames_left;
extern s16 g_opening_frame;
extern s16 g_opening_wait_frame;
extern s16 g_gather_frame;
extern s16 g_climb_frame;
extern s16 g_ascent_frame;
extern s16 g_projectile_frame;
extern s16 g_party_rays_frame;
extern s16 g_beam_triangle_frame;
extern s16 g_burst_frame;
extern s16 g_sparks_frame;
extern s16 g_finale_frame;
extern s16 g_finale_shake_frame;
extern s16 g_burst_hits_left;
extern s16 g_burst_hit_delay_frames;

extern float g_scene_center[4];
extern float g_initial_scene_center[16];
extern int g_other_actor_count;
extern int g_particles_ready;
extern int g_after_ot3d_handle;
extern int g_is_battle_567_0;
extern int g_is_battle_583_0;
extern int g_is_battle_586_0;
extern SceneActor g_caster_actors[3];
extern SceneActor g_target_actors[];
extern SceneActor g_other_actors[];
extern SceneActor g_summoner_actor;
extern u8 g_sound_oef2_data[];
extern u8 g_stage_texture_oef2_data[];

int MsBattleGetNum(void);
int MsGetRamChrMonster(int);
float MsGetChrGround(int);
void sceVu0CopyVector(float *, float *);
int MsGetSummonerNum(int);
u8 *MsGetBattleList(int, int *);
int MsGetDamageInfo(int a, int b, int *outA, int *outB, int *outC);

void scene_actor_init_from_chr(SceneActor *);
SceneActor *scene_actor_find_by_id(SceneActor *, int, int);
void scene_cue_dual_oef2_textures(void);
void effect_camera_init_prio8(int);
int effect_camera_set_active(int);
void scene_slot80_pool_clear(void);
void scene_curve_pool_init(void);
void scene_slot64_pool_clear(void);
void scene_after_ot3d_draw_pools(void *, void *);

int delta_attack_init(int eff_id)
{
    int btl_cnt;
    u8 *tgt_list;
    u8 *btl_list;
    int i;

    g_effect_id = eff_id;
    g_draw_frame_count = 0;

    if (MsBattleGetNum() == 0x02350000) {
        g_is_battle_565_0 = 1;
    } else {
        g_is_battle_565_0 = 0;
    }
    if (MsBattleGetNum() == 0x02360000) {
        g_is_battle_566_0 = 1;
    } else {
        g_is_battle_566_0 = 0;
    }
    if (MsBattleGetNum() == 0x02370000) {
        g_is_battle_567_0 = 1;
    } else {
        g_is_battle_567_0 = 0;
    }
    if (MsBattleGetNum() == 0x02470000) {
        g_is_battle_583_0 = 1;
    } else {
        g_is_battle_583_0 = 0;
    }
    if (MsBattleGetNum() == 0x024A0000) {
        g_is_battle_586_0 = 1;
    } else {
        g_is_battle_586_0 = 0;
    }
#ifndef FFX_EFFECT_EARLY_DELTA
    if (MsBattleGetNum() == 0x018B0046) {
        g_is_battle_395_70 = 1;
    } else {
        g_is_battle_395_70 = 0;
    }
#endif

    g_caster_actors[0].id = MsGetEff2Chr(g_effect_id);
    if (MsGetRamChrMonster(g_caster_actors[0].id) == 0) {
        g_caster_actors[1].id = g_caster_actors[0].id + 1;
        g_caster_actors[2].id = g_caster_actors[0].id + 2;
    } else {
        g_caster_actors[1].id = g_caster_actors[0].id - 1;
        g_caster_actors[2].id = g_caster_actors[0].id - 2;
    }

    for (i = 0; i < 3; i++) {
        SceneActor *p = &g_caster_actors[i];
        scene_actor_init_from_chr(p);
        g_scene_center[0] += p->position.pos[0];
        g_scene_center[2] += p->position.pos[2];
    }
    g_scene_center[0] /= 3.0f;
    g_scene_center[2] /= 3.0f;
    g_scene_center[1] = MsGetChrGround(g_caster_actors[0].id);
    g_scene_center[3] = 1.0f;
    if (g_is_battle_565_0 != 0) {
        g_scene_center[0] = g_caster_actors[0].position.pos[0];
        g_scene_center[2] = g_caster_actors[0].position.pos[2];
    }
    sceVu0CopyVector(g_initial_scene_center, g_scene_center);

    tgt_list = MsGetTargetList(g_effect_id, &g_target_count);
    for (i = 0; i < g_target_count; i++) {
        g_target_actors[i].id = tgt_list[i];
        scene_actor_init_from_chr(&g_target_actors[i]);
    }

    if (MsGetRamChrMonster(g_caster_actors[0].id) == 0) {
        g_summoner_actor.id = MsGetSummonerNum(g_caster_actors[0].id);
    } else {
        g_summoner_actor.id = 0xFF;
    }
    scene_actor_init_from_chr(&g_summoner_actor);

    btl_list = MsGetBattleList(16, &btl_cnt);
    g_other_actor_count = 0;
    for (i = 0; i < btl_cnt; i++) {
        int c = btl_list[i];
        if (scene_actor_find_by_id(g_caster_actors, 3, c) == 0 &&
            scene_actor_find_by_id(g_target_actors, g_target_count, c) == 0 &&
            scene_actor_find_by_id(&g_summoner_actor, 1, c) == 0) {
            SceneActor *p = &g_other_actors[g_other_actor_count++];
            p->id = c;
            scene_actor_init_from_chr(p);
        }
    }

    scene_cue_dual_oef2_textures();
    g_stage_texture_oef2 = g_stage_texture_oef2_data;
    op_oef2_set2(g_stage_texture_oef2_data);
    g_sound_oef2 = g_sound_oef2_data;
    op_oef2_set2(g_sound_oef2_data);
    g_opening_sound = op_oef2_a_get(g_sound_oef2, OEF2_TABLE_SOUNDS, 0);
    g_gather_sound = op_oef2_a_get(g_sound_oef2, OEF2_TABLE_SOUNDS, 1);
    g_climb_sound = op_oef2_a_get(g_sound_oef2, OEF2_TABLE_SOUNDS, 2);
    g_ascent_sound = op_oef2_a_get(g_sound_oef2, OEF2_TABLE_SOUNDS, 3);
    g_projectile_sound = op_oef2_a_get(g_sound_oef2, OEF2_TABLE_SOUNDS, 4);
    g_impact_sound = op_oef2_a_get(g_sound_oef2, OEF2_TABLE_SOUNDS, 5);
    g_beam_triangle_sound = op_oef2_a_get(g_sound_oef2, OEF2_TABLE_SOUNDS, 6);
    g_burst_sound = op_oef2_a_get(g_sound_oef2, OEF2_TABLE_SOUNDS, 7);
    g_finale_sound = op_oef2_a_get(g_sound_oef2, OEF2_TABLE_SOUNDS, 8);
    g_short_burst_sound = op_oef2_a_get(g_sound_oef2, OEF2_TABLE_SOUNDS, 9);
    g_short_finale_sound = op_oef2_a_get(g_sound_oef2, OEF2_TABLE_SOUNDS, 10);
    op_oef2_sound_cue_multi(g_sound_oef2, 0, 10, 0x100);
    g_vibrate_bank = op_oef2_a_get(g_sound_oef2, OEF2_TABLE_VIBRATIONS, 0);

    g_finale_frame = 0;
    g_sparks_frame = 0;
    g_burst_frame = 0;
    g_beam_triangle_frame = 0;
    g_party_rays_frame = 0;
    g_projectile_frame = 0;
    g_ascent_frame = 0;
    g_climb_frame = 0;
    g_gather_frame = 0;
    g_opening_wait_frame = 0;
    g_opening_frame = 0;
    g_finale_frames_left = 0;
    g_sparks_frames_left = 0;
    g_burst_frames_left = 0;
    g_beam_triangle_frames_left = 0;
    g_party_rays_frames_left = 0;
    g_projectile_frames_left = 0;
    g_ascent_frames_left = 0;
    g_climb_frames_left = 0;
    g_gather_frames_left = 0;
    g_opening_wait_frames_left = 0;
    g_opening_frames_left = 0;
    g_finale_started = 0;
    g_sparks_started = 0;
    g_burst_started = 0;
    g_beam_triangle_started = 0;
    g_party_rays_started = 0;
    g_projectile_started = 0;
    g_ascent_started = 0;
    g_climb_started = 0;
    g_gather_started = 0;
    g_opening_wait_started = 0;
    g_opening_started = 0;
    g_finale_shake_frame = 0x7FFF;

#ifndef FFX_EFFECT_EARLY_DELTA
    MsGetDamageInfo(g_effect_id, g_target_actors[0].id, 0, 0, 0);
    {
        int t = g_target_count;
        g_burst_hits_left = t * 5;
    }
#endif

    g_opening_part.slotIndex = g_opening_ground_part.slotIndex = g_map_hidden_part.slotIndex =
    g_party_parts[0].slotIndex = g_party_parts[1].slotIndex = g_party_parts[2].slotIndex =
    g_gather_shrink_part.slotIndex = g_world_origin_part.slotIndex = g_projectile_part.slotIndex =
    g_projectile_target_part.slotIndex = g_impact_part.slotIndex =
    g_curve_endpoint_parts[0].slotIndex = g_curve_endpoint_parts[1].slotIndex = g_curve_endpoint_parts[2].slotIndex =
    g_scene_center_part.slotIndex = g_finale_party0_part.slotIndex = g_finale_party2_part.slotIndex = g_after_ot3d_part.slotIndex =
#ifndef FFX_EFFECT_EARLY_DELTA
    g_burst_hit_delay_frames =
#endif
    0;

    g_scene_state = 0;
    g_particles_ready = 0;
    effect_camera_init_prio8(0);
    effect_camera_set_active(0);
    scene_slot80_pool_clear();
    scene_curve_pool_init();
    scene_slot64_pool_clear();
    g_after_ot3d_handle = op_func_after_ot3d_set(scene_after_ot3d_draw_pools, 0, 0, 0);
    return 0;
}
