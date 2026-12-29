#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/debug/debug_pad.h"
#include "debug_input.h"
#include "shared/battle/resident_globals.h"
typedef unsigned int u128 __attribute__((mode(TI)));

extern u16 g_debug_pad_prev_up;
extern char g_msg_world_move[];
extern char g_msg_view_move[];
extern char g_msg_lock_move[];
extern char g_msg_pos[];
extern char g_msg_ang[];
extern char g_msg_scl[];

extern int TkGetControlerHist(s32, s32, s32);

void effect_debug_pad_transform_ctrl(float *pos, s32 *rot, float *scale) {
    float move[4];
    s32 turn[4];
    float grow[4];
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

#ifdef FFX_EFFECT_EARLY
#define MOVE_STEP 0.1f
#else
#define MOVE_STEP 10.0f
#endif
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
            *(u128 *)turn = 0;
            if (g_debug_pad_held & OP_PAD_LEFT) {
                turn[1] = (s32)((float)turn[1] - (speed * 32768.0f) * 0.015625f);
            } else if (g_debug_pad_held & OP_PAD_RIGHT) {
                turn[1] = (s32)((float)turn[1] + (speed * 32768.0f) * 0.015625f);
            }
            if (rot != 0) {
                rot[0] += turn[1];
            }

            *(u128 *)grow = 0;
            if (g_debug_pad_held & OP_PAD_UP) {
                grow[1] -= speed * 0.001f;
            } else if (g_debug_pad_held & OP_PAD_DOWN) {
                grow[1] += speed * 0.001f;
            }
            if (scale != 0) {
                scale[0] += grow[1];
                scale[1] += grow[1];
                scale[2] += grow[1];
            }
        } else {
            *(u128 *)move = 0;
            if (g_debug_pad_held & OP_PAD_LEFT) {
                move[0] -= speed * MOVE_STEP;
            } else if (g_debug_pad_held & OP_PAD_RIGHT) {
                move[0] += speed * MOVE_STEP;
            }
            if (g_debug_pad_held & OP_PAD_CIRCLE) {
                if (g_debug_pad_held & OP_PAD_UP) {
                    move[1] -= speed * MOVE_STEP;
                } else if (g_debug_pad_held & OP_PAD_DOWN) {
                    move[1] += speed * MOVE_STEP;
                }
            } else {
                if (g_debug_pad_held & OP_PAD_UP) {
                    move[2] += speed * MOVE_STEP;
                } else if (g_debug_pad_held & OP_PAD_DOWN) {
                    move[2] -= speed * MOVE_STEP;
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
