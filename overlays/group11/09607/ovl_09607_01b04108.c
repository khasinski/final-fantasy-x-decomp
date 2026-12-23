#include "model_particle_scene.h"
#include "vu0.h"

#include "ovl_resident.h"
extern ParticleScene9607 *D_01B0BC98;
extern u8 D_01B0BB70[];
extern u8 D_01B0BC78[];
extern ParticleObjectConfig D_01B00E98;
extern void effect_target_get_pos(int, float *, int);
extern float effect_target_get_yaw(int);
extern s32 particle_mgr_start(void *, ParticleModel *, int, int, int, ParticleModelUpdate, float);
extern void particle_apply_damage(void);
extern void *effect_target_get_chr_id(int);
extern void effect_target_set_org_mtx(int, void *);
extern void effect_motion_seq_end(void *, int);
extern void effect_set_other_allies_visible(int);

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void dark_hellfire_targets_hit_start(void)
{
    float buf[4];
    ParticleModel *obj = D_01B0BC98->targetModels;
    int target;

    for (target = 0; target < D_01B00E98.count; target++) {
        float heading;
        int delay;
        int j;

        effect_target_get_pos(target, buf, 5);
        heading = effect_target_get_yaw(target);
        delay = MsRnd() % 5;
        for (j = 0; j < 3; j++) {
            float speed = (op_random(0.2f) + 1.0f) * 0.2f;

            particle_mgr_start(D_01B0BB70, obj, 9, delay, 0, 0, speed);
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
    effect_motion_seq_end(D_01B0BC78, 0);
    effect_set_other_allies_visible(1);
}
