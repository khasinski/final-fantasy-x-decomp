#include "vu0.h"
#include "ffx/t2.h"
typedef float ShardVec[4] __attribute__((aligned(16)));
typedef ShardVec ShardMatrix[4];
typedef R2Qw ShardQword;
/* OMD type 3 uses a 40-byte per-triangle record after the 16-byte primitive header. */
typedef struct {
    u8 colors[12];
    u16 vertex[3];
    u16 pad12;
    s16 uv[3][2];
    u16 normal[3];
    u16 pad26;
} ShardTriangle;
enum { QWORDS_PER_FACE = 34, FACES_PER_BANK = 10 };
extern void GET_PROJECTION_MATRICES(ShardMatrix, ShardMatrix);
extern void GET_FOG_VECTORS(ShardVec, s32 *);
extern void PROJECT_VERTICES(s16 *, float *, int, int);
#include "textured_mesh_matrix.h"
/* Check the projected triangle against the screen limits in vf20 and vf21. */
static inline int clip_status(void)
{
    int status;
    VU0_OP("vnop");
    VU0_OP("ctc2 $0, $vi16");
    VU0_OP("vsub.xyw $vf30, $vf22, $vf21");
    VU0_OP("vsub.xy $vf30, $vf20, $vf22");
    VU0_OP("vsub.xyw $vf30, $vf23, $vf21");
    VU0_OP("vsub.xy $vf30, $vf20, $vf23");
    VU0_OP("vsub.xyw $vf30, $vf24, $vf21");
    VU0_OP("vsub.xy $vf30, $vf20, $vf24");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_CFC2(status, 16);
    return status;
}

static inline ShardQword *bank_address(int n) { return (ShardQword *)(n ? 0x70002000 : 0x70000000); }

static inline void load_uv(const s16 uv[2])
{
    int s = (s16)uv[0], t = (s16)uv[1];
    u_long128 sq, tq, packed;
    MMI_OP3("pextlw", sq, 4096, s);
    MMI_OP3Z("pextlw", tq, t);
    MMI_OP3("pextlw", packed, tq, sq);
    VU0_QMTC2(31, packed);
    VU0_OP("vitof12.xyzw $vf31,$vf31");
}

