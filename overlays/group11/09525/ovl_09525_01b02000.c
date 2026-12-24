#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
#include "ovl_globals.h"
typedef unsigned int u128 __attribute__((mode(TI)));

extern u16 g_debug_pad_prev_up;
extern char g_msg_world_move[];
extern char g_msg_view_move[];
extern char g_msg_lock_move[];
extern char g_msg_pos[];
extern char g_msg_ang[];
extern char g_msg_scl[];

extern int TkGetControlerHist(s32, s32, s32);

void effect_debug_pad_transform_ctrl(float *pos, s32 *ang, float *scl) {
    float d00[4];
    s32 d10[4];
    float d20[4];
    float mat[16];
    float speed;

    speed = 1.0f;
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
        if (ang != 0) {
            printf(g_msg_ang, ang[0], ang[1], ang[2], ang[3]);
        }
        if (scl != 0) {
            printf(g_msg_scl, scl[0], scl[1], scl[2], scl[3]);
        }
    }

    if (g_debug_pad_held & 8) {
        speed *= 10.0f;
    }

    if (g_debug_move_mode < 2) {
        if (g_debug_pad_trig & 4) {
            if (pos != 0) {
                pos[0] = pos[1] = pos[2] = 0.0f;
            }
            if (ang != 0) {
                ang[2] = 0;
                ang[1] = 0;
                ang[0] = 0;
            }
        }

        if (ang != 0 && (g_debug_pad_held & 0x80)) {
            *(u128 *)d10 = 0;
            if (g_debug_pad_held & 0x8000) {
                d10[1] = (s32)((float)d10[1] - (speed * 32768.0f) * 0.015625f);
            } else if (g_debug_pad_held & 0x2000) {
                d10[1] = (s32)((float)d10[1] + (speed * 32768.0f) * 0.015625f);
            }
            if (ang != 0) {
                ang[0] += d10[1];
            }

            *(u128 *)d20 = 0;
            if (g_debug_pad_held & 0x1000) {
                d20[1] -= speed * 0.001f;
            } else if (g_debug_pad_held & 0x4000) {
                d20[1] += speed * 0.001f;
            }
            if (scl != 0) {
                scl[0] += d20[1];
                scl[1] += d20[1];
                scl[2] += d20[1];
            }
        } else {
            *(u128 *)d00 = 0;
            if (g_debug_pad_held & 0x8000) {
                d00[0] -= speed * 10.0f;
            } else if (g_debug_pad_held & 0x2000) {
                d00[0] += speed * 10.0f;
            }
            if (g_debug_pad_held & 0x20) {
                if (g_debug_pad_held & 0x1000) {
                    d00[1] -= speed * 10.0f;
                } else if (g_debug_pad_held & 0x4000) {
                    d00[1] += speed * 10.0f;
                }
            } else {
                if (g_debug_pad_held & 0x1000) {
                    d00[2] += speed * 10.0f;
                } else if (g_debug_pad_held & 0x4000) {
                    d00[2] -= speed * 10.0f;
                }
            }
            if (d00[0] != 0.0f || d00[1] != 0.0f || d00[2] != 0.0f) {
                if (g_debug_move_mode != 0) {
                    *(s32 *)&d00[3] = 0;
                    sceVu0InversMatrix(mat, g_pppCameraMatrix);
                    sceVu0ApplyMatrix(d00, mat, d00);
                }
                if (pos != 0) {
                    pos[0] += d00[0];
                    pos[1] += d00[1];
                    pos[2] += d00[2];
                }
            }
        }
    }

    g_debug_pad_prev_up = ~g_debug_pad_held;
}
