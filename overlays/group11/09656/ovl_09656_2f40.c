#include "model_particle_scene.h"
#include "vu0.h"

#include "ovl_resident.h"
static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

extern ParticleScene9607 *D_01B0A988;
extern ParticleObjectConfig D_01B00B50;
extern u8 D_01B0A860[];
extern u8 D_01B0A968[];

extern void func_01B037C8(s32, float *, s32);
extern float func_01B036A0(s32);
extern s32 particle_mgr_start(void *, ParticleModel *, int, int, int, ParticleModelUpdate, float);
extern void particle_apply_damage(void);
extern s32 func_01B03578(s32);
extern void func_01B04A38(s32, s32);
extern void effect_motion_seq_end(void *, s32);
extern void func_01B045D0(s32);

void func_01B02F40(void) {
    float v[4];
    ParticleModel *obj = D_01B0A988->targetModels;
    s32 i;

    for (i = 0; i < D_01B00B50.count; i++) {
        float heading;
        s32 delay;
        s32 j;

        func_01B037C8(i, v, 5);
        heading = func_01B036A0(i);
        delay = MsRnd() % 5;

        for (j = 0; j < 3; j++) {
            float spd = (op_random(0.2f) + 1.0f) * 0.2f;
            particle_mgr_start(D_01B0A860, obj, 9, delay, 0, 0, spd);
            copy_vec(obj->position, v);
            obj->scale[0] = op_random(20.0f);
            obj->scale[1] = op_random(20.0f);
            obj->scale[2] = op_random(10.0f);
            obj->heading = heading;
            if (j == 2) {
                obj->onEvent = particle_apply_damage;
                obj->arg.value = func_01B03578(i);
            }
            delay += (MsRnd() % 10) + 5;
            obj++;
        }
    }

    func_01B04A38(-1, 0);
    effect_motion_seq_end(D_01B0A968, 0);
    func_01B045D0(1);
}
