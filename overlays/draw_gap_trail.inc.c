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
    register Vec *out0 __asm__("$19");
    /* DEBT(REG): Keep the remaining sample count in s4 through the span switch. */
    register int left __asm__("$20");
    u32 centerColor;
    /* DEBT(REG): Preserve the edge color in s7 across both quad writes. */
    register u32 edgeColor __asm__("$23");
    /* Pinning out1 to fp also put the previous sample in fp, corrupting the strip. */
    Vec *out1;
    Vec *firstPoint;
    Vec *worldPtr, *viewPtr, *prevPtr;
    register int c0 __asm__("$4");
    Vec *nextPtr;
    trail = &e->trail->ring;
    if (trail->count < 2)
        return;
    q.ring = trail;
    QUERY_TRAIL(&q);
    sceVu0CopyVector(&tip, e->tip->world[3]);
    worldPtr = world;
    sceVu0MulMatrix(worldPtr, D_01B00A00, trailWorldMatrix(e));
    viewPtr = view;
    sceVu0MulMatrix(viewPtr, D_01B00980, trailWorldMatrix(e));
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
            register u32 cnt __asm__("$2") = trail->count;
            uptr mask;
            uptr fp_raw;
            int vc;
            OmdH *h1;
            register TrailPrim *g_v0 __asm__("$2");
            register u32 pa __asm__("$3");
            register u32 va __asm__("$4");
            register u8 alpha_v __asm__("$2");
            u16 pc1;
            register TrailPrim *g0 __asm__("$2");
            s8 pt;
            volatile OmdH *h2; /* DEBT(FAKE): volatile pointer only steers OmdH field store order */
            TrailPrim *g1;
            mask = ~(uptr)15u;
            fp_raw = (uptr)&h0->prim + 15;
            vc = cnt << 1;
            __asm__("" : "+r"(fp_raw), "+r"(vc), "+r"(mask));
            firstPoint = (Vec *)(fp_raw & mask);
            vc += cnt;
            verts = firstPoint;
            __asm__("" :  : "m"(verts));
            {
                s32 off = ((s32)(s16)vc) << 4;
                __asm__("");
                h1 = (OmdH *)GAP_TRAIL_HEADER;
                g_v0 = (TrailPrim *)((u8 *)firstPoint + off);
                __asm__("" :  : "r"(h1) : "$6");
            }
            group = g_v0;
            pa = (u8 *)g_v0 - (u8 *)h1;
            alpha_v = 0x44;
            __asm__("");
            va = (u8 *)firstPoint - (u8 *)h1;
            __asm__("");
            h1->blend.bytes.alpha = alpha_v;
            pc1 = 1;
            g0 = group;
            pt = 4;
            *((s32 *)&((OmdH *)GAP_TRAIL_HEADER)->flag) = 0;
            faces = (QuadPair *)(g0 + 1);
            f100 = 100.0f;
            __asm__ volatile("" : "+r"(pc1) : "f"(f100), "r"(pt), "r"(g0)); /* DEBT(FAKE): volatile asm barrier only steers scheduling and regalloc */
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
            g1->ptype = pt;
            g1->flag = 0;
            {
                register TrailEffect *e0 __asm__("$4");
                float op;
                register TrailEffect *e2 __asm__("$6");
                int c1;
                u32 rgb;
                register u32 alpha __asm__("$2");
                TrailPrim *g2;
                __asm__("");
                e0 = e;
                __asm__("" : "+r"(e0));
                g1->pc = 0;
                op = e0->gapOpacity;
                e2 = e;
                __asm__("" : "+r"(e2));
                op = op * f100;
                c1 = q.count[1];
                rgb = e2->center;
                edgeColor = e0->edge;
                __asm__ volatile("" : "+r"(edgeColor) : "r"(rgb)); /* DEBT(FAKE): volatile asm barrier only steers scheduling and regalloc */
                alpha = (u32)(s32)op;
                __asm__("" : "+r"(alpha));
                counts[1] = c1;
                g2 = group;
                __asm__ volatile("" : "+r"(g2)); /* DEBT(FAKE): volatile asm barrier only steers scheduling and regalloc */
                c0 = q.count[0];
                __asm__("");
                edge.w = f1_0;
                alpha <<= 24;
                g2->tex0 = 0;
                c0 -= 1;
                __asm__("" :  : "r"(c0));
                centerColor = rgb | alpha;
                counts[0] = c0;
            }
        }
    }
    cursor = (Vec *)q.points[0];
    {
        /* DEBT(REG): Keep &prev in a1 for the VU0 copy instruction. */
        register Vec *p1 __asm__("$5") = prevPtr;
        VU0_COPY_VEC_VF31(p1, cursor);
    }
    {
        int *sizes;
        Vec *out2;
        TrailDraw *drawPtr;
        Vec *deltaPtr, *sidePtr, *centerPtr;
        int span;
        Vec *edgePtr, *olderPtr;
        {
            register Vec *cp __asm__("$3") = &center;
            register int *sz __asm__("$6") = counts;
            register Vec *sp_ __asm__("$7");
            __asm__ volatile("" : "+r"(cp), "+r"(sz)); /* DEBT(FAKE): volatile asm barrier only steers scheduling and regalloc */
            centerPtr = cp;
            sp_ = &side;
            {
                register Vec *vp __asm__("$3") = verts;
                register Vec *dp __asm__("$2");
                register Vec *ep __asm__("$5");
                dp = &delta;
                ep = &edge;
                __asm__ volatile("" : "+r"(sp_), "+r"(dp), "+r"(ep)); /* DEBT(FAKE): volatile asm barrier only steers scheduling and regalloc */
                sizes = sz;
                sidePtr = sp_;
                __asm__("");
                left = c0;
                __asm__("");
                deltaPtr = dp;
                {
                    register Vec *op __asm__("$6") = &older;
                    register TrailDraw *drp __asm__("$7");
                    u_long128 z0;
                    register Vec *o2 __asm__("$4");
                    int spn;
                    edgePtr = ep;
                    drp = &draw;
                    z0 = 0;
                    o2 = vp + 2;
                    spn = 1;
                    __asm__ volatile("" : "+r"(op), "+r"(drp), "+r"(z0), "+r"(spn) : "r"(o2)); /* DEBT(FAKE): volatile asm barrier only steers scheduling and regalloc */
                    olderPtr = op;
                    drawPtr = drp;
                    __asm__("");
                    nextPtr = &next;
                    __asm__("");
                    *((u_long128 *)&delta) = z0;
                    cursor++;
                      out2 = o2;
                         out1 = vp + 1;
                    __asm__("");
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
                    register Vec *o2m __asm__("$6") = out0 + 2;
                    out1 = out0 + 1;
                    __asm__("" :  : "r"(o2m));
                    out2 = o2m;
                }
main:
                sceVu0CopyVector(nextPtr, cursor);
                {
                    register Vec *sp_ __asm__("$7") = sidePtr;
                    register Vec *dp_ __asm__("$3") = deltaPtr;
                    register Vec *pp_ __asm__("$4") = prevPtr;
                    __asm__("" : "+r"(pp_) : "r"(sp_), "r"(dp_));
                    section(dp_, sp_, nextPtr, pp_);
                }
                if (older.w <= 0.98f && prev.w <= 0.98f) {
                    register u16 i_m2 __asm__("$2") = vi - 2;
                    register u16 i_p1 __asm__("$3") = vi + 1;
                    register u16 i_m1 __asm__("$5") = vi - 1;
                    register u16 i_p2 __asm__("$6") = vi + 2;
                    register u16 i_m3 __asm__("$4");
                    register TrailPrim *gp __asm__("$4");
                    u16 pc;
                    __asm__("");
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
                    __asm__("" : "+r"(gp));
                    faces->secondColors[0] = centerColor;
                    pc = gp->pc;
                    __asm__("");
                    *((volatile u32 *)&faces->colors[2]) = centerColor;
                    pc += 2;
                    *((volatile u32 *)&faces->colors[0]) = centerColor;
                    faces->secondColors[3] = edgeColor;
                    faces->secondColors[1] = edgeColor;
                    faces->colors[3] = edgeColor;
                    faces->colors[1] = edgeColor;
                    gp->pc = pc;
                    faces++;
                }
                goto bottom; /* DEBT(GOTO): rotated loop branch; structured if/else likely original */
first:
                sceVu0CopyVector(nextPtr, cursor);
                {
                    register Vec *sp_ __asm__("$5") = sidePtr;
                    register Vec *dp_ __asm__("$6") = deltaPtr;
                    register Vec *pp_ __asm__("$7") = prevPtr;
                    __asm__("" : "+r"(pp_) : "r"(sp_), "r"(dp_));
                    section(dp_, sp_, nextPtr, pp_);
                }
                center.x = prev.x;
                center.z = prev.z;
                center.w = prev.w;
                center.y = prev.y - 0.1f;
                sceVu0CopyVector(firstPoint, centerPtr);
                edge.y = center.y;
                edge.x = center.x + side.x * 4.0f * (1.0f - prev.w);
                edge.z = center.z + side.z * 4.0f * (1.0f - prev.w);
                sceVu0CopyVector(out1, edgePtr);
                edge.x = center.x - side.x * 4.0f * (1.0f - prev.w);
                edge.z = center.z - side.z * 4.0f * (1.0f - prev.w);
                sceVu0CopyVector(out2, edgePtr);
                goto tail; /* DEBT(GOTO): rotated loop branch; structured if/else likely original */
bottom:
                {
                    float py = prev.y;
                    Vec *a0_o = out0;
                    float c01 = 0.1f;
                    float px = prev.x;
                    float pz;
                    Vec *a1_c;
                    __asm__("" :  : "f"(c01), "f"(px));
                    out0 += 3;
                    __asm__("");
                    py -= c01;
                    pz = prev.z;
                    a1_c = centerPtr;
                    __asm__("" : "+f"(pz), "+r"(a1_c));
                    vi += 3;
                    center.x = px;
                    center.z = pz;
                    center.w = prev.w;
                    center.y = py;
                    sceVu0CopyVector(a0_o, a1_c);
                }
                edge.y = center.y;
                edge.x = center.x + side.x * 4.0f * (1.0f - prev.w);
                edge.z = center.z + side.z * 4.0f * (1.0f - prev.w);
                sceVu0CopyVector(out1, edgePtr);
                edge.x = center.x - side.x * 4.0f * (1.0f - prev.w);
                edge.z = center.z - side.z * 4.0f * (1.0f - prev.w);
                sceVu0CopyVector(out2, edgePtr);
tail:
                sceVu0CopyVector(olderPtr, prevPtr);
                cursor++;
                sceVu0CopyVector(prevPtr, nextPtr);
                /* DEBT(ORDER): Recompute edge addresses after copying the previous sample. */
                __asm__("" : "+r"(out0));
            } while (--left > 0);
            {
                /* DEBT(REG): Hold the trailing negative-edge address in a3 across the span exit. */
                register Vec *o2e __asm__("$7") = out0 + 2;
                __asm__("" : "+r"(o2e));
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
                    register int s __asm__("$3") = span;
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
        sceVu0CopyVector(nextPtr, cursor);
        section(deltaPtr, sidePtr, nextPtr, prevPtr);
        if (older.w <= 0.98f && prev.w <= 0.98f) {
            register u16 i_m3 __asm__("$5") = vi - 3;
            register u16 i_m2 __asm__("$2") = vi - 2;
            register u16 i_p2 __asm__("$6") = vi + 2;
            register u16 i_p1 __asm__("$3") = vi + 1;
            register u16 i_m1 __asm__("$4") = vi - 1;
            register TrailPrim *gp __asm__("$7");
            u16 pc;
            __asm__("");
            *((volatile u16 *)&faces->index[1]) = i_m2;
            *((volatile u16 *)&faces->index[3]) = i_p1;
            *((volatile u16 *)&faces->secondIndex[0]) = i_m3;
            faces->secondIndex[1] = i_m1;
            faces->secondIndex[3] = i_p2;
            faces->index[0] = i_m3;
            faces->secondIndex[2] = vi;
            faces->index[2] = vi;
            *((volatile u32 *)&faces->colors[0]) = centerColor;
            __asm__("" :  :  : "$7");
            gp = group;
            faces->colors[1] = edgeColor;
            pc = gp->pc;
            __asm__("" :  : "r"(gp));
            *((volatile u32 *)&faces->secondColors[2]) = centerColor;
            pc += 2;
            *((volatile u32 *)&faces->secondColors[0]) = centerColor;
            *((volatile u32 *)&faces->colors[2]) = centerColor;
            faces->secondColors[1] = edgeColor;
            faces->colors[3] = edgeColor;
            faces->secondColors[3] = edgeColor;
            gp->pc = pc;
            faces++;
        }
        center.x = prev.x;
        center.z = prev.z;
        center.w = prev.w;
        center.y = prev.y - 0.1f;
        sceVu0CopyVector(out0, centerPtr);
        edge.y = center.y;
        edge.x = center.x + side.x * 4.0f * (1.0f - prev.w);
        edge.z = center.z + side.z * 4.0f * (1.0f - prev.w);
        sceVu0CopyVector(out1, edgePtr);
        edge.x = center.x - side.x * 4.0f * (1.0f - prev.w);
        edge.z = center.z - side.z * 4.0f * (1.0f - prev.w);
        sceVu0CopyVector(out2, edgePtr);

        ((TrailPrim *)faces)->ptype = -1;
        {
            u32 fl = 0x404;
            register u8 mat __asm__("$6") = 0x44;
            void *ctx;
            u32 col;
            u32 proj;
            __asm__("");
            ctx = g_SgPacketPtr;
            col = 0x80808080;
            proj = e->projected;
            __asm__("" :  : "r"(mat));
            draw.flags = fl;
            draw.material = mat;
            {
                register Vec *vp __asm__("$5") = verts;
                register void *wp __asm__("$6") = (Matrix *)worldPtr;
                __asm__("" : "+r"(vp) : "m"(draw.flags), "m"(draw.material));
                draw.vertices = vp;
                __asm__("" : "+r"(col) : "m"(draw.vertices));
                draw.context = ctx;
                draw.color = col;
                __asm__("");
                draw.zero1C = 0;
                draw.normals = 0;
                draw.zeroC = 0;
                draw.offset = 0;
                draw.zero40 = 0;
                __asm__("" :  : "m"(draw.zero40));
                draw.projection[0] = wp;
            }
            if (proj) {
            sceVu0CopyMatrix(override, viewPtr);
            override[3].z -= 10.0f;
            sceVu0MulMatrix(override, D_01B009C0, override);
            draw.override = &override;
            } else {
                draw.override = 0;
            }
        }
        {
            /* DEBT(REG): Keep projection/packet/header/light/request pointers in a2/v0/v1/a0/a1 across D_01B00048 load so lui picks a3. */
            register void *wp __asm__("$6");
            register void *pkt __asm__("$2");
            register void *vp __asm__("$3");
            register OmdH *hp __asm__("$4");
            register TrailDraw *dp __asm__("$5");
            wp = (Matrix *)worldPtr;
            pkt = D_01B00048;
            hp = h;
            vp = (Matrix *)viewPtr;
            dp = drawPtr;
            __asm__ volatile("" : "+r"(vp), "+r"(dp), "+r"(hp)); /* DEBT(ORDER): keep light, request, and header loads before the final draw stores */
            draw.projection[1] = wp;
            draw.projection[2] = wp;
            draw.light = vp;
            draw.projection[3] = wp;
            draw.packet = pkt;
            {
                void *ret = op1_md_draw(hp, dp);
                u32 e3, e4 __asm__("$4"), e5 __asm__("$5"), e6 __asm__("$6");
                __asm__ volatile("" : "=r"(e3), "=r"(e4), "=r"(e5), "=r"(e6)); /* DEBT(FAKE): volatile asm barrier only steers scheduling and regalloc */
                D_01B00048 = ret;
                __asm__("" : : "r"(e3), "r"(e4), "r"(e5), "r"(e6));
            }
        }
    }
}