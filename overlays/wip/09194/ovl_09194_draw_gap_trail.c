/* WIP: draw a trail as a three-vertex cross-section per sample (9194:0x01B08A78, 9647:0x01B08368).
 * Samples whose w exceeds 0.98 mark gaps: no faces connect them. Sibling of 9431 draw_trail_strip.
 * LEV 303 (-O2 -G0), frame 720 matches. Control flow reproduced from the retail block graph: a spin
 * while counts[0] <= 0, a first-sample copy of the body placed between the face block and the vertex
 * writes of the main loop and joining its tail, out1/out2 recomputed at the loop head and on loop
 * exit, the span switch re-entering the body below the head. Retail rematerialises constants in
 * every block, so its loops are not optimised by loop.c (they are entered from outside, as the gotos
 * here do), yet the structured do/while loops are needed for loop-depth weighted register priorities.
 * Remaining: register allocation (retail: s0 faces, s1 vi, s2 cursor, s3 out0, s4 left, s5 &next,
 * s6/s7 colours, fp out1; verts, group, &prev spilled; a second verts copy in t1 for the first
 * sample) and scheduling. */
#include "vu0.h"
#include "ffx/t2.h"
#include "../../trail_ring.h"

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec;
typedef Vec Matrix[4];
typedef struct {
    u8 pad00[0x920];
    u8 *root;
    TrailRing *trail;
    u8 *tip;
    u8 pad92C[0xC];
    float opacity;
    u8 pad93C[0xC];
    u32 projected;
    u32 center, edge;
} TrailEffect;
typedef struct {
    s8 flag, ptype;
    s16 pc;
    u8 tno, timposx, res[2];
    unsigned long tex0;
} Prim;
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
    u8 reserved48[0x28]; /* the request block ends 0x70 bytes in: spills follow it at 0x1C0/0x1D0 */
} Draw;
extern u8 D_01B17B90[];
extern void *D_01B00048;
extern Matrix D_01B00980, D_01B00A00, D_01B009C0;
extern void func_01B0B508(TrailQuery *);
extern void *op1_md_draw(OmdH *, Draw *);

/* Half-width direction perpendicular to the XZ tangent from prev to next. */
static inline void section(Vec *delta, Vec *side, const Vec *next, const Vec *prev)
{
    VU0_LQC2(31, 0, next);
    VU0_LQC2(30, 0, prev);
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
    VU0_SQC2(30, 0, delta);
    VU0_LQC2(29, 0, delta);
    VU0_OP("vadd.xz $vf30,$vf30,$vf29");
    VU0_OP("vmulx.xz $vf30,$vf29,$vf31x");
    VU0_OP("vaddz.x $vf31,$vf0,$vf30z");
    VU0_OP("vmulx.z $vf31,$vf31,$vf30x");
    VU0_SQC2(31, 0, side);
}

