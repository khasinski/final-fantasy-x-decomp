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

extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern void effect_task_terminate_after_delay(P8Task *);
extern u8 effect_apply_damage_all[];
extern P8Motion g_caster_motion_seq;
extern Ovl09243Ctx g_hit_particles[];
extern P8CharacterPath g_caster_path;
extern P8SoundFollower g_caster_sound_follower;
extern P8PppMgr g_particle_mgr;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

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
    u8 *p = g_work_mem;
    P8PppMgr *mgr;
    Ovl09243Ctx *ctx;
    Vec4 v00;
    Vec4 v10;
    Vec4 v20;
    Vec4 v30;
    float rot;
    int i;

    g_ppp_packet_buf = p + 0x40000;
    g_particle_heap_buf = p;
    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    ctx = g_hit_particles;
    rot = effect_target_get_yaw(0);
    for (i = 0; i < 2; i++, ctx++) {
        particle_mgr_start(mgr, ctx, 0.35f, 0, 28, 0, 0);
        effect_target_get_pos(0, &ctx->pos, 1);
        ctx->pos.x += op_random(2.0f);
        ctx->pos.y += op_random(4.0f);
        ctx->pos.z += op_random(2.0f);
        ctx->fC4 = rot;
        ctx->w114 += rand() % 8;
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

    effect_chr_path_start(&g_caster_path, -1, &v10, 28, 0.5f, 1.2f, 0.99f);
    g_caster_path.motion.done = 1;
    effect_sound_follower_start(&g_caster_sound_follower, g_effect_oef2_data, g_caster_sound_cmds, 1);
    g_caster_sound_follower.target = -1;
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_task_enqueue(effect_task_alloc(gnaw_main_task));
    return 0;
}

void gnaw_main_task(P8Task *a0)
{
    int r = effect_motion_seq_update(&g_caster_motion_seq);
    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && r == 1 && (g_caster_path.flags & P8_PATH_COMPLETE)) {
        a0->arg.value = 3;
        a0->top->fn = effect_task_terminate_after_delay;
    }
}
