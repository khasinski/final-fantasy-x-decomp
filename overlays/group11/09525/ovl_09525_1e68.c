#include "common.h"

#include "ovl_resident.h"
extern u32 *D_01B06320;
extern u32 *D_01B06324;
extern u32 *D_01B06328;
extern char D_01B04600[];
extern char D_01B04620[];
extern char D_01B04628[];

void oef2_cue_tex_and_sound_100(void *res)
{
    op_oef2_set2(res);
    op_oef2_tex_clut_cue_multi(res, 0, 1000, 0x100);
    op_oef2_sound_cue_multi(res, 0, 1000, 0x100);
}

void debug_mem_snapshot_save(u32 *a0, u32 *a1, u32 *a2)
{
    int cond;

    D_01B06320 = a0;
    D_01B06324 = a1;
    D_01B06328 = a2;
    func_002EF240(D_01B04600, a0, a1, a2);
    cond = (a0 < a1);
    if (cond) {
        do {
            *a2++ = *a0++;
        } while (a0 < a1);
    }
}

void debug_mem_snapshot_diff(int a0)
{
    u32 *p = D_01B06320;
    u32 *end = D_01B06324;
    u32 *q = D_01B06328;

    while (p < end) {
        if (*q != *p) {
            if (a0 != 0) {
                func_002EF240(D_01B04620);
            }
            func_002EF240(D_01B04628, p, *q, *p);
        }
        p++;
        q++;
    }
}
