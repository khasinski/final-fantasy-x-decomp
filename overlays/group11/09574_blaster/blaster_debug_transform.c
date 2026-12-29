#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/debug/debug_pad.h"
#include "shared/battle/resident_globals.h"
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

typedef unsigned int u128_t __attribute__((mode(TI)));

void effect_debug_pad_transform_ctrl(float *pos, int *rot, float *scale)
{
    float move[4] __attribute__((aligned(16)));
    int turn[4] __attribute__((aligned(16)));
    float grow[4] __attribute__((aligned(16)));
    float viewToWorld[16];
    float step = 1.0f;

    int buttons = TkGetControlerHist(1, 0, 0);

    g_debug_pad_held = buttons;
    g_debug_pad_prev_up &= buttons;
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
            printf(g_msg_pos, (double)pos[0], (double)pos[1], (double)pos[2], (double)pos[3]);
        }
        if (rot != 0) {
            printf(g_msg_ang, rot[0], rot[1], rot[2], rot[3]);
        }
        if (scale != 0) {
            printf(g_msg_scl, (double)scale[0], (double)scale[1], (double)scale[2], (double)scale[3]);
        }
    }

    if (g_debug_pad_held & OP_PAD_R1) {
        step = 0.100000002f;
    }

    if (g_debug_move_mode < DEBUG_MOVE_LOCK) {
        if (g_debug_pad_trig & OP_PAD_L1) {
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
            *(u128_t *)turn = 0;
            if (g_debug_pad_held & OP_PAD_LEFT) {
                turn[1] = (int)((float)turn[1] - step * 32768.0f * 0.015625f);
            } else if (g_debug_pad_held & OP_PAD_RIGHT) {
                turn[1] = (int)((float)turn[1] + step * 32768.0f * 0.015625f);
            }
            if (rot != 0) {
                rot[1] += turn[1];
            }

            *(u128_t *)grow = 0;
            if (g_debug_pad_held & OP_PAD_UP) {
                grow[1] = (float)((double)grow[1] + (double)step * 0.0010000000000000002);
            } else if (g_debug_pad_held & OP_PAD_DOWN) {
                grow[1] = (float)((double)grow[1] - (double)step * 0.0010000000000000002);
            }
            if (scale != 0) {
                scale[0] += grow[1];
                scale[1] += grow[1];
                scale[2] += grow[1];
            }
        } else {
            *(u128_t *)move = 0;
            if (g_debug_pad_held & OP_PAD_LEFT) {
                move[0] -= step;
            } else if (g_debug_pad_held & OP_PAD_RIGHT) {
                move[0] += step;
            }
            if (g_debug_pad_held & OP_PAD_CIRCLE) {
                if (g_debug_pad_held & OP_PAD_UP) {
                    move[1] -= step;
                } else if (g_debug_pad_held & OP_PAD_DOWN) {
                    move[1] += step;
                }
            } else {
                if (g_debug_pad_held & OP_PAD_UP) {
                    move[2] += step;
                } else if (g_debug_pad_held & OP_PAD_DOWN) {
                    move[2] -= step;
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
}
