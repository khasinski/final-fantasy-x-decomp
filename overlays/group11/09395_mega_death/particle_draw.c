#include "shared/particle/animated/animated_particle.h"

#include "shared/battle/resident_api.h"
extern float g_shape_draw_mtx[16];
extern float g_shape_draw_zbias_mtx[16];
extern float g_shape_post_rot_mtx[16];
extern float g_shape_pre_rot_mtx[16];

extern void op_unit_m_scale(void *, float);

void *particle_anim_draw_zbias(ParticleAnimation *s4, ShapeDrawParams *s5, void *s6, float f20) {
    float m0[16];
    float m1[16];

    MsCopyScreenMatrix(m1);
    MsCopyCameraMatrix(m0);
    sceVu0UnitMatrix(g_shape_draw_mtx);
    sceVu0UnitMatrix(g_shape_post_rot_mtx);
    sceVu0UnitMatrix(g_shape_pre_rot_mtx);
    op_unit_m_scale(g_shape_draw_mtx, s4->scale);
    sceVu0MulMatrix(g_shape_draw_mtx, g_shape_pre_rot_mtx, g_shape_draw_mtx);
    sceVu0RotMatrixZ(g_shape_draw_mtx, g_shape_draw_mtx, s4->rotation);
    sceVu0MulMatrix(g_shape_draw_mtx, g_shape_post_rot_mtx, g_shape_draw_mtx);
    sceVu0ApplyMatrix(&g_shape_draw_mtx[12], m0, s4->pos);
    sceVu0CopyMatrix(g_shape_draw_zbias_mtx, g_shape_draw_mtx);
    g_shape_draw_zbias_mtx[14] -= f20;
    sceVu0MulMatrix(g_shape_draw_zbias_mtx, m1, g_shape_draw_zbias_mtx);
    sceVu0MulMatrix(g_shape_draw_mtx, m1, g_shape_draw_mtx);

    s5->matrix = g_shape_draw_mtx;
    s5->secondMatrix = g_shape_draw_zbias_mtx;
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
    SHAPE_RGBA(*s5)[0] = s4->r;
    s5->packet = s6;
    SHAPE_RGBA(*s5)[1] = s4->g;
    SHAPE_RGBA(*s5)[2] = s4->b;
    SHAPE_RGBA(*s5)[3] = (s32)(s4->alpha * 127.0f);
    return op_shape_draw(s4->image, s5);
}
