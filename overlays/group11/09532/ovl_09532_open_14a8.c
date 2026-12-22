#include "animated_particle.h"

#include "ovl_resident.h"
extern float D_01B02030[4][4];
extern float D_01B02070[4][4];
extern float D_01B020B0[4][4];
extern float D_01B020F0[4][4];

extern void op_unit_m_scale(void *, float);

void *particle_anim_draw_zbias(ParticleAnimation *s, ShapeDrawParams *d, void *a2, float f0)
{
    float m0[4][4];
    float m1[4][4];

    MsCopyScreenMatrix(m1);
    MsCopyCameraMatrix(m0);
    sceVu0UnitMatrix(D_01B02030);
    sceVu0UnitMatrix(D_01B020B0);
    sceVu0UnitMatrix(D_01B020F0);
    op_unit_m_scale(D_01B02030, s->scale);
    sceVu0MulMatrix(D_01B02030, D_01B020F0, D_01B02030);
    sceVu0RotMatrixZ(D_01B02030, D_01B02030, s->rotation);
    sceVu0MulMatrix(D_01B02030, D_01B020B0, D_01B02030);
    sceVu0ApplyMatrix(D_01B02030[3], m0, s->pos);
    sceVu0CopyMatrix(D_01B02070, D_01B02030);
    D_01B02070[3][2] -= f0;
    sceVu0MulMatrix(D_01B02070, m1, D_01B02070);
    sceVu0MulMatrix(D_01B02030, m1, D_01B02030);
    d->matrix = D_01B02030;
    d->secondMatrix = D_01B02070;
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
