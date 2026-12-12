/* WIP: draw a trail as a three-vertex cross-section per sample (9194:0x01B08A78, 9647:0x01B08368).
 * Samples whose w exceeds 0.98 mark gaps: no faces connect them. Sibling of 9431 draw_trail_strip.
 * Linked LEV 166 (-O2 -G0), frame 720 matches. Control flow reproduced from the retail block graph: a spin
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
/* Each connected pair of samples emits two adjacent quads sharing the center edge. */
typedef struct {
    u32 colors[4];
    u16 index[4];
    u32 secondColors[4];
    u16 secondIndex[4];
} QuadPair;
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
    /* DEBT(ORDER): Save the vertex base on the stack before the first sample. */
    Vec *volatile verts, *out2;
    Prim *group;
    int span;
    /* DEBT(REG): Advance the quad write pointer in s0 across vertex calls. */
    register QuadPair *faces asm("$16");
    /* DEBT(REG): Keep the shared vertex index in s1 for both face strips. */
    register int vi asm("$17");
    /* DEBT(REG): Keep the sample cursor in s2 across the vector copies. */
    register Vec *cursor asm("$18");
    /* DEBT(REG): Preserve the center output pointer in s3 across sample iterations. */
    register Vec *out0 asm("$19");
    /* DEBT(REG): Keep the remaining sample count in s4 through the span switch. */
    register int left asm("$20");
    /* DEBT(REG): Reuse the opacity-adjusted center color in s6 across spans. */
    register u32 centerColor asm("$22");
    /* DEBT(REG): Preserve the edge color in s7 across both quad writes. */
    register u32 edgeColor asm("$23");
    /* DEBT(REG): Retain the positive edge output in fp while copying the center. */
    register Vec *out1 asm("$30");

    Vec *firstPoint;
    Vec *edgePtr;
    Vec *olderPtr;
    Vec *tipPtr;
    Draw *drawPtr;
    Vec *centerPtr;
    /* DEBT(REG): Retain the next sample address in s5 across vector copies. */
    register Vec *nextPtr asm("$21");
    trail = e->trail;
    if (trail->count < 2)
        return;
    q.ring = trail;
    func_01B0B508(&q);
    tipPtr = &tip;
    func_002DD0B0(tipPtr, e->tip + 0xD0);
    func_002DCE38(world, D_01B00A00, e->root + 0xA0);
    func_002DCE38(view, D_01B00980, e->root + 0xA0);
    h = (OmdH *)D_01B17B90;
    firstPoint = (Vec *)(((u32)h + offsetof(OmdH, prim) + 15) & ~15u);
    verts = firstPoint;
    olderPtr = &older;
    h->vc = trail->count * 3;
    group = (Prim *)(firstPoint + h->vc);
    h->flag = 0;
    h->va = (u32)firstPoint - (u32)h;
    h->pa = (u32)group - (u32)h;
    h->pc = 1;
    h->nc = 0;
    h->alpha = 0x44;
    h->alphafix = 0;
    h->vna = 0;
    group->flag = 0;
    group->ptype = 4;
    h->na = 0;
    group->pc = 0;
    group->tex0 = 0;
    faces = (QuadPair *)(group + 1);
    centerColor = e->center | ((s32)(e->opacity * 100.0f) << 24);
    edgeColor = e->edge;
    edgePtr = &edge;
    edge.w = 1.0f;
    cursor = (Vec *)q.points[0];
    VU0_LQC2(31, 0, cursor);
    VU0_SQC2(31, 0, &prev);
    *(u_long128 *)&delta = 0;
    cursor++;
    out1 = verts + 1;
    out2 = verts + 2;
    out0 = verts + 3;
    vi = 3;
    counts[1] = q.count[1];
    left = counts[0] = q.count[0] - 1;
    nextPtr = &next;
    centerPtr = &center;
    /* DEBT(ORDER): Keep the center address live through all three sample paths. */
    asm("" : "+r"(centerPtr));
    drawPtr = &draw;
    /* DEBT(ORDER): Materialize the draw request address before the span loop. */
    asm("" : "+r"(drawPtr));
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
    func_002DD0B0(nextPtr, cursor);
    /* DEBT(ORDER): Keep s5 live at entry to the tangent calculation. */
    asm("" : : "r"(nextPtr));
    section(&delta, &side, nextPtr, &prev);
    if (older.w <= 0.98f && prev.w <= 0.98f) {
        faces->colors[0] = faces->colors[2] = faces->secondColors[0] = faces->secondColors[2] = centerColor;
        faces->colors[1] = faces->colors[3] = faces->secondColors[1] = faces->secondColors[3] = edgeColor;
        faces->index[1] = vi - 2;
        faces->index[3] = vi + 1;
        faces->index[0] = faces->secondIndex[0] = vi - 3;
        faces->secondIndex[1] = vi - 1;
        faces->index[2] = vi;
        faces->secondIndex[2] = vi;
        faces->secondIndex[3] = vi + 2;
        group->pc += 2;
        faces++;
    }
            goto bottom;
