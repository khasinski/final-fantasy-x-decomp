/* Build a shaded, three-vertex cross-section along each trail sample. */
#include "vu0.h"
#include "ffx/t2.h"
#include "../../trail_ring.h"

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec;
typedef Vec Matrix[4];
typedef struct {
    u8 pad00[0x3e0];
    TrailRing *source;
    u32 pad3e4;
    float opacity;
    u8 pad3ec[8];
    u32 center, edge;
} TrailEffect;
typedef struct {
    u32 colors[4];
    u16 index[4];
} Quad;
typedef struct {
    u32 flags, context;
    u8 material;
    u8 reserved9[3];
    u32 zeroC;
    unsigned long offset;
    u32 color, zero1C;
    Matrix *projection[4], *light;
    void *packet;
    Vec *vertices;
    void *normals;
    u32 zero40;
    Matrix *override;
} Draw;
extern u8 D_01B2E100[];
extern void *D_01B00048;
extern Matrix D_01B00980, D_01B00AB0, D_01B00A30;
extern void func_01B1F758(TrailQuery *);
extern void *op1_md_draw(OmdH *, Draw *);

/* Offset the centerline down by 0.2 and offset its two edges perpendicular
 * to the forward tangent in XZ, scaled by the sample's W component. */
static inline void section(Vec *dst, const Vec *p, const Vec *next)
{
    Vec delta, side, center, edge;
    VU0_LQC2(31, 0, next);
    VU0_LQC2(30, 0, p);
    VU0_OP("vsub.xyzw $vf29,$vf31,$vf30");
    VU0_OP("vmul.xz $vf31,$vf29,$vf29");
    VU0_OP("vaddz.x $vf30,$vf31,$vf31z");
    VU0_OP("vsqrt Q,$vf30x");
    VU0_OP("vwaitq");
    VU0_OP("vaddq.y $vf30,$vf0,Q");
    VU0_OP("vdiv Q,$vf0w,$vf30y");
    VU0_QMTC2(31, 0x3f000000);
    VU0_OP("vsubw.z $vf31,$vf0,$vf0w");
    VU0_OP("vwaitq");
    VU0_OP("vmulq.xz $vf30,$vf29,Q");
    VU0_SQC2(30, 0, &delta);
    VU0_LQC2(29, 0, &delta);
    VU0_OP("vadd.xz $vf30,$vf30,$vf29");
    VU0_OP("vmulx.xz $vf30,$vf29,$vf31x");
    VU0_OP("vaddz.x $vf31,$vf0,$vf30z");
    VU0_OP("vmulx.z $vf31,$vf31,$vf30x");
    VU0_SQC2(31, 0, &side);
    center.x = p->x;
    center.y = p->y - 0.2f;
    center.z = p->z;
    center.w = p->w;
    func_002DD0B0(dst, &center);
    edge.y = center.y;
    edge.w = 1.f;
    edge.x = center.x + (side.x + side.x) * p->w;
    edge.z = center.z + (side.z + side.z) * p->w;
    func_002DD0B0(dst + 1, &edge);
    edge.x = center.x - (side.x + side.x) * p->w;
    edge.z = center.z - (side.z + side.z) * p->w;
    func_002DD0B0(dst + 2, &edge);
}
static inline void segment(Quad *q, int first, u32 center, u32 edge)
{
    int i;
    for (i = 0; i < 2; i++) {
        q[i].colors[0] = q[i].colors[2] = center;
        q[i].colors[1] = q[i].colors[3] = edge;
        q[i].index[0] = first;
        q[i].index[1] = first + 1 + i;
        q[i].index[2] = first + 3;
        q[i].index[3] = first + 4 + i;
    }
}
void func_01B1F7D8(TrailEffect *e, int unused)
{
    TrailQuery query;
    Matrix projection, light;
    OmdH *h = (OmdH *)D_01B2E100;
    Vec *verts, prev, next;
    OmdPrimH *group;
    Quad *faces;
    Draw draw;
    int span, left, vertexIndex;
    u32 edgeColor;
    Vec *cursor, *output;
    TrailRing *source = e->source;
    if (source->count < 2)
        return;
    query.ring = source;
    func_01B1F758(&query);
    func_002DCE38(projection, D_01B00AB0, D_01B00980);
    func_002DCE38(light, D_01B00A30, D_01B00980);
    verts = (Vec *)(((u32)h + offsetof(OmdH, prim) + 15) & ~15u);
    h->flag = 0;
    h->va = (u32)verts - (u32)h;
    h->pc = 1;
    h->vc = source->count * 3;
    h->nc = 0;
    h->alpha = 0x44;
    h->alphafix = 0;
    h->na = h->vna = 0;
    group = (OmdPrimH *)(verts + h->vc);
    h->pa = (u32)group - (u32)h;
    group->flag = 0;
    group->ptype = 4;
    group->pc = 0;
    group->tex0[0] = group->tex0[1] = 0;
    faces = (Quad *)(group + 1);
    edgeColor = e->edge;
    prev = *(Vec *)query.points[0];
    /* 1F340 appends four samples to the 64-slot ring created by 1D528.
     * Its nonempty first spans therefore have at least four samples. For
     * other producers retail retries the same first-span count at 1B1FA00. */
    if (query.count[0] <= 1)
        for (;;) {
            /* Retail never advances this span. */
        }
    cursor = (Vec *)query.points[0] + 1;
    func_002DD0B0(&next, cursor++);
    section(verts, &prev, &next);
    func_002DD0B0(&prev, &next);
    output = verts + 3;
    vertexIndex = 3;
    for (span = 0; span < 2; span++) {
        if (span == 1)
            cursor = (Vec *)query.points[1];
        for (left = query.count[span] - (span == 0 ? 2 : 0); left > 0; left--, cursor++, vertexIndex += 3, output += 3) {
            u32 color;
            func_002DD0B0(&next, cursor);
            section(output, &prev, &next);
            color = e->center | ((u32)(s32)((e->opacity * 100.f) * prev.w) << 24);
            segment(faces, vertexIndex - 3, color, edgeColor);
            faces += 2;
            group->pc += 2;
            func_002DD0B0(&prev, &next);
        }
    }
    /* 1F758 supplies a physical lookahead address even for an empty second
     * span. At 64 samples with head zero this is owner+0x440, the first
     * quadword of the scale node immediately following the ring. Use the
     * returned storage address: wrapping to the first point changes the edge. */
    func_002DD0B0(&next, cursor);
    section(output, &prev, &next);
    segment(faces, vertexIndex - 3, e->center | ((u32)(s32)((e->opacity * 100.f) * prev.w) << 24), edgeColor);
    group->pc += 2;
    ((OmdPrimH *)(faces + 2))->ptype = -1;
    draw.flags = 0x404;
    draw.context = D_00303550;
    draw.material = 0x44;
    draw.zeroC = 0;
    draw.offset = 0;
    draw.color = 0x80808080;
    draw.zero1C = 0;
    draw.projection[0] = draw.projection[1] = draw.projection[2] = draw.projection[3] = &projection;
    draw.light = &light;
    draw.packet = D_01B00048;
    draw.vertices = verts;
    draw.normals = 0;
    draw.zero40 = 0;
    draw.override = 0;
    D_01B00048 = op1_md_draw(h, &draw);
}