static inline void load_normal(const s16 v[3])
{
    u_long128 a, b;
    MMI_OP3("pextlw", a, (int)v[2], (int)v[0]);
    MMI_OP3("pextlw", b, 4096, (int)v[1]);
    MMI_OP3("pextlw", a, b, a);
    VU0_QMTC2(18, a);
    VU0_OP("vitof12.xyzw $vf18,$vf18");
}
#define EMIT(vf, k)                                                                                          \
    do {                                                                                                     \
        ShardQword *first = packet + 3 + 3 * k, *second = first + 11, *third = second + 11;                  \
        load_uv(tri->uv[k]);                                                                                 \
        VU0_OP("vmulw.xyz $vf31,$vf31,$vf" #vf "w");                                                         \
        VU0_SQC2(31, 0, first);                                                                              \
        load_uv(overlay->uv[k]);                                                                             \
        VU0_OP("vadd.xy $vf31,$vf31,$vf19");                                                                 \
        VU0_OP("vmulw.xyz $vf31,$vf31,$vf" #vf "w");                                                         \
        VU0_SQC2(31, 0, second);                                                                             \
        load_normal(normals[tri->normal[k]]);                                                                \
        VU0_OP("vmulax.xyzw ACC,$vf5,$vf18x");                                                               \
        VU0_OP("vmadday.xyzw ACC,$vf6,$vf18y");                                                              \
        VU0_OP("vmaddaz.xyzw ACC,$vf7,$vf18z");                                                              \
        VU0_OP("vmaddw.xyzw $vf31,$vf8,$vf18w");                                                             \
        VU0_OP("vadd.xy $vf31,$vf31,$vf25");                                                                 \
        VU0_OP("vmul.xyzw $vf31,$vf31,$vf12");                                                               \
        VU0_OP("vadd.z $vf31,$vf0,$vf25");                                                                   \
        VU0_OP("vmulw.xyz $vf31,$vf31,$vf" #vf "w");                                                         \
        VU0_SQC2(31, 0, third);                                                                              \
        /* Retail reads the auxiliary depth word before VU conversion, leaving the packet XYZ unchanged. */  \
        (void)depth[tri->vertex[k]];                                                                         \
        VU0_OP("vftoi4.xyzw $vf31,$vf" #vf);                                                                 \
        VU0_SQC2(31, 32, first);                                                                             \
        VU0_SQC2(31, 32, second);                                                                            \
        VU0_SQC2(31, 32, third);                                                                             \
    } while (0)

static inline void set_colors(ShardQword *first, const ShardQword *color)
{
    int k;
    for (k = 0; k < 3; k++, first += 3) {
        first->q = color->q;
    }
}

void DRAW_SHARD(OmdH *mesh, OmdH *overlayMesh, ShardMatrix model, ShardMatrix normalMatrix, u64 secondTexture,
                u64 thirdTexture, int firstAlpha, int secondAlpha, int thirdAlpha, int tint, float u, float v)
{
    ShardMatrix screen, camera, transform;
    ShardVec bias, scale, shift, fogParameters, normal;
    s32 fogColor[4];
    ShardQword colors[3], *packet, *bank;
    OmdPrimH *group, *otherGroup;
    ShardTriangle *overlay;
    s16(*vertices)[3], (*normals)[3];
    ShardVec *projected;
    volatile float *depth;
    int i, j, left, bankIndex = 0, used = 0;
    void *channel;
    func_002DA610(0, 0);
    colors[0].w[0] = colors[0].w[1] = colors[0].w[2] = 128;
    colors[0].w[3] = (s32)((u32)firstAlpha << 7) / 128;
    colors[1].w[0] = (u32)tint + 64;
    colors[1].w[1] = 64;
    colors[1].w[2] = 128;
    colors[1].w[3] = (s32)((u32)secondAlpha << 7) / 128;
    colors[2].w[0] = colors[2].w[1] = colors[2].w[2] = 128;
    colors[2].w[3] = (s32)((u32)thirdAlpha << 7) / 128;
    /* Each bank holds ten triangles. One GIFtag repeats the eleven-register format for all three passes. */
    for (i = 0; i < 2; i++) {
        bank = bank_address(i & 1);
        bank->q = 0;
        bank->w[0] = 0x70000000 | QWORDS_PER_FACE * FACES_PER_BANK;
        packet = bank + 1;
        for (j = 0; j < FACES_PER_BANK; j++, packet += QWORDS_PER_FACE) {
            ShardQword *second = packet + 12, *third = packet + 23;
            packet[0].d.lo = 0xb02dc00000008003UL;
            packet[0].d.hi = 0x04124124126eUL;
            packet[1].d.lo = 0x8000000044UL;
            packet[1].d.hi = 66;
            set_colors(packet + 4, &colors[0]);
            second[0].d.lo = 0x8000000048UL;
            second[0].d.hi = 66;
            second[1].d.lo = secondTexture;
            set_colors(second + 3, &colors[1]);
            third[0].d.lo = 0x8000000048UL;
            third[0].d.hi = 66;
            third[1].d.lo = thirdTexture;
            set_colors(third + 3, &colors[2]);
        }
    }
    channel = func_002DB6D8(2);
    GET_PROJECTION_MATRICES(screen, camera);
    GET_FOG_VECTORS(fogParameters, fogColor);
    bias[0] = bias[1] = bias[2] = 1;
    bias[3] = 0;
    scale[0] = scale[1] = .5f;
    scale[2] = scale[3] = 0;
    shift[0] = u;
    shift[1] = v;
    shift[2] = shift[3] = 0;
    VU0_CTC2(21, 0x437f0000);
    VU0_OP("vsub.xyzw $vf21,$vf0,$vf0");
    VU0_LQC2(25, 0, bias);
    VU0_LQC2(12, 0, scale);
    VU0_LQC2(19, 0, shift);
    VU0_LQC2(17, 0, fogParameters);
    VU0_QMTC2(20, 0x4580000045800000UL);
    VU0_LQC2(5, 0, normalMatrix);
    VU0_LQC2(6, 16, normalMatrix);
    VU0_LQC2(7, 32, normalMatrix);
    VU0_LQC2(8, 48, normalMatrix);
    bank = bank_address(0);
    packet = bank + 1;
    group = (OmdPrimH *)((u8 *)mesh + mesh->pa);
    otherGroup = (OmdPrimH *)((u8 *)overlayMesh + overlayMesh->pa);
    vertices = (s16(*)[3])((u8 *)mesh + mesh->va);
    normals = (s16(*)[3])((u8 *)mesh + mesh->na);
    multiply_matrix(transform, camera, model);
    multiply_matrix(transform, screen, transform);
    VU0_LOAD_MATRIX_ROWS(transform);
    projected = (ShardVec *)Sg_PacketGetPtr();
    depth = (float *)((u8 *)Sg_PacketGetPtr() + 0x80000);
    PROJECT_VERTICES((s16 *)vertices, (float *)projected, (s32)depth, mesh->vc);
    for (left = mesh->pc; left > 0;) {
        ShardTriangle *tri = (ShardTriangle *)(group + 1);
        u64 groupTexture = group->tex0[0] | ((u64)group->tex0[1] << 32);
        overlay = (ShardTriangle *)(otherGroup + 1);
        if (group->ptype == 3)
            for (i = 0; i < group->pc; i++, tri++, overlay++) {
                VU0_LQC2(22, 0, projected[tri->vertex[0]]);
                VU0_LQC2(23, 0, projected[tri->vertex[1]]);
                VU0_LQC2(24, 0, projected[tri->vertex[2]]);
                VU0_OP("vsub.xyz $vf31,$vf23,$vf22");
                VU0_OP("vsub.xyz $vf30,$vf24,$vf22");
                VU0_OP("vopmula.xyz ACC,$vf31,$vf30");
                VU0_OP("vopmsub.xyz $vf30,$vf30,$vf31");
                VU0_SQC2(30, 0, normal);
                if (normal[2] < 0.f || (clip_status() & 0xc0))
                    continue;
                packet[2].d.lo = groupTexture;
                EMIT(22, 0);
                EMIT(23, 1);
                EMIT(24, 2);
                packet += QWORDS_PER_FACE;
                if (++used >= FACES_PER_BANK) {
                    func_002DA610(0, 0);
                    func_002DBA28(channel, (s32)((u32)bank | 0x80000000));
                    bankIndex ^= 1;
                    bank = bank_address(bankIndex);
                    bank->q = 0;
                    bank->w[0] = 0x70000000 | QWORDS_PER_FACE * FACES_PER_BANK;
                    packet = bank + 1;
                    used = 0;
                }
            }
        if (used) {
            bank->q = 0;
            bank->w[0] = 0x70000000 | used * QWORDS_PER_FACE;
            func_002DA610(0, 0);
            func_002DBA28(channel, (s32)((u32)bank | 0x80000000));
            bankIndex ^= 1;
            bank = bank_address(bankIndex);
            bank->q = 0;
            bank->w[0] = 0x70000000 | QWORDS_PER_FACE * FACES_PER_BANK;
            packet = bank + 1;
            used = 0;
        }
        /* Other primitive types consume the group header alone in both streams. */
        left -= group->pc;
        group = (OmdPrimH *)tri;
        otherGroup = (OmdPrimH *)overlay;
    }
    func_002DA610(0, 0);
}
