/* Draw a gap-aware trail as a three-vertex cross-section per sample (9194:0x01B08A78, 9647:0x01B08368). */
#include "vu0.h"
#include "ffx/yi_image.h"
#include "trail_effect.h"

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
extern void *D_01B00048;
extern Matrix D_01B00980, D_01B00A00, D_01B009C0;
extern void QUERY_TRAIL(TrailQuery *);
extern void *op1_md_draw(OmdH *, TrailDraw *);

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

void DRAW_GAP_TRAIL(TrailEffect *e, int unused)
{
    Vec tip, prev, next, delta, side, center, edge, older;
    TrailQuery q;
    Matrix world, view, override;
    int counts[2];
    TrailDraw draw;
    TrailRing *trail;
    OmdH *h;
    Vec *verts;
    TrailPrim *group;
    QuadPair *faces;
    int vi;
    Vec *cursor;
    register Vec *out0 asm("$19");
    /* DEBT(REG): Keep the remaining sample count in s4 through the span switch. */
    register int left asm("$20");
    u32 centerColor;
    /* DEBT(REG): Preserve the edge color in s7 across both quad writes. */
    register u32 edgeColor asm("$23");
    /* Pinning out1 to fp also put the previous sample in fp, corrupting the strip. */
    Vec *out1;
    Vec *firstPoint;
    Vec *worldPtr, *viewPtr, *prevPtr;
    register int c0 asm("$4");
    Vec *nextPtr;
    trail = &e->trail->ring;
    if (trail->count < 2)
        return;
    q.ring = trail;
    QUERY_TRAIL(&q);
    func_002DD0B0(&tip, e->tip->world[3]);
    worldPtr = world;
    func_002DCE38(worldPtr, D_01B00A00, trailWorldMatrix(e));
    viewPtr = view;
    func_002DCE38(viewPtr, D_01B00980, trailWorldMatrix(e));
    {
        Vec *pp = &prev;
        prevPtr = pp;
    }
    {
        float f100;
        float f1_0;
        h = (OmdH *)GAP_TRAIL_HEADER;
        {
            OmdH *h0 = (OmdH *)GAP_TRAIL_HEADER;
            register u32 cnt asm("$2") = trail->count;
            u32 mask;
            u32 fp_raw;
            int vc;
            OmdH *h1;
            register TrailPrim *g_v0 asm("$2");
            register u32 pa asm("$3");
            register u32 va asm("$4");
            register u8 alpha_v asm("$2");
            u16 pc1;
            register TrailPrim *g0 asm("$2");
            s8 pt;
            volatile OmdH *h2; /* DEBT(FAKE): volatile pointer only steers OmdH field store order */
            TrailPrim *g1;
            mask = ~15u;
            fp_raw = (u32)h0 + offsetof(OmdH, prim) + 15;
            vc = cnt << 1;
            asm("" : "+r"(fp_raw), "+r"(vc), "+r"(mask));
            firstPoint = (Vec *)(fp_raw & mask);
            vc += cnt;
            verts = firstPoint;
            asm("" :  : "m"(verts));
            {
                s32 off = ((s32)(s16)vc) << 4;
                asm("");
                h1 = (OmdH *)GAP_TRAIL_HEADER;
                g_v0 = (TrailPrim *)((u8 *)firstPoint + off);
                asm("" :  : "r"(h1) : "$6");
            }
            group = g_v0;
            pa = (u32)g_v0 - (u32)h1;
            alpha_v = 0x44;
            asm("");
            va = (u32)firstPoint - (u32)h1;
            asm("");
            h1->blend.bytes.alpha = alpha_v;
            pc1 = 1;
            g0 = group;
            pt = 4;
            *((s32 *)&((OmdH *)GAP_TRAIL_HEADER)->flag) = 0;
            faces = (QuadPair *)(g0 + 1);
            f100 = 100.0f;
            asm volatile("" : "+r"(pc1) : "f"(f100), "r"(pt), "r"(g0)); /* DEBT(FAKE): volatile asm barrier only steers scheduling and regalloc */
            h2 = (OmdH *)GAP_TRAIL_HEADER;
            f1_0 = 1.0f;
            h2->blend.bytes.alphafix = 0;
            h2->va = va;
            h2->na = 0;
            h2->vna = 0;
            h2->vc = vc;
            h2->pc = pc1;
            h2->nc = 0;
            h2->pa = pa;
            g1 = group;
            *((s8 *)&g1->ptype) = pt;
            *((s8 *)&g1->flag) = 0;
            {
                register TrailEffect *e0 asm("$4");
                float op;
                register TrailEffect *e2 asm("$6");
                int c1;
                u32 rgb;
                register u32 alpha asm("$2");
                TrailPrim *g2;
                asm("");
                e0 = e;
                asm("" : "+r"(e0));
                *((s16 *)&g1->pc) = 0;
                op = e0->gapOpacity;
                e2 = e;
                asm("" : "+r"(e2));
                op = op * f100;
                c1 = q.count[1];
                          rgb = e2->center;
                edgeColor = e0->edge;
                asm volatile("" : "+r"(edgeColor) : "r"(rgb)); /* DEBT(FAKE): volatile asm barrier only steers scheduling and regalloc */
                alpha = (u32)(s32)op;
                asm("" : "+r"(alpha));
                *((int *)&counts[1]) = c1;
                g2 = group;
                asm volatile("" : "+r"(g2)); /* DEBT(FAKE): volatile asm barrier only steers scheduling and regalloc */
                c0 = q.count[0];
                asm("");
                *((float *)&edge.w) = f1_0;
                alpha <<= 24;
                *((unsigned long *)&g2->tex0) = 0;
                c0 -= 1;
                asm("" :  : "r"(c0));
                centerColor = rgb | alpha;
                *((int *)&counts[0]) = c0;
            }
        }
    }
    cursor = (Vec *)q.points[0];
    { register Vec *p1 asm("$5") = prevPtr;  __asm__ volatile("lqc2 $vf31, 0(%0)\n\tsqc2 $vf31, 0(%1)" : : "r"(cursor), "r"(p1) : "memory"); }
    {
        int *sizes;
        Vec *out2;
        TrailDraw *drawPtr;
        Vec *deltaPtr, *sidePtr, *centerPtr;
        int span;
        Vec *edgePtr, *olderPtr;
        {
            register Vec *cp asm("$3") = &center;
            register int *sz asm("$6") = counts;
            register Vec *sp_ asm("$7");
            asm volatile("" : "+r"(cp), "+r"(sz)); /* DEBT(FAKE): volatile asm barrier only steers scheduling and regalloc */
            centerPtr = cp;
            sp_ = &side;
            {
                register Vec *vp asm("$3") = verts;
                register Vec *dp asm("$2");
                register Vec *ep asm("$5");
                dp = &delta;
                ep = &edge;
                asm volatile("" : "+r"(sp_), "+r"(dp), "+r"(ep)); /* DEBT(FAKE): volatile asm barrier only steers scheduling and regalloc */
                sizes = sz;
                sidePtr = sp_;
                asm("");
                left = c0;
                asm("");
                deltaPtr = dp;
                {
                    register Vec *op asm("$6") = &older;
                    register TrailDraw *drp asm("$7");
                    u_long128 z0;
                    register Vec *o2 asm("$4");
                    int spn;
                    edgePtr = ep;
                    drp = &draw;
                    z0 = 0;
                    o2 = vp + 2;
                    spn = 1;
                    asm volatile("" : "+r"(op), "+r"(drp), "+r"(z0), "+r"(spn) : "r"(o2)); /* DEBT(FAKE): volatile asm barrier only steers scheduling and regalloc */
                    olderPtr = op;
                    drawPtr = drp;
                    asm("");
                    nextPtr = &next;
                    asm("");
                    *((u_long128 *)&delta) = z0;
                    cursor++;
                      out2 = o2;
                         out1 = vp + 1;
                    asm("");
                    span = spn;
                    out0 = vp + 3;
                    vi = 3;
                }
            }
        }
spin:
        if (left <= 0) {
            cursor = (Vec *)q.points[1];
            goto spin; /* DEBT(GOTO): polling loop; structured while likely original */
        }
        goto first; /* DEBT(GOTO): rotated loop entry; structured loop likely original */
        do {
            do {
                {
                    register Vec *o2m asm("$6") = out0 + 2;
                    out1 = out0 + 1;
                    asm("" :  : "r"(o2m));
                    out2 = o2m;
                }
main:
                func_002DD0B0(nextPtr, cursor);
                {
                    register Vec *sp_ asm("$7") = sidePtr;
                    register Vec *dp_ asm("$3") = deltaPtr;
                    register Vec *pp_ asm("$4") = prevPtr;
                    asm("" : "+r"(pp_) : "r"(sp_), "r"(dp_));
                    section(dp_, sp_, nextPtr, pp_);
                }
                if (older.w <= 0.98f && prev.w <= 0.98f) {
                    register u16 i_m2 asm("$2") = vi - 2;
                    register u16 i_p1 asm("$3") = vi + 1;
                    register u16 i_m1 asm("$5") = vi - 1;
                    register u16 i_p2 asm("$6") = vi + 2;
                    register u16 i_m3 asm("$4");
                    register TrailPrim *gp asm("$4");
                    u16 pc;
                    asm("");
                    *((volatile u16 *)&faces->index[1]) = i_m2;
                    i_m3 = vi - 3;
                    *((volatile u16 *)&faces->index[3]) = i_p1;
                    *((volatile u16 *)&faces->secondIndex[1]) = i_m1;
                    *((volatile u16 *)&faces->secondIndex[3]) = i_p2;
                    *((volatile u16 *)&faces->index[2]) = vi;
                    *((volatile u16 *)&faces->secondIndex[2]) = vi;
                    *((volatile u32 *)&faces->secondColors[2]) = centerColor;
                    *((volatile u16 *)&faces->secondIndex[0]) = i_m3;
                    *((volatile u16 *)&faces->index[0]) = i_m3;
                    gp = group;
                    asm("" : "+r"(gp));
                    *((u32 *)&faces->secondColors[0]) = centerColor;
                    pc = gp->pc;
                    asm("");
                    *((volatile u32 *)&faces->colors[2]) = centerColor;
                    pc += 2;
                    *((volatile u32 *)&faces->colors[0]) = centerColor;
                    *((volatile u32 *)&faces->secondColors[3]) = edgeColor;
                    *((volatile u32 *)&faces->secondColors[1]) = edgeColor;
                    *((u32 *)&faces->colors[3]) = edgeColor;
                    *((u32 *)&faces->colors[1]) = edgeColor;
                    *((s16 *)&gp->pc) = pc;
                    faces++;
                }
                goto bottom; /* DEBT(GOTO): rotated loop branch; structured if/else likely original */
first:
                func_002DD0B0(nextPtr, cursor);
                {
                    register Vec *sp_ asm("$5") = sidePtr;
                    register Vec *dp_ asm("$6") = deltaPtr;
                    register Vec *pp_ asm("$7") = prevPtr;
                    asm("" : "+r"(pp_) : "r"(sp_), "r"(dp_));
                    section(dp_, sp_, nextPtr, pp_);
                }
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
                goto tail; /* DEBT(GOTO): rotated loop branch; structured if/else likely original */
bottom:
                {
                    float py = prev.y;
                    Vec *a0_o = out0;
                    float c01 = 0.1f;
                    float px = prev.x;
                    float pz;
                    Vec *a1_c;
                    asm("" :  : "f"(c01), "f"(px));
                    out0 += 3;
                    asm("");
                    py -= c01;
                    pz = prev.z;
                    a1_c = centerPtr;
                    asm("" : "+f"(pz), "+r"(a1_c));
                    vi += 3;
                    *((float *)&center.x) = px;
                    *((float *)&center.z) = pz;
                    *((float *)&center.w) = prev.w;
                    center.y = py;
                    func_002DD0B0(a0_o, a1_c);
                }
                edge.y = center.y;
                edge.x = center.x + side.x * 4.0f * (1.0f - prev.w);
                edge.z = center.z + side.z * 4.0f * (1.0f - prev.w);
                func_002DD0B0(out1, edgePtr);
                edge.x = center.x - side.x * 4.0f * (1.0f - prev.w);
                edge.z = center.z - side.z * 4.0f * (1.0f - prev.w);
                func_002DD0B0(out2, edgePtr);
tail:
                func_002DD0B0(olderPtr, prevPtr);
                cursor++;
                func_002DD0B0(prevPtr, nextPtr);
                /* DEBT(ORDER): Recompute edge addresses after copying the previous sample. */
                asm("" : "+r"(out0));
            } while (--left > 0);
            {
                /* DEBT(REG): Hold the trailing negative-edge address in a3 across the span exit. */
                register Vec *o2e asm("$7") = out0 + 2;
                asm("" : "+r"(o2e));
                out1 = out0 + 1;
                out2 = o2e;
            }
            goto check_span; /* DEBT(GOTO): rotated loop entry; structured loop likely original */
            do {
                {
                    int sp_i = span;
                    sp_i++;
                    span = sp_i;
                }
check_span:
                {
                    /* DEBT(REG): Keep the span index in v1 across the limit check and reload. */
                    register int s asm("$3") = span;
                    if (s >= 2)
                        goto last; /* DEBT(GOTO): rotated loop exit; structured loop likely original */
                    cursor = (Vec *)q.points[1];
                    left = *(int *)((u8 *)sizes + (s << 2));
                    if (left > 0) {
                        span = s + 1;
                        goto main; /* DEBT(GOTO): rotated loop back-edge; structured loop likely original */
                    }
                }
            } while (1);
        } while (1);
last:
        func_002DD0B0(nextPtr, cursor);
        section(deltaPtr, sidePtr, nextPtr, prevPtr);
        if (older.w <= 0.98f && prev.w <= 0.98f) {
            register u16 i_m3 asm("$5") = vi - 3;
            register u16 i_m2 asm("$2") = vi - 2;
            register u16 i_p2 asm("$6") = vi + 2;
            register u16 i_p1 asm("$3") = vi + 1;
            register u16 i_m1 asm("$4") = vi - 1;
            register TrailPrim *gp asm("$7");
            u16 pc;
            asm("");
            *((volatile u16 *)&faces->index[1]) = i_m2;
            *((volatile u16 *)&faces->index[3]) = i_p1;
            *((volatile u16 *)&faces->secondIndex[0]) = i_m3;
            *((volatile u16 *)&faces->secondIndex[1]) = i_m1;
            *((volatile u16 *)&faces->secondIndex[3]) = i_p2;
            *((volatile u16 *)&faces->index[0]) = i_m3;
            *((volatile u16 *)&faces->index[2]) = vi;
            *((u16 *)&faces->secondIndex[2]) = vi;
            *((volatile u32 *)&faces->colors[0]) = centerColor;
            asm("" :  :  : "$7");
            gp = group;
            *((u32 *)&faces->colors[1]) = edgeColor;
            pc = gp->pc;
            asm("" :  : "r"(gp));
            *((volatile u32 *)&faces->secondColors[2]) = centerColor;
            pc += 2;
            *((volatile u32 *)&faces->secondColors[0]) = centerColor;
            *((volatile u32 *)&faces->colors[2]) = centerColor;
            *((volatile u32 *)&faces->secondColors[3]) = edgeColor;
            *((volatile u32 *)&faces->secondColors[1]) = edgeColor;
            *((volatile u32 *)&faces->colors[3]) = edgeColor;
            *((s16 *)&gp->pc) = pc;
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

        ((TrailPrim *)faces)->ptype = -1;
        {
            u32 fl = 0x404;
            register u8 mat asm("$6") = 0x44;
            u32 ctx;
            u32 col;
            u32 proj;
            asm("");
            ctx = D_00303550;
            col = 0x80808080;
            proj = e->projected;
            asm("" :  : "r"(mat));
            draw.flags = fl;
            draw.material = mat;
            {
                register Vec *vp asm("$5") = verts;
                register void *wp asm("$6") = (Matrix *)worldPtr;
                asm("" : "+r"(vp) : "m"(draw.flags), "m"(draw.material));
                draw.vertices = vp;
                asm("" : "+r"(col) : "m"(draw.vertices));
                draw.context = ctx;
                draw.color = col;
                asm("");
                draw.zero1C = 0;
                draw.normals = 0;
                draw.zeroC = 0;
                draw.offset = 0;
                draw.zero40 = 0;
                asm("" :  : "m"(draw.zero40));
                draw.projection[0] = wp;
            }
            if (proj) {
            func_002DD0C0(override, viewPtr);
            override[3].z -= 10.0f;
            func_002DCE38(override, D_01B009C0, override);
            draw.override = &override;
            } else {
                draw.override = 0;
            }
        }
        {
            register void *wp asm("$6");
            register void *pkt asm("$2");
            void *vp;
            register OmdH *hp asm("$4");
            TrailDraw *dp;
            u32 d3, d4 asm("$4"), d5 asm("$5");
            asm volatile("" : "=r"(d3), "=r"(d4), "=r"(d5)); /* DEBT(FAKE): volatile asm barrier only steers scheduling and regalloc */
            wp = (Matrix *)worldPtr;
            pkt = D_01B00048;
            asm("" :  : "r"(d3), "r"(d4), "r"(d5));
            hp = h;
            vp = (Matrix *)viewPtr;
            dp = drawPtr;
            asm volatile("" : "+r"(vp), "+r"(dp)); /* DEBT(FAKE): volatile asm barrier only steers scheduling and regalloc */
            *((void * volatile *)&draw.light) = vp;
            *((void * volatile *)&draw.projection[3]) = wp;
            *((void * volatile *)&draw.packet) = pkt;
            draw.projection[2] = wp;
            draw.projection[1] = wp;
            {
                void *ret = op1_md_draw(hp, dp);
                u32 e3, e4 asm("$4"), e5 asm("$5"), e6 asm("$6");
                asm volatile("" : "=r"(e3), "=r"(e4), "=r"(e5), "=r"(e6)); /* DEBT(FAKE): volatile asm barrier only steers scheduling and regalloc */
                D_01B00048 = ret;
                asm("" : : "r"(e3), "r"(e4), "r"(e5), "r"(e6));
            }
        }
    }
}