#include "triangle_selection.h"
#include "ovl_resident.h"

extern void vu0_project_points_keep_w(float *matrix, float *src, float *dst, int n);

static __inline__ void extendBounds(float *low, float *high, Vec *projected, u16 index)
{
    /* DEBT(ORDER): Keep the scaled index on the left of the EE address addition. */
    float *v = (float *)(index * sizeof(Vec) + (uptr)projected);

    if (low[0] > v[0]) low[0] = v[0];
    if (low[1] > v[1]) low[1] = v[1];
    if (low[2] > v[2]) low[2] = v[2];
    if (high[0] < v[0]) high[0] = v[0];
    if (high[1] < v[1]) high[1] = v[1];
    if (high[2] < v[2]) high[2] = v[2];
}

s32 kozuka_project_target_bounds(MdcHdr *model, Matrix transform, Vec *projected, float *low, float *high) {
    float mat[16];
    s32 total;
    s32 i;
    MdcModelEntry *entry;

    low[0] = 20000.0f;
    low[1] = 20000.0f;
    low[2] = 20000.0f;
    high[0] = -20000.0f;
    high[1] = -20000.0f;
    high[2] = -20000.0f;

    total = 0;
    entry = model->entries;
    for (i = 0; i < model->count; i++) {
        Submesh *sub = meshPart(entry);
        Group *prim = meshGroups(sub);
        Vec *verts = meshVertices(sub);
        s32 rem;

        sceVu0MulMatrix(mat, transform, entry->mat);
        vu0_project_points_keep_w(mat, *verts, *projected, sub->points);

        rem = sub->faces;
        total += rem;
        while (rem > 0) {
            Triangle *tri = (Triangle *)(prim + 1);
            if (prim->kind == 0x10) {
                s32 n = prim->count;
                s32 j;
                for (j = 0; j < n; j++, tri++) {
                    extendBounds(low, high, projected, tri->vertex[0]);
                    extendBounds(low, high, projected, tri->vertex[1]);
                    extendBounds(low, high, projected, tri->vertex[2]);
                }
            }
            rem -= prim->count;
            prim = (Group *)tri;
        }
        {
            /* DEBT(REG): The loop carries the next entry in t0 and reloads the model count in t1. */
            register MdcModelEntry *next __asm__("$8") = entry + 1;
            s32 bytes;

            /* DEBT(ORDER): Advance the entry before computing the projected vertex span. */
            __asm__("" : "+r"(next));
            entry = next;
            bytes = sub->points * (s32)sizeof(Vec);
            /* DEBT(ORDER): Keep the projected buffer update in the loop branch delay slot. */
            __asm__("" : "+r"(bytes));
            projected = (Vec *)((u8 *)projected + bytes);
        }
    }

    return total;
}
