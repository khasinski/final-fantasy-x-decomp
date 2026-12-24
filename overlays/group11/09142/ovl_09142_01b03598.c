/* Debug controller transform editor for 09142 (0x01B03598..0x01B03AC8) and 09395 (0x01B048A0..0x01B04DD0). */
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
#include "ovl_globals.h"
extern u16 g_debug_pad_prev_up;
extern char g_msg_world_move[];
extern char g_msg_view_move[];
extern char g_msg_lock_move[];
extern char g_msg_pos[];
extern char g_msg_ang[];
extern char g_msg_scl[];

extern int TkGetControlerHist(int, int, int);

typedef unsigned int u_long128 __attribute__((mode(TI)));

void effect_debug_pad_transform_ctrl(float *pos, int *rot, float *scale)
{
    float dp[4] __attribute__((aligned(16)));
    int dr[4] __attribute__((aligned(16)));
    float ds[4] __attribute__((aligned(16)));
    float mtx[16];
    float step = 1.0f;

    int buttons = TkGetControlerHist(1, 0, 0);

    g_debug_pad_held = buttons;
    g_debug_pad_prev_up &= buttons;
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
            printf(g_msg_pos, (double)pos[0], (double)pos[1], (double)pos[2], (double)pos[3]);
        }
        if (rot != 0) {
            printf(g_msg_ang, rot[0], rot[1], rot[2], rot[3]);
        }
        if (scale != 0) {
            printf(g_msg_scl, (double)scale[0], (double)scale[1], (double)scale[2], (double)scale[3]);
        }
    }

    if (g_debug_pad_held & 8) {
        step = 0.100000002f;
    }

    if (g_debug_move_mode < 2) {
        if (g_debug_pad_trig & 4) {
            if (pos != 0) {
                float z = 0.0f;
                pos[2] = z;
                pos[1] = z;
                pos[0] = z;
            }
            if (rot != 0) {
                rot[2] = 0;
                rot[1] = 0;
                rot[0] = 0;
            }
        }

        if (rot != 0 && (g_debug_pad_held & 0x80)) {
            *(u_long128 *)dr = 0;
            if (g_debug_pad_held & 0x8000) {
                dr[1] = (int)((float)dr[1] - step * 32768.0f * 0.015625f);
            } else if (g_debug_pad_held & 0x2000) {
                dr[1] = (int)((float)dr[1] + step * 32768.0f * 0.015625f);
            }
            if (rot != 0) {
                rot[1] += dr[1];
            }

            *(u_long128 *)ds = 0;
            if (g_debug_pad_held & 0x1000) {
                ds[1] = (float)((double)ds[1] + (double)step * 0.0010000000000000002);
            } else if (g_debug_pad_held & 0x4000) {
                ds[1] = (float)((double)ds[1] - (double)step * 0.0010000000000000002);
            }
            if (scale != 0) {
                scale[0] += ds[1];
                scale[1] += ds[1];
                scale[2] += ds[1];
            }
        } else {
            *(u_long128 *)dp = 0;
            if (g_debug_pad_held & 0x8000) {
                dp[0] -= step;
            } else if (g_debug_pad_held & 0x2000) {
                dp[0] += step;
            }
            if (g_debug_pad_held & 0x20) {
                if (g_debug_pad_held & 0x1000) {
                    dp[1] -= step;
                } else if (g_debug_pad_held & 0x4000) {
                    dp[1] += step;
                }
            } else {
                if (g_debug_pad_held & 0x1000) {
                    dp[2] += step;
                } else if (g_debug_pad_held & 0x4000) {
                    dp[2] -= step;
                }
            }
            if (dp[0] != 0.0f || dp[1] != 0.0f || dp[2] != 0.0f) {
                if (g_debug_move_mode != 0) {
                    dp[3] = 0.0f;
                    sceVu0InversMatrix(mtx, g_pppCameraMatrix);
                    sceVu0ApplyMatrix(dp, mtx, dp);
                }
                if (pos != 0) {
                    pos[0] += dp[0];
                    pos[1] += dp[1];
                    pos[2] += dp[2];
                }
            }
        }
    }

    g_debug_pad_prev_up = ~g_debug_pad_held;
}
