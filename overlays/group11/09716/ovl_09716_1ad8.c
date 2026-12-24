#include "common.h"
#include "effect_script.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
extern void *g_caster_hsv_palette;

extern P8PObj *particle_obj_pool_alloc(void);
extern void particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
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

void boss_hsv_death_spawn_sparks1_step(EffectScript *a0)
{
    BossHsvDeathWork *s1 = g_scene_work;

    if (--a0->reg[0].number <= 0) {
        P8PObj *p;

        a0->reg[0].number = rand() % 6 + 5;
        p = particle_obj_pool_alloc();
        if (p != 0) {
            float f = op_random(0.2f);
            particle_mgr_start(&g_particle_mgr, p, 1, 0, 0, 0, (f + 1.0f) * 0.3f);
            copy_vec(&p->trans, &s1->position);
            p->rot.v.y = s1->yaw;
            p->offset.v.x = op_random(30.0f) + 30.0f;
            p->offset.v.y = op_random(40.0f) + -60.0f;
            p->offset.v.z = op_random(30.0f) + 30.0f;
        }
    }
}

void boss_hsv_death_spawn_sparks0_step(EffectScript *a0)
{
    BossHsvDeathWork *s1 = g_scene_work;

    if (--a0->reg[0].number <= 0) {
        P8PObj *p;

        a0->reg[0].number = rand() % 6 + 5;
        p = particle_obj_pool_alloc();
        if (p != 0) {
            float f = op_random(0.2f);
            particle_mgr_start(&g_particle_mgr, p, 0, 0, 0, 0, (f + 1.0f) * 0.3f);
            copy_vec(&p->trans, &s1->position);
            p->rot.v.y = s1->yaw;
            p->offset.v.x = op_random(30.0f) + 30.0f;
            p->offset.v.y = op_random(50.0f) + -60.0f;
            p->offset.v.z = op_random(30.0f) + 30.0f;
        }
    }
}

void boss_hsv_death_hsv_shift_task(void *a0)
{
    BossHsvDeathWork *s3 = g_scene_work;
    int rem;
    int t;
    int s0;
    int s1;
    int s2;

    rem = s3->hsvFrames;
    if (rem > 0) {
        rem--;
        s3->hsvFrames = rem;
    }

    {
        int d = 80;
        t = d - rem;
        s0 = (t * 256) / d;
        s2 = lerp_int(-64, t, 80);
        s1 = lerp_int(-40, t, 80);
    }

    op_chara_hsv(effect_target_get_handle(-1), g_caster_hsv_palette, s0, s2, s1, 0);
    if (s3->hsvFrames <= 0) {
        effect_task_free(a0);
    }
}

void boss_hsv_death_flash_stop_tex_anim(void)
{
    ColorTrack *v0 = &g_scene_work->flash;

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
