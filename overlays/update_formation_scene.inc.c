/* Formation, staged effects and actor motion shared by overlays 09559, 09655, 09711 and 09712.
 * Build with -Btools/cc/ee-as-delay-r5900/: the stock assembler pads backward branches with nops. */
#include "common.h"
#include "ffx/op_timed.h"
#include "vu0.h"
#include "vu0_overlay.h"
typedef struct {
    int actorId;
    int model;
    int motion, endFrame;
    u32 frame;
    s16 originalYaw;
    s16 yaw;
    u16 phase, age;
    float width, height;
    float radius, scaledRadius;
    u8 pad2c[4];
    union {
        u_long128 position;
        float coordinates[4];
    } original;
    union {
        u_long128 position;
        float coordinates[4];
    } transform;
    u8 pad50[0x80];
} Actor;
extern u32 g_resource_ready, g_ready_sent, g_motion_ready, g_particles_ready, g_scene_state,
    g_pppUpdatePaused, g_camera_keyframe;
extern s32 g_effect_id, g_target_count, g_after_ot3d_handle;
typedef union {
    s32 clock[3];
    u8 particle[0x80];
} OpeningParticle;
extern OpeningParticle g_opening_ground_part;
extern s16 g_opening_wait_frame, g_party_rays_frame;
extern s16 g_party_rays_started;
extern u8 g_particle_cfg_data[], g_particle_prop_ops[], g_particle_heap_mgr[], g_init_texture_oef2_heap_buf[],
    g_saved_back_color[];
extern Actor g_caster_actors[3], g_target_actors[];
extern int scene_camera_seq_step(void);
extern int op_et_cue_busy_check(int), MsEffectMotionLevel(int), Sg_GetCurExecFrames(void), op_oef2_tex_clut_cue_check(int);
extern void MsEffectReady(int, int), _pppInitData(void *, void *), pppInitEnv(void *, void *, void *, int);
extern void yiRenderEnable(int), yiSetBackColor(void *), scene_actors_restore_battle_pos(Actor *, int),
    scene_actor_set_draw_situation(Actor *, int), scene_targets_set_draw_situation(int), MsEffectTerminate(int);
extern void scene_curve_pool_tick(void), scene_actors_build_matrices(Actor *, int),
    scene_camera_update_all(void);
typedef struct {
    u_long128 position;
    u8 pad10[0x70];
} Trail;
typedef struct {
    u8 pad00[0x30];
    u_long128 position;
    u8 pad40[0x10];
} Marker;
typedef struct {
    u8 data[0xb0];
} Sprite;
typedef union {
    float coordinates[4];
    u_long128 position;
} SceneVector;
extern SceneVector g_scene_center;
#define formationCenter g_scene_center.coordinates
extern int g_stage_texture_oef2, g_party_curve_styles[3], g_party_curve_colors[3];
extern void *g_PppCurrentHeapMgr;
extern u8 g_projectile_target_part[], g_party_rays_camera_script[], g_curve_texture[],
    g_world_origin_part[];
extern Sprite g_curve_pool[];
extern Trail g_party_part_positions[];
extern Marker g_party_ray_paths[];
extern void scene_camera_set_yaw_pos(float *, int);
extern int op_oef2_tex_clut_cue_multi(int, int, int, int);
extern int scene_actor_set_motion(Actor *, int);
extern void scene_curve_pool_init(void), scene_actors_place_in_circle(Actor *, int, float *, u16, u16, float);
extern void _pppAllFreePObject(void *), scene_camera_start_script(void *);
/* The three floats stand before the colour, as in the definition (09711): behind it the two calls with a constant colour
 * would load it too early. */
extern void scene_curve_init(Sprite *sprite, void *path, int points, int life, int a, int b, void *texture,
                             float size, float speed, float accel, int color, int flags, int count);
extern void scene_ppp_start_part(void *, int, float, float, float, float, float, float, float, float, float);

extern s16 g_climb_started;
extern s16 g_climb_frame;
extern u8 g_climb_camera_script[], g_party0_sprites[], g_party1_sprites[], g_party2_sprites[];
extern int g_climb_sound;
extern void scene_slot80_pool_clear(void), scene_targets_set_visible(int), scene_actor_set_pos(Actor *, float, float, float);
extern void scene_sprite_pool_spawn_on_bones(Actor *, void *, int, float);
extern int op_oef2_se_on(int, int, int);

extern s16 g_opening_frame;
extern s16 g_opening_started;
extern int g_other_actor_count;
#ifdef SCENE_MODEL_PARTS
extern int g_is_battle_565_0, g_is_battle_566_0;
#endif
extern Actor g_summoner_actor, g_other_actors[];
extern u8 g_black_color[];
extern void scene_camera_seq_stop(void), Ch_ModelSetHide(int, int, int),
    yiRenderDisable(int), yiGetBackColor(void *);
extern void scene_actors_bindeff_draw_off(Actor *, int), scene_actor_set_visible(Actor *, int),
    scene_actors_set_visible(Actor *, int, int);

extern int g_vibrate_bank, g_opening_sound, g_camera_keyframe_index, g_camera_keyframe_frames;
extern s16 g_opening_frames_left;
extern u8 g_opening_camera_script[], g_opening_part[];
extern void TkSetVibrateStream(int, int, int), scene_actors_apply_org_matrices(Actor *, int), scene_actors_hide_shadows(void);
extern void Ch_ElemGetPos(int, int, int, float *);
extern float MsGetChrGround(int);
extern float *scene_camera_get_slot(int);
extern void effect_camera_shake_start(float *, int, int, float, float), effect_camera_shake_stop(float *);

extern void TkSetVibrateStream(int, int, int), Ch_ElemGetPos(int, int, int, float *);
extern void effect_camera_shake_start(float *, int, int, float, float), effect_camera_shake_stop(float *);
extern float *scene_camera_get_slot(int);
extern int g_vibrate_bank;
extern s16 g_finale_started;
extern s16 g_finale_frame, g_finale_shake_frame;
extern u8 g_finale_camera_script[], g_finale_party0_part[], g_finale_party2_part[];
extern int SCENE_FINALE_SOUND;
extern float g_initial_scene_center[4];
extern void sceVu0CopyVector(float *, float *), pppGetRotMatrixY(float (*)[4], int),
    sceVu0ApplyMatrix(float *, float (*)[4], float *);

extern s16 g_burst_frame, g_burst_hits_left, g_burst_hit_delay_frames;
extern s16 g_burst_started;
extern int SCENE_BURST_SOUND;
extern u8 g_burst_camera_script[], g_impact_part[], g_scene_center_part[], g_after_ot3d_part[], g_map_hidden_part[],
    g_beam_texture[];
extern float g_burst_path[2][4];
extern void SCENE_TARGET_CIRCLE(Actor *, int, float *, u16, u16, float), scene_actors_apply_org_matrices(Actor *, int);
extern int FFXGetLang(void), MsSetDamage(int, int, int);
extern float frnd(void);
#define SET_MODEL_PARTS(on) \
    Ch_ModelSetHide(g_target_actors[0].model, 4, on); \
    Ch_ModelSetHide(g_target_actors[0].model, 5, on); \
    Ch_ModelSetHide(g_target_actors[0].model, 6, on); \
    Ch_ModelSetHide(g_target_actors[0].model, 7, on)
/* Frees one of the storm's flight or ascent objects: the object address is taken after the environment store. */
#define freeParticle(object) \
    { \
        u8 *obj; \
        g_PppCurrentHeapMgr = g_particle_heap_mgr; \
        obj = (object); \
        _pppAllFreePObject(obj); \
        *(u16 *)(obj + 0x1e) = 0; \
    }
#define resetParticle(obj) \
    { \
        g_PppCurrentHeapMgr = g_particle_heap_mgr; \
        _pppAllFreePObject(obj); \
        ((u16 *)(obj))[15] = 0; \
    }
#define centerEffect(obj, effect, scale) \
    scene_ppp_start_part(obj, effect, 0, formationCenter[0], 0, 0, 0, 0, scale, scale, scale)

