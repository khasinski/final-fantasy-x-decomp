#include "triangle_selection.h"

extern void *Sg_PacketGetPtr(void);
extern void kozuka_capture_target_mdc(void);

s32 kozuka_find_hit_triangles(Hit *out, Matrix transform, float *reference) {
    float low[4];
    float high[4];
    MdcHdr *model;
    Vec *projected;
    s32 tri_count;

    kozuka_capture_target_mdc();
    model = g_target_mdc;
    projected = Sg_PacketGetPtr();
    tri_count = kozuka_project_target_bounds(model, transform, projected, low, high);
    if (tri_count < 3) {
        return tri_count;
    }
    tri_count = kozuka_filter_hit_triangles(out, reference, low, high, projected, 10.0f, 1, 1, 1);
    if (tri_count >= 3) {
        return tri_count;
    }
    tri_count = kozuka_filter_hit_triangles(out, reference, low, high, projected, 10.0f, 0, 1, 1);
    if (tri_count >= 3) {
        return tri_count;
    }
    tri_count = kozuka_filter_hit_triangles(out, reference, low, high, projected, 10.0f, 0, 0, 1);
    if (tri_count >= 3) {
        return tri_count;
    }
    tri_count = kozuka_filter_hit_triangles(out, reference, low, high, projected, 1000.0f, 0, 0, 1);
    if (tri_count >= 3) {
        return tri_count;
    }
    return kozuka_filter_hit_triangles(out, reference, low, high, projected, 1000.0f, 0, 0, 0);
}
