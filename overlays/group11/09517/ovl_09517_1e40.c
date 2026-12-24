#include "color_track.h"
#include "p8_types.h"

typedef struct {
    u8 pad000[0xC4];
    float fC4;
    u8 pad0C8[0x8];
    float fD0;
    u8 pad0D4[0x14];
    float fE8;
    u8 pad0EC[0x44];
    ColorTrack sub130;
    u8 pad1D0[0x140];
    u8 sub310[0x80];
    u8 sub390[0x10];
} Obj9517_2;

extern u8 g_particle_mgr[];
extern Obj9517_2 *g_scene_work;
extern void giga_graviton_uv_shell_task(P8Task *);

extern void particle_mgr_start(void *, void *, int, int, int, int, float);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_light_mgr_set_color(void *, int, float *, int);
extern void effect_light_mgr_set_dir(void *, int, float *, int);
extern void effect_screen_fade_gray_start(void *, int, int, float, float);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_color_flash_start(void *, int);
extern void Sg_FadeOutW(int);
extern void effect_apply_damage(int, int);
extern void particle_mgr_free_all(void *);

static inline void set_vec3(float *v, float x, float y, float z)
{
    v[2] = z;
    v[1] = y;
    v[0] = x;
}

static inline void set_vec2(float *v, float x, float y)
{
    v[1] = y;
    v[0] = x;
}

void giga_graviton_start_shell_and_lights(void)
{
    float v3[4];
    float v2[2];
    float zero;
    Obj9517_2 *s1 = g_scene_work;
    void *s0 = s1->sub390;

    particle_mgr_start(g_particle_mgr, s1, 0, 0, 0, 0, 0.15f);
    zero = 0.0f;
    effect_target_get_pos(-1, &s1->fD0, 0);
    s1->fC4 = effect_target_get_yaw(-1);
    s1->fE8 = -50.0f;

    v3[2] = zero;
    v3[1] = zero;
    v3[0] = zero;
    effect_light_mgr_set_color(s0, 3, v3, 30);

    v2[1] = zero;
    v2[0] = 2.268928050994873f;
    effect_light_mgr_set_dir(s0, 2, v2, 100);

    v3[0] = zero;
    v3[1] = zero;
    v3[2] = zero;
    effect_light_mgr_set_color(s0, 0, v3, 100);
    effect_light_mgr_set_color(s0, 1, v3, 100);

    v3[0] = 1.3f;
    v3[1] = 1.3f;
    v3[2] = 1.3f;
    effect_light_mgr_set_color(s0, 2, v3, 100);

    effect_screen_fade_gray_start(s1->sub310, 60, 0, 1.0f, 0.5f);
    effect_task_enqueue(effect_task_alloc(giga_graviton_uv_shell_task));
}

void giga_graviton_white_flash(void)
{
    ColorTrack *v0 = &g_scene_work->sub130;

    v0->start[2] = 0xFF;
    v0->start[1] = 0xFF;
    v0->start[0] = 0xFF;
    v0->start[3] = 0x80;
    v0->end[0] = 0xFF;
    v0->end[1] = 0xFF;
    v0->end[2] = 0xFF;
    v0->end[3] = 0;
    v0->delay = 0;
    v0->blend = 0x48;
    v0->fix = 0;
    effect_color_flash_start(v0, 0x14);
}

void giga_graviton_fade_out_white(void)
{
    Sg_FadeOutW(100);
}

void giga_graviton_apply_damage_and_clear(void)
{
    effect_apply_damage(-5, 0);
    particle_mgr_free_all(g_particle_mgr);
}
