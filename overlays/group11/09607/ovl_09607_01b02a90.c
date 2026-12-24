#include "model_particle_scene.h"
#include "animated_particle_slot.h"
#include "vu0.h"

#include "ovl_resident.h"
extern u8 g_particle_mgr[];
extern ParticleScene9607 *g_scene_work;

float effect_target_get_ground_y(int a0);
void effect_target_get_bone_pos(int a0, int a1, int a2, float *a3);
void effect_task_free(P8Task *a0);
ShapeAnimation **particle_mgr_get_shape_anim(void *a0, int a1);
void shape_player_init(ShapePlayer *, ShapeAnimation *);
AnimatedParticleSlot *animated_particle_pool_alloc(void);

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void dark_hellfire_origin_sparks_update(void)
{
    float mat[16];
    float v40[4];
    float v50[4];
    ParticleScene9607 *w = g_scene_work;
    int i;

    v50[0] = 0.0f;
    v50[1] = 0.0f;
    v50[3] = 1.0f;

    for (i = 0; i < 8; i++) {
        AnimatedParticleSlot *p = animated_particle_pool_alloc();
        if (p == 0) {
            break;
        }
        shape_player_init(&p->animation, *particle_mgr_get_shape_anim(g_particle_mgr, 5));
        copy_vec(p->pos, w->origin);
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, op_random(3.1415927f));
        v50[2] = op_random(80.0f);
        sceVu0ApplyMatrix(v40, mat, v50);
        p->pos[0] += v40[0];
        p->pos[1] += op_random(40.0f);
        p->pos[2] += v40[2];
        p->velocity[0] = v40[0] * (op_random_p(0.01f) + 0.03f);
        p->velocity[1] = -op_random_p(5.0f);
        p->velocity[2] = v40[2] * (op_random_p(0.01f) + 0.03f);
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

void hellfire_foot_sparks_task(P8Task *a0)
{
    float v[4][4];
    float (*vp)[4];
    float y;
    int i;

    if (a0->arg.half[0] > 0) {
        a0->arg.half[0]--;
        return;
    }
    a0->arg.half[1]--;
    if (a0->arg.half[1] <= 0) {
        effect_task_free(a0);
        return;
    }

    effect_target_get_bone_pos(-1, 0x11, 0, v[0]);
    effect_target_get_bone_pos(-1, 0x37, 0, v[1]);
    effect_target_get_bone_pos(-1, 0x92, 0, v[2]);
    effect_target_get_bone_pos(-1, 0xA3, 0, v[3]);

    y = effect_target_get_ground_y(-1) - 2.0f;
    vp = v;
    for (i = 0; i < 2; vp++, i++) {
        AnimatedParticleSlot *p;
        if ((*vp)[1] < y) {
            continue;
        }
        p = animated_particle_pool_alloc();
        if (p == 0) {
            break;
        }
        shape_player_init(&p->animation, *particle_mgr_get_shape_anim(g_particle_mgr, 9));
        copy_vec(p->pos, *vp);
        p->pos[0] += op_random(1.0f);
        p->pos[1] = y - 1.0f;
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
