#include "triangle_selection.h"
#include "shared/battle/resident_api.h"

extern void vu0_project_points_keep_w(float *matrix, float *src, float *dst, int n);

static __inline__ void extendBounds(float *low, float *high, float *v)
{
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
    Submesh *sub;
    float *local;
    Group *prim;
    Vec *verts;
    s32 points;
    s32 rem;
    s32 kind;
    Triangle *tri;
    s32 j;

    low[0] = 20000.0f;
    low[1] = 20000.0f;
    low[2] = 20000.0f;
    high[0] = -20000.0f;
    high[1] = -20000.0f;
    high[2] = -20000.0f;

    total = 0;
    {
        /* Declared here, behind the other variables: its number decides the order of the registers in the loop (gcse). */
        MdcModelEntry *entry = model->entries;

        for (i = 0; i < model->count; i++) {
            sub = meshPart(entry);
            prim = meshGroups(sub);
            verts = meshVertices(sub);

            local = entry->mat;
            sceVu0MulMatrix(mat, transform, local);
            vu0_project_points_keep_w(mat, *verts, *projected, sub->points);

            rem = sub->faces;
            total += rem;
            while (rem > 0) {
                tri = (Triangle *)(prim + 1);
                kind = prim->kind;
                if (kind == 0x10) {
                    for (j = 0; j < prim->count; j++, tri++) {
                        extendBounds(low, high, projected[tri->vertex[0]]);
                        extendBounds(low, high, projected[tri->vertex[1]]);
                        extendBounds(low, high, projected[tri->vertex[2]]);
                    }
                }
                rem -= prim->count;
                prim = (Group *)tri;
            }
            entry++;
            points = sub->points;
            projected += points;
        }
    }

    return total;
}
