#include "common.h"

extern void *g_saved_ppp_packet_ptr;
extern unsigned char g_after_ot3d_part[];
extern void *g_pppPacketPtr;
void scene_ppp_step_part(void *);
void scene_curve_pool_draw(void);
void scene_line_trail_pool_draw(void);

void scene_after_ot3d_draw_pools(void *unused0, void *unused1)
{
    g_pppPacketPtr = g_saved_ppp_packet_ptr;
    scene_ppp_step_part(g_after_ot3d_part);
    scene_curve_pool_draw();
    scene_line_trail_pool_draw();
}
