#include "common.h"
#include "shared/script/effect_script.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "task_api.h"
extern void *g_caster_hsv_palette;

extern P8PObj *particle_obj_pool_alloc(void);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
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

void boss_hsv_death_spawn_sparks1_step(EffectScript *script)
{
    BossHsvDeathWork *work = g_scene_work;

    if (--script->reg[0].number <= 0) {
        P8PObj *p;

        script->reg[0].number = rand() % 6 + 5;
        p = particle_obj_pool_alloc();
        if (p != 0) {
            float f = op_random(0.2f);
            particle_mgr_start(&g_particle_mgr, p, 1, (f + 1.0f) * 0.3f, 0, 0, 0);
            copy_vec(&p->trans, &work->position);
            p->rot.v.y = work->rotation.v.y;
            p->offset.v.x = op_random(30.0f) + 30.0f;
            p->offset.v.y = op_random(40.0f) + -60.0f;
            p->offset.v.z = op_random(30.0f) + 30.0f;
        }
    }
}

void boss_hsv_death_spawn_sparks0_step(EffectScript *script)
{
    BossHsvDeathWork *work = g_scene_work;

    if (--script->reg[0].number <= 0) {
        P8PObj *p;

        script->reg[0].number = rand() % 6 + 5;
        p = particle_obj_pool_alloc();
        if (p != 0) {
            float f = op_random(0.2f);
            particle_mgr_start(&g_particle_mgr, p, 0, (f + 1.0f) * 0.3f, 0, 0, 0);
            copy_vec(&p->trans, &work->position);
            p->rot.v.y = work->rotation.v.y;
            p->offset.v.x = op_random(30.0f) + 30.0f;
            p->offset.v.y = op_random(50.0f) + -60.0f;
            p->offset.v.z = op_random(30.0f) + 30.0f;
        }
    }
}

void boss_hsv_death_hsv_shift_task(void *task)
{
    BossHsvDeathWork *work = g_scene_work;
    int framesLeft;
    int t;
    int hue;
    int value;
    int saturation;

    framesLeft = work->hsvFrames;
    if (framesLeft > 0) {
        framesLeft--;
        work->hsvFrames = framesLeft;
    }

    {
        int d = 80;
        t = d - framesLeft;
        hue = (t * 256) / d;
        saturation = lerp_int(-64, t, 80);
        value = lerp_int(-40, t, 80);
    }

    op_chara_hsv(effect_target_get_handle(-1), g_caster_hsv_palette, hue, saturation, value, 0);
    if (work->hsvFrames <= 0) {
        effect_task_free(task);
    }
}

void boss_hsv_death_flash_stop_tex_anim(void)
{
    ColorTrack *flash = &g_scene_work->flash;

    flash->start[2] = 0xFF;
    flash->start[1] = 0xFF;
    flash->start[0] = 0xFF;
    flash->start[3] = 0x80;
    flash->end[2] = 0xFF;
    flash->end[1] = 0xFF;
    flash->end[0] = 0xFF;
    flash->end[3] = 0;
    flash->delay = 0;
    flash->blend = 0x48;
    flash->fix = 0;
    effect_color_flash_start(flash, 0x1E);
    Ch_TextureSetAnimTimer(effect_target_get_handle(-1), 0);
}
