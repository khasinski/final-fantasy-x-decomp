/* EE Battle-Effect Overlay: group 0x11, file 09396 (0x01B00FC0..0x01B01030)
 * Load base: 0x01B00000, .text: 0x01B00FC0..0x01B01030 (1 function)
 */
#include "common.h"
#include "externs.h"

typedef struct Ovl09396Ctx {
    u8 pad00[0x104];
    void *p104;
    u8 pad108[0x1E];
    u8 b126;
} Ovl09396Ctx;

extern u8 *g_scene_work;


float effect_camera_get_depth_scale(void);
int particle_mgr_start(void *, void *, int, int, float, int, void *);

void mind_blast_pre_shatter_lens_start(void)
{
    Ovl09396Ctx *ctx = (Ovl09396Ctx *)(g_scene_work + 0x5F0);
    float sc = effect_camera_get_depth_scale() * 0.008f;

    particle_mgr_start(g_particle_mgr, ctx, 5, 0, sc, 0, 0);
    {
        int two = 2;
        ctx->b126 = two;
    }
    ctx->p104 = mind_blast_follow_camera_cb;
}
