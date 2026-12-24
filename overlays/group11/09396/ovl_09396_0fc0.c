/* EE Battle-Effect Overlay: group 0x11, file 09396 (0x01B00FC0..0x01B01030)
 * Load base: 0x01B00000, .text: 0x01B00FC0..0x01B01030 (1 function)
 */
#include "scene.h"
#include "externs.h"

extern MindBlastWork *g_scene_work;


float effect_camera_get_depth_scale(void);
int particle_mgr_start(void *, P8PObj *, int, float, int, int, void *);

void mind_blast_pre_shatter_lens_start(void)
{
    P8PObj *ctx = &g_scene_work->shatter[5];
    float sc = effect_camera_get_depth_scale() * 0.008f;

    particle_mgr_start(g_particle_mgr, ctx, 5, sc, 0, 0, 0);
    {
        int two = 2;
        ctx->mode = two;
    }
    ctx->on_tick = (P8PObjFn)mind_blast_follow_camera_cb;
}
