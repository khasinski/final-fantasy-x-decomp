#include "vu0.h"
#include "shared/draw/sprite_animation.h"
#include "camera_script.h"

#include "shared/battle/resident_api.h"

/* The step function gets the frame that was drawn. */
typedef void (*SpriteStep)(SceneSlot80 *, ShapeFrame *);

extern float g_pppCameraMatrix[4][4], g_pppScreenMatrix[4][4];
extern int g_pppUpdatePaused;
extern void *g_pppPacketPtr;
extern void pppGetRotMatrixZ(void *, u32);
extern void mtx_scale_3x3(void *, void *, float);

void scene_sprite_pool_draw(void)
{
    SpriteDraw draw;
    float model[4][4], transformed[4][4];
    SceneSlot80 *sprite = g_sprite_pool;
    int i;
    draw.flags = 0x80;
    draw.packedParams = 0;
    draw.field18 = 0;
    draw.matrix = draw.secondMatrix = transformed;
    sceVu0UnitMatrix(model);
    for (i = 256; i != 0; i--, sprite++) {
        if (sprite->animation) {
            ShapeFrame *frame;
            if (sprite->inViewSpace) {
                model[0][0] = model[1][1] = model[2][2] = sprite->scale;
                *(u_long128 *)model[3] = *(u_long128 *)sprite->pos;
            } else {
                pppGetRotMatrixZ(model, sprite->rotation);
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
                SpriteDraw *out = &draw;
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
