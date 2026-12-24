/* Effect 09355 (Self-Destruct): init and main task of the scene. The caster moves along a path to a point 10 units in
 * front of the first target. There the explosion particle starts and applies the damage; a white flash fills the
 * screen and the caster is made invisible. The map is dimmed to half brightness meanwhile. The movement along the
 * path is in ovl_09355_4cf0.c. */
#include "p8_character_path.h"
#include "color_track.h"
#include "p8_effects.h"
#include "p8_particle_setup.h"

extern u8 g_particle_prop_ops[];
extern u8 g_explosion_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern void effect_task_terminate_after_delay(P8Task *);
extern void effect_apply_damage_all(P8PObj *);
extern P8CharacterPath g_caster_path;
extern ColorTrack g_explosion_flash;
extern P8Fade g_screen_fades[];
extern s32 g_detonation_timer;
extern P8PppMgr g_particle_mgr;
extern P8PObj g_explosion_particle;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, P8Vec *, int);
extern void effect_target_set_visible(int, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_set_map_color_mod(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(P8PppMgr *, P8PObj *, float, int, int, int, P8PObjFn);
extern int particle_mgr_update(void *, void *);
extern void vec3_dir_to_pitch_yaw(P8Vec *, P8Vec *, P8Vec *);
extern void vec3_add_rotated_offset(P8Vec *, P8Vec *, P8Vec *);
extern void effect_chr_path_start(P8CharacterPath *, int, P8Point *, int, float, float, float);
extern void effect_color_flash_start(void *, int);
extern void effect_screen_fade_gray_start(P8Fade *, float, float, int, int);

void flan_self_destruct_main_task(P8Task *a0);

int flan_self_destruct_scene_init(void)
{
    u8 *p = g_work_mem;
    u8 *res = g_effect_oef2_data;
    P8PppMgr *mgr;
    P8PObj *ctx;
    P8Vec v00;
    P8Vec v10;
    P8Vec v20;
    P8Vec v30;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    ctx = &g_explosion_particle;
    particle_mgr_start(mgr, ctx, 0.07f, 0, 30, 2, effect_apply_damage_all);
    effect_target_get_pos(-1, &ctx->trans, 3);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->trans.v.y -= 20.0f;

    p += 0x140000;
    effect_sound_seq_init(p, res, g_explosion_sound_cmds);
    ctx->attachment = p;

    effect_target_get_pos(-1, &v00, 0);
    effect_target_get_pos(0, &v10, 0);
    v10.v.y = v00.v.y;
    vec3_dir_to_pitch_yaw(&v20, &v00, &v10);
    v20.v.x = 0.0f;
    v30.v.x = 0.0f;
    v30.v.y = 0.0f;
    v30.v.z = 10.0f;
    vec3_add_rotated_offset(&v20, &v10, &v30);

    ctx->trans.v.x = v10.v.x;
    ctx->trans.v.z = v10.v.z;

    effect_chr_path_start(&g_caster_path, -1, &v10.v, 30, 0.5f, 1.2f, 0.99f);
    effect_motion_seq_init(-1, &g_caster_path.motion, g_caster_motion_cmds);

    g_explosion_flash.start[2] = 255;
    g_explosion_flash.start[1] = 255;
    g_explosion_flash.start[0] = 255;
    g_explosion_flash.start[3] = 128;
    g_explosion_flash.end[3] = 0;
    g_explosion_flash.end[2] = 0;
    g_explosion_flash.end[1] = 0;
    g_explosion_flash.end[0] = 0;
    g_explosion_flash.delay = 32;
    g_explosion_flash.blend = 72;
    g_explosion_flash.fix = 0;
    effect_color_flash_start(&g_explosion_flash, 10);

    g_detonation_timer = g_explosion_flash.delay;
    effect_screen_fade_gray_start(&g_screen_fades[0], 1.0f, 0.5f, 30, 0);
    effect_screen_fade_gray_start(&g_screen_fades[1], 0.5f, 1.0f, 16, 54);
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(flan_self_destruct_main_task));
    return 0;
}

void flan_self_destruct_main_task(P8Task *a0)
{
    if (g_detonation_timer > 0) {
        if (--g_detonation_timer == 0) {
            effect_target_set_visible(-1, 0);
        }
    }
    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && (g_caster_path.flags & P8_PATH_COMPLETE)) {
        a0->arg.value = 3;
        a0->top->fn = effect_task_terminate_after_delay;
    }
}
