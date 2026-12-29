/* 09715/09757 camera-locked sprite update, spawn, and cleanup (420 B span / 416 B code, 3 funcs). */

#include "shared/script/effect_script.h"
#include "common.h"
#include "ffx/op_timed.h"

#include "shared/battle/resident_api.h"
#include "shared/draw/screen/screen_state.h"
#include "shared/battle/effect_types.h"
#include "shared/motion/effect_motion_types.h"

extern P8PObj g_screen_overlay_particle;

extern void effect_copy_screen_camera_mtx(void *, void *);
extern float effect_camera_get_depth_scale(void);
extern void Sg_FadeInW(int);
extern void *particle_mgr_start(void *, void *, int, float, int, int, int);
extern void screen_overlay_draw_white_flash_cb(void *unused0, void *unused1);
extern int particle_mgr_free_all(void *);

void screen_overlay_sync_cam_cb(P8PObj *overlay)
{
    EffectVec screenMatrix[4];
    EffectVec cameraMatrix[4];
    EffectVec offset;
    float scale;

    effect_copy_screen_camera_mtx(screenMatrix, cameraMatrix);
    sceVu0InversMatrix(overlay->basis.matrix, cameraMatrix);
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 5.0f;
    offset.w = 1.0f;
    sceVu0ApplyMatrix(&overlay->trans, overlay->basis.matrix, &offset);
    overlay->trans.v.w = 1.0f;
    scale = effect_camera_get_depth_scale() * 0.003f;
    overlay->scale.v.w = scale;
    overlay->scale.v.z = scale;
    overlay->scale.v.y = scale;
    overlay->scale.v.x = scale;
}

void screen_overlay_start_flash_cb(void)
{
    P8PObj *overlay;

    Sg_FadeInW(1);
    overlay = &g_screen_overlay_particle;
    particle_mgr_start(g_ovl_mgr, overlay, 0, 0.003f, 30, 0, 0);
    overlay->on_tick = screen_overlay_sync_cam_cb;
    overlay->mode = 2;
    g_white_flash_draw_hook_id = op_func_after_ot3d_set(screen_overlay_draw_white_flash_cb, 0, 0, 0);
}

void screen_overlay_wait_end_cb(EffectScript *scr)
{
    if (g_end_requested == 1) {
        particle_mgr_free_all(g_ovl_mgr);
        op_func_after_ot3d_free(g_white_flash_draw_hook_id);
        g_white_flash_draw_hook_id = -1;
        scr->state = EFFECT_SCRIPT_RUNNING;
    }
}
