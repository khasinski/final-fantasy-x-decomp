#include "p8_character_path.h"
#include "color_track.h"
#include "p8_particle_setup.h"

extern u8 g_particle_prop_ops[];
extern u8 g_explosion_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern u8 effect_apply_damage_all[];
extern P8CharacterPath g_caster_path;
extern ColorTrack g_explosion_flash;
extern u8 g_screen_fades[];
extern s32 g_detonation_timer;
extern u8 *g_shape_packet_buf;
extern P8PppMgr g_particle_mgr;
extern P8PObj g_explosion_particle;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

extern void shape_draw_work_reset_packet(P8Task *);
extern void bomb_self_destruct_main_task(P8Task *);
extern void bomb_self_destruct_emit_embers_task(P8Task *);
extern void bomb_self_destruct_vibrate_cb(P8PObj *);
extern float effect_target_get_yaw(s32);
extern void effect_target_get_pos(s32, float *, s32);
extern float effect_target_get_width(s32);
extern void effect_target_set_shade_color(s32, float, float, float, s32);
extern void effect_motion_seq_init(s32, P8Motion *, const P8MotCmd *);
extern void effect_set_map_color_mod(s32);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, s32);
extern void particle_mgr_start(void *, void *, s32, s32, float, s32, void *);
extern void vec3_dir_to_pitch_yaw(float *, float *, float *);
extern void vec3_add_rotated_offset(float *, float *, float *);
extern float vec3_distance(float *, float *);
extern void effect_chr_path_start(P8CharacterPath *, s32, float *, float, float, float, s32);
extern void effect_color_flash_start(ColorTrack *, s32);
extern void effect_screen_fade_gray_start(void *, float, float, s32, s32);
extern void animated_particle_pool_init(void *, s32);

s32 bomb_self_destruct_scene_init(void) {
    float vec0[4];
    float vec1[4];
    float vec2[4];
    float vec3[4];
    s32 n;
    s32 t;
    u8 *base;
    u8 *p;
    P8PppMgr *s6638;
    P8Task *task;

    base = g_work_mem;
    g_particle_heap_buf = base;
    g_ppp_packet_buf = base + 0x40000;
    g_shape_packet_buf = base + 0x140000;
    s6638 = &g_particle_mgr;

    s6638->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(s6638, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    effect_target_get_pos(-1, vec0, 0);
    {
        float *pvec1 = vec1;
        effect_target_get_pos(0, pvec1, 0);
        vec1[1] = vec0[1];
        vec3_dir_to_pitch_yaw(vec2, vec0, pvec1);
        vec2[0] = 0.0f;
        vec3[0] = 0.0f;
        vec3[1] = 0.0f;
        vec3[2] = effect_target_get_width(0);
        vec3_add_rotated_offset(vec2, pvec1, vec3);

        n = (s32)(vec3_distance(vec0, pvec1) / 3.0f);
        particle_mgr_start(s6638, &g_explosion_particle, 0, n + 3, 0.07f, 2, effect_apply_damage_all);
        effect_target_get_pos(-1, &g_explosion_particle.trans.v.x, 3);
        g_explosion_particle.rot.v.y = effect_target_get_yaw(-1);
        g_explosion_particle.trans.v.y -= 20.0f;
        g_explosion_particle.on_tick = bomb_self_destruct_vibrate_cb;

        p = base + 0x188000;
        effect_sound_seq_init(p, g_effect_oef2_data, g_explosion_sound_cmds);
        g_explosion_particle.attachment = p;
        g_explosion_particle.trans.v.x = vec1[0];
        g_explosion_particle.trans.v.z = vec1[2];

        effect_chr_path_start(&g_caster_path, -1, pvec1, 0.25f, 0.7f, 1.0f, n);
    }
    effect_motion_seq_init(-1, &g_caster_path.motion, g_caster_motion_cmds);
    g_caster_path.flags = P8_PATH_RUN_SEQUENCE_DURING_DELAY;
    g_caster_path.delay = 9;
    effect_target_set_shade_color(-1, 2.0f, 0.3f, 0.3f, n);

    {
        ColorTrack *flash = &g_explosion_flash;
        flash->start[0] = flash->start[1] = flash->start[2] = 0xFF;
        flash->start[3] = 0x80;
        flash->delay = n + 5;
        flash->blend = 0x48;
        flash->end[0] = flash->end[1] = flash->end[2] = flash->end[3] = 0;
        flash->fix = 0;
        effect_color_flash_start(flash, 0x14);
        g_detonation_timer = flash->delay;
    }
    t = 16;
    if (6 >= n) {
        t = 9;
    }
    effect_screen_fade_gray_start(g_screen_fades, 1.0f, 0.5f, t, 0);
    effect_screen_fade_gray_start(g_screen_fades + 0x40, 0.5f, 1.0f, 16, t + n - 1);
    effect_set_map_color_mod(1);

    task = effect_task_alloc(shape_draw_work_reset_packet);
    task->group = 1;
    effect_task_enqueue(task);

    effect_task_enqueue(effect_task_alloc(bomb_self_destruct_emit_embers_task));
    animated_particle_pool_init(base + 0x180000, 0x100);

    task = effect_task_alloc(bomb_self_destruct_main_task);
    task->group = 2;
    effect_task_enqueue(task);

    return 0;
}
