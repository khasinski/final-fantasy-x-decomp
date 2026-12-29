/* Effect 09516 (command "Enters shell."): init of the scene. The caster plays one motion and its motion level is set
 * to 0. Two particles start at the position of the caster, one after 75 and one after 100 frames, and a sound follows
 * the caster. The effect touches no target and applies no damage; it ends when the motion and the particles are done. */
#include "shared/motion/motion_sequence.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/particle/particle_config.h"

extern u8 g_work_mem[];
extern u8 g_effect_oef2_data[];
extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Motion g_caster_motion_seq;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8PppMgr g_particle_mgr;
extern P8PObj g_caster_particles[];
extern P8SoundFollower g_caster_sound_follower;

extern void particle_mgr_init(void *, void *, void *, int);
extern void *particle_mgr_start(void *, void *, int, float, int, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_sound_follower_start(P8SoundFollower *, void *, void *, int);
extern void effect_target_set_motion_level(int, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_script_particles_poll(P8Task *);

int enter_shell_scene_init(void)
{
    u8 *mem = g_work_mem;
    P8PppMgr *mgr;
    P8PObj *particle;
    P8SoundFollower *follower;

    g_particle_heap_buf = mem;
    g_ppp_packet_buf = mem + 0x40000;
    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    particle = g_caster_particles;
    particle_mgr_start(mgr, particle, 0, 0.6f, 100, 0, 0);
    effect_target_get_pos(-1, &particle->trans.v.x, 0);
    particle->rot.v.y = effect_target_get_yaw(-1);
    particle->trans.v.y -= 0.5f;
    particle++;
    particle_mgr_start(mgr, particle, 1, 0.6f, 75, 0, 0);
    effect_target_get_pos(-1, &particle->trans.v.x, 0);
    particle->rot.v.y = effect_target_get_yaw(-1);
    particle->trans.v.y -= 0.5f;
    follower = &g_caster_sound_follower;
    effect_sound_follower_start(follower, g_effect_oef2_data, g_caster_sound_cmds, 1);
    follower->target = -1;
    effect_target_set_motion_level(-1, 0);
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_task_enqueue(effect_task_alloc(effect_script_particles_poll));
    return 0;
}
