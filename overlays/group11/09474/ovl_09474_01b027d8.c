#include "common.h"
#include "ffx/types.h"
#include "ffx/op_timed.h"

#include "vector_ops.h"
#include "ovl_resident.h"
#include "yojimbo_scene.h"
#include "paired_scene.h"

/* Work area of the petal particles behind the script header. The names are guessed. */
typedef struct {
    ScriptWork script;
    u8 padA0[0xC4];
    float *lightPosition;       /* 0x164 */
} PetalWork;

extern int g_warp_grid_hook_id;

extern void sceVu0CopyVectorXYZ(void *, void *);
extern void yojimbo_summon_warp_grid_cb(void *arg0, void *arg1);
extern void effect_color_flash_start(void *, int);

void yojimbo_summon_warp_grid_start(void) {
    YojimboWork *s = g_scene;
    g_warp_grid_hook_id = op_func_after_ot3d_set(yojimbo_summon_warp_grid_cb, 0, 0, 0);
    s->warpFrames = 50;
    s->warpPhase = 0;
}

void yojimbo_summon_portal_open_start(void) {
    int color[4];
    YojimboWork *s = g_scene;
    ParticlePoseView *portal;
    ColorTrack *flash;

    /* Plain float arrays: the members of the P8Vec union would change the order of the stores. */
    portal = (ParticlePoseView *)&s->particles[8];
    particle_mgr_start(&g_particle_mgr, portal, 8, 0, 0, 0, 0.01f);
    copy_vec(portal->translation, s->origin.f);
    portal->rotation[0] = -1.57079637f;
    portal->rotation[1] = s->yaw;
    portal->translation[1] -= 30.0f;

    flash = &s->flash;
    flash->end[3] = 0x40;
    flash->delay = 0x82;
    flash->blend = 0x44;
    flash->start[3] = 0;
    flash->start[2] = 0;
    flash->start[1] = 0;
    flash->start[0] = 0;
    flash->end[0] = 0;
    flash->end[1] = 0;
    flash->end[2] = 0;
    flash->fix = 0;
    effect_color_flash_start(flash, 20);

    color[0] = 0;
    color[1] = 0;
    color[2] = 0;
    color[3] = 128;
    yiSetBackColor(color);
}

void yojimbo_summon_emit_point_light(struct ScriptWork *script_work, void *context) {
    PetalWork *petal = (PetalWork *)script_work;
    P8PObj *pobj = context;
    float mat[16];
    float v[4];
    YojimboWork *s = g_scene;
    int idx = script_work->cls->callbackIndex;
    float *src = petal->lightPosition;
    float *dst1 = s->lightPositions[idx];
    float *dst2 = s->lightColors[idx];

    sceVu0UnitMatrix(mat);
    mat[0] = pobj->scale.f[0];
    mat[5] = pobj->scale.f[1];
    mat[10] = pobj->scale.f[2];
    sceVu0RotMatrix(mat, mat, pobj->rot.f);
    sceVu0CopyVectorXYZ(&mat[12], pobj->trans.f);
    v[0] = src[0];
    v[1] = src[1];
    v[2] = src[2];
    v[3] = 1.0f;
    sceVu0ApplyMatrix(v, mat, v);
    dst1[0] = v[0];
    dst1[1] = v[1];
    dst1[2] = v[2];
    dst1[3] = 10.0f;
    dst2[0] = 0.5f;
    dst2[1] = 0.5f;
    dst2[2] = 0.5f;
    dst2[3] = 1.0f;
}
