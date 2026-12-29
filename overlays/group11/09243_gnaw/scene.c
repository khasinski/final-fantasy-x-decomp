/* Effect 09243 (GNAW): the caster rushes to the first target and hits it. The start function sends the caster there
 * in 28 frames and starts three hit particles: two at a random offset and 0 to 7 frames after the arrival, and one
 * exactly on arrival that deals the damage. The main task ends the effect when the caster has arrived and its motions
 * and the particles are finished. */
#include "shared/character/character_path.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/particle/particle_config.h"
#include "shared/math/vector_types.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"

extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Motion g_caster_motion_seq;
extern P8PObj g_hit_particles[];
extern P8CharacterPath g_caster_path[2];
extern P8SoundFollower g_caster_sound_follower;
extern P8PppMgr g_particle_mgr;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];


void gnaw_main_task(P8Task *task);
#ifdef FFX_EFFECT_JP
static void gnaw_return(P8CharacterPath *path);
#endif

int gnaw_scene_init(void)
{
    u8 *p = g_work_mem;
    P8PppMgr *mgr;
    P8PObj *ctx;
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
        particle_mgr_start(mgr, ctx, 0, 0.35f, 28, 0, 0);
        effect_target_get_pos(0, ctx->trans.f, 1);
        ctx->trans.v.x += op_random(2.0f);
        ctx->trans.v.y += op_random(4.0f);
        ctx->trans.v.z += op_random(2.0f);
        ctx->rot.v.y = rot;
        ctx->delay += rand() % 8;
    }

    particle_mgr_start(mgr, ctx, 0, 0.35f, 28, 0, effect_apply_damage_all);
    effect_target_get_pos(0, ctx->trans.f, 1);
    ctx->rot.v.y = rot;

    effect_target_get_pos(-1, &v00, 0);
    effect_target_get_pos(0, &v10, 0);
    vec3_dir_to_pitch_yaw(&v20, &v00, &v10);
    v30.x = 0.0f;
    v30.y = 0.0f;
    v30.z = 4.0f;
    vec3_add_rotated_offset(&v20, &v10, &v30);

    effect_chr_path_start(&g_caster_path[0], -1, &v10, 0.5f, 1.2f, 0.99f, 28);
    g_caster_path[0].motion.done = 1;
#ifdef FFX_EFFECT_JP
    g_caster_path[0].onArrival = gnaw_return;
#endif
    effect_sound_follower_start(&g_caster_sound_follower, g_effect_oef2_data, g_caster_sound_cmds, 1);
    g_caster_sound_follower.target = -1;
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_task_enqueue(effect_task_alloc(gnaw_main_task));
    return 0;
}

void gnaw_main_task(P8Task *task)
{
    int r = effect_motion_seq_update(&g_caster_motion_seq);
    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && r == 1 &&
        (g_caster_path[0].flags & P8_PATH_COMPLETE)
#ifdef FFX_EFFECT_JP
        && (g_caster_path[1].flags & P8_PATH_COMPLETE)
#endif
    ) {
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}

#ifdef FFX_EFFECT_JP
static void gnaw_return(P8CharacterPath *path)
{
    Vec4 position;
    P8CharacterPath *ret;

    effect_target_get_btl_pos(-1, &position.x);
    ret = &g_caster_path[1];
    effect_chr_path_start(ret, -1, &position, 0.5f, 1.2f, 0.99f, 28);
    ret->motion.done = 1;
    ret->delay = 40;
}
#endif
