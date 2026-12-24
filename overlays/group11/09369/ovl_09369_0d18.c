#include "color_track.h"
#include "p8_motion.h"
#include "p8_effects.h"

extern int g_ovl_delays[];
extern float g_burst_offset_x[];
extern float g_burst_offset_y[];
extern float g_burst_offset_z[];
extern float g_burst_yaws[];
extern unsigned char g_caster_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Motion g_caster_motion_seq;
extern P8PObj g_burst_particles[];
extern ColorTrack g_screen_flash;
extern P8SoundFollower g_caster_sound_follower;
extern int g_caster_hide_timer;
extern unsigned char g_ovl_mgr[];
extern P8PObj g_start_particle;
extern P8PObj g_vanish_particle;
extern unsigned char g_ovl_res[];

extern void boss_flash_death_main_task(P8Task *);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, float *, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void particle_mgr_start(void *, P8PObj *, int, float, int, int, void *);
extern void effect_color_flash_start(ColorTrack *, int);
extern void effect_sound_follower_start(P8SoundFollower *, void *, void *, int);

void boss_flash_death_burst_task(P8Task *t) {
    unsigned char *mgr;
    P8PObj *obj;
    ColorTrack *c;
    P8SoundFollower *cam;
    float rot;
    int i;

    t->arg.value--;
    if (t->arg.value > 0) {
        return;
    }

    mgr = g_ovl_mgr;
    rot = effect_target_get_yaw(-1);

    obj = &g_start_particle;
    particle_mgr_start(mgr, obj, 0, 0.18f, 0, 0, 0);
    effect_target_get_pos(-1, obj->trans.f, 1);
    obj->rot.v.y = rot;
    obj->offset.v.z = 5.0f;

    obj = g_burst_particles;
    for (i = 0; i < 6; i++, obj++) {
        particle_mgr_start(mgr, obj, 1, 0.2f, g_ovl_delays[i], 0, 0);
        effect_target_get_pos(-1, obj->trans.f, 1);
        obj->offset.v.x = g_burst_offset_x[i];
        obj->offset.v.y = g_burst_offset_y[i];
        obj->offset.v.z = g_burst_offset_z[i] + 5.0f;
        obj->rot.v.y = g_burst_yaws[i];
    }

    obj = &g_vanish_particle;
    particle_mgr_start(mgr, obj, 2, 0.32f, 180, 0, 0);
    effect_target_get_pos(-1, obj->trans.f, 1);
    obj->rot.v.y = rot;
    obj->offset.v.z = 5.0f;

    c = &g_screen_flash;
    c->start[2] = 255;
    c->start[1] = 255;
    c->start[0] = 255;
    c->start[3] = 128;
    c->end[3] = 0;
    c->end[2] = 0;
    c->end[1] = 0;
    c->end[0] = 0;
    c->delay = 180;
    c->blend = 72;
    c->fix = 0;
    effect_color_flash_start(c, 96);

    g_caster_hide_timer = 180;
    cam = &g_caster_sound_follower;
    effect_sound_follower_start(cam, g_ovl_res, g_caster_sound_cmds, 1);
    cam->target = -1;
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    t->top->fn = boss_flash_death_main_task;
}
