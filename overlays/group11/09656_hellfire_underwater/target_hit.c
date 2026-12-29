#include "shared/particle/model_particle_scene.h"
#include "shared/math/vector_ops.h"

#include "shared/battle/resident_api.h"
extern ParticleScene9607 *g_scene_work;
extern ParticleObjectConfig g_targets;
extern u8 g_particle_mgr[];
extern u8 g_caster_motion_seq[];

extern void effect_target_get_pos(s32, float *, s32);
extern float effect_target_get_yaw(s32);
extern s32 particle_mgr_start(void *, ParticleModel *, int, float, int, int, ParticleModelUpdate);
extern void particle_apply_damage(ParticleModel *);
extern s32 effect_target_get_chr_id(s32);
extern void effect_target_set_org_mtx(s32, void *);
extern void effect_motion_seq_end(void *, s32);
extern void effect_set_other_allies_visible(s32);

void dark_hellfire_targets_hit_start(void) {
    float position[4];
    ParticleModel *model = g_scene_work->targetModels;
    s32 i;

    for (i = 0; i < g_targets.count; i++) {
        float heading;
        s32 delay;
        s32 j;

        effect_target_get_pos(i, position, 5);
        heading = effect_target_get_yaw(i);
        delay = MsRnd() % 5;

        for (j = 0; j < 3; j++) {
            float speed = (op_random(0.2f) + 1.0f) * 0.2f;
            particle_mgr_start(g_particle_mgr, model, 9, speed, delay, 0, 0);
            copy_vec(model->position, position);
            model->scale[0] = op_random(20.0f);
            model->scale[1] = op_random(20.0f);
            model->scale[2] = op_random(10.0f);
            model->heading = heading;
            if (j == 2) {
                model->onEvent = particle_apply_damage;
                model->arg.value = effect_target_get_chr_id(i);
            }
            delay += (MsRnd() % 10) + 5;
            model++;
        }
    }

    effect_target_set_org_mtx(-1, 0);
    effect_motion_seq_end(g_caster_motion_seq, 0);
    effect_set_other_allies_visible(1);
}
