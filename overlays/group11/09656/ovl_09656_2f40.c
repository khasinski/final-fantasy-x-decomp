#include "model_particle_scene.h"
#include "vu0.h"

#include "ovl_resident.h"
static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

extern ParticleScene9607 *g_scene_work;
extern ParticleObjectConfig g_targets;
extern u8 g_particle_mgr[];
extern u8 g_caster_motion_seq[];

extern void effect_target_get_pos(s32, float *, s32);
extern float effect_target_get_yaw(s32);
extern s32 particle_mgr_start(void *, ParticleModel *, int, int, int, ParticleModelUpdate, float);
extern void particle_apply_damage(void);
extern s32 effect_target_get_chr_id(s32);
extern void effect_target_set_org_mtx(s32, s32);
extern void effect_motion_seq_end(void *, s32);
extern void effect_set_other_allies_visible(s32);

void dark_hellfire_targets_hit_start(void) {
    float v[4];
    ParticleModel *obj = g_scene_work->targetModels;
    s32 i;

    for (i = 0; i < g_targets.count; i++) {
        float heading;
        s32 delay;
        s32 j;

        effect_target_get_pos(i, v, 5);
        heading = effect_target_get_yaw(i);
        delay = MsRnd() % 5;

        for (j = 0; j < 3; j++) {
            float spd = (op_random(0.2f) + 1.0f) * 0.2f;
            particle_mgr_start(g_particle_mgr, obj, 9, delay, 0, 0, spd);
            copy_vec(obj->position, v);
            obj->scale[0] = op_random(20.0f);
            obj->scale[1] = op_random(20.0f);
            obj->scale[2] = op_random(10.0f);
            obj->heading = heading;
            if (j == 2) {
                obj->onEvent = particle_apply_damage;
                obj->arg.value = effect_target_get_chr_id(i);
            }
            delay += (MsRnd() % 10) + 5;
            obj++;
        }
    }

    effect_target_set_org_mtx(-1, 0);
    effect_motion_seq_end(g_caster_motion_seq, 0);
    effect_set_other_allies_visible(1);
}
