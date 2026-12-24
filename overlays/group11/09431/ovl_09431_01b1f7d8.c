/* Draw the ribbon of a laser beam along the points of its emitter: a cross-section of three vertices per point (9431:0x01B1F7D8).
 * The same method as overlays/draw_gap_trail.inc.c. There the samples carry how far the trail has faded out, and faded parts are
 * left out; here w is the opacity of the point, it scales the width and the alpha of the center, and nothing is left out. */
#include "vu0.h"
#include "../../trail_effect.h"
#include "../../trail_sections.h"
#include "total_annihilation.h"

extern u8 g_laser_ribbon_omd[];
extern void *g_ego_packet_ptr, *g_SgPacketPtr;
extern Matrix g_root_world_mtx, g_ego_world_screen_mtx, g_ego_camera_mtx;
extern void EgoRing_get_spans(PointSpans *);
extern void *op1_md_draw(TrailHeader *, TrailDraw *);

/* Center of the cross-section at `point`, a little above the ground. */
static inline void section_center(Vec *center, const Vec *point)
{
    center->x = point->x;
    center->z = point->z;
    center->w = point->w;
    center->y = point->y - 0.2f;
}

/* The two outer points: from the center to either side. */
static inline void section_left_edge(Vec *edge, const Vec *center, const Vec *side, const Vec *point)
{
    edge->y = center->y;
    edge->x = center->x + side->x * 2.0f * point->w;
    edge->z = center->z + side->z * 2.0f * point->w;
}

/* y is still that of the left edge. */
static inline void section_right_edge(Vec *edge, const Vec *center, const Vec *side, const Vec *point)
{
    edge->x = center->x - side->x * 2.0f * point->w;
    edge->z = center->z - side->z * 2.0f * point->w;
}

/* The steps for one point. They work on the locals of the function below; gcc 2.9 does not inline a function that ends in a call. */

/* Read the point at the cursor into `next` and find the direction across the ribbon at `prev`. */
#define READ_NEXT_POINT() \
    sceVu0CopyVector(&next, cursor); \
    section_side(&side, &delta, &next, &prev)
/* Write the three vertices of the cross-section at `prev`. */
#define PUT_CROSS_SECTION() \
    section_center(&center, &prev); \
    sceVu0CopyVector(vertices, &center); \
    section_left_edge(&edge, &center, &side, &prev); \
    sceVu0CopyVector(vertices + 1, &edge); \
    section_right_edge(&edge, &center, &side, &prev); \
    sceVu0CopyVector(vertices + 2, &edge)
/* Connect the cross-section at `prev` with the one before it. */
#define PUT_FACES() \
    centerColor = beam->center | (u32)(int)(beam->opacity * 100.0f * prev.w) << 24; \
    connect_sections(faces, vertex, centerColor, edgeColor); \
    group->pc += 2; \
    faces++

/* Called with the EgoLzr as its data. */
void trail_draw_three_vertex_ribbon(void *data, int unused)
{
    Vec prev, next, delta, side, center, edge, older;
    PointSpans spans;
    Matrix world, view;
    Matrix override; /* DEBT(PADDING): not used here; draw_gap_trail builds its projected matrix in it, and retail keeps the space */
    int counts[2];
    TrailDraw draw;
    Vec *cursor, *firstVertex;
    EgoLzr *beam = data;
    u32 centerColor, edgeColor;
    TrailPrim *group;
    PointRing *ring = &beam->emitter->ring;
    TrailHeader *h;
    Vec *vertices;
    int span;
    int left;
    int vertexCount;
    TrailPrim *end;
    int vertex;
    QuadPair *faces;

    if (ring->count < 2)
        return;
    spans.ring = ring;
    EgoRing_get_spans(&spans);
    sceVu0MulMatrix(world, g_ego_world_screen_mtx, g_root_world_mtx);
    sceVu0MulMatrix(view, g_ego_camera_mtx, g_root_world_mtx);

    /* The model: the header, the vertices, then one group of quads. */
    h = (TrailHeader *)g_laser_ribbon_omd;
    vertices = (Vec *)(((uptr)(h + 1) + 15) & ~(uptr)15);
    vertexCount = ring->count * 3;
    h->vc = vertexCount;
    firstVertex = vertices;
    group = (TrailPrim *)(vertices + (s16)vertexCount);
    h->flag = 0;
    h->pa = (u8 *)group - (u8 *)h;
    h->va = (u8 *)vertices - (u8 *)h;
    h->na = 0;
    h->pc = 1;
    h->nc = 0;
    h->blend.b.alpha = 0x44;
    h->blend.b.alphafix = 0;
    h->vna = 0;
    faces = (QuadPair *)(group + 1);
    group->flag = 0;
    group->ptype = 4;
    group->pc = 0;
    group->tex0 = 0;

    edge.w = 1.0f;
    edgeColor = beam->edge;
    counts[0] = spans.count[0] - 1;
    counts[1] = spans.count[1];
    cursor = (Vec *)spans.points[0];
    OVL_COPY_VEC_VF31_M(&prev, cursor);
    *(u_long128 *)&delta = 0;
    cursor++;
    vertex = 0;
    span = 0;

    /* The ring gives the points in two spans. The first cross-section has none before it to connect to. */
    for (;;) {
        left = counts[span];
        if (left > 0) {
            READ_NEXT_POINT();
            /* DEBT(REG): a second use of delta's address in this section. With only one, the loop pass puts the shared register
             * of the address straight into the block above, and the loop does not keep the address in s1 as retail does. */
            __asm__("" : : "r"(&delta));
            PUT_CROSS_SECTION();
            goto advance; /* DEBT(GOTO): the first point enters the loop behind the faces, as in draw_gap_trail */
        }
        cursor = (Vec *)spans.points[1];
    }
    do {
        for (; left > 0; left--) {
            READ_NEXT_POINT();
            PUT_FACES();
            PUT_CROSS_SECTION();
advance:
            sceVu0CopyVector(&older, &prev);
            cursor++;
            sceVu0CopyVector(&prev, &next);
            vertices += 3;
            vertex += 3;
        }
        span++;
        if (span < 2) {
            cursor = (Vec *)spans.points[1];
            left = counts[span];
        }
    } while (span < 2);
    READ_NEXT_POINT();
    PUT_FACES();
    PUT_CROSS_SECTION();
    end = (TrailPrim *)faces;
    end->ptype = -1; /* end of the groups */

    draw.flags = 0x404;
    draw.material = 0x44;
    draw.vertices = firstVertex;
    draw.context = g_SgPacketPtr;
    draw.color = 0x80808080;
    draw.zero1C = 0;
    draw.normals = 0;
    draw.zeroC = 0;
    draw.offset = 0;
    draw.zero40 = 0;
    draw.projection[0] = &world;
    draw.override = 0;
    draw.projection[1] = &world;
    draw.projection[2] = &world;
    draw.light = &view;
    draw.projection[3] = &world;
    draw.packet = g_ego_packet_ptr;
    g_ego_packet_ptr = op1_md_draw(h, &draw);
}
