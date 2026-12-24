#include "animated_particle.h"

#include "ovl_resident.h"
extern float g_shape_draw_mtx[4][4];
extern float g_shape_draw_zbias_mtx[4][4];
extern float g_shape_post_rot_mtx[4][4];
extern float g_shape_pre_rot_mtx[4][4];

extern void op_unit_m_scale(void *, float);

void *particle_anim_draw_zbias(ParticleAnimation *s, ShapeDrawParams *d, void *a2, float f0)
{
    float m0[4][4];
    float m1[4][4];

    MsCopyScreenMatrix(m1);
    MsCopyCameraMatrix(m0);
    sceVu0UnitMatrix(g_shape_draw_mtx);
    sceVu0UnitMatrix(g_shape_post_rot_mtx);
    sceVu0UnitMatrix(g_shape_pre_rot_mtx);
    op_unit_m_scale(g_shape_draw_mtx, s->scale);
    sceVu0MulMatrix(g_shape_draw_mtx, g_shape_pre_rot_mtx, g_shape_draw_mtx);
    sceVu0RotMatrixZ(g_shape_draw_mtx, g_shape_draw_mtx, s->rotation);
    sceVu0MulMatrix(g_shape_draw_mtx, g_shape_post_rot_mtx, g_shape_draw_mtx);
    sceVu0ApplyMatrix(g_shape_draw_mtx[3], m0, s->pos);
    sceVu0CopyMatrix(g_shape_draw_zbias_mtx, g_shape_draw_mtx);
    g_shape_draw_zbias_mtx[3][2] -= f0;
    sceVu0MulMatrix(g_shape_draw_zbias_mtx, m1, g_shape_draw_zbias_mtx);
    sceVu0MulMatrix(g_shape_draw_mtx, m1, g_shape_draw_mtx);
    d->matrix = g_shape_draw_mtx;
    d->secondMatrix = g_shape_draw_zbias_mtx;
    s->timer -= 0x200;
    if (s->timer == 0) {
        ShapeFrame *f;
        s->index++;
        if (s->index >= s->data->frameCount) {
            s->index = 0;
        }
        f = &s->data->frames[s->index];
        s->frame = f;
        s->image = ParticleFrameImage(s->data, f->offset);
        s->timer += f->duration;
    }
    d->color.channel[0] = s->r;
    d->color.channel[1] = s->g;
    d->color.channel[2] = s->b;
    d->color.channel[3] = (u8)(int)(s->alpha * 127.0f);
    d->packet = a2;
    return op_shape_draw(s->image, d);
}
