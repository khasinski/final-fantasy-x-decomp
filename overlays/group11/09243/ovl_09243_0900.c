#include "p8_character_path.h"
#include "p8_effects.h"
#include "p8_particle_setup.h"

#include "ovl_resident.h"
typedef struct {
    float x, y, z, w;
} Vec4 __attribute__((aligned(16)));

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x08];
    Vec4 pos;
    u8 padE0[0x34];
    s32 w114;
    u8 pad118[0x18];
} Ovl09243Ctx;

extern u8 D_01B00040[];
extern u8 D_01B004A0[];
extern const P8MotCmd D_01B004B8[];
extern void effect_task_terminate_after_delay(P8Task *);
extern u8 effect_apply_damage_all[];
extern P8Motion D_01B05168;
extern Ovl09243Ctx D_01B05190[];
extern P8CharacterPath D_01B05520;
extern P8SoundFollower D_01B056A0;
extern P8PppMgr D_01B05700;
extern u8 *D_01B05740;
extern u8 *D_01B05744;
extern u8 D_01B0AAA0[];
extern u8 D_01B9B5C0[];

extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, Vec4 *, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern int effect_motion_seq_update(P8Motion *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, float, int, int, int, void *);
extern int particle_mgr_update(void *, void *);
extern void vec3_dir_to_pitch_yaw(Vec4 *, Vec4 *, Vec4 *);
extern void vec3_add_rotated_offset(Vec4 *, Vec4 *, Vec4 *);
extern void effect_chr_path_start(P8CharacterPath *, int, Vec4 *, int, float, float, float);
extern void effect_sound_follower_start(P8SoundFollower *, void *, void *, int);

void gnaw_main_task(P8Task *a0);

int gnaw_scene_init(void)
{
    u8 *p = D_01B9B5C0;
    P8PppMgr *mgr;
    Ovl09243Ctx *ctx;
    Vec4 v00;
    Vec4 v10;
    Vec4 v20;
    Vec4 v30;
    float rot;
    int i;

    D_01B05744 = p + 0x40000;
    D_01B05740 = p;
    mgr = &D_01B05700;
    mgr->cfg = P8ParticleConfig(D_01B0AAA0, 0);
    particle_mgr_init(mgr, D_01B00040, D_01B05740, 0x40000);

    ctx = D_01B05190;
    rot = effect_target_get_yaw(0);
    for (i = 0; i < 2; i++, ctx++) {
        particle_mgr_start(mgr, ctx, 0.35f, 0, 28, 0, 0);
        effect_target_get_pos(0, &ctx->pos, 1);
        ctx->pos.x += op_random(2.0f);
        ctx->pos.y += op_random(4.0f);
        ctx->pos.z += op_random(2.0f);
        ctx->fC4 = rot;
        ctx->w114 += func_002EFD78() % 8;
    }

    particle_mgr_start(mgr, ctx, 0.35f, 0, 28, 0, effect_apply_damage_all);
    effect_target_get_pos(0, &ctx->pos, 1);
    ctx->fC4 = rot;

    effect_target_get_pos(-1, &v00, 0);
    effect_target_get_pos(0, &v10, 0);
    vec3_dir_to_pitch_yaw(&v20, &v00, &v10);
    v30.x = 0.0f;
    v30.y = 0.0f;
    v30.z = 4.0f;
    vec3_add_rotated_offset(&v20, &v10, &v30);

    effect_chr_path_start(&D_01B05520, -1, &v10, 28, 0.5f, 1.2f, 0.99f);
    D_01B05520.motion.done = 1;
    effect_sound_follower_start(&D_01B056A0, D_01B0AAA0, D_01B004A0, 1);
    D_01B056A0.target = -1;
    effect_motion_seq_init(-1, &D_01B05168, D_01B004B8);
    effect_task_enqueue(effect_task_alloc(gnaw_main_task));
    return 0;
}

void gnaw_main_task(P8Task *a0)
{
    int r = effect_motion_seq_update(&D_01B05168);
    if (particle_mgr_update(&D_01B05700, D_01B05744) == 1 && r == 1 && (D_01B05520.flags & P8_PATH_COMPLETE)) {
        a0->arg.value = 3;
        a0->top->fn = effect_task_terminate_after_delay;
    }
}
