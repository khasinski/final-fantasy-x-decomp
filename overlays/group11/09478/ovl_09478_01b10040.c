#include "common.h"
#include "vu0.h"

#include "ovl_resident.h"
extern void effect_target_get_pos(void *a0, float *a1, s32 a2);
extern void effect_target_get_bone_pos(void *a0, s32 a1, void *a2, float *a3);
extern u8 *effect_camera_get_slot(s32 a0);
extern void effect_copy_screen_camera_mtx(float (*a0)[4], float (*a1)[4]);
extern void sceVu0RotTransPers(s32 *dst, float (*mat)[4], float *src, s32 a3);

void effect_project_target_to_screen(u8 *a0)
{
    float m0[4][4];
    float m1[4][4];
    float m2[4][4];
    float vC0[4];
    s32 out[4];
    s32 flag = 0;

    switch (*(s16 *)(a0 + 292)) {
        case 0:
            break;
        case 1:
            effect_target_get_pos(*(void **)(a0 + 284), vC0, *(s32 *)(a0 + 288));
            flag = 1;
            break;
        case 2:
            effect_target_get_bone_pos(*(void **)(a0 + 284), *(s32 *)(a0 + 288), 0, vC0);
            flag = 1;
            break;
        case 3:
            effect_target_get_bone_pos(*(void **)(a0 + 284), *(s32 *)(a0 + 288), a0 + 224, vC0);
            flag = 1;
            break;
        case 4: {
            u8 *p = effect_camera_get_slot(*(s32 *)(a0 + 288));
            if (*(s8 *)(p + 326) == 0) {
                MMI_COPY_VEC_A3(vC0, p + 96);
            } else {
                sceVu0ApplyMatrix(vC0, p, p + 96);
            }
            flag = 1;
            break;
        }
        case 5:
            (*(void (*)(u8 *))(*(void **)(a0 + 244)))(a0);
            break;
    }

    if (flag == 1) {
        effect_copy_screen_camera_mtx(m1, m2);
        sceVu0MulMatrix(m0, m1, m2);
        sceVu0RotTransPers(out, m0, vC0, 0);
        *(s32 *)(a0 + 276) = (out[0] >> 4) - 1792;
        *(s32 *)(a0 + 280) = (out[1] >> 4) - 1840;
    }
}
