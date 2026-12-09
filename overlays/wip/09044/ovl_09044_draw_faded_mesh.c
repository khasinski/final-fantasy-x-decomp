#include "common.h"
#include "vu0.h"
typedef unsigned long U64;
typedef float Vec[4] __attribute__((aligned(16)));
typedef union {
    u_long128 q;
    U64 d[2];
    u32 w[4];
    int i[4];
    u16 h[8];
    u8 b[16];
    float f[4];
} Q;
typedef struct {
    u32 pad, groups, vertices, normals;
    s16 faces, nvertices, nnormals;
    u8 blend0, blend1;
} Mesh;
typedef struct {
    u8 flags;
    s8 type;
    s16 count;
    u32 color, tex0lo, tex0hi;
    u8 pad[16];
} Group;
typedef struct {
    u16 vertex[3], spare;
    struct {
        s16 s, t;
    } uv[3];
    u16 normal[3], unused;
} Face;
typedef struct {
    Vec xyz;
    u32 extras[3], fog;
} Projected;
typedef struct {
    u8 pad[0x44];
    float level;
} FadeControl;
typedef struct {
    Vec min, max;
} Bounds;
typedef struct {
    Q st, color, xyzf;
} PacketVertex;
typedef struct {
    Q dma, giftag;
    PacketVertex vertices[8 * 3];
    u8 unused[0x800 - 2 * sizeof(Q) - 24 * sizeof(PacketVertex)];
} FaceBank;
typedef union {
    u8 bytes[0x1800];
    struct {
        u8 beforeMaterial[0x100];
        Q material[6];
        u8 beforeFaceTags[0x80];
        Q untexturedTag, faceTag;
        u8 beforeBatch[0xc0];
        u16 batchBytes, batchQwords;
        u8 beforeColor[0x1c];
        Vec groupColor;
        u8 beforeContext[0x10];
        Q context[5];
        Vec colorScale;
        Q textureOffset;
        Vec tint;
        u8 beforeTransformed[0x10];
        Vec *lighting;
        Projected *projected;
        u8 beforeWeights[0x68];
        Vec *weights;
        u8 beforeRange[0xc];
        float lowerY, centerY, upperY, unused41C, lowerRadius, unused424, upperRadius;
        u8 beforeBanks[0x800 - 0x42c];
        FaceBank banks[2];
    } layout;
} Scratch;
typedef char AssertBanks[(offsetof(Scratch, layout.banks) == 0x800) ? 1 : -1];
typedef char AssertScratch[(sizeof(Scratch) == 0x1800) ? 1 : -1];
extern Q D_006F2D90[], D_004F43A0[];
extern int D_003F3900[], D_006F2E60[];
extern Scratch *func_002B3888(int);
extern void func_002B39C0(int);
extern u32 func_002B7320(void);
extern void func_002D10D8(Mesh *, Q *, Scratch *), func_01B02E48(Mesh *, Q *, Scratch *);
static inline u_long128 rgba(u32 x) {
    u_long128 a;
    MMI_OP2Z("pextlb", a, x);
    MMI_OP2Z("pextlh", a, a);
    return a;
}
static inline void wait_gif(void)
{
    volatile u32 *channel = (volatile u32 *)0x1000a000;
    while (channel[0] & 0x100) {
    }
}

static inline void start_gif(Q *packet)
{
    volatile u32 *channel = (volatile u32 *)0x1000a000;
    if (channel[12] != 0xffffffff)
        channel[12] = (u32)packet | 0x80000000;
    channel[8] = 0;
    channel[0] = 0x105;
}

