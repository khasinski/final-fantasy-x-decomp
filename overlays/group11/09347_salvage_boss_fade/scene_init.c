/* Effect 09347: an actor of an event scene (actor 20 of the field script) disappears. A script lifts the actor
 * slowly, lets it sink faster and faster, then starts a particle burst in which it fades out; a second script moves
 * the camera and sets the screen blur. This init starts both scripts; the task in scene.c runs them, hides
 * the actor and ends the effect. */
#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "shared/camera/effect_camera.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/particle/particle_config.h"
#include "shared/math/vector_types.h"
#include "shared/battle/effect_api.h"

extern s32 g_effect_id;
extern P8Targets g_targets;
extern u8 g_work_mem[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 *g_shape_packet_buf;
extern u8 g_effect_oef2_data[];
extern P8PppMgr g_particle_mgr;
extern u8 g_particle_prop_ops[];
extern P8PObj g_caster_particle;
extern P8Motion g_caster_motion_seq;
extern const P8MotCmd g_caster_motion_cmds[];
extern EffectScript g_scene_script;
extern EffectScriptWord g_scene_script_code[];
extern EffectScript g_camera_script;
extern EffectScriptWord g_camera_script_code[];
extern P8SoundFollower g_caster_sound_follower;
extern u8 g_caster_sound_cmds[];
extern void float_death_main_task(P8Task *);
extern s32 g_caster_sink_speed;


s32 float_death_scene_init(void)
{
    Vec4 v;
    u8 *s3 = g_work_mem;
    u8 *s2;
    P8PppMgr *particles;
    EffectCamera *cam;
    P8Task *n;

    g_particle_heap_buf = s3;
    g_ppp_packet_buf = s3 + 0x40000;
    g_shape_packet_buf = s3 + 0x140000;
    g_targets.chr = 20;
    g_targets.count = 0;
    effect_targets_init_field(g_effect_id);

    s2 = g_effect_oef2_data;
    particles = &g_particle_mgr;
    particles->cfg = P8ParticleConfig(s2, 0);
    particle_mgr_init(particles, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    particle_mgr_start(particles, &g_caster_particle, 1, 0.4f, 0, 0, 0);
    effect_target_get_pos(-1, g_caster_particle.trans.f, 1);
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_script_start(&g_camera_script, g_camera_script_code);
    effect_camera_init(1);
    effect_target_get_pos(-1, &v, 1);
    effect_camera_set_active(0);
    cam = effect_camera_get_slot(0);
    cam->position.x = -88.7f;
    cam->position.y = 5.0f;
    cam->position.z = 54.73f;
    {
        float x = v.x;
        float y = v.y;
        float z = v.z;
        cam->target.x = x;
        cam->target.y = y;
        cam->target.z = z;
    }
    effect_sound_follower_start(&g_caster_sound_follower, s2, g_caster_sound_cmds, 1);
    g_caster_sound_follower.target = -1;
    n = effect_task_alloc(shape_draw_work_reset_packet);
    n->group = 1;
    effect_task_enqueue(n);
    simple_particle_pool_init(s3 + 0x160000, 512);
    n = effect_task_alloc(float_death_main_task);
    n->group = 2;
    effect_task_enqueue(n);
    g_caster_sink_speed = 0;
    return 0;
}
