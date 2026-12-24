#include "common.h"

#include "ovl_resident.h"
extern u32 *g_mem_snapshot_top;
extern u32 *g_mem_snapshot_end;
extern u32 *g_mem_snapshot_wk;
extern char g_msg_top_end_wk[];
extern char g_msg_str[];
extern char g_msg_find_error_mem[];

void oef2_cue_tex_and_sound_100(void *res)
{
    op_oef2_set2(res);
    op_oef2_tex_clut_cue_multi(res, 0, 1000, 0x100);
    op_oef2_sound_cue_multi(res, 0, 1000, 0x100);
}

void debug_mem_snapshot_save(u32 *a0, u32 *a1, u32 *a2)
{
    int cond;

    g_mem_snapshot_top = a0;
    g_mem_snapshot_end = a1;
    g_mem_snapshot_wk = a2;
    printf(g_msg_top_end_wk, a0, a1, a2);
    cond = (a0 < a1);
    if (cond) {
        do {
            *a2++ = *a0++;
        } while (a0 < a1);
    }
}

void debug_mem_snapshot_diff(int a0)
{
    u32 *p = g_mem_snapshot_top;
    u32 *end = g_mem_snapshot_end;
    u32 *q = g_mem_snapshot_wk;

    while (p < end) {
        if (*q != *p) {
            if (a0 != 0) {
                printf(g_msg_str);
            }
            printf(g_msg_find_error_mem, p, *q, *p);
        }
        p++;
        q++;
    }
}
