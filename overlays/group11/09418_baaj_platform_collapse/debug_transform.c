/* The debug pad of 09418. Unlike shared/debug/debug_pad_transform.inc.c it returns the new buttons, R1 makes the steps larger, and up makes the
 * model smaller. */
#include "common.h"
#include "shared/debug/debug_pad.h"

#include "shared/battle/resident_api.h"
#include "debug_input.h"
#include "shared/battle/resident_globals.h"
extern u16 g_debug_pad_prev_up;
extern char g_msg_world_move[];
extern char g_msg_view_move[];
extern char g_msg_lock_move[];
extern char g_msg_pos[];
extern char g_msg_ang[];
extern char g_msg_scl[];

extern int TkGetControlerHist(int, int, int);

u16 effect_debug_pad_transform_ctrl(float *pos, s32 *rot, float *scale)
{
    float move[4] __attribute__((aligned(16)));
    s32 turn[4] __attribute__((aligned(16)));
    float grow[4] __attribute__((aligned(16)));
    float viewToWorld[16];
    float speed = 1.0f;

    g_debug_pad_held = TkGetControlerHist(1, 0, 0);
    g_debug_pad_prev_up &= g_debug_pad_held;
    g_debug_pad_trig = g_debug_pad_prev_up;
    if (g_debug_pad_trig & OP_PAD_CROSS) {
        g_debug_move_mode++;
        if (g_debug_move_mode >= DEBUG_MOVE_COUNT) {
            g_debug_move_mode = 0;
        }
        if (g_debug_move_mode == DEBUG_MOVE_WORLD) {
            printf(g_msg_world_move);
        } else if (g_debug_move_mode == DEBUG_MOVE_VIEW) {
            printf(g_msg_view_move);
        } else if (g_debug_move_mode == DEBUG_MOVE_LOCK) {
            printf(g_msg_lock_move);
        }
    }
    if (g_debug_pad_trig & OP_PAD_TRIANGLE) {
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
    if (g_debug_pad_held & OP_PAD_R1) {
        speed *= 10.0f;
    }
    if (g_debug_move_mode < DEBUG_MOVE_LOCK) {
        if (g_debug_pad_trig & OP_PAD_L1) {
            if (pos != 0) {
                pos[0] = pos[1] = pos[2] = 0.0f;
            }
            if (rot != 0) {
                rot[2] = 0;
                rot[1] = 0;
                rot[0] = 0;
            }
        }
        if (rot != 0 && (g_debug_pad_held & OP_PAD_SQUARE)) {
            *(u_long128 *)turn = 0;
            if (g_debug_pad_held & OP_PAD_LEFT) {
                turn[1] = (s32)((float)turn[1] - speed * 32768.0f * 0.015625f);
            } else if (g_debug_pad_held & OP_PAD_RIGHT) {
                turn[1] = (s32)((float)turn[1] + speed * 32768.0f * 0.015625f);
            }
            if (rot != 0) {
                rot[1] += turn[1];
            }
            *(u_long128 *)grow = 0;
            if (g_debug_pad_held & OP_PAD_UP) {
                grow[1] = (float)((double)grow[1] - (double)speed * 0.001);
            } else if (g_debug_pad_held & OP_PAD_DOWN) {
                grow[1] = (float)((double)grow[1] + (double)speed * 0.001);
            }
            if (scale != 0) {
                scale[0] += grow[1];
                scale[1] += grow[1];
                scale[2] += grow[1];
            }
        } else {
            *(u_long128 *)move = 0;
            if (g_debug_pad_held & OP_PAD_LEFT) {
                move[0] -= speed;
            } else if (g_debug_pad_held & OP_PAD_RIGHT) {
                move[0] += speed;
            }
            if (g_debug_pad_held & OP_PAD_CIRCLE) {
                if (g_debug_pad_held & OP_PAD_UP) {
                    move[1] -= speed;
                } else if (g_debug_pad_held & OP_PAD_DOWN) {
                    move[1] += speed;
                }
            } else {
                if (g_debug_pad_held & OP_PAD_UP) {
                    move[2] += speed;
                } else if (g_debug_pad_held & OP_PAD_DOWN) {
                    move[2] -= speed;
                }
            }
            if (move[0] != 0.0f || move[1] != 0.0f || move[2] != 0.0f) {
                if (g_debug_move_mode != DEBUG_MOVE_WORLD) {
                    move[3] = 0.0f;
                    sceVu0InversMatrix(viewToWorld, g_pppCameraMatrix);
                    sceVu0ApplyMatrix(move, viewToWorld, move);
                }
                if (pos != 0) {
                    pos[0] += move[0];
                    pos[1] += move[1];
                    pos[2] += move[2];
                }
            }
        }
    }
    g_debug_pad_prev_up = ~g_debug_pad_held;
    return g_debug_pad_trig;
}
