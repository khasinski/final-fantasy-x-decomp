/* Draw_09431_01b1f7d8 a trail as a three-vertex cross-section per sample (9431:0x01B1F7D8).
 * Same control-flow skeleton as the 9194/9647 gap trail (overlays/draw_gap_trail.inc.c):
 * a spin reloading counts[0] while it is <= 0, a first-sample copy of the body (placed before the
 * main loop here) joining the loop tail, out1/out2 recomputed at the loop head and on loop exit, and
 * a span switch re-entering the body below the head. The face indices are computed before
 * each pair of quads and reused when the cursor switches to the second span. */
#include "vu0.h"
#include "ffx/yi_image.h"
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
} TrailEffect_09431;
typedef struct {
    s8 flag, ptype;
    s16 pc;
    u8 tno, timposx, res[2];
    unsigned long tex0;
} Prim;
typedef struct {
    u32 colors[4];
    u16 index[4];
    u32 secondColors[4];
    u16 secondIndex[4];
} QuadPair;
typedef struct {
    u32 flags;
    void *context;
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
} Draw_09431_01b1f7d8;
extern u8 D_01B2E100[];
extern void *D_01B00048;
extern Matrix D_01B00980, D_01B00AB0, D_01B00A30;
extern void func_01B1F758(TrailQuery *);
struct OpMdDrawReq;
extern void *op1_md_draw(void *a, struct OpMdDrawReq *req);
typedef union {
    void *p;
    u8 *b;
    Vec *v;
    Prim *pr;
    QuadPair *qp;
    int *ip;
    Matrix *m;
    TrailEffect_09431 *e;
    uptr up;
    u32 u;
    s32 s;
    int i;
} RegF7D8;

/* Half-width direction perpendicular to the XZ tangent from prev to next. */
static inline void section(Vec *delta, Vec *side, const Vec *next, const Vec *prev)
{
    u32 tmp;
    __asm__ volatile (
        "lqc2 $vf31,0(%4)\n\t"
        "lqc2 $vf30,0(%3)\n\t"
        "vsub.xyzw $vf29,$vf31,$vf30\n\t"
        "vmul.xz $vf31,$vf29,$vf29\n\t"
        "vaddz.x $vf30,$vf31,$vf31z\n\t"
        "vsqrt Q,$vf30x\n\t"
        "vwaitq\n\t"
        "vaddq.y $vf30,$vf0,Q\n\t"
        "vdiv Q,$vf0w,$vf30y\n\t"
        "lui %0,0x3f00\n\t"
        "qmtc2 %0,$vf31\n\t"
        "vsubw.z $vf31,$vf0,$vf0w\n\t"
        "vwaitq\n\t"
        "vmulq.xz $vf30,$vf29,Q\n\t"
        "sqc2 $vf30,0(%2)\n\t"
        "lqc2 $vf29,0(%2)\n\t"
        "vadd.xz $vf30,$vf30,$vf29\n\t"
        "vmulx.xz $vf30,$vf29,$vf31x\n\t"
        "vaddz.x $vf31,$vf0,$vf30z\n\t"
        "vmulx.z $vf31,$vf31,$vf30x\n\t"
        "sqc2 $vf31,0(%1)"
        : "=&r"(tmp) : "r"(side), "r"(delta), "r"(prev), "r"(next) : "memory");
}

