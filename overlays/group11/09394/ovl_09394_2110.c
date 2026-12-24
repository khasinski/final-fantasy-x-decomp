#include "common.h"
#include "externs.h"

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x8];
    u8 subD0[0x60];
} Sub720_9394;

typedef struct {
    u8 pad000[0x720];
    Sub720_9394 sub720;
    Sub720_9394 sub850;
    u8 pad980[0x4];
    float f984;
    u8 pad988[0x268];
    u8 subBF0[0x40];
    u8 subC30[0x1C0];
    u8 subDF0[0x10];
    u8 subE00[0x10];
    u8 subE10[0x40];
    u8 subE50[0x10];
    u8 subE60[0x10];
    u8 subE70[0x10];
    u8 subE80[0x10];
} Obj9394_3;

extern Obj9394_3 *g_scene_work;

extern void effect_target_get_bone_pos(int, int, int, void *);
extern void effect_light_mgr_set_dir(void *, int, void *, int);
extern void effect_light_mgr_set_color(void *, int, void *, int);

void metamorphosis2_hand_flares_start(void)
{
    Obj9394_3 *s1 = g_scene_work;
    u8 *s0 = g_particle_mgr;
    Sub720_9394 *s2 = &s1->sub720;

    particle_mgr_start(s0, s2, 5, 0.19f, 0, 0, 0);
    effect_target_get_bone_pos(-1, 0x17, 0, s2->subD0);
    s2->fC4 = s1->f984;

    s2 = &s1->sub850;
    particle_mgr_start(s0, s2, 5, 0.19f, 0, 0, 0);
    effect_target_get_bone_pos(-1, 0x1A, 0, s2->subD0);
    s2->fC4 = s1->f984;
}

void metamorphosis2_restore_lights_start(void)
{
    Obj9394_3 *s1 = g_scene_work;
    u8 *s0 = s1->subC30;

    effect_light_mgr_set_dir(s0, 0, s1->subDF0, 30);
    effect_light_mgr_set_dir(s0, 1, s1->subE00, 30);
    effect_light_mgr_set_dir(s0, 2, s1->subE10, 30);
    effect_light_mgr_set_color(s0, 0, s1->subE50, 30);
    effect_light_mgr_set_color(s0, 1, s1->subE60, 30);
    effect_light_mgr_set_color(s0, 2, s1->subE70, 30);
    effect_light_mgr_set_color(s0, 3, s1->subE80, 30);
    effect_screen_fade_gray_start(s1->subBF0, 30, 0, 0.5f, 1.0f);
}