extern s16 g_ascent_frame;
extern s16 g_ascent_started;
extern int g_ascent_sound;
extern u8 g_ascent_camera_script[], g_projectile_part[], g_party_parts[][0x80];
extern float eff_sin_t[4096];
static inline float sampleAngle(u32 angle) { return eff_sin_t[(angle >> 4) & 4095]; }
extern u8 g_party0_sprites[], g_party1_sprites[], g_party2_sprites[];
extern void scene_sprite_pool_spawn_on_bones(Actor *, void *, int, float);
static inline void descendActor(Actor *a, void *path, float drop)
{
    scene_sprite_pool_spawn_on_bones(a, path, 4, 0.06f);
    a->transform.coordinates[1] -= drop;
}
#define scaleAngle(value, range, total) ((value) * (range) / (total))
/* Rise along a descent path; the height combines the overall ascent with a bob of the given phase. */
#define ASCEND_ALONG(a, path, TOTAL) \
    scene_sprite_pool_spawn_on_bones(a, path, 4, 0.06f); \
    (a)->transform.coordinates[1] = -550.0f - (1.0f - sampleAngle(scaleAngle((a)->age, 0x4000, TOTAL))) * -275.0f - \
                                    (sampleAngle(phase + 0x4000) + 1.0f) * 20.0f
/* One actor of the ascent; expands inside a switch case, so break leaves the case. The rising motion jumps back
 * into the shared path step (RISE labels it). */
#define ASCEND_ACTOR(a, MOTION, DELAY, PERIOD, path, RISE, EXTRA) \
    { \
        int phase; \
        if ((a)->motion == MOTION) { \
            if ((a)->age == DELAY) \
                scene_actor_set_motion(a, MOTION + 1); \
            phase = 0; \
        RISE: \
            ASCEND_ALONG(a, path, DELAY + PERIOD); \
        } else if ((a)->motion == MOTION + 1) { \
            if ((s32)(a)->frame >= (a)->endFrame) \
                scene_actor_set_motion(a, MOTION + 2); \
            else { \
                phase = ((a)->age - DELAY) * 0x8000 / (PERIOD); \
                goto RISE; /* goto: shared ASCEND_ALONG tail with previous motion branch */ \
            } \
        } else { \
            EXTRA \
        } \
    }

extern s16 g_projectile_started;
extern s16 g_projectile_frame;
extern u8 g_projectile_camera_script[], g_curve_endpoint_parts[][0x80], g_projectile_spline[];
extern float g_projectile_curve_paths[][3][4];
extern float g_projectile_points[3][4];
extern int g_projectile_launched, g_projectile_step, g_projectile_elapsed, g_projectile_sound,
    g_impact_sound;
extern void op_spline_xyz_table(void *, void *, int), op_spline_xyz(void *, float, void *, void *, int);

extern s16 g_gather_frame;
/* VU0 square root of a float, as in VU0_ABM_SQRT; the float goes through a GPR in both directions.
 * DEBT(ORDER): memory clobber so memory reads keep the retail order around the block. */
#define SQRT_FLOAT(r, x) \
    OVL_SQRT_ORDERED(r, x)
extern s16 g_gather_started;
extern int g_gather_sound, g_party_part_effects[3];
extern u8 g_gather_camera_script[], g_gather_shrink_part[];
extern float ratio_clamped_inv(int, int);
extern void vec3_from_yaw_len(float *, int, float), scene_actors_hide_shadows(void);

typedef struct {
    float position[4], velocity[3], spin[3];
    void *texture;
    int type;
    void (*update)(void *);
    float size, growth, acceleration;
    int pad40, color;
    u16 age, flags;
} Spark;
extern s16 g_sparks_frame;
extern s16 g_sparks_started;
#ifdef SCENE_MODEL_PARTS
extern int g_is_battle_583_0, g_is_battle_586_0, g_is_battle_395_70;
#endif
extern u8 g_ending_camera_scripts[][0x48], g_spark_texture[];
extern void scene_actors_restore_shadows(void), scene_actors_bindeff_draw_on(Actor *, int), MsGetChrScale(int, float *),
    Ch_SetOrgMatrix(int, int), scene_sprite_step_motion(void *);
extern float Ch_GetDataScale(int), MsGetChrGround(int);
extern Spark *scene_slot80_pool_alloc(void);
#define variedSpark(center, range) (((frnd() - 1.0f) - (center)) * (range))
typedef float Position[4];
typedef struct {
    u_long128 from, to;
    int active, subdivisions, age, lifetime;
    u32 color;
    float width;
    u8 pad38[8];
} Beam;
extern s16 g_beam_triangle_started;
extern s16 g_beam_triangle_frame;
extern u8 g_beam_triangle_camera_script[];
extern int g_beam_triangle_sound, g_line_trail_wrap_index;
extern Position g_beam_triangle_sides[3], g_beam_triangle_paths[3][3], g_finish_path[2];
extern float g_beam_triangle_matrices[3][4][4], g_beam_triangle_eye_keys[6], g_beam_triangle_target_keys[6];
extern Beam g_line_trail_pool[512];
extern void sceVu0Normalize(Position, Position), sceVu0ScaleVector(Position, Position, float),
    sceVu0AddVector(Position, Position, Position), sceVu0SubVector(Position, Position, Position);
extern u16 atan2_to_u16_angle(float, float);
extern void mtx_look_dir(float (*)[4], Position), scene_slot64_pool_clear(void);
extern int scene_line_trail_pool_add(Position, Position, int, void *, int, int, float);
extern Sprite *scene_curve_pool_alloc(void);

#define GRAY(c) ((c) | (c) << 8 | (c) << 16 | (c) << 24)
/* Each batch connects all three actor pairs in both directions. Selected emissions use a three-point sprite
 * path. */


