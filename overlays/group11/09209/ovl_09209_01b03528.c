#include "vu0.h"
#include "scene.h"
#include "externs.h"


static inline void copy_vec128(void *dst, void *src)
{
    u_long128 *d = (u_long128 *)dst;
    u_long128 *s = (u_long128 *)src;
    MMI_COPY_VEC_A3(d, s);
}

void diamond_dust_freeze_burst_start(void)
{
    DiamondDustScene *scene = (DiamondDustScene *)g_scene_work;
    u8 *mgr = g_particle_mgr;
    float *startPos = scene->casterStartPos;
    FadeActor *part;

    particle_mgr_free(mgr, &scene->particles[2]);
    part = &scene->particles[3];
    particle_mgr_start(mgr, part, 3, 0.13f, 0, 0, 0);
    copy_vec128(part->position, startPos);
    part->rotation[1] = scene->casterYaw;
    part->position[1] -= 15.0f;
    part->offset[2] = -5.0f;

    part = &scene->particles[5];
    particle_mgr_start(mgr, part, 5, 0.08f, 0, 0, 0);
    copy_vec128(part->position, startPos);
    scene->particles[scene->iceBlockParticle].flags &= ~1;
    part->rotation[1] = scene->casterYaw;
    part->position[1] -= 15.0f;
    part->offset[2] = -5.0f;

    {
        ColorTrack *flash = &scene->freezeFlash;
        flash->start[2] = 0xFF;
        flash->start[1] = 0xFF;
        flash->start[0] = 0xFF;
        flash->start[3] = 0x80;
        flash->end[0] = 0xFF;
        flash->end[1] = 0xFF;
        flash->end[2] = 0xFF;
        flash->end[3] = 0;
        flash->delay = 0;
        flash->blend = 0x48;
        flash->fix = 0;
        effect_color_flash_start(flash, 0x18);
    }
    {
        ScreenProjection *blur = &scene->zoomBlurs[0];
        blur->rgba[0] = 0x80;
        blur->rgba[1] = 0x80;
        blur->rgba[2] = 0x80;
        blur->rgba[3] = 0x30;
        blur->mode = 4;
        blur->params[1] = 0.05f;
        blur->target = 0;
        blur->w110 = 0;
        blur->params[0] = 0.0f;
        blur->params[2] = 0.0f;
        effect_zoom_blur_start(blur, 0x32);
    }
}
