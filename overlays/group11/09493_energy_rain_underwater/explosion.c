#include "common.h"
#include "shared/math/vector_ops.h"

#include "shared/battle/resident_api.h"
#include "scene_resources.h"
#include "scene.h"
#include "shared/draw/vu0_overlay.h"
extern u8 g_explosion_success_sound_cmds[];
extern u8 g_explosion_miss_sound_cmds[];
extern P8Targets g_targets;
extern void energy_rain_targets_knockback_task(P8Task *);

extern float effect_target_get_height(s32);
extern float effect_target_get_width(s32);
extern void effect_target_get_root_mtx(s32, void *);
extern s32 effect_target_can_move(s32);
extern void effect_target_set_org_mtx(s32, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void vec3_dir_to_pitch_yaw(float *, void *, void *);
extern void effect_color_flash_start(ColorTrack *, s32);
extern void effect_screen_shake_start(ParticleShake *, s32);

void energy_rain_explosion_start(void) {
    float identity[16];
    float rotation[16];
    float direction[4];
    float angles[4];
    EnergyRainWork *work = g_scene_work;
    u8 *soundCmds;
    s32 idx;
    P8PObj *obj;
    ColorTrack *flash;
    ParticleShake *shake;
    EnergyRainTarget *target;
    s32 i;
    P8Task *task;

    if (work->success != 0) {
        idx = 0;
        soundCmds = g_explosion_success_sound_cmds;
    } else {
        idx = 9;
        soundCmds = g_explosion_miss_sound_cmds;
    }

    obj = &work->particles[idx];
    particle_mgr_start(&g_particle_mgr, obj, idx, 0.3f, 0, 0, 0);
    obj->rot.f[1] = work->swimRotation.f[1];
    copy_vec(&obj->trans, &work->targetCenter);
    obj->trans.f[1] -= 0.5f;

    effect_sound_seq_init(&work->sounds[2], g_effect_oef2_data, soundCmds);
    obj->attachment = &work->sounds[2];

    flash = &work->flashes[1];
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
    effect_color_flash_start(flash, 20);

    shake = &work->shake;
    effect_screen_shake_start(shake, 50);
    shake->curve[0][1] = 0.2f;
    shake->curve[1][0] = 3.0f;
    shake->curve[1][1] = 1.5f;
    shake->curve[0][0] = 0.0f;
    shake->curve[0][2] = 0.0f;
    shake->curve[1][2] = 0.0f;
    shake->flags |= 3;

    direction[3] = 1.0f;
    direction[0] = 0.0f;
    direction[1] = 0.0f;
    sceVu0UnitMatrix(identity);

    target = work->targets;
    for (i = 0; i < g_targets.count; i++, target++) {
        effect_target_get_root_mtx(i, &target->matrix);
        copy_vec(&target->origin, &target->matrix.r[3]);
        effect_target_set_org_mtx(i, &target->matrix);
        target->remaining = target->duration = rand() % 6 + 45;
        target->moves = effect_target_can_move(i);
        if (target->moves == 1) {
            float width, height;
            vec3_dir_to_pitch_yaw(angles, &target->origin, &work->targetCenter);
            direction[2] = 1.2f;
            sceVu0RotMatrixX(rotation, identity, angles[0]);
            sceVu0RotMatrixY(rotation, rotation, angles[1]);
            sceVu0ApplyMatrix(target->velocity.f, rotation, direction);
            OVL_DIV_XYZ(target->acceleration.f, target->velocity.f, -(float)target->remaining);
            sceVu0CopyMatrix(&target->start, &target->matrix);
            target->angles.f[0] = 0.0f;
            target->angles.f[1] = 0.0f;
            target->angles.f[2] = 0.0f;
            if ((rand() & 1) == 0) {
                target->endAngles.f[0] = 6.2831855f;
            } else {
                target->endAngles.f[0] = -6.2831855f;
            }
            target->endAngles.f[1] = op_random(0.31415927f);
            target->endAngles.f[2] = op_random(1.5707964f);
            width = effect_target_get_width(i);
            height = effect_target_get_height(i);
            if (width <= 13.0f && height <= 26.0f) {
                target->rotates = 1;
            } else {
                target->rotates = 0;
            }
        } else {
            target->remaining = 4;
        }
    }

    task = effect_task_alloc(energy_rain_targets_knockback_task);
    task->group = 1;
    effect_task_enqueue(task);
    effect_screen_fade_gray_start(&work->fades[2], 0.5f, 1.0f, 30, 50);
    work->fades[2].start[0] = 0.6f;
    op_et_weapon_afterimage_fade(work->afterimage);
    work->afterimage = -1;
}
