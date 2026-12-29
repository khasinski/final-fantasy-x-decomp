#include "shared/particle/animated/animated_particle.h"

#include "shared/battle/resident_api.h"
extern float g_shape_draw_mtx[4][4];
extern float g_shape_draw_zbias_mtx[4][4];
extern float g_shape_post_rot_mtx[4][4];
extern float g_shape_pre_rot_mtx[4][4];

extern void op_unit_m_scale(void *, float);

void *particle_anim_draw_zbias(ParticleAnimation *animation, ShapeDrawParams *d, void *pkt, float z_bias)
{
    float camera_mtx[4][4];
    float screen_mtx[4][4];

    MsCopyScreenMatrix(screen_mtx);
    MsCopyCameraMatrix(camera_mtx);
    sceVu0UnitMatrix(g_shape_draw_mtx);
    sceVu0UnitMatrix(g_shape_post_rot_mtx);
    sceVu0UnitMatrix(g_shape_pre_rot_mtx);
    op_unit_m_scale(g_shape_draw_mtx, animation->scale);
    sceVu0MulMatrix(g_shape_draw_mtx, g_shape_pre_rot_mtx, g_shape_draw_mtx);
    sceVu0RotMatrixZ(g_shape_draw_mtx, g_shape_draw_mtx, animation->rotation);
    sceVu0MulMatrix(g_shape_draw_mtx, g_shape_post_rot_mtx, g_shape_draw_mtx);
    sceVu0ApplyMatrix(g_shape_draw_mtx[3], camera_mtx, animation->pos);
    sceVu0CopyMatrix(g_shape_draw_zbias_mtx, g_shape_draw_mtx);
    g_shape_draw_zbias_mtx[3][2] -= z_bias;
    sceVu0MulMatrix(g_shape_draw_zbias_mtx, screen_mtx, g_shape_draw_zbias_mtx);
    sceVu0MulMatrix(g_shape_draw_mtx, screen_mtx, g_shape_draw_mtx);
    d->matrix = g_shape_draw_mtx;
    d->secondMatrix = g_shape_draw_zbias_mtx;
    animation->timer -= 0x200;
    if (animation->timer == 0) {
        ShapeFrame *f;
        animation->index++;
        if (animation->index >= animation->data->frameCount) {
            animation->index = 0;
        }
        f = &animation->data->frames[animation->index];
        animation->frame = f;
        animation->image = ParticleFrameImage(animation->data, f->offset);
        animation->timer += f->duration;
    }
    SHAPE_RGBA(*d)[0] = animation->r;
    SHAPE_RGBA(*d)[1] = animation->g;
    SHAPE_RGBA(*d)[2] = animation->b;
    SHAPE_RGBA(*d)[3] = (u8)(int)(animation->alpha * 127.0f);
    d->packet = pkt;
    return op_shape_draw(animation->image, d);
}
