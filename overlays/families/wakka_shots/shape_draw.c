#include "trail_draw.h"
#include "shape_player.h"

#include "shared/battle/resident_api.h"
typedef struct {
    ShapePlayer animation;
    u8 pad0C[4];
    float position[4];
    ShapeColor color;
    float scale;
    u8 pad28[8];
} ShapeInstance;

extern void effect_copy_screen_camera_mtx(float *, float *);

void shape_draw_object_list_gated(ShapeInstance *object, float *basis, s32 count) {
    float local[16];
    float screen[16];
    float camera[16];
    ShapeDrawParams *draw;
    s32 i;

    effect_copy_screen_camera_mtx(screen, camera);
    draw = &g_shape_draw_work;
    draw->matrix = local;
    draw->secondMatrix = 0;

    for (i = 0; i < count; i++, object++) {
        ShapeFrame *frame;
        float scaleX = object->scale;
        draw->color = object->color.packed;
        sceVu0ScaleVectorXYZ(&local[0], &basis[0], scaleX);
        sceVu0ScaleVectorXYZ(&local[4], &basis[4], object->scale);
        sceVu0ScaleVectorXYZ(&local[8], &basis[8], object->scale);
        sceVu0ApplyMatrix(&local[12], camera, object->position);
        sceVu0MulMatrix(local, screen, local);

        frame = ShapePlayerTickGated(&object->animation);
        draw->packet = op_shape_draw((u8 *)object->animation.data + frame->offset, draw);
    }
}
