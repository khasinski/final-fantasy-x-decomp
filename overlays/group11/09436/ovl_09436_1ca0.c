#include "common.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}


extern void mtx_scale_xyz(float *, float);
extern float bezier_eval_cubic(float, float, float, float, float);
extern void animated_trail_draw(void *, float *, float *);

typedef struct {
    float p00[4];
    float p10[4];
    float p20[4];
    float p30[4];
    u8 unk40[0x130];
    u8 unk170[0x228];
    s32 unk398;
    s32 pad39C;
    s32 unk3A0;
    s32 unk3A4;
    u8 pad3A8[0x8];
} Item1CA0_09436_1ca0;

void energy_rain_beams_task(void) {
    float mat[16];
    float vec[4];
    u8 *s = g_scene_work;
    Item1CA0_09436_1ca0 *it;
    s32 i;

    sceVu0UnitMatrix(mat);
    mtx_scale_xyz(mat, 0.06f);

    it = (Item1CA0_09436_1ca0 *)(s + 0x1220);
    for (i = 0; i < 16; it++, i++) {
        if (it->unk3A0 > 0) {
            float t;
            s32 j;

            it->unk3A0--;
            t = (float)it->unk3A0 / (float)it->unk3A4;
            for (j = 0; j < 3; j++) {
                vec[j] = bezier_eval_cubic(it->p30[j], it->p20[j], it->p10[j], it->p00[j], t);
            }
            animated_trail_draw(it->unk170, mat, vec);
            if (it->unk3A0 == 0) {
                u8 *obj = it->unk40;
                particle_mgr_start(g_particle_mgr, obj, 1, 0, 0, 0, (op_random(0.5f) + 1.0f) * 0.3f);
                *(float *)(obj + 0xC4) = *(float *)(s + 0xFB4);
                copy_vec(it->unk40 + 0xD0, it->p30);
                *(float *)(obj + 0xD4) -= 0.5f;
            }
        } else if (it->unk398 > 0) {
            it->unk398 /= 2;
            animated_trail_draw(it->unk170, mat, it->p30);
        }
    }
}
