/* Draw a gap-aware trail as a three-vertex cross-section per sample (9194:0x01B08A78, 9647:0x01B08368). */
#include "vu0.h"
#include "ffx/yi_image.h"
#include "trail_effect.h"
#include "vu0_overlay.h"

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
extern u8 GAP_TRAIL_HEADER[];
extern void *g_ego_packet_ptr;
extern Matrix g_ego_camera_mtx, g_ego_world_screen_mtx, g_ego_screen_mtx;
extern void QUERY_TRAIL(TrailQuery *);
extern void *op1_md_draw(OmdH *, TrailDraw *);

/* Half-width direction perpendicular to the XZ tangent from prev to next. */
static inline void section_side(Vec *side, Vec *delta, const Vec *next, const Vec *prev)
{
    u32 half;
    OVL_TRAIL_SIDE(side, delta, prev, next, half);
}

/* Center of the cross-section at `sample`, a little above the ground. */
static inline void section_center(Vec *center, const Vec *sample)
{
    center->x = sample->x;
    center->z = sample->z;
    center->w = sample->w;
    center->y = sample->y - 0.1f;
}

/* The two outer points: from the center to either side. w of a sample is 0 for the full width and 1 where the trail has faded out. */
static inline void section_left_edge(Vec *edge, const Vec *center, const Vec *side, const Vec *sample)
{
    edge->x = center->x;
    edge->z = center->z;
    edge->y = center->y;
    edge->x += side->x * 4.0f * (1.0f - sample->w);
    edge->z += side->z * 4.0f * (1.0f - sample->w);
}

/* y is still that of the left edge. */
static inline void section_right_edge(Vec *edge, const Vec *center, const Vec *side, const Vec *sample)
{
    edge->x = center->x;
    edge->z = center->z;
    edge->x -= side->x * 4.0f * (1.0f - sample->w);
    edge->z -= side->z * 4.0f * (1.0f - sample->w);
}

/* Two quads between the cross-section at `vertex` and the one before it (vertex - 3): center to left, center to right. */
static inline void connect_sections(QuadPair *faces, int vertex, u32 centerColor, u32 edgeColor)
{
    faces->index[0] = vertex - 3;
    faces->index[1] = vertex - 2;
    faces->index[2] = vertex;
    faces->index[3] = vertex + 1;
    faces->secondIndex[0] = vertex - 3;
    faces->secondIndex[1] = vertex - 1;
    faces->secondIndex[2] = vertex;
    faces->secondIndex[3] = vertex + 2;
    faces->colors[0] = faces->colors[2] = faces->secondColors[0] = faces->secondColors[2] = centerColor;
    faces->colors[1] = faces->colors[3] = faces->secondColors[1] = faces->secondColors[3] = edgeColor;
}

/* The steps for one sample. They work on the locals of the function below; gcc 2.9 does not inline a function that ends in a call. */

/* Read the sample at the cursor into `next` and find the direction across the trail at `prev`. */
#define READ_NEXT_SAMPLE() \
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
/* Connect the cross-sections of `older` and `prev`, except where the trail has faded out. */
#define PUT_FACES() \
    if (older.w <= 0.98f && prev.w <= 0.98f) { \
        connect_sections(faces, vertex, centerColor, edgeColor); \
        group->pc += 2; \
        faces++; \
    }

/* Callback with the TrailEffect as its data. */
void DRAW_GAP_TRAIL(void *data, int unused)
{
    Vec tip, prev, next, delta, side, center, edge, older;
    TrailQuery q;
    Matrix world, view, override;
    int counts[2];
    TrailDraw draw;
    Vec *cursor, *firstVertex;
    TrailEffect *e = data;
    u32 centerColor, edgeColor;
    TrailPrim *group;
    TrailRing *trail = &e->trail->ring;
    OmdH *h;
    Vec *vertices;
    int span;
    int left;
    QuadPair *faces;
    int vertex;

    if (trail->count < 2)
        return;
    q.ring = trail;
    QUERY_TRAIL(&q);
    sceVu0CopyVector(&tip, e->tip->world[3]);
    sceVu0MulMatrix(world, g_ego_world_screen_mtx, trailWorldMatrix(e));
    sceVu0MulMatrix(view, g_ego_camera_mtx, trailWorldMatrix(e));

    /* The model: the header, the vertices, then one group of quads. */
    h = (OmdH *)GAP_TRAIL_HEADER;
    vertices = (Vec *)(((uptr)&h->prim + 15) & ~(uptr)15);
    h->vc = trail->count * 3;
    firstVertex = vertices;
    group = (TrailPrim *)(vertices + h->vc);
    h->flag = 0;
    h->pa = (u8 *)group - (u8 *)h;
    h->va = (u8 *)vertices - (u8 *)h;
    h->na = 0;
    h->pc = 1;
    h->nc = 0;
    h->blend.bytes.alpha = 0x44;
    h->blend.bytes.alphafix = 0;
    h->vna = 0;
    faces = (QuadPair *)(group + 1);
    group->flag = 0;
    group->ptype = 4;
    group->pc = 0;
    group->tex0 = 0;

    edge.w = 1.0f;
    edgeColor = e->edge;
    centerColor = e->center | (u32)(int)(e->gapOpacity * 100.0f) << 24;
    counts[1] = q.count[1];
    counts[0] = q.count[0] - 1;
    cursor = (Vec *)q.points[0];
    OVL_COPY_VEC_VF31_M(&prev, cursor);
    *(u_long128 *)&delta = 0;
    cursor++;
    vertex = 0;
    span = 0;

    /* The ring gives the samples in two spans. The first cross-section has none before it to connect to. */
    for (;;) {
        left = counts[span];
        if (left > 0) {
            READ_NEXT_SAMPLE();
            PUT_CROSS_SECTION();
            goto advance; /* DEBT(GOTO): the first sample enters the loop behind the faces; retail has this section once in front of the loop and one shared step behind it. 19 loops with a test or with the step written twice differ in 270 instructions or more */
        }
        cursor = (Vec *)q.points[1];
    }
    do {
        for (; left > 0; left--) {
            READ_NEXT_SAMPLE();
            PUT_FACES()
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
            cursor = (Vec *)q.points[1];
            left = counts[span];
        }
    } while (span < 2);
    READ_NEXT_SAMPLE();
    PUT_FACES()
    PUT_CROSS_SECTION();
    ((TrailPrim *)faces)->ptype = -1; /* end of the groups */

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
    if (e->projected) {
        sceVu0CopyMatrix(override, view);
        override[3].z -= 10.0f;
        sceVu0MulMatrix(override, g_ego_screen_mtx, override);
        draw.override = &override;
    } else {
        draw.override = 0;
    }
    draw.projection[1] = &world;
    draw.projection[2] = &world;
    draw.light = &view;
    draw.projection[3] = &world;
    draw.packet = g_ego_packet_ptr;
    g_ego_packet_ptr = op1_md_draw(h, &draw);
}

#undef READ_NEXT_SAMPLE
#undef PUT_CROSS_SECTION
#undef PUT_FACES
