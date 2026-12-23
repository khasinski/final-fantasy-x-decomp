#include "particle_runtime.h"
#include "oef_overlay.h"

extern int D_01B00A24;
extern Slot80 D_01B0BFF0;
extern Slot80 D_01B0C070;
extern Slot80 D_01B0C0F0;
extern Slot80 D_01B0C170[3];
extern Slot80 D_01B0C2F0;
extern Slot80 D_01B0C370;
extern Slot80 D_01B0C3F0;
extern Slot80 D_01B0C470;
extern Slot80 D_01B0C4F0;
extern Slot80 D_01B0C570[3];
extern Slot80 D_01B0C6F0;
extern Slot80 D_01B0C770;
extern Slot80 D_01B0C7F0;
extern HeapMgr D_01B0C8F0;
extern int D_01B0C9A0;
extern int D_01B0C9A4;
extern int D_01B0C9A8;
extern s16 D_01B0C9D8;
extern s16 D_01B0C9DC;
extern s16 D_01B0C9E6;
extern s16 D_01B0C9E8;
extern s16 D_01B0C9EA;
extern int D_01B0CA58;
extern void *D_01B1D37C;
extern u8 D_01D985C0[];

void op_zbuf_fill(int);
void scene_draw_formation_ground_model(void);
void scene_ppp_step_part(void *);
void Ch_DrawMainSituation(int);
void scene_screen_fade_in_draw(int, int, int, u8, u8, u8);
void func_01B04650(int, int, int, int, u8, u8, u8, int);
void scene_sprite_pool_draw(void);

int delta_attack_formation_alt_draw(void)
{
    /* DEBT(REG): reserve s0 to reproduce the saved register set. */
    register u_long128 _s0 __asm__("$16");
    if (D_01B00A24 == 0) {
        return 0;
    }
    if (D_01B0CA58 == 0) {
        return 0;
    }
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    SelectParticleHeap(&D_01B0C8F0);
    if (D_01B0C070.slotIndex != 0) {
        op_zbuf_fill(0);
        scene_draw_formation_ground_model();
    }
    g_pppPacketPtr = D_01D985C0;
    scene_ppp_step_part(&D_01B0BFF0);
    scene_ppp_step_part(&D_01B0C070);
    scene_ppp_step_part(&D_01B0C0F0);
    scene_ppp_step_part(&D_01B0C170[0]);
    scene_ppp_step_part(&D_01B0C170[1]);
    scene_ppp_step_part(&D_01B0C170[2]);
    scene_ppp_step_part(&D_01B0C2F0);
    scene_ppp_step_part(&D_01B0C370);
    scene_ppp_step_part(&D_01B0C3F0);
    scene_ppp_step_part(&D_01B0C470);
    scene_ppp_step_part(&D_01B0C4F0);
    scene_ppp_step_part(&D_01B0C570[0]);
    scene_ppp_step_part(&D_01B0C570[1]);
    scene_ppp_step_part(&D_01B0C570[2]);
    scene_ppp_step_part(&D_01B0C6F0);
    scene_ppp_step_part(&D_01B0C770);
    scene_ppp_step_part(&D_01B0C7F0);
    if (D_01B0C070.slotIndex != 0) {
        Ch_DrawMainSituation(1);
    }
    switch (D_01B0C9A8) {
    case 0:
        if (D_01B0C9D8 <= 20) {
            scene_screen_fade_in_draw(D_01B0C9D8, 0, 20, 0, 0, 0);
        }
        break;
    case 1:
        if ((D_01B0C070.currentTime >> 12) >= (D_01B0C070.duration >> 12) - 65) {
            scene_screen_fade_in_draw(D_01B0C070.currentTime >> 12, (D_01B0C070.duration >> 12) - 65, 20, 0, 0, 0);
        }
        break;
    case 3:
        if (D_01B0C9DC < 40) {
            scene_screen_fade_in_draw(40 - D_01B0C9DC, 0, 40, 0, 0, 0);
        }
        break;
    case 16:
        func_01B04650(D_01B0C9E6, 20, 4, 15, 64, 64, 64, 72);
        func_01B04650(D_01B0C9E6, 274, 4, 15, 64, 64, 64, 72);
        break;
    case 21:
        if (D_01B0C9E8 < 40) {
            scene_screen_fade_in_draw(40 - D_01B0C9E8, 0, 40, 0, 0, 0);
        }
        func_01B04650(D_01B0C9E8, 85, 4, 15, 255, 255, 255, 68);
        if (D_01B0C9E8 > 175) {
            int t = D_01B0C9E8 - 175;
            if (t <= 60) {
                scene_screen_fade_in_draw(t, 0, 60, 255, 255, 255);
            }
        }
        break;
    case 23:
        if (D_01B0C9EA < 30) {
            scene_screen_fade_in_draw(30 - D_01B0C9EA, 0, 30, 255, 255, 255);
        }
        break;
    }
    /* DEBT(FAKE): force the original s0 save and restore with a dummy output. */
    __asm__ volatile("" : "=r"(_s0));
    scene_sprite_pool_draw();
    if (g_pppUpdatePaused == 0) {
        D_01B0C9A8 = D_01B0C9A4;
        D_01B0C9A0++;
    }
    D_01B1D37C = g_pppPacketPtr;
    return 0;
}
