#include "mesh_work.h"



typedef struct {
    u8 pad00[0x94];
    float limitY, limitZ;
} SelectionObject;
typedef struct ScriptSub ScriptSub;
typedef struct {
    u32 flags;
    Projected *projected;
    u8 pad08[0x10];
    u32 colorScale, tint;
    Vec *projection, *normalMatrix, *lightMatrix, *selectionMatrix;
    u8 pad30[8];
    Vec *positions, *normals;
    u32 pad40;
    Vec *depthMatrix;
    u32 pad48;
    u8 ambientMix;
    u8 pad4d[3];
} MeshRequest;
extern MeshRequest *func_002B73D8(Mesh *, MeshRequest *, Scratch *);
extern void func_002D0AF0(Vec *, Vec *, Vec *);
extern void func_002D0F58(Mesh *, MeshRequest *, Scratch *);
extern Q D_00703FA0[];

/* One transformed coordinate contributes a linear fade beyond the threshold.
 * NaNs follow the same unordered-comparison path as c.le.s on the EE. */
static inline float coordinate_weight(float coordinate, float limit, float rate,
                               unsigned index, unsigned short *selected)
{
    float weight;
    if (coordinate <= limit)
        return 1.0f;
    weight = 1.0f + (limit - coordinate) * rate;
    if (weight <= 0.0f)
        return 0.0f;
    *selected = index;
    return weight;
}

/* Draw contiguous type-16 groups and return the last vertex in either fade band.
 * 5C48 passes its script subobject as the third argument and its selection
 * matrix both as the fifth argument and through context+0x2C. The kernel
 * reads the matrix through the context. The caller treats index zero as empty. */
int func_01B05F98(Mesh *mesh, MeshRequest *context, ScriptSub *sub,
                   SelectionObject *object, Vec *selectionMatrix)
{
    Scratch *work = func_002B3888(0x1800);
    MeshRequest *args;
    u32 env, flags;
    u_long128 packed;
    Projected *projected;
    Vec *lighting, *weights, *positions, *primary, *secondary;
    Group *group;
    unsigned k, n;
    mesh->flags |= 4;
    args = func_002B73D8(mesh, context, work);
    VU0_QMTC2(31, rgba(args->colorScale));
    packed = 0x3c000000;
    MMI_OP3("pextlw", packed, packed, packed);
    MMI_OP3("pextlw", packed, packed, packed);
    VU0_QMTC2(30, packed);
    VU0_OP("vitof0.xyzw $vf31,$vf31");
    VU0_OP("vmul.xyzw $vf31,$vf31,$vf30");
    VU0_SQC2(31, 0x350, work);
    env = func_002B7320();
    VU0_QMTC2(31, rgba(args->tint));
    VU0_OP("vitof0.xyzw $vf31,$vf31");
    VU0_QMTC2(30, rgba(env));
    VU0_OP("vitof0.xyzw $vf30,$vf30");
    flags = args->ambientMix;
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

    work->layout.range.selection.limitY = object->limitY;
    work->layout.range.selection.limitZ = object->limitZ;
    work->layout.range.selection.rateY = work->layout.range.selection.rateZ = 0.05f;
    projected = args->projected;
    lighting = (Vec *)(projected + mesh->nvertices);
    weights = lighting + mesh->nnormals;
    work->layout.projected = projected;
    work->layout.lighting = lighting;
    work->layout.attributes.weights = weights;
    func_002D0AF0((Vec *)(work->bytes + 0x2c0), args->lightMatrix, args->selectionMatrix);
    weights = work->layout.attributes.weights;
    VU0_OP("vmove.xyzw $vf28,$vf0");
    primary = args->projection;
    secondary = args->selectionMatrix;
    VU0_LQC2(24,0,primary);
    VU0_LQC2(25,16,primary);
    VU0_LQC2(26,32,primary);
    VU0_LQC2(27,48,primary);
    VU0_LQC2(20,0,secondary);
    VU0_LQC2(21,16,secondary);
    VU0_LQC2(22,32,secondary);
    VU0_LQC2(23,48,secondary);
    /* Each vertex has a 32-byte projection and a separate 16-byte weight slot. */
    n = (u16)mesh->nvertices;
    positions = args->positions;
    projected = work->layout.projected;
    VU0_LQC2(12,16,D_00703FA0);
    work->layout.selectedVertex = 0;
    args->depthMatrix = args->projection;
    for (k = 0; k < n; k++) {
        Q transformed;
        float zWeight, yWeight;
        int status;
        VU0_LQC2(28,0,positions[k]);
        VU0_OP("vmove.w $vf28,$vf0");
        MESH_TRANSFORM_POINT(20,21,22,23,31);
        VU0_QMFC2(transformed.q,31);
        zWeight = coordinate_weight(transformed.f[2], work->layout.range.selection.limitZ,
                                    work->layout.range.selection.rateZ, k, &work->layout.selectedVertex);
        yWeight = coordinate_weight(transformed.f[1], work->layout.range.selection.limitY,
                                    work->layout.range.selection.rateY, k, &work->layout.selectedVertex);
        /* Either coordinate can select this index before the weights are multiplied. */
        weights[k][0] = zWeight * yWeight;
        MESH_TRANSFORM_POINT(24,25,26,27,31);
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vdiv Q,$vf0w,$vf31w");
        VU0_CFC2(status,17);
        VU0_SQC2(0,0,&projected[k]);
        if (!(status & 17)) {
            VU0_OP("vmulx.w $vf14,$vf31,$vf12x");
            VU0_OP("vadd.w $vf14,$vf14,$vf12");
            VU0_OP("vminiw.w $vf14,$vf14,$vf12w");
            VU0_OP("vmaxy.w $vf14,$vf14,$vf12y");
            VU0_OP("vftoi4.xyzw $vf14,$vf14");
            VU0_SQC2(14,16,&projected[k]);
            VU0_OP("vwaitq");
            VU0_OP("vmulq.xyz $vf29,$vf31,Q");
            VU0_OP("vmulq.w $vf29,$vf0,Q");
            VU0_SQC2(29,0,&projected[k]);
        }
    }
    func_002D0F58(mesh,args,work);
    group = (Group *)((u8 *)mesh + mesh->groups);
    projected = work->layout.projected;
    lighting = work->layout.lighting;
    VU0_LQC2(27, 0x30, D_004F43A0);
    VU0_LQC2(28, 0x40, D_004F43A0);
    VU0_LQC2(29, 0x50, D_004F43A0);
    while (group->type == 16) {
        int bank = 0, remaining;
        Face *face;

        work->layout.faceTag.d[0] = 0x903dc00000008001UL;
        work->layout.faceTag.d[1] = 0x412412412UL;
        work->layout.groupColor[0] = work->layout.groupColor[1] =
            work->layout.groupColor[2] = work->layout.groupColor[3] = 128.0f;
        work->layout.material[2].w[0] = group->tex0lo;
        work->layout.material[2].w[1] = group->tex0hi;
        work->layout.textureOffset.q = 0;
#define MESH_FACE_ST(uv, offset) mesh_signed_st((uv).halves.s, (uv).halves.t, offset)
#include "emit_lit_faces.inc.c"
#undef MESH_FACE_ST
    }
    wait_gif();
    func_002B39C0(0x1800);
    return work->layout.selectedVertex;
}