first:
    func_002DD0B0(nextPtr, cursor);
    /* DEBT(ORDER): Keep s5 live at entry to the tangent calculation. */
    asm("" : : "r"(nextPtr));
    section(&delta, &side, nextPtr, &prev);
    center.x = prev.x;
    center.z = prev.z;
    center.w = prev.w;
    center.y = prev.y - 0.1f;
    func_002DD0B0(firstPoint, centerPtr);
    edge.y = center.y;
    edge.x = center.x + side.x * 4.0f * (1.0f - prev.w);
    edge.z = center.z + side.z * 4.0f * (1.0f - prev.w);
    func_002DD0B0(out1, edgePtr);
    edge.x = center.x - side.x * 4.0f * (1.0f - prev.w);
    edge.z = center.z - side.z * 4.0f * (1.0f - prev.w);
    func_002DD0B0(out2, edgePtr);
            goto tail;
bottom:
    vi += 3;
    center.x = prev.x;
    center.z = prev.z;
    center.w = prev.w;
    center.y = prev.y - 0.1f;
    func_002DD0B0(out0, centerPtr);
    out0 += 3;
    edge.y = center.y;
    edge.x = center.x + side.x * 4.0f * (1.0f - prev.w);
    edge.z = center.z + side.z * 4.0f * (1.0f - prev.w);
    func_002DD0B0(out1, edgePtr);
    edge.x = center.x - side.x * 4.0f * (1.0f - prev.w);
    edge.z = center.z - side.z * 4.0f * (1.0f - prev.w);
    func_002DD0B0(out2, edgePtr);
tail:
            func_002DD0B0(olderPtr, &prev);
            cursor++;
            left--;
            func_002DD0B0(&prev, nextPtr);
        } while (left > 0);
        out1 = out0 + 1;
        out2 = out0 + 2;
        do {
            /* DEBT(ORDER): Keep the span index separate from the loop exit comparison. */
            asm("" : "+r"(span));
            if (span >= 2)
                goto last;
            cursor = (Vec *)q.points[1];
            left = counts[span];
            span++;
        } while (left <= 0);
        goto main;
    } while (1);
last:
    func_002DD0B0(nextPtr, cursor);
    /* DEBT(ORDER): Keep s5 live at entry to the tangent calculation. */
    asm("" : : "r"(nextPtr));
    section(&delta, &side, nextPtr, &prev);
    if (older.w <= 0.98f && prev.w <= 0.98f) {
        faces->colors[0] = faces->colors[2] = faces->secondColors[0] = faces->secondColors[2] = centerColor;
        faces->colors[1] = faces->colors[3] = faces->secondColors[1] = faces->secondColors[3] = edgeColor;
        faces->index[1] = vi - 2;
        faces->index[3] = vi + 1;
        faces->index[0] = faces->secondIndex[0] = vi - 3;
        faces->secondIndex[1] = vi - 1;
        faces->index[2] = vi;
        faces->secondIndex[2] = vi;
        faces->secondIndex[3] = vi + 2;
        group->pc += 2;
        faces++;
    }
    center.x = prev.x;
    center.z = prev.z;
    center.w = prev.w;
    center.y = prev.y - 0.1f;
    func_002DD0B0(out0, centerPtr);
    edge.y = center.y;
    edge.x = center.x + side.x * 4.0f * (1.0f - prev.w);
    edge.z = center.z + side.z * 4.0f * (1.0f - prev.w);
    func_002DD0B0(out1, edgePtr);
    edge.x = center.x - side.x * 4.0f * (1.0f - prev.w);
    edge.z = center.z - side.z * 4.0f * (1.0f - prev.w);
    func_002DD0B0(out2, edgePtr);

    ((Prim *)faces)->ptype = -1;
    draw.flags = 0x404;
    draw.projection[0] = draw.projection[1] = draw.projection[2] = draw.projection[3] = &world;
    draw.material = 0x44;
    draw.context = D_00303550;
    draw.normals = 0;
    draw.zeroC = 0;
    draw.offset = 0;
    draw.color = 0x80808080;
    draw.light = &view;
    draw.packet = D_01B00048;
    draw.vertices = verts;
    draw.zero40 = 0;
    draw.zero1C = 0;
    if (e->projected) {
        func_002DD0C0(override, view);
        override[3].z -= 10.0f;
        func_002DCE38(override, D_01B009C0, override);
        draw.override = &override;
    } else {
        draw.override = 0;
    }
    D_01B00048 = op1_md_draw(h, drawPtr);
}
