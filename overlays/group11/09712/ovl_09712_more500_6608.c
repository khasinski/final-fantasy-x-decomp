#include "common.h"

extern int D_01B1D37C;
extern unsigned char D_01B0C870[];
extern int g_pppPacketPtr;
void scene_ppp_step_part(void *);
void scene_curve_pool_draw(void);
void scene_line_trail_pool_draw(void);

void scene_after_ot3d_draw_pools(void)
{
    g_pppPacketPtr = D_01B1D37C;
    scene_ppp_step_part(D_01B0C870);
    scene_curve_pool_draw();
    scene_line_trail_pool_draw();
}