static inline u_long128 stcoord(s16 s, s16 t, Q *offset) {
    Q q;
    q.i[0] = s;
    q.i[1] = t;
    q.i[2] = 4096;
    q.i[3] = 0;
    MMI_OP3("paddw", q.q, q.q, offset->q);
    return q.q;
}
#define AT(off) (work->bytes + (off))
#define QU(off) (*(Q *)AT(off))
#define WORD(off) (*(u32 *)AT(off))
#define SCALAR(off) (*(float *)AT(off))
void func_01B03078(Mesh *mesh, Q *ctx, void *unused, FadeControl *fade, Bounds *bounds) {
    Scratch *work = func_002B3888(0x1800);
    Q *args = work->layout.context;
    float height, center, radius;
    u32 env, flags;
    u_long128 packed;
    Projected *projected;
    Vec *lighting, *weights;
    Group *group;
    int k;
    for (k = 0; k < 5; k++)
        args[k].q = ctx[k].q;
    work->layout.untexturedTag.q = 0;
    height = bounds->max[1] - bounds->min[1];
    center = bounds->max[1] - (height * fade->level) * (1.0f / 256.0f);
    radius = height * 0.05f;
    work->layout.lowerY = center - radius;
    work->layout.centerY = center;
    work->layout.upperY = center + radius;
    work->layout.lowerRadius = work->layout.upperRadius = radius;
    WORD(0x338) = (u32)mesh + mesh->vertices;
    WORD(0x33c) = (u32)mesh + mesh->normals;
    VU0_QMTC2(31, rgba(WORD(0x318)));
    packed = 0x3c000000;
    MMI_OP3("pextlw", packed, packed, packed);
    MMI_OP3("pextlw", packed, packed, packed);
    VU0_QMTC2(30, packed);
    VU0_OP("vitof0.xyzw $vf31,$vf31");
    VU0_OP("vmul.xyzw $vf31,$vf31,$vf30");
    VU0_SQC2(31, 0x350, work);
    env = func_002B7320();
    VU0_QMTC2(31, rgba(WORD(0x31c)));
    VU0_OP("vitof0.xyzw $vf31,$vf31");
    VU0_QMTC2(30, rgba(env));
    VU0_OP("vitof0.xyzw $vf30,$vf30");
    flags = *AT(0x34c);
    MMI_OP3("pextlw", packed, flags, flags);
    MMI_OP3("pextlw", packed, packed, packed);
    VU0_QMTC2(29, packed);
    VU0_QMTC2(28, 0x3c000000);
    VU0_OP("vitof0.xyzw $vf29,$vf29");
    VU0_OP("vmulx.xyzw $vf29,$vf29,$vf28x");
    VU0_OP("vsub.w $vf29,$vf0,$vf29");
    VU0_OP("vmulw.xyzw $vf31,$vf31,$vf29w");
    VU0_OP("vmulx.xyzw $vf30,$vf30,$vf29x");
    VU0_OP("vadd.xyzw $vf31,$vf31,$vf30");
    VU0_SQC2(31, 0x370, work);
    projected = (Projected *)WORD(0x304);
    lighting = (Vec *)(projected + mesh->nvertices);
    weights = lighting + mesh->nnormals;
    work->layout.projected = projected;
    work->layout.lighting = lighting;
    work->layout.weights = weights;
    func_002D10D8(mesh, args, work);
    func_01B02E48(mesh, args, work);
    work->layout.material[0].d[0] = 0x70000005;
    work->layout.material[0].d[1] = 0;
    work->layout.material[1].d[0] = 0x4000000000008001UL;
    work->layout.material[1].d[1] = 0xeeeeeeee;
    work->layout.material[2].d[1] = 6;
    group = (Group *)((u8 *)mesh + mesh->groups);
    projected = work->layout.projected;
    lighting = work->layout.lighting;
    work->layout.material[3].w[0] = args[0].h[4] ? args[0].b[8] : mesh->blend0;
    work->layout.material[3].w[1] = args[0].h[4] ? args[0].b[9] : mesh->blend1;
    work->layout.material[3].d[1] = 0x42;
    work->layout.material[4].q = D_006F2D90[3].q;
    work->layout.material[5].d[0] = 5;
    work->layout.material[5].d[1] = 8;
    VU0_LQC2(27, 0x30, D_004F43A0);
    VU0_LQC2(28, 0x40, D_004F43A0);
    VU0_LQC2(29, 0x50, D_004F43A0);
    while (group->type == 16) {
        int bank = 0, remaining;
        Face *face;
        U64 tex;
        work->layout.faceTag.d[0] = 0x903dc00000008001UL;
        work->layout.untexturedTag.d[0] = 0x9035c00000008001UL;
        work->layout.faceTag.d[1] = work->layout.untexturedTag.d[1] = 0x412412412UL;
        VU0_QMTC2(31, rgba(group->color));
        VU0_OP("vitof0.xyzw $vf31,$vf31");
        VU0_SQC2(31, 0x2e0, work);
        work->layout.material[2].w[0] = group->tex0lo + args[0].h[6];
        work->layout.material[2].w[1] = group->tex0hi + ((u32)args[0].h[7] << 5);
        tex = work->layout.material[2].d[0];
        work->layout.textureOffset.q = 0;
        for (k = 0; k < 2; k++) {
            int dimension = D_003F3900[(tex >> (26 + 4 * k)) & 15];
            int off = args[1].i[k];
            work->layout.textureOffset.i[k] = ((off % (dimension << 16)) >> 4) / dimension;
        }
        wait_gif();
        start_gif(&work->layout.material[0]);
        remaining = group->count;
        face = (Face *)(group + 1);
        D_006F2E60[1] += remaining;
        flags = WORD(0x300);
        work->layout.batchQwords = (work->layout.faceTag.b[7] >> 4) + 2;
        work->layout.batchBytes = work->layout.batchQwords << 4;
        VU0_QMTC2(19, rgba(0));
        VU0_QMTC2(20, rgba(0xffffffff));
        VU0_OP("vitof0.xyzw $vf19,$vf19");
        VU0_OP("vitof0.xyzw $vf20,$vf20");
        while (remaining) {
            FaceBank *base;
            PacketVertex *out;
            int accepted = 0;
            bank ^= 1;
            base = &work->layout.banks[bank];
            base->giftag.q = work->layout.faceTag.q;
            out = base->vertices;
            do {
                int clip;
                Projected *a = &projected[face->vertex[0]], *b = &projected[face->vertex[1]],
                          *c = &projected[face->vertex[2]];
                VU0_LQC2(15, 0, a);
                VU0_LQC2(16, 0, b);
                VU0_LQC2(17, 0, c);
                if (flags & 16) {
                    Q cross;
                    VU0_OP("vsub.xyzw $vf7,$vf15,$vf16");
                    VU0_OP("vsub.xyzw $vf8,$vf17,$vf16");
                    VU0_OP("vopmula.xyz ACC,$vf7,$vf8");
                    VU0_OP("vopmsub.xyz $vf9,$vf8,$vf7");
                    VU0_OP("vftoi4.z $vf9,$vf9");
                    VU0_QMFC2(cross.q, 9);
                    if (cross.i[2] <= 0)
                        goto next;
                }
                VU0_OP("vsub.xyz $vf1,$vf15,$vf27");
                VU0_OP("vsub.xyz $vf2,$vf16,$vf27");
                VU0_OP("vsub.xyz $vf3,$vf17,$vf27");
                VU0_OP("vnop");
                VU0_OP("vmax.xyz $vf5,$vf1,$vf2");
                VU0_OP("vmax.xyz $vf5,$vf5,$vf3");
                VU0_OP("vmini.xyz $vf6,$vf1,$vf2");
                VU0_OP("vmini.xyz $vf6,$vf6,$vf3");
                VU0_OP("vclipw.xy $vf5,$vf28w");
                VU0_OP("vclipw.xy $vf6,$vf28w");
                VU0_OP("vclipw.xy $vf5,$vf29w");
                VU0_OP("vclipw.xy $vf6,$vf29w");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_CFC2(clip, 18);
                VU0_OP("vclipw.z $vf5,$vf27w");
                VU0_OP("vclipw.z $vf6,$vf27w");
                if (clip & 0x28514a)
                    goto next;
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_CFC2(clip, 18);
                if (clip & 0x810)
                    goto next;
                weights = work->layout.weights;
                VU0_LQC2(6, 0, weights[face->vertex[0]]);
                VU0_LQC2(7, 0, weights[face->vertex[1]]);
                VU0_LQC2(8, 0, weights[face->vertex[2]]);
                VU0_LQC2(22, 0, lighting[face->normal[0]]);
                VU0_LQC2(23, 0, lighting[face->normal[1]]);
                VU0_LQC2(24, 0, lighting[face->normal[2]]);
                VU0_LQC2(1, 0x2e0, work);
                VU0_LQC2(2, 0x2e0, work);
                VU0_LQC2(3, 0x2e0, work);
                VU0_LQC2(9, 0x370, work);
                VU0_LQC2(10, 0x350, work);
                VU0_OP("vmul.xyz $vf1,$vf1,$vf22");
                VU0_OP("vmul.xyz $vf2,$vf2,$vf23");
                VU0_OP("vmul.xyz $vf3,$vf3,$vf24");
                VU0_OP("vmul.xyzw $vf1,$vf1,$vf10");
                VU0_OP("vmul.xyzw $vf2,$vf2,$vf10");
                VU0_OP("vmul.xyzw $vf3,$vf3,$vf10");
                VU0_OP("vadd.xyzw $vf1,$vf1,$vf9");
                VU0_OP("vadd.xyzw $vf2,$vf2,$vf9");
                VU0_OP("vadd.xyzw $vf3,$vf3,$vf9");
                VU0_OP("vmulx.xyzw $vf1,$vf1,$vf6x");
                VU0_OP("vmulx.xyzw $vf2,$vf2,$vf7x");
                VU0_OP("vmulx.xyzw $vf3,$vf3,$vf8x");
                VU0_OP("vmini.xyzw $vf1,$vf1,$vf20");
                VU0_OP("vmini.xyzw $vf2,$vf2,$vf20");
                VU0_OP("vmini.xyzw $vf3,$vf3,$vf20");
                VU0_OP("vmax.xyzw $vf1,$vf1,$vf19");
                VU0_OP("vmax.xyzw $vf2,$vf2,$vf19");
                VU0_OP("vmax.xyzw $vf3,$vf3,$vf19");
                VU0_OP("vftoi0.xyzw $vf1,$vf1");
                VU0_OP("vftoi0.xyzw $vf2,$vf2");
                VU0_OP("vftoi0.xyzw $vf3,$vf3");
                VU0_SQC2(1, 16, out);
                VU0_SQC2(2, 64, out);
                VU0_SQC2(3, 112, out);
                VU0_QMTC2(1, stcoord(face->uv[0].s, face->uv[0].t, &work->layout.textureOffset));
                VU0_QMTC2(2, stcoord(face->uv[1].s, face->uv[1].t, &work->layout.textureOffset));
                VU0_QMTC2(3, stcoord(face->uv[2].s, face->uv[2].t, &work->layout.textureOffset));
                VU0_OP("vitof12.xyz $vf1,$vf1");
                VU0_OP("vitof12.xyz $vf2,$vf2");
                VU0_OP("vitof12.xyz $vf3,$vf3");
                VU0_OP("vmulw.xyz $vf4,$vf1,$vf15w");
                VU0_OP("vmulw.xyz $vf5,$vf2,$vf16w");
                VU0_OP("vmulw.xyz $vf6,$vf3,$vf17w");
                VU0_SQC2(4, 0, out);
                VU0_SQC2(5, 48, out);
                VU0_SQC2(6, 96, out);
                VU0_OP("vftoi4.xyzw $vf15,$vf15");
                VU0_OP("vftoi4.xyzw $vf16,$vf16");
                VU0_OP("vftoi4.xyzw $vf17,$vf17");
                VU0_SQC2(15, 32, out);
                VU0_SQC2(16, 80, out);
                VU0_SQC2(17, 128, out);
                out[0].xyzf.w[3] = a->fog;
                out[1].xyzf.w[3] = b->fog;
                out[2].xyzf.w[3] = c->fog;
                out += 3;
                accepted++;
            next:
                remaining--;
                face++;
            } while (remaining > 0 && accepted < 8);
            if (accepted) {
                int registersPerTriangle;
                wait_gif();
                /* One PACKED loop emits the three vertices of a triangle.
                 * Each vertex contributes ST, RGBAQ and XYZF2. */
                registersPerTriangle = base->giftag.b[7] >> 4;
                base->giftag.b[0] = accepted;
                base->dma.q = 0;
                base->dma.b[3] = 0x70;
                base->dma.h[0] = accepted * registersPerTriangle + 1;
                start_gif(&base->dma);
            }
        }
        group = (Group *)face;
    }
    wait_gif();
    func_002B39C0(0x1800);
}
