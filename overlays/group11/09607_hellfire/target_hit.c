#include "shared/particle/model_particle_scene.h"
#include "shared/math/vector_ops.h"

#include "shared/battle/resident_api.h"
extern ParticleScene9607 *g_scene_work;
extern u8 g_particle_mgr[];
extern u8 g_caster_motion_seq[];
extern ParticleObjectConfig g_targets;
extern void effect_target_get_pos(int, float *, int);
extern float effect_target_get_yaw(int);
extern s32 particle_mgr_start(void *, ParticleModel *, int, float, int, int, ParticleModelUpdate);
extern void particle_apply_damage(ParticleModel *);
extern void *effect_target_get_chr_id(int);
extern void effect_target_set_org_mtx(int, void *);
extern void effect_motion_seq_end(void *, int);
extern void effect_set_other_allies_visible(int);

void dark_hellfire_targets_hit_start(void)
{
    float buf[4];
    ParticleModel *obj = g_scene_work->targetModels;
    int target;

    for (target = 0; target < g_targets.count; target++) {
        float heading;
        int delay;
        int j;

        effect_target_get_pos(target, buf, 5);
        heading = effect_target_get_yaw(target);
        delay = MsRnd() % 5;
        for (j = 0; j < 3; j++) {
            float speed = (op_random(0.2f) + 1.0f) * 0.2f;

            particle_mgr_start(g_particle_mgr, obj, 9, speed, delay, 0, 0);
            copy_vec(obj->position, buf);
            obj->scale[0] = op_random(20.0f);
            obj->scale[1] = op_random(20.0f);
            obj->scale[2] = op_random(10.0f);
            obj->heading = heading;
            if (j == 2) {
                obj->onEvent = particle_apply_damage;
                obj->arg.ptr = effect_target_get_chr_id(target);
            }
            delay += MsRnd() % 10 + 5;
            obj++;
        }
    }
    effect_target_set_org_mtx(-1, 0);
    effect_motion_seq_end(g_caster_motion_seq, 0);
    effect_set_other_allies_visible(1);
}
