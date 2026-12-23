#include "p8_character_path.h"
#include "color_track.h"
#include "p8_particle_setup.h"

extern u8 D_01B00040[];
extern u8 D_01B004F0[];
extern const P8MotCmd D_01B00508[];
extern u8 effect_apply_damage_all[];
extern P8CharacterPath D_01B06450;
extern ColorTrack D_01B06510;
extern u8 D_01B065B0[];
extern s32 D_01B06630;
extern u8 *D_01B06634;
extern P8PppMgr D_01B06638;
extern P8PObj D_01B06680;
extern u8 *D_01B067B0;
extern u8 *D_01B067B4;
extern u8 D_01B0C420[];
extern u8 D_01B6A180[];

extern void shape_draw_work_reset_packet(P8Task *);
extern void bomb_self_destruct_main_task(P8Task *);
extern void bomb_self_destruct_emit_embers_task(P8Task *);
extern void bomb_self_destruct_vibrate_cb(P8PObj *);
extern float effect_target_get_yaw(s32);
extern void effect_target_get_pos(s32, float *, s32);
extern float effect_target_get_width(s32);
extern void effect_target_set_shade_color(s32, s32, float, float, float);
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
extern void effect_color_flash_start(void *, s32, s32);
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

    base = D_01B6A180;
    D_01B067B0 = base;
    D_01B067B4 = base + 0x40000;
    D_01B06634 = base + 0x140000;
    s6638 = &D_01B06638;

    s6638->cfg = P8ParticleConfig(D_01B0C420, 0);
    particle_mgr_init(s6638, D_01B00040, D_01B067B0, 0x40000);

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
        particle_mgr_start(s6638, &D_01B06680, 0, n + 3, 0.07f, 2, effect_apply_damage_all);
        effect_target_get_pos(-1, &D_01B06680.trans.v.x, 3);
        D_01B06680.rot.v.y = effect_target_get_yaw(-1);
        D_01B06680.trans.v.y -= 20.0f;
        D_01B06680.on_tick = bomb_self_destruct_vibrate_cb;

        p = base + 0x188000;
        effect_sound_seq_init(p, D_01B0C420, D_01B004F0);
        D_01B06680.attachment = p;
        D_01B06680.trans.v.x = vec1[0];
        D_01B06680.trans.v.z = vec1[2];

        effect_chr_path_start(&D_01B06450, -1, pvec1, 0.25f, 0.7f, 1.0f, n);
    }
    effect_motion_seq_init(-1, &D_01B06450.motion, D_01B00508);
    D_01B06450.flags = P8_PATH_RUN_SEQUENCE_DURING_DELAY;
    D_01B06450.delay = 9;
    effect_target_set_shade_color(-1, n, 2.0f, 0.3f, 0.3f);

    {
        ColorTrack *s6510 = &D_01B06510;
        u8 cff = 0xFF;
        s32 dur;
        u8 c80;
        u8 c48;
        ColorTrack *a0;
        /* DEBT(ORDER): Keep s6510, cff live across this instruction boundary. */
        __asm__("" : "+r"(cff) : "r"(s6510));
        dur = n + 5;
        c80 = 0x80;
        c48 = 0x48;
        /* DEBT(ORDER): Keep dur, c80 live across this instruction boundary. */
        __asm__("" : "+r"(c80), "+r"(c48) : "r"(cff), "r"(dur));
        s6510->start[0] = cff;
        a0 = s6510;
        /* DEBT(ORDER): Preserve the order of writes to the effect state. */
        *(volatile u8 *)&s6510->start[3] = c80;
        *(volatile s32 *)&s6510->delay = dur;
        *(volatile u8 *)&s6510->blend = c48;
        *(volatile u8 *)&s6510->start[2] = cff;
        *(volatile u8 *)&s6510->start[1] = cff;
        s6510->end[3] = 0;
        s6510->end[2] = 0;
        s6510->end[1] = 0;
        s6510->end[0] = 0;
        /* DEBT(ORDER): Keep s6510, s6510->end[0] live across this instruction boundary. */
        __asm__("" : "+r"(s6510) : "r"(c80), "r"(c80), "r"(c48));
        s6510->fix = 0;
        effect_color_flash_start(a0, 0x14, dur);
        D_01B06630 = s6510->delay;
    }
    t = 16;
    if (6 >= n) {
        t = 9;
    }
    effect_screen_fade_gray_start(D_01B065B0, 1.0f, 0.5f, t, 0);
    effect_screen_fade_gray_start(D_01B065B0 + 0x40, 0.5f, 1.0f, 16, t + n - 1);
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
