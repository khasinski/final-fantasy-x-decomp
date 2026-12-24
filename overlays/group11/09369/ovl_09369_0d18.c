#include "p8_motion.h"
#include "p8_effects.h"

typedef struct {
    float x;
    float y;
    float z;
} OvlVec3_09369_0d18;

typedef struct {
    unsigned char pad0[0xC4];
    float fC4;
    unsigned char padC8[0x08];
    OvlVec3_09369_0d18 pos;
    unsigned char padDC[0x04];
    float fE0;
    float fE4;
    float fE8;
    unsigned char padEC[0x44];
} OvlObj_09369_0d18;

typedef struct {
    unsigned char pad0[0x80];
    unsigned char r0;
    unsigned char g0;
    unsigned char b0;
    unsigned char a0;
    unsigned char r1;
    unsigned char g1;
    unsigned char b1;
    unsigned char a1;
    int delay;
    unsigned char pad8C[0x0C];
    unsigned char b98;
    unsigned char b99;
} OvlColor;

extern int g_ovl_delays[];
extern float g_burst_offset_x[];
extern float g_burst_offset_y[];
extern float g_burst_offset_z[];
extern float g_burst_yaws[];
extern unsigned char g_caster_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Motion g_caster_motion_seq;
extern OvlObj_09369_0d18 g_burst_particles[];
extern OvlColor g_screen_flash;
extern P8SoundFollower g_caster_sound_follower;
extern int g_caster_hide_timer;
extern unsigned char g_ovl_mgr[];
extern OvlObj_09369_0d18 g_start_particle;
extern OvlObj_09369_0d18 g_vanish_particle;
extern unsigned char g_ovl_res[];

extern void boss_flash_death_main_task(P8Task *);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, OvlVec3_09369_0d18 *, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void particle_mgr_start(void *, OvlObj_09369_0d18 *, int, float, int, int, void *);
extern void effect_color_flash_start(OvlColor *, int);
extern void effect_sound_follower_start(P8SoundFollower *, void *, void *, int);

void boss_flash_death_burst_task(P8Task *t) {
    unsigned char *mgr;
    OvlObj_09369_0d18 *obj;
    OvlColor *c;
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
    effect_target_get_pos(-1, &obj->pos, 1);
    obj->fC4 = rot;
    obj->fE8 = 5.0f;

    obj = g_burst_particles;
    for (i = 0; i < 6; i++, obj++) {
        particle_mgr_start(mgr, obj, 1, 0.2f, g_ovl_delays[i], 0, 0);
        effect_target_get_pos(-1, &obj->pos, 1);
        obj->fE0 = g_burst_offset_x[i];
        obj->fE4 = g_burst_offset_y[i];
        obj->fE8 = g_burst_offset_z[i] + 5.0f;
        obj->fC4 = g_burst_yaws[i];
    }

    obj = &g_vanish_particle;
    particle_mgr_start(mgr, obj, 2, 0.32f, 180, 0, 0);
    effect_target_get_pos(-1, &obj->pos, 1);
    obj->fC4 = rot;
    obj->fE8 = 5.0f;

    c = &g_screen_flash;
    c->b0 = 255;
    c->g0 = 255;
    c->r0 = 255;
    c->a0 = 128;
    c->a1 = 0;
    c->b1 = 0;
    c->g1 = 0;
    c->r1 = 0;
    c->delay = 180;
    c->b98 = 72;
    c->b99 = 0;
    effect_color_flash_start(c, 96);

    g_caster_hide_timer = 180;
    cam = &g_caster_sound_follower;
    effect_sound_follower_start(cam, g_ovl_res, g_caster_sound_cmds, 1);
    cam->target = -1;
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    t->top->fn = boss_flash_death_main_task;
}
