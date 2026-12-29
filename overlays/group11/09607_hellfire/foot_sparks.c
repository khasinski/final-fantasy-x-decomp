#include "shared/particle/model_particle_scene.h"
#include "shared/particle/animated/animated_particle_slot.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
extern u8 g_particle_mgr[];
extern ParticleScene9607 *g_scene_work;

float effect_target_get_ground_y(int idx);
void effect_target_get_bone_pos(int idx, int bone, void *offset, float *out);
void effect_task_free(P8Task *task);
ShapeAnimation **particle_mgr_get_shape_anim(void *mgr, int index);
void shape_player_init(ShapePlayer *, ShapeAnimation *);
AnimatedParticleSlot *animated_particle_pool_alloc(void);

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void dark_hellfire_origin_sparks_update(void)
{
    float mat[16];
    float spread[4];
    float radius[4];
    ParticleScene9607 *scene = g_scene_work;
    int i;

    radius[0] = 0.0f;
    radius[1] = 0.0f;
    radius[3] = 1.0f;

    for (i = 0; i < 8; i++) {
        AnimatedParticleSlot *p = animated_particle_pool_alloc();
        if (p == 0) {
            break;
        }
        shape_player_init(&p->animation, *particle_mgr_get_shape_anim(g_particle_mgr, 5));
        copy_vec(p->pos, scene->origin);
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, op_random(3.1415927f));
        radius[2] = op_random(80.0f);
        sceVu0ApplyMatrix(spread, mat, radius);
        p->pos[0] += spread[0];
        p->pos[1] += op_random(40.0f);
        p->pos[2] += spread[2];
        p->velocity[0] = spread[0] * (op_random_p(0.01f) + 0.03f);
        p->velocity[1] = -op_random_p(5.0f);
        p->velocity[2] = spread[2] * (op_random_p(0.01f) + 0.03f);
        p->angle = op_random(3.1415927f);
        p->acceleration[0] = p->velocity[0] * -0.01f;
        p->acceleration[1] = 0.1f;
        p->acceleration[2] = p->velocity[2] * -0.01f;
        p->accelerationScale = 1.0f;
        p->baseScale = (op_random(0.2f) + 1.0f) * 0.15f;
        p->scaleFactor = 0.5f;
        p->scaleDuration = 0x40;
        p->scaleFrame = 0;
        p->life = 0x40;
        p->colorDuration = 0x40;
        p->endColor.rgba[3] = 0;
        p->delay = 0;
    }
}

void hellfire_foot_sparks_task(P8Task *task)
{
    float bonePos[4][4];
    float (*pos)[4];
    float groundY;
    int i;

    if (task->arg.half[0] > 0) {
        task->arg.half[0]--;
        return;
    }
    task->arg.half[1]--;
    if (task->arg.half[1] <= 0) {
        effect_task_free(task);
        return;
    }

    effect_target_get_bone_pos(-1, 0x11, 0, bonePos[0]);
    effect_target_get_bone_pos(-1, 0x37, 0, bonePos[1]);
    effect_target_get_bone_pos(-1, 0x92, 0, bonePos[2]);
    effect_target_get_bone_pos(-1, 0xA3, 0, bonePos[3]);

    groundY = effect_target_get_ground_y(-1) - 2.0f;
    pos = bonePos;
    for (i = 0; i < 2; pos++, i++) {
        AnimatedParticleSlot *p;
        if ((*pos)[1] < groundY) {
            continue;
        }
        p = animated_particle_pool_alloc();
        if (p == 0) {
            break;
        }
        shape_player_init(&p->animation, *particle_mgr_get_shape_anim(g_particle_mgr, 9));
        copy_vec(p->pos, *pos);
        p->pos[0] += op_random(1.0f);
        p->pos[1] = groundY - 1.0f;
        p->pos[2] += op_random(1.0f);
        p->velocity[0] = op_random(0.15f);
        p->velocity[1] = op_random(0.04f) + -0.08f;
        p->velocity[2] = op_random(0.15f);
        p->angle = op_random(3.1415927f);
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = 0.0001f;
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        p->baseScale = (op_random(0.2f) + 1.0f) * 0.35f;
        p->life = 0x20;
        p->colorDuration = 0x20;
        p->endColor.rgba[3] = 0;
        p->delay = 0;
    }
}
