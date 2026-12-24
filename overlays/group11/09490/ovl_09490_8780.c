#include "trail_draw.h"
#include "shape_player_gated.h"

#include "ovl_resident.h"
typedef struct {
    ShapePlayer animation;
    u8 pad0C[4];
    float position[4];
    ShapeColor color;
    float scale;
    u8 pad28[8];
} ShapeInstance;

extern void effect_copy_screen_camera_mtx(float *, float *);

void shape_draw_object_list_gated(ShapeInstance *arg0, float *arg1, s32 arg2) {
    float mat0[16];
    float mat1[16];
    float mat2[16];
    ShapeDrawParams *draw;
    s32 i;

    effect_copy_screen_camera_mtx(mat1, mat2);
    draw = &g_shape_draw_work;
    draw->matrix = mat0;
    draw->secondMatrix = 0;

    for (i = 0; i < arg2; i++, arg0++) {
        ShapeFrame *cur;
        float scaleX = arg0->scale;
        draw->color.word = arg0->color.packed;
        sceVu0ScaleVectorXYZ(&mat0[0], &arg1[0], scaleX);
        sceVu0ScaleVectorXYZ(&mat0[4], &arg1[4], arg0->scale);
        sceVu0ScaleVectorXYZ(&mat0[8], &arg1[8], arg0->scale);
        sceVu0ApplyMatrix(&mat0[12], mat2, arg0->position);
        sceVu0MulMatrix(mat0, mat1, mat0);

        cur = ShapePlayerTickGated(&arg0->animation);
        draw->packet = op_shape_draw((u8 *)arg0->animation.data + cur->offset, draw);
    }
}
