#include "vu0.h"
#include "shape_draw.h"

typedef struct Sprite Sprite;
typedef struct {
    s16 offset;
    u8 rest[6];
} Frame;

struct Sprite {
    float position[4];
    u8 pad10[0x18];
    u8 *shape;
    int billboard;
    void (*update)(Sprite *, Frame *);
    float scale;
    u8 pad38[8];
    s16 rotation;
    u16 pad42;
    u32 color;
    u16 pad48;
    s16 frame;
    u8 pad4C[4];
};

extern Sprite D_01B18BA0[256];
extern float D_006A3970[4][4], D_006A3A70[4][4];
extern int D_006A3BC4;
extern void *D_006A3BCC;
extern void func_002DD128(void *);
extern void func_0026BEB0(void *, u32);
extern void func_01B049B8(void *, void *, float);
extern void *func_002CD590(void *, ShapeDraw *);

void func_01B06038(void)
{
    ShapeDraw draw;
    float model[4][4], transformed[4][4];
    Sprite *sprite = D_01B18BA0;
    int i;
    draw.flags = 0x80;
    draw.flags08 = 0;
    draw.flags18 = 0;
    draw.matrix = draw.matrix1C = transformed;
    func_002DD128(model);
    for (i = 256; i != 0; i--, sprite++) {
        if (sprite->shape) {
            Frame *frame;
            if (sprite->billboard) {
                model[0][0] = model[1][1] = model[2][2] = sprite->scale;
                *(u_long128 *)model[3] = *(u_long128 *)sprite->position;
            } else {
                func_0026BEB0(model, sprite->rotation);
                func_01B049B8(model, model, sprite->scale);
                *(u_long128 *)model[3] = *(u_long128 *)sprite->position;
                VU0_ABM_MUL_MATRIX(model, D_006A3970, model);
            }
            VU0_ABM_MUL_MATRIX(transformed, D_006A3A70, model);
            {
                int index;
                u32 color;
                u8 *shape;
                void *packet;
                int offset;
                /* DEBT(REG): Keep out in $5 for the func_002CD590 operands. */
                register ShapeDraw *out __asm__("$5") = &draw;
                index = sprite->frame;
                /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to color. */
                color = *(volatile u32 *)&sprite->color;
                /* DEBT(ORDER): Keep out live across this point. */
                __asm__ volatile("" : "+r"(out));
                draw.color = color;
                shape = sprite->shape;
                frame = (Frame *)(shape + (0x10 + index * 8));
                /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to packet. */
                packet = *(void *volatile *)&D_006A3BCC;
                offset = frame->offset;
                draw.packet = packet;
                D_006A3BCC = func_002CD590(shape + offset, out);
            }
            if (!D_006A3BC4) {
                sprite->update(sprite, frame);
            }
        }
    }
}
