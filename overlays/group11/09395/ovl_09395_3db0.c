#include "animated_particle.h"

#include "ovl_resident.h"
extern float D_01B05A90[16];
extern float D_01B05AD0[16];
extern float D_01B05B10[16];
extern float D_01B05B50[16];

extern void op_unit_m_scale(void *, float);

void *particle_anim_draw_zbias(ParticleAnimation *s4, ShapeDrawParams *s5, void *s6, float f20) {
    float m0[16];
    float m1[16];

    MsCopyScreenMatrix(m1);
    MsCopyCameraMatrix(m0);
    sceVu0UnitMatrix(D_01B05A90);
    sceVu0UnitMatrix(D_01B05B10);
    sceVu0UnitMatrix(D_01B05B50);
    op_unit_m_scale(D_01B05A90, s4->scale);
    sceVu0MulMatrix(D_01B05A90, D_01B05B50, D_01B05A90);
    sceVu0RotMatrixZ(D_01B05A90, D_01B05A90, s4->rotation);
    sceVu0MulMatrix(D_01B05A90, D_01B05B10, D_01B05A90);
    sceVu0ApplyMatrix(&D_01B05A90[12], m0, s4->pos);
    sceVu0CopyMatrix(D_01B05AD0, D_01B05A90);
    D_01B05AD0[14] -= f20;
    sceVu0MulMatrix(D_01B05AD0, m1, D_01B05AD0);
    sceVu0MulMatrix(D_01B05A90, m1, D_01B05A90);

    s5->matrix = D_01B05A90;
    s5->secondMatrix = D_01B05AD0;
    s4->timer -= 0x200;
    if (s4->timer == 0) {
        ShapeAnimation *anim = s4->data;
        ShapeFrame *frame;
        int offset;
        s4->index++;
        if (s4->index >= anim->frameCount) {
            s4->index = 0;
        }
        frame = (ShapeFrame *)((u8 *)anim + s4->index * sizeof(*frame));
        frame += sizeof(*anim) / sizeof(*frame);
        offset = frame->offset;
        s4->frame = frame;
        s4->timer += ((ShapeFrame *)frame)->duration;
        s4->image = ParticleFrameImage(anim, offset);
    }
    s5->color.channel[0] = s4->r;
    s5->packet = s6;
    s5->color.channel[1] = s4->g;
    s5->color.channel[2] = s4->b;
    s5->color.channel[3] = (s32)(s4->alpha * 127.0f);
    return op_shape_draw(s4->image, s5);
}
