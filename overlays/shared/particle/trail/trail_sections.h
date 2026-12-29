#ifndef FFX_TRAIL_SECTIONS_H
#define FFX_TRAIL_SECTIONS_H

/* Trails as a model with a cross-section of three vertices per sample (center, left, right):
 * gap_trail_draw.inc.c and trail_draw_three_vertex_ribbon of 09431. */
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec;
typedef Vec Matrix[4];
/* Each connected pair of samples emits two adjacent quads sharing the center edge. */
typedef struct {
    u32 colors[4];
    u16 index[4];
    u32 secondColors[4];
    u16 secondIndex[4];
} QuadPair;

/* Half-width direction perpendicular to the XZ tangent from prev to next. */
static inline void section_side(Vec *side, Vec *delta, const Vec *next, const Vec *prev)
{
    u32 half;
    OVL_TRAIL_SIDE(side, delta, prev, next, half);
}

/* Two quads between the cross-section at `vertex` and the one before it (vertex - 3): center to left, center to right. */
static inline void connect_sections(QuadPair *faces, int vertex, u32 centerColor, u32 edgeColor)
{
    faces->colors[0] = faces->colors[2] = faces->secondColors[0] = faces->secondColors[2] = centerColor;
    faces->colors[1] = faces->colors[3] = faces->secondColors[1] = faces->secondColors[3] = edgeColor;
    faces->index[0] = vertex - 3;
    faces->index[1] = vertex - 2;
    faces->index[2] = vertex;
    faces->index[3] = vertex + 1;
    faces->secondIndex[0] = vertex - 3;
    faces->secondIndex[1] = vertex - 1;
    faces->secondIndex[2] = vertex;
    faces->secondIndex[3] = vertex + 2;
}

/* Fills the draw request of a trail from the locals of the drawing function. With `projected` the model gets a view matrix of its
 * own, 10 units nearer to the camera; the trail function keeps it in `override` until the model is drawn. */
#define FILL_TRAIL_DRAW(projected)                             \
    draw.flags = 0x404;                                        \
    draw.material = 0x44;                                      \
    draw.vertices = firstVertex;                               \
    draw.context = g_SgPacketPtr;                              \
    draw.color = 0x80808080;                                   \
    draw.zero1C = 0;                                           \
    draw.normals = 0;                                          \
    draw.zeroC = 0;                                            \
    draw.offset = 0;                                           \
    draw.zero40 = 0;                                           \
    draw.projection[0] = &world;                               \
    if (projected) {                                           \
        sceVu0CopyMatrix(override, view);                      \
        override[3].z -= 10.0f;                                \
        sceVu0MulMatrix(override, g_ego_screen_mtx, override); \
        draw.override = &override;                             \
    } else {                                                   \
        draw.override = 0;                                     \
    }                                                          \
    draw.projection[1] = &world;                               \
    draw.projection[2] = &world;                               \
    draw.light = &view;                                        \
    draw.projection[3] = &world;                               \
    draw.packet = g_ego_packet_ptr

#endif
