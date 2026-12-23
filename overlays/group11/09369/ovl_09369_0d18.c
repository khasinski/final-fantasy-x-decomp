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
extern float g_ovl_fx[];
extern float g_ovl_fy[];
extern float g_ovl_fz[];
extern float g_ovl_fr[];
extern unsigned char g_ovl_dat_0720[];
extern const P8MotCmd g_ovl_dat_0738[];
extern P8Motion g_ovl_dat_5628;
extern OvlObj_09369_0d18 g_ovl_objs[];
extern OvlColor g_ovl_color;
extern P8SoundFollower g_ovl_cam;
extern int g_ovl_t0;
extern unsigned char g_ovl_mgr[];
extern OvlObj_09369_0d18 g_ovl_obj0;
extern OvlObj_09369_0d18 g_ovl_obj2;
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

    obj = &g_ovl_obj0;
    particle_mgr_start(mgr, obj, 0, 0.18f, 0, 0, 0);
    effect_target_get_pos(-1, &obj->pos, 1);
    obj->fC4 = rot;
    obj->fE8 = 5.0f;

    obj = g_ovl_objs;
    for (i = 0; i < 6; i++, obj++) {
        particle_mgr_start(mgr, obj, 1, 0.2f, g_ovl_delays[i], 0, 0);
        effect_target_get_pos(-1, &obj->pos, 1);
        obj->fE0 = g_ovl_fx[i];
        obj->fE4 = g_ovl_fy[i];
        obj->fE8 = g_ovl_fz[i] + 5.0f;
        obj->fC4 = g_ovl_fr[i];
    }

    obj = &g_ovl_obj2;
    particle_mgr_start(mgr, obj, 2, 0.32f, 180, 0, 0);
    effect_target_get_pos(-1, &obj->pos, 1);
    obj->fC4 = rot;
    obj->fE8 = 5.0f;

    c = &g_ovl_color;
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

    g_ovl_t0 = 180;
    cam = &g_ovl_cam;
    effect_sound_follower_start(cam, g_ovl_res, g_ovl_dat_0720, 1);
    cam->target = -1;
    effect_motion_seq_init(-1, &g_ovl_dat_5628, g_ovl_dat_0738);
    t->top->fn = boss_flash_death_main_task;
}
