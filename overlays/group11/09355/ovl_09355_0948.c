#include "p8_character_path.h"
#include "color_track.h"
#include "p8_effects.h"
#include "p8_particle_setup.h"

extern u8 D_01B00040[];
extern u8 D_01B004F0[];
extern const P8MotCmd D_01B00508[];
extern void effect_task_terminate_after_delay(P8Task *);
extern void effect_apply_damage_all(P8PObj *);
extern P8CharacterPath D_01B05420;
extern ColorTrack D_01B054E0;
extern P8Fade D_01B05580[];
extern s32 D_01B05600;
extern P8PppMgr D_01B05608;
extern P8PObj D_01B05650;
extern u8 *D_01B05780;
extern u8 *D_01B05784;
extern u8 D_01B0ACA0[];
extern u8 D_01B67E00[];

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
    u8 *p = D_01B67E00;
    u8 *res = D_01B0ACA0;
    P8PppMgr *mgr;
    P8PObj *ctx;
    P8Vec v00;
    P8Vec v10;
    P8Vec v20;
    P8Vec v30;

    D_01B05780 = p;
    D_01B05784 = p + 0x40000;
    mgr = &D_01B05608;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, D_01B00040, D_01B05780, 0x40000);

    ctx = &D_01B05650;
    particle_mgr_start(mgr, ctx, 0.07f, 0, 30, 2, effect_apply_damage_all);
    effect_target_get_pos(-1, &ctx->trans, 3);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->trans.v.y -= 20.0f;

    p += 0x140000;
    effect_sound_seq_init(p, res, D_01B004F0);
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

    effect_chr_path_start(&D_01B05420, -1, &v10.v, 30, 0.5f, 1.2f, 0.99f);
    effect_motion_seq_init(-1, &D_01B05420.motion, D_01B00508);

    D_01B054E0.start[2] = 255;
    D_01B054E0.start[1] = 255;
    D_01B054E0.start[0] = 255;
    D_01B054E0.start[3] = 128;
    D_01B054E0.end[3] = 0;
    D_01B054E0.end[2] = 0;
    D_01B054E0.end[1] = 0;
    D_01B054E0.end[0] = 0;
    D_01B054E0.delay = 32;
    D_01B054E0.blend = 72;
    D_01B054E0.fix = 0;
    effect_color_flash_start(&D_01B054E0, 10);

    D_01B05600 = D_01B054E0.delay;
    effect_screen_fade_gray_start(&D_01B05580[0], 1.0f, 0.5f, 30, 0);
    effect_screen_fade_gray_start(&D_01B05580[1], 0.5f, 1.0f, 16, 54);
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(flan_self_destruct_main_task));
    return 0;
}

void flan_self_destruct_main_task(P8Task *a0)
{
    if (D_01B05600 > 0) {
        if (--D_01B05600 == 0) {
            effect_target_set_visible(-1, 0);
        }
    }
    if (particle_mgr_update(&D_01B05608, D_01B05784) == 1 && (D_01B05420.flags & P8_PATH_COMPLETE)) {
        a0->arg.value = 3;
        a0->top->fn = effect_task_terminate_after_delay;
    }
}
