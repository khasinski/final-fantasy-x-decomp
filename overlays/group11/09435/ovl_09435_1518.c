#include "common.h"
#include "vu0.h"
#include "externs.h"

typedef struct {
    u8 pad0[0x720];
    float v720[4];
    float v730[4];
    u8 pad740[0x10];
    float v750[4];
    float v760[4];
    u8 pad770[0x30];
    float v7A0[4];
    u8 pad7B0[0x1A4];
    s32 w954;
    s32 w958;
    s32 w95C;
    u8 pad960[0x10];
    s32 w970;
    s32 w974;
    s32 w978;
    s32 w97C;
} State9435_1518;

#define COPY_VEC4(dst, src) MMI_COPY_VEC_A3(dst, src)
#define COPY_VEC4_BOTH(dst, src) COPY_VEC4(dst, src)

extern float D_01B00500[][4];
extern float D_01B005D0[][4];

extern void effect_target_get_pos(int, float *, int);
extern void vec3_add_rotated_offset(float *, float *, float *);

void slice_dice_select_preset_waypoint(State9435_1518 *s1)
{
    float v0[4];
    float v1[4];
    float v2[4];
    float v3[4];
    float v4[4];
    float *p0;

    if (s1->w970 != -2) {
        p0 = D_01B00500[s1->w970];
    } else {
        p0 = D_01B005D0[s1->w974];
        v3[0] = 0.0f;
        v3[1] = effect_target_get_yaw(0);
        v3[2] = 0.0f;
        v3[3] = 0.0f;
        effect_target_get_pos(0, v0, 0);
        v1[0] = p0[0];
        v1[1] = 0.0f;
        v1[2] = p0[1];
        v1[3] = 1.0f;
        vec3_add_rotated_offset(v3, v0, v1);
        v4[0] = v0[0];
        v4[1] = v0[2];
        effect_target_get_pos(0, v0, 0);
        v1[0] = p0[2];
        v1[1] = 0.0f;
        v1[2] = p0[3];
        v1[3] = 1.0f;
        vec3_add_rotated_offset(v3, v0, v1);
        v4[2] = v0[0];
        v4[3] = v0[2];
        p0 = v4;
    }

    if (s1->w97C != 0 && (s1->w958 & 1) == 0) {
        v1[0] = p0[2];
        v1[2] = p0[3];
    } else {
        v1[0] = p0[0];
        v1[2] = p0[1];
    }

    COPY_VEC4(v0, s1->v7A0);
    v1[1] = v0[1];
    v1[3] = 1.0f;
    vec3_dir_to_pitch_yaw(v3, v0, v1);
    v3[0] = 0.0f;
    v3[2] = 0.0f;
    v2[0] = p0[0] + (p0[2] - p0[0]) * 0.5f;
    v2[1] = v0[1];
    v2[2] = p0[1] + (p0[3] - p0[1]) * 0.5f;
    v2[3] = 1.0f;
    COPY_VEC4_BOTH(s1->v760, v2);
    COPY_VEC4_BOTH(s1->v750, v1);

    s1->v720[0] = 0.0f;
    s1->v720[1] = effect_target_get_yaw(-1);
    {
        float *p730 = s1->v730;
        s1->v720[2] = 0.0f;
        s1->v720[3] = 0.0f;
        COPY_VEC4_BOTH(p730, v3);
    }

    effect_target_get_pos(0, v1, 0);
    vec3_dir_to_pitch_yaw(v3, v0, v1);
    if (s1->v730[1] <= angle_unwrap_signed(s1->v730[1], v3[1])) {
        s1->w954 = 0;
    } else {
        s1->w954 = 1;
    }
}
