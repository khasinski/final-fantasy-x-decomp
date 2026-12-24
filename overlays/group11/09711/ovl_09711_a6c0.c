#include "particle_runtime.h"
#include "oef_overlay.h"
#include "externs.h"

extern int g_motion_ready;
extern Slot80 g_opening_part;
extern Slot80 g_opening_ground_part;
extern Slot80 g_map_hidden_part;
extern Slot80 g_party_parts[3];
extern Slot80 g_gather_shrink_part;
extern Slot80 g_world_origin_part;
extern Slot80 g_projectile_part;
extern Slot80 g_projectile_target_part;
extern Slot80 g_impact_part;
extern Slot80 g_curve_endpoint_parts[3];
extern Slot80 g_scene_center_part;
extern Slot80 g_finale_party0_part;
extern Slot80 g_finale_party2_part;
extern HeapMgr g_particle_heap_mgr;
extern int g_draw_scene_state;
extern void *g_saved_ppp_packet_ptr;
extern u8 g_ppp_packet_mem[];

void op_zbuf_fill(int);
void scene_draw_formation_ground_model(void);
void scene_ppp_step_part(void *);
void Ch_DrawMainSituation(int);
void scene_screen_fade_in_draw(int, int, int, u8, u8, u8);
void scene_screen_flash_draw(int, int, int, int, u8, u8, u8, int);
void scene_sprite_pool_draw(void);

int delta_attack_formation_draw(void)
{
    /* DEBT(REG): reserve s0 to reproduce the saved register set. */
    register u_long128 _s0 __asm__("$16");
    if (g_motion_ready == 0) {
        return 0;
    }
    if (g_particles_ready == 0) {
        return 0;
    }
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    SelectParticleHeap(&g_particle_heap_mgr);
    if (g_opening_ground_part.slotIndex != 0) {
        op_zbuf_fill(0);
        scene_draw_formation_ground_model();
    }
    g_pppPacketPtr = g_ppp_packet_mem;
    scene_ppp_step_part(&g_opening_part);
    scene_ppp_step_part(&g_opening_ground_part);
    scene_ppp_step_part(&g_map_hidden_part);
    scene_ppp_step_part(&g_party_parts[0]);
    scene_ppp_step_part(&g_party_parts[1]);
    scene_ppp_step_part(&g_party_parts[2]);
    scene_ppp_step_part(&g_gather_shrink_part);
    scene_ppp_step_part(&g_world_origin_part);
    scene_ppp_step_part(&g_projectile_part);
    scene_ppp_step_part(&g_projectile_target_part);
    scene_ppp_step_part(&g_impact_part);
    scene_ppp_step_part(&g_curve_endpoint_parts[0]);
    scene_ppp_step_part(&g_curve_endpoint_parts[1]);
    scene_ppp_step_part(&g_curve_endpoint_parts[2]);
    scene_ppp_step_part(&g_scene_center_part);
    scene_ppp_step_part(&g_finale_party0_part);
    scene_ppp_step_part(&g_finale_party2_part);
    if (g_opening_ground_part.slotIndex != 0) {
        Ch_DrawMainSituation(1);
    }
    switch (g_draw_scene_state) {
    case 1:
        if ((g_opening_ground_part.currentTime >> 12) >= (g_opening_ground_part.duration >> 12) - 65) {
            scene_screen_fade_in_draw(g_opening_ground_part.currentTime >> 12, (g_opening_ground_part.duration >> 12) - 65, 20, 0, 0, 0);
        }
        break;
    case 3:
        if (g_gather_frame < 40) {
            scene_screen_fade_in_draw(40 - g_gather_frame, 0, 40, 0, 0, 0);
        }
        break;
    case 16:
        scene_screen_flash_draw(g_beam_triangle_frame, 20, 4, 15, 64, 64, 64, 72);
        scene_screen_flash_draw(g_beam_triangle_frame, 274, 4, 15, 64, 64, 64, 72);
        break;
    case 21:
        scene_screen_flash_draw(g_burst_frame, 55, 4, 15, 255, 255, 255, 68);
        if (g_burst_frame > 145) {
            int frame = g_burst_frame - 145;
            if (frame <= 60) {
                scene_screen_fade_in_draw(frame, 0, 60, 255, 255, 255);
            }
        }
        break;
    case 23:
        if (g_sparks_frame < 30) {
            scene_screen_fade_in_draw(30 - g_sparks_frame, 0, 30, 255, 255, 255);
        }
        break;
    }
    /* DEBT(FAKE): force the original s0 save and restore with a dummy output. */
    __asm__ volatile("" : "=r"(_s0));
    scene_sprite_pool_draw();
    if (g_pppUpdatePaused == 0) {
        g_draw_scene_state = g_scene_state;
        g_draw_frame_count++;
    }
    g_saved_ppp_packet_ptr = g_pppPacketPtr;
    return 0;
}
