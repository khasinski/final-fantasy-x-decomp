#include "particle_runtime.h"
#include "oef_overlay.h"
#include "externs.h"

extern int D_01B00A24;
extern Slot80 D_01B0C120;
extern Slot80 D_01B0C1A0;
extern Slot80 D_01B0C220;
extern Slot80 D_01B0C2A0[3];
extern Slot80 D_01B0C420;
extern Slot80 D_01B0C4A0;
extern Slot80 D_01B0C520;
extern Slot80 D_01B0C5A0;
extern Slot80 D_01B0C620;
extern Slot80 D_01B0C6A0[3];
extern Slot80 D_01B0C820;
extern Slot80 D_01B0C8A0;
extern Slot80 D_01B0C920;
extern HeapMgr D_01B0CA20;
extern int D_01B0CAD8;
extern void *D_01B1D4AC;
extern u8 D_01D986F0[];

void op_zbuf_fill(int);
void scene_draw_formation_ground_model(void);
void func_01B044C8(void *);
void Ch_DrawMainSituation(int);
void func_01B04560(int, int, int, u8, u8, u8);
void func_01B04650(int, int, int, int, u8, u8, u8, int);
void scene_sprite_pool_draw(void);

int func_01B0A6C0(void)
{
    /* DEBT(REG): reserve s0 to reproduce the saved register set. */
    register u_long128 _s0 __asm__("$16");
    if (D_01B00A24 == 0) {
        return 0;
    }
    if (D_01B0CB88 == 0) {
        return 0;
    }
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    SelectParticleHeap(&D_01B0CA20);
    if (D_01B0C1A0.slotIndex != 0) {
        op_zbuf_fill(0);
        scene_draw_formation_ground_model();
    }
    g_pppPacketPtr = D_01D986F0;
    func_01B044C8(&D_01B0C120);
    func_01B044C8(&D_01B0C1A0);
    func_01B044C8(&D_01B0C220);
    func_01B044C8(&D_01B0C2A0[0]);
    func_01B044C8(&D_01B0C2A0[1]);
    func_01B044C8(&D_01B0C2A0[2]);
    func_01B044C8(&D_01B0C420);
    func_01B044C8(&D_01B0C4A0);
    func_01B044C8(&D_01B0C520);
    func_01B044C8(&D_01B0C5A0);
    func_01B044C8(&D_01B0C620);
    func_01B044C8(&D_01B0C6A0[0]);
    func_01B044C8(&D_01B0C6A0[1]);
    func_01B044C8(&D_01B0C6A0[2]);
    func_01B044C8(&D_01B0C820);
    func_01B044C8(&D_01B0C8A0);
    func_01B044C8(&D_01B0C920);
    if (D_01B0C1A0.slotIndex != 0) {
        Ch_DrawMainSituation(1);
    }
    switch (D_01B0CAD8) {
    case 1:
        if ((D_01B0C1A0.currentTime >> 12) >= (D_01B0C1A0.duration >> 12) - 65) {
            func_01B04560(D_01B0C1A0.currentTime >> 12, (D_01B0C1A0.duration >> 12) - 65, 20, 0, 0, 0);
        }
        break;
    case 3:
        if (D_01B0CB0C < 40) {
            func_01B04560(40 - D_01B0CB0C, 0, 40, 0, 0, 0);
        }
        break;
    case 16:
        func_01B04650(D_01B0CB16, 20, 4, 15, 64, 64, 64, 72);
        func_01B04650(D_01B0CB16, 274, 4, 15, 64, 64, 64, 72);
        break;
    case 21:
        func_01B04650(D_01B0CB18, 55, 4, 15, 255, 255, 255, 68);
        if (D_01B0CB18 > 145) {
            int t = D_01B0CB18 - 145;
            if (t <= 60) {
                func_01B04560(t, 0, 60, 255, 255, 255);
            }
        }
        break;
    case 23:
        if (D_01B0CB1A < 30) {
            func_01B04560(30 - D_01B0CB1A, 0, 30, 255, 255, 255);
        }
        break;
    }
    /* DEBT(FAKE): force the original s0 save and restore with a dummy output. */
    __asm__ volatile("" : "=r"(_s0));
    scene_sprite_pool_draw();
    if (g_pppUpdatePaused == 0) {
        D_01B0CAD8 = D_01B0CAD4;
        D_01B0CAD0++;
    }
    D_01B1D4AC = g_pppPacketPtr;
    return 0;
}
