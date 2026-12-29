#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/debug/debug_pad.h"
#include "scene_globals.h"
#include "shared/battle/resident_globals.h"
extern u16 g_debug_pad_prev_up;

extern u16 TkGetControlerHist(int, int, int);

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
    if (g_debug_pad_trig & OP_PAD_CROSS) {
        g_debug_move_mode++;
        if (g_debug_move_mode >= DEBUG_MOVE_COUNT) {
            g_debug_move_mode = DEBUG_MOVE_WORLD;
        }
    }
    {
        u16 trig = g_debug_pad_trig;
        if (g_debug_pad_held & OP_PAD_R1) {
            speed = 0.100000002f;
        }
        if (g_debug_move_mode < DEBUG_MOVE_LOCK) {
            if (trig & OP_PAD_L1) {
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
        if (rot != 0 && (g_debug_pad_held & OP_PAD_SQUARE)) {
            *(u_long128 *)drot = 0;
            if (g_debug_pad_held & OP_PAD_LEFT) {
                drot[1] = (s32)((float)drot[1] - speed * 32768.0f * 0.015625f);
            } else if (g_debug_pad_held & OP_PAD_RIGHT) {
                drot[1] = (s32)((float)drot[1] + speed * 32768.0f * 0.015625f);
            }
            if (rot != 0) {
                rot[1] += drot[1];
            }
            *(u_long128 *)dscale = 0;
            if (g_debug_pad_held & OP_PAD_UP) {
                dscale[1] = (float)((double)dscale[1] + (double)speed * 0.0010000000000000002);
            } else if (g_debug_pad_held & OP_PAD_DOWN) {
                dscale[1] = (float)((double)dscale[1] - (double)speed * 0.0010000000000000002);
            }
            if (scale != 0) {
                scale[0] += dscale[1];
                scale[1] += dscale[1];
                scale[2] += dscale[1];
            }
        } else {
            *(u_long128 *)dpos = 0;
            if (g_debug_pad_held & OP_PAD_LEFT) {
                dpos[0] -= speed;
            } else if (g_debug_pad_held & OP_PAD_RIGHT) {
                dpos[0] += speed;
            }
            if (g_debug_pad_held & OP_PAD_CIRCLE) {
                if (g_debug_pad_held & OP_PAD_UP) {
                    dpos[1] -= speed;
                } else if (g_debug_pad_held & OP_PAD_DOWN) {
                    dpos[1] += speed;
                }
            } else {
                if (g_debug_pad_held & OP_PAD_UP) {
                    dpos[2] += speed;
                } else if (g_debug_pad_held & OP_PAD_DOWN) {
                    dpos[2] -= speed;
                }
            }
            if (dpos[0] != 0.0f || dpos[1] != 0.0f || dpos[2] != 0.0f) {
                if (g_debug_move_mode != DEBUG_MOVE_WORLD) {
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
    }
    g_debug_pad_prev_up = ~g_debug_pad_held;
}
