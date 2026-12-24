/* Shared debug pad transform controller (Sub-family A: 9541, 9685, 9710, 9713).
 * .text in 9541: 0x01B01448..0x01B01958 (1 function, .rodata at 0x01B02408).
 */
#include "common.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
extern u16 g_debug_pad_held;
extern u16 g_debug_pad_prev_up;
extern u16 g_debug_pad_trig;
extern u8 g_debug_move_mode;
extern char g_msg_world_move[];
extern char g_msg_view_move[];
extern char g_msg_lock_move[];
extern char g_msg_pos[];
extern char g_msg_ang[];
extern char g_msg_scl[];

extern int TkGetControlerHist(int, int, int);

void effect_debug_pad_transform_ctrl(float *pos, s32 *rot, float *scale)
{
    float dpos[4] __attribute__((aligned(16)));
    s32 drot[4] __attribute__((aligned(16)));
    float dscale[4] __attribute__((aligned(16)));
    float inv_mtx[16];
    float speed = 1.0f;

    g_debug_pad_held = TkGetControlerHist(1, 0, 0);
    g_debug_pad_prev_up &= g_debug_pad_held;
    g_debug_pad_trig = g_debug_pad_prev_up;
    if (g_debug_pad_trig & 0x40) {
        g_debug_move_mode++;
        if (g_debug_move_mode >= 3) {
            g_debug_move_mode = 0;
        }
        if (g_debug_move_mode == 0) {
            printf(g_msg_world_move);
        } else if (g_debug_move_mode == 1) {
            printf(g_msg_view_move);
        } else if (g_debug_move_mode == 2) {
            printf(g_msg_lock_move);
        }
    }
    if (g_debug_pad_trig & 0x10) {
        if (pos != 0) {
            printf(g_msg_pos, pos[0], pos[1], pos[2], pos[3]);
        }
        if (rot != 0) {
            printf(g_msg_ang, rot[0], rot[1], rot[2], rot[3]);
        }
        if (scale != 0) {
            printf(g_msg_scl, scale[0], scale[1], scale[2], scale[3]);
        }
    }
    if (g_debug_pad_held & 0x8) {
        speed /= 10.0f;
    }
    if (g_debug_move_mode < 2) {
        if (g_debug_pad_trig & 0x4) {
            if (pos != 0) {
                pos[0] = pos[1] = pos[2] = 0.0f;
            }
            if (rot != 0) {
                rot[2] = 0;
                rot[1] = 0;
                rot[0] = 0;
            }
        }
        if (rot != 0 && (g_debug_pad_held & 0x80)) {
            *(u_long128 *)drot = 0;
            if (g_debug_pad_held & 0x8000) {
                drot[1] = (s32)((float)drot[1] - speed * 32768.0f * 0.015625f);
            } else if (g_debug_pad_held & 0x2000) {
                drot[1] = (s32)((float)drot[1] + speed * 32768.0f * 0.015625f);
            }
            if (rot != 0) {
                rot[1] += drot[1];
            }
            *(u_long128 *)dscale = 0;
            if (g_debug_pad_held & 0x1000) {
                dscale[1] = (float)((double)dscale[1] + (double)speed * 0.001);
            } else if (g_debug_pad_held & 0x4000) {
                dscale[1] = (float)((double)dscale[1] - (double)speed * 0.001);
            }
            if (scale != 0) {
                scale[0] += dscale[1];
                scale[1] += dscale[1];
                scale[2] += dscale[1];
            }
        } else {
            *(u_long128 *)dpos = 0;
            if (g_debug_pad_held & 0x8000) {
                dpos[0] -= speed;
            } else if (g_debug_pad_held & 0x2000) {
                dpos[0] += speed;
            }
            if (g_debug_pad_held & 0x20) {
                if (g_debug_pad_held & 0x1000) {
                    dpos[1] -= speed;
                } else if (g_debug_pad_held & 0x4000) {
                    dpos[1] += speed;
                }
            } else {
                if (g_debug_pad_held & 0x1000) {
                    dpos[2] += speed;
                } else if (g_debug_pad_held & 0x4000) {
                    dpos[2] -= speed;
                }
            }
            if (dpos[0] != 0.0f || dpos[1] != 0.0f || dpos[2] != 0.0f) {
                if (g_debug_move_mode != 0) {
                    dpos[3] = 0.0f;
                    sceVu0InversMatrix(inv_mtx, g_pppCameraMatrix);
                    sceVu0ApplyMatrix(dpos, inv_mtx, dpos);
                }
                if (pos != 0) {
                    pos[0] += dpos[0];
                    pos[1] += dpos[1];
                    pos[2] += dpos[2];
                }
            }
        }
    }
    g_debug_pad_prev_up = ~g_debug_pad_held;
}
