#include "shared/particle/particle_shake.h"
#include "shared/battle/effect_types.h"
#include "common.h"
#include "shared/math/vector_ops.h"

#include "shared/battle/resident_api.h"
#include "scene.h"
extern u8 g_explosion_success_sound_cmds[];
extern u8 g_explosion_miss_sound_cmds[];

extern void effect_color_flash_start(void *, s32);
extern void effect_screen_shake_start(ParticleShake *, s32);
extern void effect_target_get_root_mtx(s32, void *);
extern void effect_target_set_org_mtx(s32, void *);
extern s32 effect_target_can_jump(s32);
extern float effect_target_get_height(s32);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(void *);
extern void energy_rain_targets_knockback_task(P8Task *);
struct Chr;

void energy_rain_explosion_start(void) {
    EnergyRainWork *w = g_scene_work;
    s32 idx;
    void *tbl;
    P8PObj *obj;
    ColorTrack *flash;
    ParticleShake *shake;
    EnergyRainTarget *it;
    s32 i;
    P8Task *task;

    if (w->damageLimit != 0) {
        idx = 3;
        tbl = g_explosion_success_sound_cmds;
    } else {
        idx = 10;
        tbl = g_explosion_miss_sound_cmds;
    }

    obj = &w->particles[idx];
    particle_mgr_start(&g_particle_mgr, obj, idx, 0.3f, 0, 0, 0);
    obj->rot.f[1] = w->backflipRotation.f[1];
    copy_vec(&obj->trans, &w->center);
    obj->trans.f[1] -= 0.5f;
    effect_sound_seq_init(&w->explosionSound, g_effect_oef2_data, tbl);
    obj->attachment = &w->explosionSound;

    flash = &w->explosionFlash;
    flash->start[3] = 0x80;
    flash->start[2] = 0x80;
    flash->start[1] = 0x80;
    flash->start[0] = 0x80;
    flash->end[0] = 0x80;
    flash->end[1] = 0x80;
    flash->end[2] = 0x80;
    flash->end[3] = 0;
    flash->delay = 0;
    flash->blend = 0x48;
    flash->fix = 0;
    effect_color_flash_start(flash, 0x14);

    shake = &w->shake;
    effect_screen_shake_start(shake, 50);
    shake->flags |= 3;
    shake->curve[0][1] = 0.2f;
    shake->curve[1][0] = 3.0f;
    shake->curve[1][1] = 1.5f;
    shake->curve[0][2] = 0.0f;
    shake->curve[1][2] = 0.0f;
    shake->curve[0][0] = 0.0f;

    it = w->targets;
    for (i = 0; i < g_targets.count; i++, it++) {
        s32 dur;
        float half_neg;
        s32 st;

        effect_target_get_root_mtx(i, &it->matrix);
        copy_vec(&it->ground, &it->matrix.r[3]);
        effect_target_set_org_mtx(i, &it->matrix);

        dur = rand() % 6 + 45;
        it->duration = dur;
        it->frames = dur;
        half_neg = (float)dur * -0.5f;
        st = effect_target_can_jump(i);
        it->jumps = st;
        if (st == 1) {
            float width;
            float height;

            it->velocity.f[1] = -4.0f;
            it->acceleration.f[1] = -4.0f / half_neg;
            sceVu0CopyMatrix(&it->start, &it->matrix);
            it->angle.f[0] = 0.0f;
            it->angle.f[1] = 0.0f;
            it->angle.f[2] = 0.0f;
            if ((rand() & 1) == 0) {
                it->spin.f[0] = 6.2831855f;
            } else {
                it->spin.f[0] = -6.2831855f;
            }
            it->spin.f[1] = op_random(0.31415927f);
            it->spin.f[2] = op_random(1.5707964f);
            width = effect_target_get_width(i);
            height = effect_target_get_height(i);
            if (width <= 13.0f && height <= 26.0f) {
                it->turns = 1;
            } else {
                it->turns = 0;
            }
        } else {
            it->frames = 4;
        }
    }

    task = effect_task_alloc(energy_rain_targets_knockback_task);
    task->group = 1;
    effect_task_enqueue(task);
    effect_screen_fade_gray_start(&w->fades[2], 30, 50, 0.5f, 1.0f);
    w->fades[2].start[0] = 0.6f;
    op_et_weapon_afterimage_fade(w->afterimage);
    w->afterimage = -1;
}
