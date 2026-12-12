/* WIP: draw a trail as a three-vertex cross-section per sample (9431:0x01B1F7D8).
 * Same control-flow skeleton as the 9194/9647 gap trail (overlays/wip/09194/ovl_09194_draw_gap_trail.c):
 * a spin reloading counts[0] while it is <= 0, a first-sample copy of the body (placed before the
 * main loop here) joining the loop tail, out1/out2 recomputed at the loop head and on loop exit, and
 * a span switch re-entering the body below the head. The face indices are computed before
 * each pair of quads and reused when the cursor switches to the second span. */
#include "vu0.h"
#include "ffx/t2.h"
#include "../../trail_ring.h"

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec;
typedef Vec Matrix[4];
typedef struct {
    u8 pad00[0x3E0];
    TrailRing *trail;
    u32 pad3E4;
    float opacity;
    u8 pad3EC[8];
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
extern u8 D_01B2E100[];
extern void *D_01B00048;
extern Matrix D_01B00980, D_01B00AB0, D_01B00A30;
extern void func_01B1F758(TrailQuery *);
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

void func_01B1F7D8(TrailEffect *e)
{
    Vec prev, next, delta, side, center, edge, older;
    TrailQuery q;
    Matrix world, view, spare;
    int counts[2];
    Draw draw;
    TrailRing *trail;
    OmdH *h;
    Vec *verts, *cursor, *out1, *out2;
    /* DEBT(REG): Keep the center vertex pointer in s7 across the three vector copies. */
    register Vec *out0 __asm__("$23");
    Prim *group;
    Quad *faces;
    u32 centerColor, edgeColor;
    int span, left, vi;

    /* DEBT(REG): Use s2 for the previous center shared by both faces. */
    register int prevCenter __asm__("$18");
    /* DEBT(REG): Keep the previous left vertex in s3 across the tangent calculation. */
    register int prevLeft __asm__("$19");
    /* DEBT(REG): Use s4 for the new left vertex of the first face. */
    register int leftIndex __asm__("$20");
    /* DEBT(REG): Keep the previous right vertex in s5 until the second face is written. */
    register int prevRight __asm__("$21");
    /* DEBT(REG): Use s1 for the new right vertex of the second face. */
    register int rightIndex __asm__("$17");

    trail = e->trail;
    if (trail->count < 2)
        return;
    q.ring = trail;
    func_01B1F758(&q);
    func_002DCE38(world, D_01B00AB0, D_01B00980);
    func_002DCE38(view, D_01B00A30, D_01B00980);
    h = (OmdH *)D_01B2E100;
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
    edgeColor = e->edge;
    counts[0] = q.count[0] - 1;
    counts[1] = q.count[1];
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
    span = 1;
    for (;;) {
        if ((left = counts[0]) > 0) {
            func_002DD0B0(&next, cursor);
            section(&delta, &side, &next, &prev);
            center.x = prev.x;
            center.y = prev.y - 0.2f;
            center.z = prev.z;
            center.w = prev.w;
            func_002DD0B0(verts, &center);
            edge.y = center.y;
            edge.x = center.x + (side.x + side.x) * prev.w;
            edge.z = center.z + (side.z + side.z) * prev.w;
            func_002DD0B0(out1, &edge);
            edge.x = center.x - (side.x + side.x) * prev.w;
            edge.z = center.z - (side.z + side.z) * prev.w;
            func_002DD0B0(out2, &edge);
            goto tail;
        }
        cursor = (Vec *)q.points[1];
    }
    do {
        do {
            out1 = out0 + 1;
            out2 = out0 + 2;
            prevCenter = vi - 3;
            prevLeft = vi - 2;
            leftIndex = vi + 1;
            prevRight = vi - 1;
            rightIndex = vi + 2;
main:
            func_002DD0B0(&next, cursor);
            section(&delta, &side, &next, &prev);
            centerColor = e->center | ((u32)(s32)((e->opacity * 100.0f) * prev.w) << 24);
            faces[0].colors[0] = faces[0].colors[2] = centerColor;
            faces[0].colors[1] = faces[0].colors[3] = edgeColor;
            faces[0].index[0] = prevCenter;
            faces[0].index[1] = prevLeft;
            faces[0].index[2] = vi;
            faces[0].index[3] = leftIndex;
            faces[1].colors[0] = faces[1].colors[2] = centerColor;
            faces[1].colors[1] = faces[1].colors[3] = edgeColor;
            faces[1].index[0] = prevCenter;
            faces[1].index[1] = prevRight;
            faces[1].index[2] = vi;
            faces[1].index[3] = rightIndex;
            group->pc += 2;
            faces += 2;
            center.x = prev.x;
            center.y = prev.y - 0.2f;
            center.z = prev.z;
            center.w = prev.w;
            func_002DD0B0(out0, &center);
            edge.y = center.y;
            edge.x = center.x + (side.x + side.x) * prev.w;
            edge.z = center.z + (side.z + side.z) * prev.w;
            func_002DD0B0(out1, &edge);
            edge.x = center.x - (side.x + side.x) * prev.w;
            edge.z = center.z - (side.z + side.z) * prev.w;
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
        prevCenter = vi - 3;
        prevLeft = vi - 2;
        leftIndex = vi + 1;
        prevRight = vi - 1;
        rightIndex = vi + 2;

        do {
            if (span >= 2)
                goto last;
            cursor = (Vec *)q.points[1];
            left = counts[span];
            span++;
        } while (left <= 0);
        goto main;
    } while (1);
last:
    func_002DD0B0(&next, cursor);
    section(&delta, &side, &next, &prev);
    centerColor = e->center | ((u32)(s32)((e->opacity * 100.0f) * prev.w) << 24);
    faces[0].colors[0] = faces[0].colors[2] = centerColor;
    faces[0].colors[1] = faces[0].colors[3] = edgeColor;
    faces[0].index[0] = prevCenter;
    faces[0].index[1] = prevLeft;
    faces[0].index[2] = vi;
    faces[0].index[3] = leftIndex;
    faces[1].colors[0] = faces[1].colors[2] = centerColor;
    faces[1].colors[1] = faces[1].colors[3] = edgeColor;
    faces[1].index[0] = prevCenter;
    faces[1].index[1] = prevRight;
    faces[1].index[2] = vi;
    faces[1].index[3] = rightIndex;
    group->pc += 2;
    faces += 2;
    center.x = prev.x;
    center.y = prev.y - 0.2f;
    center.z = prev.z;
    center.w = prev.w;
    func_002DD0B0(out0, &center);
    edge.y = center.y;
    edge.x = center.x + (side.x + side.x) * prev.w;
    edge.z = center.z + (side.z + side.z) * prev.w;
    func_002DD0B0(out1, &edge);
    edge.x = center.x - (side.x + side.x) * prev.w;
    edge.z = center.z - (side.z + side.z) * prev.w;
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
    draw.override = 0;
    D_01B00048 = op1_md_draw(h, &draw);
}