void func_01B08A78(TrailEffect *e)
{
    Vec tip, prev, next, delta, side, center, edge, older;
    TrailQuery q;
    Matrix world, view, override;
    int counts[2];
    Draw draw;
    TrailRing *trail;
    OmdH *h;
    Vec *verts, *cursor, *out0, *out1, *out2;
    Prim *group;
    Quad *faces;
    u32 centerColor, edgeColor;
    int span, left, vi;

    trail = e->trail;
    if (trail->count < 2)
        return;
    q.ring = trail;
    func_01B0B508(&q);
    func_002DD0B0(&tip, e->tip + 0xD0);
    func_002DCE38(world, D_01B00A00, e->root + 0xA0);
    func_002DCE38(view, D_01B00980, e->root + 0xA0);
    h = (OmdH *)D_01B17B90;
    verts = (Vec *)(((u32)h + offsetof(OmdH, prim) + 15) & ~15u);
    h->vc = trail->count * 3;
    group = (Prim *)(verts + h->vc);
    h->flag = 0;
    h->pa = (u32)group - (u32)h;
    h->va = (u32)verts - (u32)h;
    h->na = 0;
    h->pc = 1;
    h->nc = 0;
    h->alpha = 0x44;
    h->alphafix = 0;
    h->vna = 0;
    group->flag = 0;
    group->ptype = 4;
    group->pc = 0;
    group->tex0 = 0;
    faces = (Quad *)(group + 1);
    centerColor = e->center | ((s32)(e->opacity * 100.0f) << 24);
    edgeColor = e->edge;
    edge.w = 1.0f;
    cursor = (Vec *)q.points[0];
    VU0_LQC2(31, 0, cursor);
    VU0_SQC2(31, 0, &prev);
    *(u_long128 *)&delta = 0;
    cursor++;
    out0 = verts + 3;
    out1 = verts + 1;
    out2 = verts + 2;
    vi = 3;
    counts[1] = q.count[1];
    left = counts[0] = q.count[0] - 1;
    span = 1;
spin:
    if (left <= 0) {
        cursor = (Vec *)q.points[1];
        goto spin;
    }
    goto first;
    do {
        do {
            out1 = out0 + 1;
            out2 = out0 + 2;
main:
    func_002DD0B0(&next, cursor);
    section(&delta, &side, &next, &prev);
    if (older.w <= 0.98f && prev.w <= 0.98f) {
        faces[0].colors[0] = faces[0].colors[2] = centerColor;
        faces[0].colors[1] = faces[0].colors[3] = edgeColor;
        faces[0].index[0] = vi - 3;
        faces[0].index[1] = vi - 2;
        faces[0].index[2] = vi;
        faces[0].index[3] = vi + 1;
        faces[1].colors[0] = faces[1].colors[2] = centerColor;
        faces[1].colors[1] = faces[1].colors[3] = edgeColor;
        faces[1].index[0] = vi - 3;
        faces[1].index[1] = vi - 1;
        faces[1].index[2] = vi;
        faces[1].index[3] = vi + 2;
        group->pc += 2;
        faces += 2;
    }
            goto bottom;
first:
    func_002DD0B0(&next, cursor);
    section(&delta, &side, &next, &prev);
    center.x = prev.x;
    center.y = prev.y - 0.1f;
    center.z = prev.z;
    center.w = prev.w;
    func_002DD0B0(verts, &center);
    edge.y = center.y;
    edge.x = center.x + side.x * 4.0f * (1.0f - prev.w);
    edge.z = center.z + side.z * 4.0f * (1.0f - prev.w);
    func_002DD0B0(out1, &edge);
    edge.x = center.x - side.x * 4.0f * (1.0f - prev.w);
    edge.z = center.z - side.z * 4.0f * (1.0f - prev.w);
    func_002DD0B0(out2, &edge);
            goto tail;
bottom:
    center.x = prev.x;
    center.y = prev.y - 0.1f;
    center.z = prev.z;
    center.w = prev.w;
    func_002DD0B0(out0, &center);
    edge.y = center.y;
    edge.x = center.x + side.x * 4.0f * (1.0f - prev.w);
    edge.z = center.z + side.z * 4.0f * (1.0f - prev.w);
    func_002DD0B0(out1, &edge);
    edge.x = center.x - side.x * 4.0f * (1.0f - prev.w);
    edge.z = center.z - side.z * 4.0f * (1.0f - prev.w);
    func_002DD0B0(out2, &edge);
            out0 += 3;
            vi += 3;
tail:
            func_002DD0B0(&older, &prev);
            cursor++;
            left--;
            func_002DD0B0(&prev, &next);
        } while (left > 0);
        out1 = out0 + 1;
        out2 = out0 + 2;
        do {
            if (span >= 2)
                goto last;
            cursor = (Vec *)q.points[1];
            left = counts[span];
            span++;
        } while (left <= 0);
    } while (1);
last:
    func_002DD0B0(&next, cursor);
    section(&delta, &side, &next, &prev);
    if (older.w <= 0.98f && prev.w <= 0.98f) {
        faces[0].colors[0] = faces[0].colors[2] = centerColor;
        faces[0].colors[1] = faces[0].colors[3] = edgeColor;
        faces[0].index[0] = vi - 3;
        faces[0].index[1] = vi - 2;
        faces[0].index[2] = vi;
        faces[0].index[3] = vi + 1;
        faces[1].colors[0] = faces[1].colors[2] = centerColor;
        faces[1].colors[1] = faces[1].colors[3] = edgeColor;
        faces[1].index[0] = vi - 3;
        faces[1].index[1] = vi - 1;
        faces[1].index[2] = vi;
        faces[1].index[3] = vi + 2;
        group->pc += 2;
        faces += 2;
    }
    center.x = prev.x;
    center.y = prev.y - 0.1f;
    center.z = prev.z;
    center.w = prev.w;
    func_002DD0B0(out0, &center);
    edge.y = center.y;
    edge.x = center.x + side.x * 4.0f * (1.0f - prev.w);
    edge.z = center.z + side.z * 4.0f * (1.0f - prev.w);
    func_002DD0B0(out1, &edge);
    edge.x = center.x - side.x * 4.0f * (1.0f - prev.w);
    edge.z = center.z - side.z * 4.0f * (1.0f - prev.w);
    func_002DD0B0(out2, &edge);

    ((Prim *)faces)->ptype = -1;
    draw.flags = 0x404;
    draw.context = D_00303550;
    draw.material = 0x44;
    draw.zeroC = 0;
    draw.offset = 0;
    draw.color = 0x80808080;
    draw.zero1C = 0;
    draw.projection[0] = draw.projection[1] = draw.projection[2] = draw.projection[3] = &world;
    draw.light = &view;
    draw.packet = D_01B00048;
    draw.vertices = verts;
    draw.normals = 0;
    draw.zero40 = 0;
    if (e->projected) {
        func_002DD0C0(override, view);
        override[3].z -= 10.0f;
        func_002DCE38(override, D_01B009C0, override);
        draw.override = &override;
    } else {
        draw.override = 0;
    }
    D_01B00048 = op1_md_draw(h, &draw);
}
