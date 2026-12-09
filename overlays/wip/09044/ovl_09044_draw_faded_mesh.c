#include "mesh_work.h"

typedef struct {
    u8 pad[0x44];
    float level;
} FadeControl;
typedef struct {
    Vec min, max;
} Bounds;

extern Q D_006F2D90[];
extern int D_003F3900[];
extern void func_002D10D8(Mesh *, Q *, Scratch *), func_01B02E48(Mesh *, Q *, Scratch *);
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
    work->layout.batchState.untexturedTag.q = 0;
    height = bounds->max[1] - bounds->min[1];
    center = bounds->max[1] - (height * fade->level) * (1.0f / 256.0f);
    radius = height * 0.05f;
    work->layout.range.fade.lowerY = center - radius;
    work->layout.range.fade.centerY = center;
    work->layout.range.fade.upperY = center + radius;
    work->layout.range.fade.lowerRadius = work->layout.range.fade.upperRadius = radius;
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
    work->layout.attributes.weights = weights;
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
        work->layout.batchState.untexturedTag.d[0] = 0x9035c00000008001UL;
        work->layout.faceTag.d[1] = work->layout.batchState.untexturedTag.d[1] = 0x412412412UL;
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
#include "emit_lit_faces.inc.c"
    }
    wait_gif();
    func_002B39C0(0x1800);
}