int UPDATE_FORMATION_SCENE(void)
{
    int i;
    int t;
    if (!g_resource_ready) {
        if (op_et_cue_busy_check(g_effect_id))
            return 0;
        g_resource_ready++;
    }
    if (!g_ready_sent) {
        g_ready_sent = 1;
        MsEffectReady(g_effect_id, 0);
    }
    if (!g_motion_ready) {
        if (MsEffectMotionLevel(g_effect_id) <= 0)
            return 0;
        g_motion_ready++;
    }
    if (Sg_GetCurExecFrames() == 0)
        g_pppUpdatePaused = 1;
    else
        g_pppUpdatePaused = 0;
    if (!g_particles_ready) {
        if (op_oef2_tex_clut_cue_check(256))
            return 0;
        g_particles_ready = 1;
        _pppInitData(g_particle_cfg_data, g_particle_prop_ops);
        pppInitEnv(g_particle_heap_mgr, g_particle_cfg_data, g_init_texture_oef2_heap_buf, 0x80000);
    }
    switch (g_scene_state) {
    /* Start the full or abbreviated opening. */
    case 0:
#ifdef SCENE_SHORT_OPENING
    /* DEBT(FAKE): the abbreviated builds still compile the full opening behind a constant-false test. It
     * emits nothing, but its pseudos shift the numbering of the later PRE registers so the burst sprite
     * loop's spill slots come out in retail's order. */
    if (0)
#endif
    {
        float scale;
        int i;
        float *layer;
        if (!g_opening_started) {
            g_opening_started = 1;
#ifdef SCENE_MODEL_PARTS
            if (g_is_battle_565_0) {
                SET_MODEL_PARTS(1);
            } else if (g_is_battle_566_0) {
                SET_MODEL_PARTS(1);
            }
#endif
            TkSetVibrateStream(7, 0, g_vibrate_bank);
            scene_targets_set_visible(0);
            scene_actors_bindeff_draw_off(g_target_actors, g_target_count);
            scene_actor_set_visible(&g_caster_actors[1], 0);
            scene_actor_set_visible(&g_caster_actors[2], 0);
            scene_actor_set_visible(&g_summoner_actor, 0);
            scene_actors_set_visible(g_other_actors, g_other_actor_count, 0);
            scene_actors_apply_org_matrices(g_caster_actors, 3);
            scene_actors_apply_org_matrices(g_target_actors, g_target_count);
            g_opening_frames_left = scene_actor_set_motion(g_caster_actors, 192);
            {
                u_long128 *p = &g_caster_actors[0].transform.position;
                *p = g_scene_center.position;
            }
            scene_camera_set_yaw_pos(formationCenter, g_caster_actors[0].yaw);
            scene_camera_start_script(g_opening_camera_script);
        }
        if (!g_pppUpdatePaused) {
            if (g_camera_keyframe_index == 2 && !g_camera_keyframe_frames)
                scene_actors_hide_shadows();
            if (g_opening_frames_left == 62) {
                op_oef2_se_on(g_opening_sound, 64, 256);
                scene_ppp_start_part(g_opening_part, 10, formationCenter[0], formationCenter[1],
                                   formationCenter[2], 0, g_caster_actors[0].yaw, 0, 0.2f, 0.2f, 0.2f);
            } else if (g_opening_frames_left == 25) {
                Ch_ElemGetPos(g_caster_actors[0].model, 5, 0, formationCenter);
                formationCenter[1] = MsGetChrGround(g_caster_actors[0].actorId) - 0.1f;
                scene_ppp_start_part(g_opening_ground_part.particle, 12, formationCenter[0], formationCenter[1],
                                   formationCenter[2], 0, g_caster_actors[0].yaw, 0, 0.09f, 0.09f, 0.09f);
                scene_actor_set_draw_situation(g_caster_actors, 1);
            }
            if (g_opening_frames_left >= 6 && g_opening_frames_left <= 21) {
                scale = (g_opening_frames_left - 6) / 15.0f;
                layer = scene_camera_get_slot(0);
                effect_camera_shake_start(layer, 1, 1, scale, scale);
            } else
                effect_camera_shake_stop(scene_camera_get_slot(0));
            g_opening_frame++;
            if (!--g_opening_frames_left) {
                g_opening_frames_left = scene_actor_set_motion(g_caster_actors, 193);
                g_scene_state = 1;
            }
        }
        break;
    }
#ifdef SCENE_SHORT_OPENING
    else
    {
        int i;
        if (!g_opening_started) {
            g_opening_started = 1;
            scene_camera_seq_stop();
            scene_targets_set_visible(0);
            op_oef2_tex_clut_cue_multi(g_stage_texture_oef2, 0, 29, 256);
#ifdef SCENE_MODEL_PARTS
            if (g_is_battle_565_0) {
                SET_MODEL_PARTS(1);
            } else if (g_is_battle_566_0) {
                SET_MODEL_PARTS(1);
            }
#endif
        }
        if (!g_pppUpdatePaused && (s16)++g_opening_frame >= 20) {
            yiRenderDisable(1);
            yiRenderDisable(4);
            yiRenderDisable(16);
            yiGetBackColor(g_saved_back_color);
            yiSetBackColor(g_black_color);
            scene_actors_bindeff_draw_off(g_target_actors, g_target_count);
            scene_actor_set_visible(&g_summoner_actor, 0);
            scene_actors_set_visible(g_other_actors, g_other_actor_count, 0);
            scene_actor_set_visible(&g_caster_actors[0], 0);
            scene_actor_set_visible(&g_caster_actors[1], 0);
            scene_actor_set_visible(&g_caster_actors[2], 0);
            g_scene_state = 21;
        }
        break;
    }
#endif
    case 1:
        if (!g_pppUpdatePaused)
            g_opening_wait_frame++;
        if (g_opening_ground_part.clock[2] >= (s32)((u32)g_opening_ground_part.clock[1] - 0x2d000))
            g_scene_state = 3;
        break;
    /* Gather the party and scale the target formation. */
    case 3: {
        int i, frame;
        float root, ratio;
        Actor *a;
        if (!g_gather_started) {
            g_gather_started = 1;
            resetParticle(g_opening_ground_part.particle);
            op_oef2_tex_clut_cue_multi(g_stage_texture_oef2, 0, 3, 256);
            formationCenter[0] = formationCenter[1] = formationCenter[2] = 0;
            scene_camera_set_yaw_pos(formationCenter, 0);
            scene_camera_start_script(g_gather_camera_script);
            scene_actor_set_draw_situation(g_caster_actors, 0);
            yiRenderDisable(1);
            yiRenderDisable(4);
            yiRenderDisable(16);
            yiGetBackColor(g_saved_back_color);
            yiSetBackColor(g_black_color);
            scene_actors_hide_shadows();
            scene_actor_set_visible(&g_caster_actors[0], 1);
            scene_actor_set_visible(&g_caster_actors[1], 1);
            scene_actor_set_visible(&g_caster_actors[2], 1);
            scene_targets_set_visible(1);
            scene_actor_set_motion(&g_caster_actors[0], 194);
            scene_actor_set_motion(&g_caster_actors[1], 192);
            scene_actor_set_motion(&g_caster_actors[2], 192);
            scene_actors_place_in_circle(g_caster_actors, 3, formationCenter, 0, 0x8000, 100);
            SCENE_TARGET_CIRCLE(g_target_actors, g_target_count, formationCenter, 0, 0, 25);
            scene_ppp_start_part(g_map_hidden_part, 0, formationCenter[0], -410, formationCenter[2], 0, 5461, 0,
                               0.051f, 0.051f, 0.051f);
        }
        if (!g_pppUpdatePaused) {
            ratio = ratio_clamped_inv((s16)g_gather_frame - 205, 60);
            if (!(s16)g_gather_frame)
                op_oef2_se_on(g_gather_sound, 64, 256);
            SQRT_FLOAT(root, ratio);
#ifndef SCENE_MODEL_PARTS
            ratio = root;
#endif
            frame = (s16)++g_gather_frame;
            if (frame == 90) {
                Actor *a = g_caster_actors;
                for (i = 0; i < 3; i++, a++) {
                    float pos[4];
                    vec3_from_yaw_len(pos, a->yaw, 2 * a->width);
                    pos[0] += a->transform.coordinates[0];
                    pos[1] = a->transform.coordinates[1] - a->height * 0.25f;
                    pos[2] += a->transform.coordinates[2];
                    scene_ppp_start_part(g_party_parts[i], g_party_part_effects[i], pos[0], pos[1], pos[2],
                                       0, -a->yaw - 0x4000, 0, 0.5f, 0.5f, 0.5f);
                }
            } else if (frame == 110) {
                scene_ppp_start_part(g_gather_shrink_part, 16, 0, 0, 0, 0, 0, 0, 0.5f, 0.5f, 0.5f);
            } else if (frame == 215) {
                scene_ppp_start_part(g_world_origin_part, 2, 0, 0, 0, 0, -5461, 0, 0.5f, 0.5f, 0.5f);
            } else if (frame == 278) {
                resetParticle(g_gather_shrink_part);
            }
            if ((s16)g_gather_frame >= 260) {
                if ((s16)g_gather_frame == 260) {
                    scene_actor_set_motion(&g_caster_actors[0], 195);
                    scene_actor_set_motion(&g_caster_actors[1], 193);
                    scene_actor_set_motion(&g_caster_actors[2], 193);
                }
                a = g_caster_actors;
                for (i = 0; i < 3; i++, a++) {
                    switch (i) {
                    case 0:
                        if (a->motion == 195) {
                            if ((s32)a->frame < 23)
                                break;
                            if (a->frame == a->endFrame)
                                scene_actor_set_motion(a, 196);
                        } else if (a->motion != 196)
                            break;
                        scene_sprite_pool_spawn_on_bones(a, g_party0_sprites, 4, 0.06f);
                        a->transform.coordinates[1] -= 1.5f;
                        break;
                    case 1:
                        if (a->motion == 193) {
                            if ((s32)a->frame < 20)
                                break;
                            if (a->frame == a->endFrame)
                                scene_actor_set_motion(a, 194);
                        } else if (a->motion != 194)
                            break;
                        scene_sprite_pool_spawn_on_bones(a, g_party1_sprites, 4, 0.06f);
                        a->transform.coordinates[1] -= 5.0f;
                        break;
                    case 2:
                        if (a->motion == 193) {
                            if ((s32)a->frame < 28)
                                break;
                            if (a->frame == a->endFrame)
                                scene_actor_set_motion(a, 194);
                        } else if (a->motion != 194)
                            break;
                        scene_sprite_pool_spawn_on_bones(a, g_party2_sprites, 4, 0.06f);
                        a->transform.coordinates[1] -= 5.0f;
                        break;
                    }
                }
            }
            if ((s16)g_gather_frame >= 205) {
                float half = root * 0.5f;
                float *scale = (float *)g_gather_shrink_part;
                scale[26] = half;
                scale[25] = half;
                scale[24] = half;
            }
            a = g_target_actors;
    #ifdef SCENE_MODEL_PARTS
            root = root * 0.5f + 0.5f;
            SCENE_TARGET_CIRCLE(a, g_target_count, formationCenter, (u16)(g_gather_frame << 8), 0,
                                root * 25);
    #else
            root = root * 0.5f + 0.5f;
            SCENE_TARGET_CIRCLE(a, g_target_count, formationCenter, (u16)(g_gather_frame << 8), 0,
                                root * 25);
            root = ratio / 3.0f + 1.0f / 3.0f;
    #endif
            {
                int n;
                for (n = 0; n < g_target_count; n++, a++)
                    a->scaledRadius = a->radius * root;
            }
            if ((s16)g_gather_frame >= 320)
                g_scene_state = 6;
        }
        break;
    }
    /* Move the three actors down their individual paths. */
    case 6: {
        int i;
        Actor *a;
        if (!g_climb_started) {
            op_oef2_tex_clut_cue_multi(g_stage_texture_oef2, 5, 9, 256);
            g_climb_started = 1;
            {
                float *center = formationCenter;
                center[1] = -400.0f;
                scene_camera_set_yaw_pos(center, 0);
            }
            scene_camera_start_script(g_climb_camera_script);
            scene_slot80_pool_clear();
            scene_targets_set_visible(0);
            scene_actor_set_pos(&g_caster_actors[0], 0, -390, 0);
            g_caster_actors[0].yaw = 0x5400;
            scene_actor_set_pos(&g_caster_actors[1], 15, -405, 0);
            g_caster_actors[1].yaw = 0x6800;
            scene_actor_set_pos(&g_caster_actors[2], -15, -400, 0);
            g_caster_actors[2].yaw = -0x400;
        }
        if (!g_pppUpdatePaused) {
            if (g_climb_frame == 0)
                op_oef2_se_on(g_climb_sound, 64, 256);
            if (g_climb_frame == 45) {
                scene_slot80_pool_clear();
                scene_actor_set_pos(&g_caster_actors[0], 0, -390, 0);
                g_caster_actors[0].yaw = 0x4000;
                scene_actor_set_pos(&g_caster_actors[1], 15, -405, 0);
                scene_actor_set_pos(&g_caster_actors[2], -15, -400, 0);
            }
            a = g_caster_actors;
            for (i = 0; i < 3; i++, a++) {
                switch (i) {
                case 0:
                    descendActor(a, g_party0_sprites, 1.5f);
                    break;
                case 1:
                    descendActor(a, g_party1_sprites, 5.0f);
                    break;
                case 2:
                    descendActor(a, g_party2_sprites, 5.0f);
                    break;
                }
            }
            if (++g_climb_frame >= 105)
                g_scene_state = 8;
        }
        break;
    }
    /* Advance the ascent animations and trigger their effects. */
    case 8: {
        int i, frame;
        Actor *a;
        if (!g_ascent_started) {
            g_ascent_started = 1;
            scene_camera_start_script(g_ascent_camera_script);
            scene_slot80_pool_clear();
            {
                int n;
                Actor *p;
                for (n = 0, p = g_caster_actors; n < 3; n++, p++)
                    p->phase = p->age = 0;
            }
            scene_actors_place_in_circle(g_caster_actors, 3, formationCenter, 0, 0x8000, 72);
            g_caster_actors[0].transform.coordinates[1] = -275;
        }
        if (!g_pppUpdatePaused) {
            if (g_ascent_frame == 85)
                op_oef2_se_on(g_ascent_sound, 64, 256);
            a = g_caster_actors;
            for (i = 0; i < 3; i++, a++) {
                switch (i) {
                case 0:
                    ASCEND_ACTOR(a, 196, 50, 44, g_party0_sprites, rise0, ;);
                    break;
                case 1:
                    ASCEND_ACTOR(a, 194, 20, 30, g_party1_sprites, rise1, ;);
                    break;
                case 2:
                    ASCEND_ACTOR(a, 194, 20, 30, g_party2_sprites, rise2,
                                 if (a->motion == 197 && (s32)a->frame >= a->endFrame) scene_actor_set_motion(a, 198););
                    break;
                }
                a->age++;
            }
            frame = g_ascent_frame;
            if (frame == 105) {
                TkSetVibrateStream(7, 1, g_vibrate_bank);
                scene_actor_set_motion(&g_caster_actors[2], 197);
            } else if (frame == 125) {
                scene_ppp_start_part(g_projectile_part, 13, g_caster_actors[2].transform.coordinates[0],
                                   g_caster_actors[2].transform.coordinates[1] + 8,
                                   g_caster_actors[2].transform.coordinates[2], 0, 0, 0, 0.05f, 0.05f, 0.05f);
            } else if (frame == 165) {
                int i;
                Actor *p = g_caster_actors;
                for (i = 0; i < 3; i++, p++)
                    scene_ppp_start_part(g_party_parts[i], 18, p->transform.coordinates[0],
                                       p->transform.coordinates[1], p->transform.coordinates[2], 0, 0, 0, 0.084f,
                                       0.084f, 0.084f);
            } else if (frame == 225) {
                op_oef2_tex_clut_cue_multi(g_stage_texture_oef2, 10, 14, 256);
            }
            if (++g_ascent_frame >= 265)
                g_scene_state = 9;
        }
        break;
    }
    /* Follow the second actor's joint, then sample the effect spline. */
    case 9: {
        Actor *a;
        u8 *flash;
        const float ground = -2954.7095f;
        int i;
        if (!g_projectile_started) {
            g_projectile_started = 1;
            resetParticle(g_world_origin_part);
            scene_camera_start_script(g_projectile_camera_script);
            scene_ppp_start_part(g_projectile_target_part, 5, 0, ground, 0, 0, 0, 0, 0.195998f, 0.195998f,
                               0.195998f);
            scene_actor_set_motion(&g_caster_actors[1], 197);
            g_projectile_launched = g_projectile_step = 0;
            g_projectile_elapsed = -1;
        }
        if (!g_pppUpdatePaused) {
            a = &g_caster_actors[1];
            if (!g_projectile_frame)
                op_oef2_se_on(g_projectile_sound, 64, 256);
            if (a->motion == 197) {
                if (a->frame == (u32)a->endFrame - 10) {
                    scene_ppp_start_part(g_projectile_part, 7, 0, 0, 0, 0, 0, 0, 0.05f, 0.05f, 0.05f);
                } else if ((s32)a->frame >= a->endFrame)
                    scene_actor_set_motion(a, 198);
            } else if (a->motion == 198) {
                if ((s32)a->frame >= 28)
                    scene_actor_set_motion(a, 199);
            } else if (a->motion == 199) {
                if ((s32)a->frame >= 23 && !g_projectile_launched) {
                    Ch_ElemGetPos(a->model, 123, 0, g_projectile_points[0]);
                    g_projectile_points[0][3] = g_projectile_points[1][3] = g_projectile_points[2][3] = 1;
                    g_projectile_points[2][0] = g_projectile_points[2][2] = 0;
                    g_projectile_points[2][1] = ground;
                    g_projectile_points[1][0] = g_projectile_points[0][0] * 0.7 + g_projectile_points[2][0] * 0.3;
                    g_projectile_points[1][1] = g_projectile_points[0][1] * 0.5 + g_projectile_points[2][1] * 0.5;
                    g_projectile_points[1][2] = g_projectile_points[0][2] * 0.7 + g_projectile_points[2][2] * 0.3;
                    op_spline_xyz_table(g_projectile_spline, g_projectile_points, 3);
                    g_projectile_elapsed = 0;
                    g_projectile_launched = 1;
                }
            }
            flash = g_projectile_part;
            if (*(u16 *)(flash + 0x1e)) {
                if (!g_projectile_launched)
                    Ch_ElemGetPos(g_caster_actors[1].model, 123, 0, (float *)(flash + 0x40));
                else if (g_projectile_step >= 51) {
                    resetParticle(flash);
                } else
                    op_spline_xyz(flash + 0x40, g_projectile_step++ / 50.0f,
                                  g_projectile_points, g_projectile_spline, 3);
                {
                    u8 *g = g_projectile_part;
                    *(float *)(g + 0x4c) = 1;
                }
            }
            if (g_projectile_frame == 131) {
                op_oef2_se_on(g_impact_sound, 64, 256);
                scene_ppp_start_part(g_impact_part, 4, 0, ground, 0, 0, 0, 0, 1.1f, 1.1f, 1.1f);
            } else if (g_projectile_frame == 151) {
                /* DEBT(REG): Reserve a1 while the flight object and style bases are formed. */
                register int guard __asm__("$5");
                int unused;
                /* DEBT(FAKE): This dead reference makes GCC consider sprites before colors
                 * for common address calculations across the flight and storm cases. */
                __asm__("" : "=r"(unused) : "m"(*(u32 *)g_curve_pool));
                /* DEBT(FAKE): The dummy output keeps v0 free for the path address. */
                __asm__("" : "=r"(guard) : : "$2");
                /* DEBT(ORDER): Consume the dummy guard to form the color and object bases before the style table. */
                __asm__("" : "+m"(g_curve_endpoint_parts[0][0]) : "m"(g_party_curve_colors[0]), "r"(guard) : "$3");
                /* DEBT(FAKE): The style output only constrains address allocation to t3.
                 * The empty block emits no store and the table retains its contents. */
                __asm__("" : "+m"(*(u32 *)g_curve_pool), "=m"(g_party_curve_styles[0])
                        : : "$3", "$5", "$6", "$7", "$8", "$9", "$10");
                for (i = 0; i < 3; i++) {
                    float zero = 0;
                    u8 *obj = g_curve_endpoint_parts[i];
                    float *p = g_projectile_curve_paths[i][0];
                    scene_ppp_start_part(obj, 3, p[0], p[1], p[2], zero, zero, zero, 1.2f, 1.2f, 1.2f);
                    scene_curve_init(&g_curve_pool[i], p, 3, 76, 0, 0, g_curve_texture, 2, -0.2f, 0.04f,
                                g_party_curve_styles[i], g_party_curve_colors[i], 4);
                }
            }
            if (g_projectile_elapsed >= 0)
                g_projectile_elapsed++;
            if ((s16)++g_projectile_frame >= 190)
                g_scene_state = 13;
        }
        break;
    }
    /* Place the three actors and start their marker sprites. */
    case 13:
        if (!g_party_rays_started) {
            int i;
            formationCenter[1] = -2400.0f;
            scene_camera_set_yaw_pos(formationCenter, 0);
            op_oef2_tex_clut_cue_multi(g_stage_texture_oef2, 15, 15, 256);
            scene_actor_set_motion(&g_caster_actors[0], 198);
            scene_actor_set_motion(&g_caster_actors[1], 196);
            scene_actor_set_motion(&g_caster_actors[2], 196);
            g_party_rays_started = 1;
            scene_curve_pool_init();
            scene_actors_place_in_circle(g_caster_actors, 3, formationCenter, 0, 0x8000, 72.0f);
            g_PppCurrentHeapMgr = g_particle_heap_mgr;
            _pppAllFreePObject(g_projectile_target_part);
            *(u16 *)(g_projectile_target_part + 0x1e) = 0;
            scene_camera_start_script(g_party_rays_camera_script);
            /* DEBT(FAKE): Model a style-table write to reuse t3 for its high half.
             * No store is emitted here or in the corresponding storm setup. */
            __asm__("" : "=m"(g_party_curve_styles[0]) : : "$4", "$5", "$6", "$7", "$8", "$9", "$10");
            {
                Actor *party = g_caster_actors;
                for (i = 0; i < 3; i++) {
                    u_long128 p = party[i].transform.position;
                    u_long128 *mp = &g_party_ray_paths[i].position;
                    g_party_part_positions[i].position = *mp = p;
                    scene_curve_init(&g_curve_pool[i], &g_party_ray_paths[i], 4, 64, 0, 0, g_curve_texture, 2.0f,
                                -0.2f, 0.04f, g_party_curve_styles[i], g_party_curve_colors[i], 2);
                }
            }
            scene_ppp_start_part(g_world_origin_part, 21, 0, 0, 0, 0, 0, 0, 0.5f, 0.5f, 0.5f);
        }
        if (!g_pppUpdatePaused && (s16)++g_party_rays_frame >= 60)
            g_scene_state = 16;
        break;
    /* Charge the party with beams and sprites. */
    case 16: {
        int k, life, color;
        Beam *beam;
        if (!g_beam_triangle_started) {
            int i;
            float *n;
            Position (*paths)[3];
            Trail *trail;
            g_beam_triangle_started = 1;
            scene_curve_pool_init();
            formationCenter[1] = -1000;
            scene_camera_set_yaw_pos(formationCenter, 0);
            scene_actors_place_in_circle(g_caster_actors, 3, formationCenter, 0, 0x8000, 112.32f);
            resetParticle(g_world_origin_part);
            resetParticle(g_projectile_target_part);
            scene_camera_start_script(g_beam_triangle_camera_script);
            /* DEBT(FAKE): Keep the style and direction addresses in t3 and a0.
             * Only the subsequent loop actually writes the directions. */
            __asm__("" : "=m"(g_party_curve_styles[0]), "+m"(g_beam_triangle_sides[0][0])
                    : : "$5", "$6", "$7", "$8", "$9", "$10");
            for (i = 0, paths = g_beam_triangle_paths, trail = g_party_part_positions, n = g_beam_triangle_sides[0]; i < 3;
                 trail++, n += 4, i++) {
                Position *path;
                Actor *a = &g_caster_actors[i];
                float x, y, z;
                n[1] = n[3] = 0;
                n[0] = a->transform.coordinates[0];
                n[2] = a->transform.coordinates[2];
                sceVu0Normalize(n, n);
                path = paths[i];
                x = a->transform.coordinates[0];
                y = a->transform.coordinates[1];
                z = a->transform.coordinates[2];
                {
                    u_long128 *src = &a->transform.position;
                    trail->position = *src;
                }
                path[0][0] = x * 8;
                path[0][1] = y;
                path[0][2] = z * 8;
                path[1][0] = x * 4;
                path[1][1] = y;
                path[1][2] = z * 4;
                path[2][0] = x + n[0] * 10;
                path[2][1] = y;
                path[2][2] = z + n[2] * 10;
                scene_curve_init(&g_curve_pool[i], path, 3, 20, 0, 0, g_curve_texture, 2, -0.2f, 0.04f,
                            g_party_curve_styles[i], g_party_curve_colors[i], 8);
            }
            for (i = 0; i < 3; i++)
                freeParticle(g_curve_endpoint_parts[i]);
        }
        if (!g_pppUpdatePaused) {
            if (!g_beam_triangle_frame)
                op_oef2_se_on(g_beam_triangle_sound, 64, 256);
            if (g_beam_triangle_frame == 20) {
                /* DEBT(FAKE): The fictitious output schedules the object base before
                 * the direction base. The effect call initializes the object. */
                __asm__("" : "=m"(g_curve_endpoint_parts[0][0]) : : "$3");
                {
                    Actor *a = g_caster_actors;
                    float *n = g_beam_triangle_sides[0];
                    int i;
                    for (i = 0; i < 3; n += 4, i++, a++) {
                        Position pos, delta;
                        int angle;
                        pos[0] = a->transform.coordinates[0] + n[0] * 10;
                        pos[1] = a->transform.coordinates[1];
                        pos[2] = a->transform.coordinates[2] + n[2] * 10;
                        angle = atan2_to_u16_angle(n[0], n[2]);
                        scene_ppp_start_part(g_curve_endpoint_parts[i], 20, pos[0], pos[1], pos[2], 0, angle, 0, 0.5f, 0.5f,
                                           0.5f);
                        {
                            Actor *b;
                            if (i >= 2)
                                b = g_caster_actors;
                            else
                                b = &g_caster_actors[i + 1];
                            sceVu0SubVector(delta, b->transform.coordinates, a->transform.coordinates);
                            mtx_look_dir(g_beam_triangle_matrices[i], delta);
                            scene_line_trail_pool_add(a->transform.coordinates, b->transform.coordinates, 10, g_beam_texture, 0, 1, 5);
                        }
                    }
                    g_line_trail_wrap_index = 3;
                }
            }
            t = g_beam_triangle_frame - 20;
            if (t >= 0) {
                if (t < 100) {
                int age = t;
                float fraction = age / 100.f;
                int count = (age >> 3) + 2;
                float width = (fraction + 3.0f) * 0.025;
                float life = (60.0f - fraction * 24.0f) * 0.25f;
                int sequence = g_beam_triangle_frame;
                int i, j;
                if (age == 0)
                    count = 32;
                do {
                    Actor *actor = g_caster_actors;
                    for (i = 0; i < 3; i++, actor++) {
                        for (j = 0; j < 2; j++, sequence++) {
                            Position v, extra, mirror, pad[2], path[3];
                            float w, *to;
                            int steps;
                            int fork;
                            v[0] = variedSpark(0.5, 2);
                            v[1] = variedSpark(0.5, 2);
                            v[2] = (frnd() - 1.0f) + 0.2;
                            if (age > 0 && age < 70 && (sequence & 31) == 0) {
                                fork = 1;
                                if (v[0] > 0)
                                    v[0] += 1;
                                else
                                    v[0] -= 1;
                                if (v[1] > 0)
                                    v[1] += 1;
                                else
                                    v[1] -= 1;
                            } else
                                fork = 0;
                            v[3] = 0;
                            sceVu0Normalize(v, v);
                            sceVu0ScaleVector(v, v, 20);
                            v[3] = 1;
                            mirror[0] = v[0];
                            mirror[1] = v[1];
                            mirror[2] = -v[2];
                            mirror[3] = 1;
                            if (fork) {
                                extra[0] = 2 * v[0];
                                extra[1] = 2 * v[1];
                                extra[2] = 0;
                                extra[3] = 1;
                            }
                            sceVu0ApplyMatrix(v, g_beam_triangle_matrices[i], v);
                            sceVu0ApplyMatrix(mirror, g_beam_triangle_matrices[i], mirror);
                            if (fork)
                                sceVu0ApplyMatrix(extra, g_beam_triangle_matrices[i], extra);
                            {
                                Actor *b = i < 2 ? &g_caster_actors[i + 1] : g_caster_actors;
                                to = b->transform.coordinates;
                            }
                            sceVu0AddVector(path[0], actor->transform.coordinates, v);
                            path[0][3] = 1;
                            sceVu0AddVector(path[2], to, mirror);
                            path[2][3] = 1;
                            w = (frnd() - 1.0f) * 3.0 * width;
                            steps = (int)((frnd() - 1.0f) * 3.0 * life);
                            if (fork) {
                                Sprite *sprite;
                                sceVu0AddVector(path[1], actor->transform.coordinates, to);
                                sceVu0ScaleVector(path[1], path[1], 0.5);
                                sceVu0AddVector(path[1], path[1], extra);
                                path[1][3] = 1;
                                sprite = scene_curve_pool_alloc();
                                if (sprite)
                                    scene_curve_init(sprite, path, 3, (steps >> 2) + 5, 1, j & 1, g_spark_texture, 0.05f,
                                                0.0015625f, 0, 0x80808ca0, 0x04040404, 1);
                            } else if (j == 0)
                                scene_line_trail_pool_add(path[0], path[2], steps, g_spark_texture, 0x40808080, 1, w);
                            else
                                scene_line_trail_pool_add(path[2], path[0], steps, g_spark_texture, 0x40808080, 1, w);
                        }
                    }
                } while (--count);
                }
                if (g_beam_triangle_frame < 184) {
                    int i;
                    {
                        int n = 512 - 3;
                        Beam *b = &g_line_trail_pool[3];
                        do {
                            if (b->active && ++b->age >= b->lifetime)
                                b->active = 0;
                            b++;
                        } while (--n);
                    }
                    if (t >= 15) {
                        int fade = t - 15;
                        int n = 3;
                        Beam *b = g_line_trail_pool;
                        color = fade * 96 / 85;
                        life = 30 - fade * 30 / 85;
                        k = fade >> 2;
                        if (k > 20)
                            k = 20;
                        if (color > 96)
                            color = 96;
                        if (life < 4)
                            life = 4;
                        color = GRAY(color);
                        do {
                            if (b->active) {
                                b->subdivisions = k;
                                b->lifetime = life;
                                b->color = color;
                                if (++b->age >= life)
                                    b->age = 0;
                            }
                            b++;
                        } while (--n);
                    }
                }
                if (g_beam_triangle_frame == 150) {
                    Actor *a = g_caster_actors;
                    float *layer = scene_camera_get_slot(0);
                    int i;
                    g_beam_triangle_eye_keys[0] = layer[36];
                    g_beam_triangle_eye_keys[1] = layer[37];
                    g_beam_triangle_eye_keys[2] = layer[38];
                    g_beam_triangle_target_keys[0] = layer[40];
                    g_beam_triangle_target_keys[1] = layer[41];
                    g_beam_triangle_target_keys[2] = layer[42];
                    op_oef2_tex_clut_cue_multi(g_stage_texture_oef2, 20, 24, 256);
                    for (i = 0; i < 3; i++, a++)
                        scene_actor_set_visible(a, 0);
                }
                t = g_beam_triangle_frame - 150;
                if (t >= 0 && t <= 70) {
                    int yaw = (int)((t / 70.0f) * 16384) + 0x4000;
                    int i;
                    Actor *a = g_caster_actors;
                    Trail *trail;
                    scene_actors_place_in_circle(a, 3, formationCenter, 0, 0x8000, sampleAngle(yaw) * 112.32000000000001);
                    trail = g_party_part_positions;
                    beam = g_line_trail_pool;
                    /* DEBT(ORDER): Keep the beam address high part ahead of the trail's. The first
                     * assignment below overwrites this whole field before it can be read. */
                    __asm__("" : "=m"(*(u32 *)&g_line_trail_pool[0].from));
                    for (i = 0; i < 3; i++, a++, beam++, trail++) {
                        beam->from = a->transform.position;
                        {
                            Actor *b;
                            if (i >= 2)
                                b = g_caster_actors;
                            else
                                b = &g_caster_actors[i + 1];
                            beam->to = b->transform.position;
                        }
                        trail->position = a->transform.position;
                    }
                    if (t < 30) {
                        s16 fade = (int)(4096.0f - (t << 12) / 30.0f);
                        u8 *o = g_party_parts[0];
                        int n;
                        for (n = 0; n < 3; n++, o += 0x80) {
                            *(s16 *)(o + 0x76) = fade;
                            *(s16 *)(o + 0x74) = fade;
                            *(s16 *)(o + 0x72) = fade;
                            *(s16 *)(o + 0x70) = fade;
                        }
                    }
                }
                t = g_beam_triangle_frame - 190;
                if (t >= 0 && t < 60) {
                    int rest = 60 - t;
                    float width = rest / 12.0f;
                    int n = 3;
                    Beam *b;
                    int gray;
                    b = g_line_trail_pool;
                    gray = rest * 96 / 60;
                    k = rest / 3;
                    gray = GRAY(gray);
                    do {
                        if (b->active) {
                            b->color = gray;
                            b->subdivisions = k;
                            b->width = width;
                        }
                        b++;
                    } while (--n);
                } else if (t == 60)
                    scene_slot64_pool_clear();
                if (g_beam_triangle_frame == 184) {
                    scene_ppp_start_part(g_scene_center_part, 15, 0, formationCenter[1], 0, 0, 0, 0, 0.4f, 0.4f, 0.4f);
                } else if (g_beam_triangle_frame == 194) {
                    int i;
                    for (i = 0; i < 3; i++)
                        freeParticle(g_party_parts[i]);
                    scene_curve_pool_init();
                } else if (g_beam_triangle_frame == 274) {
                    sceVu0CopyVector(g_finish_path[0], formationCenter);
                    sceVu0CopyVector(g_finish_path[1], formationCenter);
                    g_finish_path[1][1] += 2000;
                    scene_curve_init(g_curve_pool, g_finish_path, 2, 60, 0, 0, g_beam_texture, 4, -0.4f, 0.08f,
                                0x10808ca0, 0, 8);
                    scene_ppp_start_part(g_impact_part, 14, 0, formationCenter[1] + 100, 0, 0, 0, 0, 1, 1, 1);
                }
            }
            if (++g_beam_triangle_frame >= 304)
                g_scene_state = 21;
        }
        break;
    }
    /* Time the burst effects and target cues. */
    case 21: {
        int i, burstFrame, frame;
        float scale;
#ifdef SCENE_SHORT_OPENING
        const int delay = 30;
#else
        const int delay = 0;
#endif
        if (!g_burst_started) {
            g_burst_started = 1;
            op_oef2_tex_clut_cue_multi(g_stage_texture_oef2, 30, 32, 256);
            scene_curve_pool_init();
            formationCenter[1] = formationCenter[0] = formationCenter[2] = 0;
            formationCenter[3] = 1;
            scene_camera_set_yaw_pos(formationCenter, 0);
#ifdef SCENE_SHORT_OPENING
            {
                Actor *a = g_target_actors;
#ifdef SCENE_MODEL_PARTS
                float k = 0.5f;
#else
                float k = 1.0f / 3.0f;
#endif
                for (i = 0; i < g_target_count; i++, a++)
                    a->scaledRadius = a->radius * k;
            }
            scene_actors_apply_org_matrices(g_caster_actors, 3);
            scene_actors_apply_org_matrices(g_target_actors, g_target_count);
            scene_ppp_start_part(g_map_hidden_part, 0, formationCenter[0], -410, formationCenter[2], 0, 5461, 0,
                               0.051f, 0.051f, 0.051f);
#else
            do {} while (0); /* DEBT(FAKE): another empty debug-macro loop; keeps the particle-env high part after the centre call */
            resetParticle(g_impact_part);
            resetParticle(g_scene_center_part);
            resetParticle(g_projectile_target_part);
#endif
            scene_camera_start_script(g_burst_camera_script);
            centerEffect(g_world_origin_part, 21, 0.5f);
            scene_targets_set_visible(1);
            SCENE_TARGET_CIRCLE(g_target_actors, g_target_count, formationCenter, 0, 0, 10.0f);
        }
        if (!g_pppUpdatePaused) {
            if (!g_burst_frame) {
    #ifndef SCENE_SHORT_OPENING
                op_oef2_se_on(SCENE_BURST_SOUND, 64, 256);
    #endif
                TkSetVibrateStream(7, 2, g_vibrate_bank);
            }
    #ifdef SCENE_SHORT_OPENING
            if (g_burst_frame == 5)
                op_oef2_se_on(SCENE_BURST_SOUND, 64, 256);
    #endif
            burstFrame = g_burst_frame;
            if (burstFrame == delay) {
                sceVu0CopyVector(g_burst_path[0], formationCenter);
                sceVu0CopyVector(g_burst_path[1], formationCenter);
                g_burst_path[0][1] -= 2000;
                scene_curve_init(g_curve_pool, g_burst_path, 2, 15, 0, 0, g_beam_texture, 5.6f, -0.4f, 0.08f,
                            0x40808ca0, 0x02000000, 4);
            }
            frame = g_burst_frame;
            if (frame >= delay + 15 && frame < delay + 30) {
                float *layer;
                {
                    /* DEBT(FAKE): hand-expanded u32->float; the asm stops gas from moving cvt.s.w into the
                     * b delay slot, which retail leaves as a nop */
                    u32 d = frame - delay - 15;
                    float f;
                    if ((s32)d >= 0) {
                        f = (s32)d;
                        /* DEBT(FAKE): Preserve the empty branch delay slot. */
                        OVL_NO_DELAY_SLOT();
                    } else {
                        f = (s32)((d & 1) | (d >> 1));
                        f += f;
                    }
                    scale = 1.0f;
                    scale -= f / 15.0f;
                }
                layer = scene_camera_get_slot(0);
                scale *= 5.0f;
                effect_camera_shake_start(layer, 1, 1, scale, scale);
            } else if (frame >= delay + 55) {
                float fade = 1.0f - (frame / 150);
                effect_camera_shake_start(scene_camera_get_slot(0), 1, 1, fade, fade);
                if (FFXGetLang() != 1) {
                    if (!g_burst_hit_delay_frames && (s16)g_burst_hits_left > 0) {
                        g_burst_hit_delay_frames = (int)(((frnd() - 1.0f) * 10.0f + 20.0f) / g_target_count);
                        MsSetDamage(g_effect_id,
                                      g_target_actors[(s16)g_burst_hits_left % g_target_count].actorId, 0);
                        g_burst_hits_left--;
                    }
                    g_burst_hit_delay_frames--;
                }
            } else
                effect_camera_shake_stop(scene_camera_get_slot(0));
            if ((s16)g_burst_frame == delay + 15) {
                centerEffect(g_after_ot3d_part, 8, 2);
                centerEffect(g_impact_part, 23, 2);
            } else if ((s16)g_burst_frame == delay + 55)
                centerEffect(g_scene_center_part, 1, 2);
            if ((s16)g_burst_frame == delay + 61) {
                resetParticle(g_world_origin_part);
                scene_targets_set_visible(0);
            }
            if ((s16)++g_burst_frame >= delay + 205)
                g_scene_state = 23;
        }
        break;
    }
    /* Restore the scene and scatter sparks. */
    case 23: {
        float scale[4];
        int i;
        if (!g_sparks_started) {
            float minX, maxX, minZ, maxZ;
            Actor *a;
            g_sparks_started = 1;
            scene_curve_pool_init();
            scene_slot80_pool_clear();
            scene_actors_restore_shadows();
            op_oef2_tex_clut_cue_multi(g_stage_texture_oef2, 35, 36, 256);
            minZ = 1e17f;
            maxZ = -1e17f;
            resetParticle(g_map_hidden_part);
            minX = minZ;
            resetParticle(g_world_origin_part);
            maxX = maxZ;
            resetParticle(g_impact_part);
            resetParticle(g_scene_center_part);
            yiRenderEnable(1);
            yiRenderEnable(4);
            yiRenderEnable(16);
            yiSetBackColor(g_saved_back_color);
            formationCenter[1] = formationCenter[2] = formationCenter[0] = 0;
            scene_actors_bindeff_draw_on(g_target_actors, g_target_count);
            for (i = 0, a = g_target_actors; i < g_target_count; i++, a++) {
                if (a->original.coordinates[0] < minX)
                    minX = a->original.coordinates[0];
                if (a->original.coordinates[0] > maxX)
                    maxX = a->original.coordinates[0];
                if (a->original.coordinates[2] < minZ)
                    minZ = a->original.coordinates[2];
                if (a->original.coordinates[2] > maxZ)
                    maxZ = a->original.coordinates[2];
                a->transform.position = a->original.position;
                MsGetChrScale(a->actorId, scale);
                a->scaledRadius = Ch_GetDataScale(a->model) * scale[1] * 0.001f;
                a->yaw = a->originalYaw;
                scene_actor_set_visible(a, 1);
                Ch_SetOrgMatrix(a->model, 0);
            }
            formationCenter[0] = (minX + maxX) * 0.5f;
            formationCenter[1] = MsGetChrGround(g_target_actors[0].actorId);
            formationCenter[2] = (minZ + maxZ) * 0.5f;
            formationCenter[3] = 1;
            scene_camera_set_yaw_pos(formationCenter, g_target_actors[0].yaw);
    #ifdef SCENE_MODEL_PARTS
            if (g_is_battle_565_0) {
                SET_MODEL_PARTS(0);
                Ch_SetOrgMatrix(g_target_actors[0].model, 0);
                scene_camera_start_script(g_ending_camera_scripts[1]);
            } else if (g_is_battle_566_0) {
                SET_MODEL_PARTS(0);
                Ch_SetOrgMatrix(g_target_actors[0].model, 0);
                scene_camera_start_script(g_ending_camera_scripts[2]);
            } else if (g_is_battle_583_0) {
                scene_actors_set_visible(g_other_actors, g_other_actor_count, 1);
                scene_camera_start_script(g_ending_camera_scripts[3]);
            } else if (g_is_battle_586_0) {
                scene_actors_set_visible(g_other_actors, g_other_actor_count, 1);
                scene_camera_start_script(g_ending_camera_scripts[4]);
            } else if (g_is_battle_395_70)
                scene_camera_start_script(g_ending_camera_scripts[5]);
            else
    #endif
                scene_camera_start_script(g_ending_camera_scripts[0]);
        }
        if (!g_pppUpdatePaused) {
            if ((s16)g_sparks_frame < 60) {
                int n = 16;
                while (n--) {
                    float r;
                    Spark *s = scene_slot80_pool_alloc();
                    if (!s)
                        break;
                    s->update = scene_sprite_step_motion;
                    s->flags = s->age = 0;
                    s->texture = g_spark_texture;
                    s->type = 1;
                    s->color = 0x20808080;
                    s->size = 0.005f;
                    s->growth = 0.001f;
                    s->acceleration = -0.0002f;
                    s->position[0] = variedSpark(0.5, 8);
                    s->position[1] = variedSpark(0.5, 8);
                    r = frnd() - 1.0f;
                    s->position[2] = (r + 1.0f) * 10.0f;
                    s->position[3] = 1;
                    s->velocity[0] = variedSpark(0.5, 0.1f);
                    s->velocity[1] = variedSpark(0.3, 0.02f);
                    s->velocity[2] = variedSpark(0.5, 0.1f);
                    s->spin[0] = variedSpark(0.5, 0.01f);
                    r = frnd() - 1.0f;
                    s->spin[1] = r * 0.002f;
                    s->spin[2] = variedSpark(0.5, 0.01f);
                }
            }
            if (g_sparks_frame == 30)
                MsSetDamage(g_effect_id, -5, 0);
            if ((s16)++g_sparks_frame >= 90)
                g_scene_state = 24;
        }
        break;
    }
    /* Finish the actor animations and fade the effect layer. */
    case 24: {
        float offset[4], matrix[4][4], right[4], left[4], scale;
        int i;
        Actor *actor;
        if (!g_finale_started) {
            int i;
            Actor *p;
            g_finale_started = 1;
            scene_targets_set_visible(0);
            sceVu0CopyVector(formationCenter, g_initial_scene_center);
            for (i = 0, p = g_caster_actors; i < 3; i++, p++) {
                p->yaw = g_caster_actors[0].yaw;
                p->transform.position = g_scene_center.position;
            }
            offset[0] = 9.5f;
            offset[1] = 0;
            offset[2] = 10.5f;
            offset[3] = 1;
            pppGetRotMatrixY(matrix, 0x4000 - g_caster_actors[0].yaw);
            sceVu0ApplyMatrix(offset, matrix, offset);
            g_caster_actors[1].transform.coordinates[0] += offset[0];
            g_caster_actors[1].transform.coordinates[2] += offset[2];
            scene_actor_set_visible(&g_caster_actors[1], 1);
            scene_actor_set_motion(&g_caster_actors[1], 200);
            scene_camera_set_yaw_pos(formationCenter, g_caster_actors[0].yaw);
            scene_camera_start_script(g_finale_camera_script);
        }
        if (!g_pppUpdatePaused) {
            if (g_finale_frame == 0) {
                op_oef2_se_on(SCENE_FINALE_SOUND, 64, 256);
                TkSetVibrateStream(7, 3, g_vibrate_bank);
            }
            actor = g_caster_actors;
            for (i = 0; i < 3; i++, actor++) {
                switch (i) {
                case 0:
                    if (g_finale_frame == 40) {
                        scene_actor_set_visible(actor, 1);
                        scene_actor_set_motion(actor, 200);
                    }
                    if (actor->motion == 200) {
                        if (actor->frame == 17) {
                            scene_ppp_start_part(g_finale_party0_part, 11, actor->transform.coordinates[0],
                                               actor->transform.coordinates[1] - 0.1f,
                                               actor->transform.coordinates[2], 0, 0, 0, 0.17f, 0.17f, 0.17f);
                            g_finale_shake_frame = 0;
                        } else if (actor->frame == actor->endFrame)
                            scene_actor_set_motion(actor, 201);
                    }
                    break;
                case 1:
                    if (actor->motion == 200) {
                        if (actor->frame == actor->endFrame)
                            scene_actor_set_motion(actor, 201);
                    }
                    break;
                case 2:
                    if (g_finale_frame == 40) {
                        scene_actor_set_visible(actor, 1);
                        scene_actor_set_motion(actor, 200);
                    }
                    if (actor->motion == 200) {
                        if (actor->frame == 84) {
                            Ch_ElemGetPos(actor->model, 28, 0, right);
                            Ch_ElemGetPos(actor->model, 17, 0, left);
                            right[0] = (right[0] + left[0]) * 0.5f;
                            right[1] = (right[1] + left[1]) * 0.5f;
                            right[2] = (right[2] + left[2]) * 0.5f;
                            scene_ppp_start_part(g_finale_party2_part, 19, right[0], right[1], right[2], 0, 0, 0,
                                               0.1f, 0.1f, 0.1f);
                        } else if (actor->frame == actor->endFrame)
                            scene_actor_set_motion(actor, 201);
                    }
                    break;
                }
            }
            if ((s16)g_finale_shake_frame < 15) {
                scale = 1.0f - (s16)g_finale_shake_frame / 15.0f;
                effect_camera_shake_start(scene_camera_get_slot(0), 1, 1, scale, scale);
                g_finale_shake_frame++;
            } else
                effect_camera_shake_stop(scene_camera_get_slot(0));
            if ((s16)++g_finale_frame >= 160)
                g_scene_state = 100;
        }
        break;
    }
    case 100:
        op_func_after_ot3d_free(g_after_ot3d_handle);
        yiRenderEnable(1);
        yiRenderEnable(4);
        yiRenderEnable(16);
        yiSetBackColor(g_saved_back_color);
        scene_actors_restore_battle_pos(g_caster_actors, 3);
        scene_actors_restore_battle_pos(g_target_actors, g_target_count);
        scene_actor_set_draw_situation(g_caster_actors, 0);
        scene_targets_set_draw_situation(0);
        MsEffectTerminate(g_effect_id);
        break;
    }
    if (!g_pppUpdatePaused) {
        Actor *a;
        scene_curve_pool_tick();
        for (i = 0, a = g_caster_actors; i < 3; i++, a++)
            a->frame++;
        {
            Actor *t;
            int n;
            for (n = 0, t = g_target_actors; n < g_target_count; n++, t++)
                t->frame++;
        }
        scene_camera_seq_step();
    }
    scene_actors_build_matrices(g_caster_actors, 3);
    scene_actors_build_matrices(g_target_actors, g_target_count);
    if (g_camera_keyframe)
        scene_camera_update_all();
    return 0;
}
