#include "ffx/types.h"
#include "p9_overlay.h"

/* Draw a list of keyframed primitives under one parent matrix (family F11, TU rank 58). */

typedef struct EffectMotObj {
    ShapePlayer head;
    u8 pad0C[4];
    EffectVec pos;
    int col;
    float scale;
    u8 pad[8];
} EffectMotObj;

extern ShapeDrawWork g_shape_draw_work;

void effect_copy_screen_camera_mtx(float a[4][4], float b[4][4]);

void shape_draw_object_list(EffectMotObj *obj, float mtx[4][4], int count)
{
    float m[4][4] __attribute__((aligned(16)));
    float rot[4][4] __attribute__((aligned(16)));
    float wld[4][4] __attribute__((aligned(16)));
    ShapeDrawParams *ctx;
    int i;

    effect_copy_screen_camera_mtx(rot, wld);
    ctx = &g_shape_draw_work.draw;
    ctx->matrix = m;
    ctx->secondMatrix = 0;
    for (i = 0; i < count; i++, obj++) {
        ShapeAnimation *data;
        ShapeFrame *key;

        {
            int col = obj->col;
            float s = obj->scale; /* DEBT(ORDER): loads hoisted above the colour store */

            ctx->color.word = col;
            sceVu0ScaleVectorXYZ(m[0], mtx[0], s);
        }
        sceVu0ScaleVectorXYZ(m[1], mtx[1], obj->scale);
        sceVu0ScaleVectorXYZ(m[2], mtx[2], obj->scale);
        sceVu0ApplyMatrix(m[3], wld, &obj->pos.x);
        sceVu0MulMatrix(m, rot, m);
        data = obj->head.data;
        key = ShapePlayerTick(&obj->head);
        ctx->packet = op_shape_draw((u8 *)data + key->offset, ctx);
    }
}
