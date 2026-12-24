#include "color_track.h"
#include "common.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x2C];
    int w2C;
} Timer9716;

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x8];
    u_long128 qD0;
    float fE0;
    float fE4;
    float fE8;
} Part9716;

typedef struct {
    u8 pad000[0x264];
    float f264;
    u8 pad268[0x8];
    u_long128 q270;
    ColorTrack sub280;
    u8 pad320[0x2A8];
    int w5C8;
} Obj9716_2;

extern Obj9716_2 *g_scene_work;
extern void *g_caster_hsv_palette;

extern Part9716 *particle_obj_pool_alloc(void);
extern void particle_mgr_start(void *, void *, int, int, int, int, float);
struct Chr;
extern struct Chr *effect_target_get_handle(int);
extern void op_chara_hsv(struct Chr *, void *, int, int, int, int);
extern void effect_color_flash_start(void *, int);
struct Chr;
extern void Ch_TextureSetAnimTimer(struct Chr *chr, int value);

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

static inline int lerp_int(int x, int t, int d)
{
    return (t * x) / d;
}

void boss_hsv_death_spawn_sparks1_step(Timer9716 *a0)
{
    Obj9716_2 *s1 = g_scene_work;

    if (--a0->w2C <= 0) {
        Part9716 *p;

        a0->w2C = rand() % 6 + 5;
        p = particle_obj_pool_alloc();
        if (p != 0) {
            float f = op_random(0.2f);
            particle_mgr_start(g_particle_mgr, p, 1, 0, 0, 0, (f + 1.0f) * 0.3f);
            copy_vec(&p->qD0, &s1->q270);
            p->fC4 = s1->f264;
            p->fE0 = op_random(30.0f) + 30.0f;
            p->fE4 = op_random(40.0f) + -60.0f;
            p->fE8 = op_random(30.0f) + 30.0f;
        }
    }
}

void boss_hsv_death_spawn_sparks0_step(Timer9716 *a0)
{
    Obj9716_2 *s1 = g_scene_work;

    if (--a0->w2C <= 0) {
        Part9716 *p;

        a0->w2C = rand() % 6 + 5;
        p = particle_obj_pool_alloc();
        if (p != 0) {
            float f = op_random(0.2f);
            particle_mgr_start(g_particle_mgr, p, 0, 0, 0, 0, (f + 1.0f) * 0.3f);
            copy_vec(&p->qD0, &s1->q270);
            p->fC4 = s1->f264;
            p->fE0 = op_random(30.0f) + 30.0f;
            p->fE4 = op_random(50.0f) + -60.0f;
            p->fE8 = op_random(30.0f) + 30.0f;
        }
    }
}

void boss_hsv_death_hsv_shift_task(void *a0)
{
    Obj9716_2 *s3 = g_scene_work;
    int rem;
    int t;
    int s0;
    int s1;
    int s2;

    rem = s3->w5C8;
    if (rem > 0) {
        rem--;
        s3->w5C8 = rem;
    }

    {
        int d = 80;
        t = d - rem;
        s0 = (t * 256) / d;
        s2 = lerp_int(-64, t, 80);
        s1 = lerp_int(-40, t, 80);
    }

    op_chara_hsv(effect_target_get_handle(-1), g_caster_hsv_palette, s0, s2, s1, 0);
    if (s3->w5C8 <= 0) {
        effect_task_free(a0);
    }
}

void boss_hsv_death_flash_stop_tex_anim(void)
{
    ColorTrack *v0 = &g_scene_work->sub280;

    v0->start[2] = 0xFF;
    v0->start[1] = 0xFF;
    v0->start[0] = 0xFF;
    v0->start[3] = 0x80;
    v0->end[2] = 0xFF;
    v0->end[1] = 0xFF;
    v0->end[0] = 0xFF;
    v0->end[3] = 0;
    v0->delay = 0;
    v0->blend = 0x48;
    v0->fix = 0;
    effect_color_flash_start(v0, 0x1E);
    Ch_TextureSetAnimTimer(effect_target_get_handle(-1), 0);
}