void func_01B1F7D8(void *arg)
{
    register RegF7D8 r2 __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register RegF7D8 r3 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register RegF7D8 r4 __asm__("$4"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register RegF7D8 r5 __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register RegF7D8 r6 __asm__("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register RegF7D8 r7 __asm__("$7"); /* DEBT(REG): pin to match ee-gcc register allocation */
    float c100;
    u32 va;
    Vec prev, next, delta, side, center, edge, older;
    TrailQuery q;
    Matrix world, view, spare;
    int counts[2];
    Draw_09431_01b1f7d8 draw;
    TrailRing *trail;
    OmdH *h;
    Vec *cursor;
    Vec *verts;
    TrailEffect_09431 *e;
    register Vec *firstPoint __asm__("$19"); /* DEBT(REG): pin to match ee-gcc register allocation */
    Vec *out0;
    u32 edgeColor, centerColor;
    Prim *group;
    QuadPair *faces;
    int left;
    /* DEBT(REG): Keep the shared vertex index in s6 across both face strips. */
    register int vi __asm__("$22");
    float drop;

    int prevCenter;
    int prevLeft;
    int leftIndex;
    /* DEBT(REG): Keep the previous right vertex in s5 until the second face is written. */
    register int prevRight __asm__("$21");
    /* DEBT(REG): Use s1 for the new right vertex of the second face. */
    register RegF7D8 rightIndex __asm__("$17");

    e = (TrailEffect_09431 *)arg;
    trail = e->trail;
    if (trail->count < 2)
        return;
    q.ring = trail;
    func_01B1F758(&q);
    {
        void *m980 = D_01B00980;
        /* DEBT(ORDER): each matrix call needs a separate copy of m980
         * while the original pointer stays live across the first call. */
        {
            void *a2 = m980;
            __asm__("" : "+r"(a2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            sceVu0MulMatrix(world, D_01B00AB0, a2);
        }
        {
            void *a1 = D_01B00A30;
            void *a2 = m980;
            __asm__("" : "+r"(a2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            sceVu0MulMatrix(view, a1, a2);
        }
    }
    {
        float f1_0;
        OmdH *h0 = (OmdH *)D_01B2E100;
        u32 cnt = trail->count;
        OmdH *h2;
        h = (OmdH *)D_01B2E100;
        r3.up = ~(uptr)0xFFFFu;
        __asm__("" : "+r"(h0), "+r"(r3.up) : "r"(cnt)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        r5.i = cnt << 1;
        r4.up = (uptr)((u8 *)h0->prim + 15);
        __asm__("" : "+r"(r4.up) : "r"(h0), "r"(r5.i)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        r3.up |= 0xfff0u;
        firstPoint = (Vec *)(r4.up & r3.up);
        r5.i += cnt;
        verts = firstPoint;
        __asm__("" : "+r"(firstPoint)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        {
            s32 off = ((s32)(s16)r5.i) << 4;
            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            ((OmdH *)D_01B2E100)->flag = 0;
            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            group = (Prim *)((u8 *)firstPoint + off);
            f1_0 = 1.0f;
            __asm__("" : : "f"(f1_0) : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        }
        {
            OmdH *h1_loc = (OmdH *)D_01B2E100;
            OmdH *ha;
            u32 pa;
            r4.b = (u8 *)group;
            __asm__ volatile("" : "+r"(h1_loc), "+r"(r4.b)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            va = (u32)((u8 *)firstPoint - (u8 *)h1_loc);
            ha = (OmdH *)D_01B2E100;
            __asm__("" : : "r"(ha)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            pa = (u32)(r4.b - (u8 *)h1_loc);
            r2.u = 0x44;
            r4.u = 1;
            ha->blend.bytes.alpha = (u8)r2.u;
            __asm__("" : "+r"(pa) : "r"(r4.u)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            h2 = (OmdH *)D_01B2E100;
            r7.s = 4;
            h2->pa = pa;
        }
        r3.pr = group;
        h2->blend.bytes.alphafix = 0;
        __asm__("" : : "m"(h2->blend.bytes.alphafix)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        h2->va = va;
        faces = (QuadPair *)(r3.pr + 1);
        __asm__("" : "+r"(r3.pr), "+m"(h2->va) : "m"(h2->blend.bytes.alphafix)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        h2->pc = (u16)r4.u;
        h2->vc = r5.i;
        h2->na = 0;
        h2->nc = 0;
        h2->vna = 0;
        r3.pr->ptype = (s8)r7.s;
        r3.pr->flag = 0;
        __asm__("" : : "m"(r3.pr->flag)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        r3.pr->pc = 0;
        {
            int c0;
            int c1;
            Prim *g2;
            r4.e = e;
            __asm__("" : "+r"(r4.e)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            c0 = q.count[0];
            {
                r4.u = r4.e->edge;
                c1 = q.count[1];
                c0 -= 1;
                g2 = group;
                __asm__ volatile("" : "+r"(c0), "+r"(g2) : "r"(c1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                edgeColor = r4.u;
            }
            edge.w = f1_0;
            counts[0] = c0;
            counts[1] = c1;
            g2->tex0 = 0;
        }
    }
    {
        r6.v = (Vec *)q.points[0];
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        cursor = r6.v;
        VU0_COPY_VEC_VF31(&prev, r6.v);
    }
    {
        Vec *out1, *out2;
        int *sizes;
        Draw_09431_01b1f7d8 *drawPtr;
        QuadPair *faces1;
        Vec *nextPtr, *deltaPtr, *sidePtr, *centerPtr, *edgePtr;
        int span;
        Vec *olderPtr;
        {
            Draw_09431_01b1f7d8 *drp;
            register Vec *f_next __asm__("$18"); /* DEBT(REG): pin to match ee-gcc register allocation */
            register Vec *f_edge __asm__("$20"); /* DEBT(REG): pin to match ee-gcc register allocation */
            int *sz0;
            r2.v = &delta;
            r7.v = &next;
            __asm__ volatile("" : "+r"(r2.v), "+r"(r7.v)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            deltaPtr = r2.v;
            r4.ip = counts;
            drp = &draw;
            __asm__("" : "+r"(r4.ip), "+r"(drp)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            nextPtr = r7.v;
            drawPtr = drp;
            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            r3.v = &edge;
            __asm__ volatile("" : "+r"(r3.v)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            sizes = r4.ip;
            sz0 = r4.ip;
            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            r5.v = &side;
            r6.v = &center;
            r7.v = &older;
            {
                register u_long128 z0 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
                __asm__ volatile("" : "+r"(r5.v), "+r"(r6.v), "+r"(r7.v)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                r4.v = cursor;
                __asm__ volatile("" : "+r"(r4.v)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                edgePtr = r3.v;
                f_edge = r3.v;
                __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                sidePtr = r5.v;
                z0 = 0;
                centerPtr = r6.v;
                r4.v += 1;
                olderPtr = r7.v;
                vi = 3;
                r5.v = verts;
                __asm__ volatile("" : "+r"(z0), "+r"(r5.v) : "r"(r4.v)); /* DEBT(ORDER): hold zeroed delta and first verts reload before verts+2/group loads */
                r6.v = verts;
                r7.b = (u8 *)group;
                __asm__ volatile("" : "+r"(r6.v), "+r"(r7.b)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                r5.v += 1;
                __asm__ volatile("" : "+r"(r5.v)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                *(u_long128 *)&delta = z0;
                r6.v += 2;
                cursor = r4.v;
                r7.b += 64;
                r3.v = verts;
                r4.i = 1;
                f_next = nextPtr;
                rightIndex.v = deltaPtr;
                __asm__("" : "+r"(r4.i), "+r"(f_next)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                out0 = r3.v + 3;
                drop = 0.2f;
                __asm__ volatile("" : "+f"(drop)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                out1 = r5.v;
                out2 = r6.v;
                faces1 = (QuadPair *)r7.b;
                span = r4.i;
            }
        for (;;) {
            __asm__("" : "+r"(sz0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            if ((left = *sz0) > 0) {
                sceVu0CopyVector(f_next, cursor);
                { r5.v = sidePtr; __asm__("" : "+r"(r5.v)); section(rightIndex.v, r5.v, f_next, &prev); } /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                center.x = prev.x;
                center.z = prev.z;
                center.w = prev.w;
                center.y = prev.y - drop;
                sceVu0CopyVector(firstPoint, centerPtr);
                edge.y = center.y;
                edge.x = center.x + (side.x + side.x) * prev.w;
                edge.z = center.z + (side.z + side.z) * prev.w;
                sceVu0CopyVector(out1, f_edge);
                edge.x = center.x - (side.x + side.x) * prev.w;
                edge.z = center.z - (side.z + side.z) * prev.w;
                sceVu0CopyVector(out2, f_edge);
                goto tail; /* DEBT(GOTO): rotated loop entry; structured loop likely original */
            }
            { r6.v = (Vec *)q.points[1]; __asm__("" : "+r"(r6.v)); cursor = r6.v; } /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        }
    }
    do {
        do {
            {
                Vec *o2m;
                r7.v = out0 + 1;
                o2m = out0 + 2;
                __asm__("" :  : "r"(o2m)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                out1 = r7.v;
                prevCenter = vi - 3;
                out2 = o2m;
            }
            prevLeft = vi - 2;
            leftIndex = vi + 1;
            prevRight = vi - 1;
            rightIndex.i = vi + 2;
main:
            sceVu0CopyVector(nextPtr, cursor);
            { r3.v = sidePtr; r4.v = deltaPtr; r5.v = nextPtr; __asm__("" : "+r"(r3.v), "+r"(r4.v), "+r"(r5.v)); section(r4.v, r3.v, r5.v, &prev); } /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            {
                Vec *a0_o0;
                r5.e = e;
                a0_o0 = out0;
                c100 = 100.0f;
                __asm__("" : "+r"(a0_o0) : "r"(r5.e)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                out0 += 3;
                __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                {
                    u32 alpha_m = ((u32)(s32)((r5.e->opacity * c100) * prev.w)) << 24;
                    va = e->center | alpha_m;
                    centerColor = va;
                }
                faces->index[2] = vi;
                faces->secondIndex[2] = vi;
                faces->secondIndex[3] = rightIndex.i;
                faces->index[1] = prevLeft;
                faces->index[3] = leftIndex;
                faces->index[0] = prevCenter;
                faces->secondIndex[0] = prevCenter;
                faces->secondIndex[1] = prevRight;
                faces->colors[1] = faces->colors[3] = faces->secondColors[1] = faces->secondColors[3] = edgeColor;
                faces->colors[0] = faces->colors[2] = faces->secondColors[0] = faces->secondColors[2] = centerColor;
                group->pc += 2;
                faces = faces1;
                faces1 = faces + 1;
                center.x = prev.x;
                center.z = prev.z;
                center.w = prev.w;
                center.y = prev.y - 0.2f;
                sceVu0CopyVector(a0_o0, centerPtr);
            }
            edge.y = center.y;
            edge.x = center.x + (side.x + side.x) * prev.w;
            edge.z = center.z + (side.z + side.z) * prev.w;
            sceVu0CopyVector(out1, edgePtr);
            edge.x = center.x - (side.x + side.x) * prev.w;
            edge.z = center.z - (side.z + side.z) * prev.w;
            sceVu0CopyVector(out2, edgePtr);
            vi += 3;
tail:
            left--;
            sceVu0CopyVector(olderPtr, &prev);
            {
                r4.v = cursor;
                r5.v = nextPtr;
                __asm__("" : "+r"(r4.v), "+r"(r5.v)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                r4.v += 1;
                cursor = r4.v;
                sceVu0CopyVector(&prev, r5.v);
            }
            /* DEBT(ORDER): Recompute edge addresses and face indices after copying prev. */
            __asm__ volatile("" : "+r"(out0), "+r"(vi));
        } while (left > 0);
        {
            r5.v = out0 + 1;
            r6.v = out0 + 2;
            out1 = r5.v;
            prevCenter = vi - 3;
            __asm__("" :  : "r"(r5.v)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            out2 = r6.v;
            prevLeft = vi - 2;
        }
        leftIndex = vi + 1;
        prevRight = vi - 1;
        rightIndex.i = vi + 2;

        goto check_span; /* DEBT(GOTO): rotated loop entry; structured loop likely original */
        do {
            {
                __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                r7.s = span;
                __asm__("" :  : "r"(r7.s)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                r7.s++;
                span = r7.s;
            }
check_span:
            {
                r3.s = span;
                if (r3.s >= 2)
                    goto last; /* DEBT(GOTO): rotated loop exit; structured loop likely original */
                {
                    int off = r3.s << 2;
                    int *sz = sizes;
                    r4.v = (Vec *)q.points[1];
                    cursor = r4.v;
                    {
                        int *lp = (int *)((u8 *)sz + off);
                        __asm__("" : "+r"(r3.s), "+r"(lp)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        left = *lp;
                    }
                }
                if (left > 0) {
                    span = r3.s + 1;
                    goto main; /* DEBT(GOTO): rotated loop back-edge; structured loop likely original */
                }
            }
        } while (1);
    } while (1);
last:
    sceVu0CopyVector(nextPtr, cursor);
    {
        r6.v = sidePtr;
        r7.v = deltaPtr;
        r3.v = nextPtr;
        section(r7.v, r6.v, r3.v, &prev);
    }
    {
        u32 alpha;
        u32 cc;
        r2.e = e;
        __asm__("" : "+r"(r2.e) : "r"(r6.v), "r"(r7.v), "r"(r3.v)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        r4.v = out0;
        c100 = 100.0f;
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        alpha = ((u32)(s32)((r2.e->opacity * c100) * prev.w)) << 24;
        faces->secondIndex[3] = rightIndex.i;
        faces->index[1] = prevLeft;
        faces->index[3] = leftIndex;
        faces->index[0] = prevCenter;
        faces->index[2] = vi;
        faces->secondIndex[0] = prevCenter;
        faces->secondIndex[1] = prevRight;
        faces->secondIndex[2] = vi;
        cc = e->center | alpha;
        faces->colors[1] = faces->colors[3] = faces->secondColors[1] = faces->secondColors[3] = edgeColor;
        faces->colors[0] = faces->colors[2] = faces->secondColors[0] = faces->secondColors[2] = cc;
        group->pc += 2;
        center.x = prev.x;
        center.z = prev.z;
        center.w = prev.w;
        center.y = prev.y - 0.2f;
        sceVu0CopyVector(r4.v, centerPtr);
    }
    faces = faces1;
    edge.y = center.y;
    edge.x = center.x + (side.x + side.x) * prev.w;
    edge.z = center.z + (side.z + side.z) * prev.w;
    sceVu0CopyVector(out1, edgePtr);
    edge.x = center.x - (side.x + side.x) * prev.w;
    edge.z = center.z - (side.z + side.z) * prev.w;
    sceVu0CopyVector(out2, edgePtr);

    {
        s8 m1 = -1;
        void *ctx;
        void *pkt;
        Draw_09431_01b1f7d8 *dp;
        r3.u = 0x80800000;
        ((Prim *)faces)->ptype = m1;
        r3.u |= 0x8080;
        r6.u = 0x404;
        r7.u = 0x44;
        __asm__("" : : "r"(r6.u), "r"(r7.u)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        {
            ctx = g_SgPacketPtr;
            __asm__("" : "+r"(r6.u) : "r"(ctx)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            draw.flags = r6.u;
            __asm__("" : "+r"(r7.u) : "m"(draw.flags)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            draw.material = (u8)r7.u;
            __asm__("" : "+r"(r3.u) : "m"(draw.material)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            draw.color = r3.u;
            __asm__("" : "+m"(draw.color) : "m"(draw.flags), "m"(draw.material), "r"(r6.u), "r"(r7.u) : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            r4.p = h;
            r3.m = &world;
            __asm__("" : "+r"(r3.m)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            pkt = D_01B00048;
            r6.v = verts;
            r7.m = &view;
            dp = drawPtr;
            __asm__ volatile("" : "+r"(pkt), "+r"(r7.m), "+r"(dp) : "r"(r3.m)); /* DEBT(ORDER): keep packet, light, and draw request loads before draw field stores */
            draw.vertices = r6.v;
            __asm__("" : : "m"(draw.vertices)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            draw.context = ctx;
            draw.light = r7.m;
            draw.projection[3] = r3.m;
            __asm__("" : : "m"(draw.projection[3])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            draw.packet = pkt;
            draw.zero1C = 0;
            draw.normals = 0;
            draw.zeroC = 0;
            draw.offset = 0;
            draw.zero40 = 0;
            draw.projection[0] = r3.m;
            draw.override = 0;
            __asm__("" : : "m"(draw.override)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            draw.projection[2] = r3.m;
            draw.projection[1] = r3.m;
            {
                r2.p = op1_md_draw(r4.p, (struct OpMdDrawReq *)dp);
                __asm__("" : "=r"(r3.u), "=r"(r7.u), "+r"(r2.p)); /* DEBT(ORDER): pre-existing HEAD barrier for lui a0, %hi(D_01B00048) */
                D_01B00048 = r2.p;
                __asm__("" : : "r"(r3.u), "r"(r7.u)); /* DEBT(ORDER): pre-existing HEAD barrier for lui a0, %hi(D_01B00048) */
            }
        }
    }
    }
}

