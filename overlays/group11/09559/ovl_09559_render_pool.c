#include "vu0.h"
#include "shape_draw.h"
#include "scene.h"

#include "ovl_resident.h"
extern void *op_shape_draw(void *, ShapeDraw *);

/* The step function gets the frame that was drawn. */
typedef void (*SpriteStep)(SceneSlot80 *, ShapeFrame *);

extern float g_pppCameraMatrix[4][4], g_pppScreenMatrix[4][4];
extern int g_pppUpdatePaused;
extern void *g_pppPacketPtr;
extern void pppGetRotMatrixZ(void *, u32);
extern void mtx_scale_3x3(void *, void *, float);

void scene_sprite_pool_draw(void)
{
    ShapeDraw draw;
    float model[4][4], transformed[4][4];
    SceneSlot80 *sprite = g_sprite_pool;
    int i;
    draw.flags = 0x80;
    draw.flags08 = 0;
    draw.flags18 = 0;
    draw.matrix = draw.matrix1C = transformed;
    sceVu0UnitMatrix(model);
    for (i = 256; i != 0; i--, sprite++) {
        if (sprite->animation) {
            ShapeFrame *frame;
            if (sprite->flag2C) {
                model[0][0] = model[1][1] = model[2][2] = sprite->scale;
                *(u_long128 *)model[3] = *(u_long128 *)sprite->pos;
            } else {
                pppGetRotMatrixZ(model, sprite->unk40);
                mtx_scale_3x3(model, model, sprite->scale);
                *(u_long128 *)model[3] = *(u_long128 *)sprite->pos;
                VU0_ABM_MUL_MATRIX(model, g_pppCameraMatrix, model);
            }
            VU0_ABM_MUL_MATRIX(transformed, g_pppScreenMatrix, model);
            {
                int index;
                u32 color;
                ShapeAnimation *animation;
                void *packet;
                int offset;
                ShapeDraw *out = &draw;
                index = sprite->frame;
                color = sprite->color;
                draw.color = color;
                animation = sprite->animation;
                frame = &animation->frames[index];
                packet = g_pppPacketPtr;
                offset = frame->offset;
                draw.packet = packet;
                g_pppPacketPtr = op_shape_draw(shapePacketAt(animation, offset), out);
            }
            if (!g_pppUpdatePaused) {
                SpriteStep step = sprite->cb;

                step(sprite, frame);
            }
        }
    }
}
