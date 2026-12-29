/* Effect 09193 (Sonic Wings): init of the scene. It places four particle parts: one at the caster, one halfway to the
 * first target and two at the target; one of these two applies the damage to all targets. It also starts the caster's
 * motion and the sounds. The task in scene_task.c then updates everything and vibrates the pad after 25 and 48
 * frames. */
#include "shared/particle/particle_config.h"
#include "shared/motion/motion_sequence.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/battle/effect_api.h"
#include "shared/math/effect_interpolation.h"
#include "vibration_timing.h"

extern unsigned char g_ovl_buf[];
extern unsigned char g_particle_prop_ops[];
extern unsigned char g_caster_sound_cmds[];
extern unsigned char g_target_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Motion g_caster_motion_seq;
extern P8PObj g_midpoint_particle;
extern P8SoundFollower g_caster_sound_follower;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_particles[];
extern unsigned char *g_particle_heap_buf;
extern unsigned char *g_ppp_packet_buf;
extern unsigned char g_ovl_res[];

extern void sceVu0InterVectorXYZ(P8Vec *, P8Vec *, P8Vec *, float);
extern void sonic_wings_main_task(P8Task *);

int sonic_wings_scene_init(void) {
    P8Vec ang;
    P8Vec pos2;
    unsigned char *p;
    P8PppMgr *mgr;
    P8PObj *obj;
    P8SoundFollower *cam;
    void *slot;
    float a;

    p = g_ovl_buf;
    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x80000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x80000);

    obj = &g_particles[3];
    particle_mgr_start(mgr, obj, 3, 0.06f, 38, 0, 0);
    effect_target_get_pos(-1, &obj->trans, 1);
    effect_target_get_pos(0, &pos2, 1);
    vec3_dir_to_pitch_yaw(&ang, &obj->trans, &pos2);
    obj->rot.v.x = ang.v.x;
    obj->rot.v.y = ang.v.y;
    obj->offset.v.z = -8.0f;

    cam = &g_caster_sound_follower;
    effect_sound_follower_start(cam, g_ovl_res, g_caster_sound_cmds, 1);
    cam->target = -1;

    obj--;
    particle_mgr_start(mgr, obj, 2, 0.06f, 48, 2, effect_apply_damage_all);
    effect_target_get_pos(0, &obj->trans, 1);
    obj->rot.v.x = wrapped_angle(ang.v.x + 3.1415927f);
    obj->rot.v.y = ang.v.y;
    obj->offset.v.z = -10.0f;
    slot = p + 0x180040;
    effect_sound_seq_init(slot, g_ovl_res, g_target_sound_cmds);
    obj->attachment = slot;

    obj = &g_particles[0];
    particle_mgr_start(mgr, obj, 0, 0.04f, 48, 0, 0);
    effect_target_get_pos(0, &obj->trans, 3);
    obj->rot.v.x = 1.5707964f;
    a = wrapped_angle(ang.v.y + 3.1415927f);
    obj->rot.v.y = a;
    obj->trans.v.y -= 12.0f;
    obj->offset.v.y = -15.0f;

    obj = &g_midpoint_particle;
    particle_mgr_start(mgr, obj, 1, 0.04f, 43, 0, 0);
    obj->rot.v.x = ang.v.x;
    obj->rot.v.y = ang.v.y;
    sceVu0InterVectorXYZ(&obj->trans, &g_particles[3].trans, &g_particles[2].trans, 0.5f);

    g_first_vibrate_delay_frames = 25;
    g_hit_vibrate_delay_frames = 48;
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_task_enqueue(effect_task_alloc(sonic_wings_main_task));
    return 0;
}
