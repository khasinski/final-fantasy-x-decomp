#include "model_particle_scene.h"

#include "animated_particle_slot.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
typedef unsigned int u128 __attribute__((mode(TI)));

typedef union QWord_09351 {
    u128 q;
    float f[4];
} QWord_09351;

extern ParticleScene9351 *g_scene_work;
extern void hellfire_target_impact_cb(ParticleModel *);
extern P8Motion g_caster_motion_seq;

extern void effect_target_get_pos(s32, void *, s32);
extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern s32 particle_mgr_start(void *, ParticleModel *, s32, float, s32, s32, ParticleModelUpdate);
extern void effect_screen_shake_start(ParticleShake *, s32);
extern void effect_target_set_org_mtx(s32, s32);
extern void effect_motion_seq_end(P8Motion *, s32);
extern void effect_set_other_allies_visible(s32);

extern void effect_targets_get_center_pos(void *);
extern ShapeAnimation **particle_mgr_get_shape_anim(void *, s32);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);

void hellfire_targets_fall_start(void)
{
    QWord_09351 sp00;
    ParticleModel *model;
    ParticleTarget *target;
    ParticleShake *shake;
    s32 count;
    s32 delay = 32;
    s32 i;

    target = g_scene_work->targets;
    model = g_scene_work->items;
    shake = g_scene_work->shakes;
    count = g_target_count;

    for (i = 0; i < count; i++) {
        s32 trigger;
        target->motion.done = 1;
        effect_target_get_pos(i, &sp00, 3);
        trigger = delay + 16;
        target->position[0] = sp00.f[0];
        target->position[1] -= 200.0f;
        target->position[2] = sp00.f[2];
        target->rotation[0] = 0.0f;
        target->rotation[1] = 0.0f;
        target->rotation[2] = 0.0f;
        target->scale[0] = 1.0f;
        target->scale[1] = 1.0f;
        target->scale[2] = 1.0f;
        effect_target_make_scale_rot_mtx(i, target->matrix, &target->rotation[0]);

        target->matrix[12] = target->position[0];
        target->matrix[13] = target->position[1];
        target->matrix[14] = target->position[2];
        target->startRadius = 0;
        target->endRadius = 0;
        target->velocity[0] = 0.0f;
        target->velocity[1] = -((target->position[1] - sp00.f[1]) * 0.0625f);
        target->velocity[2] = 0.0f;
        target->velocity[3] = 0.0f;
        target->acceleration[0] = 0.0f;
        target->acceleration[1] = 0.0f;
        target->acceleration[2] = 0.0f;
        target->acceleration[3] = 0.0f;
        target->remaining = 16;
        target->delay = delay;
        target->mode = 0;
        target->finished = 0;
        particle_mgr_start(g_particle_mgr, model, 13, 0.1f, trigger, 0, hellfire_target_impact_cb);

        {
            void *dst = model->position;
            MMI_COPY_VEC_A3(dst, &sp00);
        }
        model->position[1] -= 2.0f;
        model->arg.value = i;
        effect_screen_shake_start(shake, 10);

        shake->curve[0][0] = 2.0f;
        shake->curve[0][1] = 1.0f;
        shake->curve[0][2] = 0;
        shake->curve[1][0] = 2.0f;
        shake->curve[1][1] = 1.0f;
        shake->curve[1][2] = 0;
        shake->delay = trigger;
        shake->flags |= 3;

        delay += 1 + rand() % 10;
        target++;
        model++;
        shake++;
    }

    effect_target_set_org_mtx(-1, 0);
    effect_motion_seq_end(&g_caster_motion_seq, 0);
    effect_set_other_allies_visible(1);
}

void hellfire_rising_embers_update(void)
{
    float mtx[16];
    QWord_09351 sp40;
    QWord_09351 sp50;
    QWord_09351 sp60;
    ParticleScene9351 *scene = g_scene_work;
    s32 i;

    sp60.f[0] = 0.0f;
    sp60.f[1] = 0.0f;
    sp60.f[3] = 1.0f;
    effect_targets_get_center_pos(&sp40);
    sp40.f[1] = 0.0f;

    for (i = 0; i < 3; i++) {
        AnimatedParticleSlot *p;
        ShapeAnimation **tex;
        float r;

        p = animated_particle_pool_alloc();
        if (p == 0) {
            break;
        }
        tex = particle_mgr_get_shape_anim(g_particle_mgr, 0);
        shape_player_init(&p->animation, *tex);
        sceVu0UnitMatrix(mtx);
        sceVu0RotMatrixY(mtx, mtx, op_random(3.1415927f));
        r = op_random(100.0f);
        r += op_random(50.0f);
        sp60.f[2] = r;
        sceVu0ApplyMatrix(&sp50, mtx, &sp60);

        MMI_COPY_VEC_A3(p, &sp40);
        p->pos[0] += op_random(50.0f);
        p->pos[1] = scene->origin[1] - op_random_p(10.0f) + 30.0f - 50.0f;
        p->pos[2] += op_random(50.0f);
        p->velocity[0] = sp50.f[0] * 0.005f + op_random(0.1f);
        p->velocity[1] = op_random_p(1.0f);
        p->velocity[2] = sp50.f[2] * 0.005f + op_random(0.1f);
        p->angle = op_random(3.1415927f);
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = 0.01f;
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        p->baseScale = (op_random(0.2f) + 1.0f) * 0.1f;
        p->scaleFactor = 0.0f;
        p->scaleDuration = 98;
        p->scaleFrame = 0;
        p->life = 98;
        p->colorDuration = 0;
        p->delay = 0;

        p = animated_particle_pool_alloc();
        if (p == 0) {
            break;
        }
        tex = particle_mgr_get_shape_anim(g_particle_mgr, 1);
        shape_player_init(&p->animation, *tex);
        sceVu0UnitMatrix(mtx);
        sceVu0RotMatrixY(mtx, mtx, op_random(3.1415927f));
        r = op_random(100.0f);
        r += op_random(50.0f);
        sp60.f[2] = r;
        sceVu0ApplyMatrix(&sp50, mtx, &sp60);

        MMI_COPY_VEC_A3(p, &sp40);
        p->pos[0] += op_random(50.0f);
        p->pos[1] = scene->origin[1] - op_random_p(10.0f) + 30.0f - 50.0f;
        p->pos[2] += op_random(50.0f);
        p->velocity[0] = sp50.f[0] * 0.01f + op_random(0.3f);
        p->velocity[1] = op_random(0.15f);
        p->velocity[2] = sp50.f[2] * 0.01f + op_random(0.3f);
        p->angle = op_random(3.1415927f);
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = 0.035f;
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        p->baseScale = (op_random(0.4f) + 1.0f) * 0.02f;
        p->life = 80;
        p->colorDuration = 0;
        p->delay = 0;
        p->endColor.rgba[0] = 40;
        p->endColor.rgba[1] = 40;
        p->endColor.rgba[2] = 40;
        p->angularVelocity = op_random(0.62831855f);
    }
}
