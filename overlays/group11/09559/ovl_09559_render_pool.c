#include "vu0.h"
#include "shape_draw.h"

#include "ovl_resident.h"
extern void *op_shape_draw(void *, ShapeDraw *);
typedef struct Sprite Sprite;
typedef struct {
    s16 offset;
    u8 rest[6];
} Frame_09559;

struct Sprite {
    float position[4];
    u8 pad10[0x18];
    u8 *shape;
    int billboard;
    void (*update)(Sprite *, Frame_09559 *);
    float scale;
    u8 pad38[8];
    s16 rotation;
    u16 pad42;
    u32 color;
    u16 pad48;
    s16 frame;
    u8 pad4C[4];
};

extern Sprite g_sprite_pool[256];
extern float g_pppCameraMatrix[4][4], g_pppScreenMatrix[4][4];
extern int g_pppUpdatePaused;
extern void *g_pppPacketPtr;
extern void pppGetRotMatrixZ(void *, u32);
extern void mtx_scale_3x3(void *, void *, float);

void scene_sprite_pool_draw(void)
{
    ShapeDraw draw;
    float model[4][4], transformed[4][4];
    Sprite *sprite = g_sprite_pool;
    int i;
    draw.flags = 0x80;
    draw.flags08 = 0;
    draw.flags18 = 0;
    draw.matrix = draw.matrix1C = transformed;
    sceVu0UnitMatrix(model);
    for (i = 256; i != 0; i--, sprite++) {
        if (sprite->shape) {
            Frame_09559 *frame;
            if (sprite->billboard) {
                model[0][0] = model[1][1] = model[2][2] = sprite->scale;
                *(u_long128 *)model[3] = *(u_long128 *)sprite->position;
            } else {
                pppGetRotMatrixZ(model, sprite->rotation);
                mtx_scale_3x3(model, model, sprite->scale);
                *(u_long128 *)model[3] = *(u_long128 *)sprite->position;
                VU0_ABM_MUL_MATRIX(model, g_pppCameraMatrix, model);
            }
            VU0_ABM_MUL_MATRIX(transformed, g_pppScreenMatrix, model);
            {
                int index;
                u32 color;
                u8 *shape;
                void *packet;
                int offset;
                ShapeDraw *out = &draw;
                index = sprite->frame;
                color = sprite->color;
                draw.color = color;
                shape = sprite->shape;
                frame = (Frame_09559 *)(shape + (0x10 + index * 8));
                packet = *(void **)&g_pppPacketPtr;
                offset = frame->offset;
                draw.packet = packet;
                g_pppPacketPtr = op_shape_draw(shape + offset, out);
            }
            if (!g_pppUpdatePaused) {
                sprite->update(sprite, frame);
            }
        }
    }
}
