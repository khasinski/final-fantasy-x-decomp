#include "ffx/gs_regs.h"
#include "ffx/types.h"
#include "shared/battle/resident_api.h"
#include "shared/draw/packet/fade_quad_packet.h"

extern void earthquake_restore_gs_env(void);

void event_scene_draw_fb_fade_quad(u32 alpha)
{
    fade_quad_fill(alpha);
    op_packet_add_ot_after_ppp(&g_fb_fade_packet, sizeof(FadeQuadPacket) / 16, 1, 0);
    earthquake_restore_gs_env();
}
