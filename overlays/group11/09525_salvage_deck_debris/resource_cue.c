#include "common.h"

#include "shared/battle/resident_api.h"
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

void debug_mem_snapshot_save(u32 *src, u32 *end, u32 *dst)
{
    int cond;

    g_mem_snapshot_top = src;
    g_mem_snapshot_end = end;
    g_mem_snapshot_wk = dst;
    printf(g_msg_top_end_wk, src, end, dst);
    cond = (src < end);
    if (cond) {
        do {
            *dst++ = *src++;
        } while (src < end);
    }
}

void debug_mem_snapshot_diff(int printHeader)
{
    u32 *p = g_mem_snapshot_top;
    u32 *end = g_mem_snapshot_end;
    u32 *q = g_mem_snapshot_wk;

    while (p < end) {
        if (*q != *p) {
            if (printHeader != 0) {
                printf(g_msg_str);
            }
            printf(g_msg_find_error_mem, p, *q, *p);
        }
        p++;
        q++;
    }
}
