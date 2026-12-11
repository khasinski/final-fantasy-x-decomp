#include "vu0.h"
#include "../../dual_texture_mesh.h"

typedef unsigned long u64;
typedef float Vec[4];
typedef Vec Matrix[4];
typedef union {
    u_long128 q;
    u64 d[2];
    u32 w[4];
} Qword;

typedef struct {
    Qword stq;
    Qword rgbaq;
    Qword xyzf2;
} PackedVertex;

typedef struct {
    Qword alpha, tex0;
    PackedVertex vertices[3];
} MaterialPass;

typedef struct {
    /* Two GIF loops, each with ALPHA, TEX0 and the three vertex triplets. */
    Qword gif_tag;
    MaterialPass passes[2];
} TrianglePacket;

typedef struct {
    u16 vertex[3];
    u8 pad06[14];
    u16 normal[3];
    u8 pad1A[2];
} Triangle;

typedef struct {
    u8 flag;
    s8 kind;
    s16 count;
    u8 pad04[28];
} Group;

typedef struct {
    u32 unused, group_offset, vertex_offset, normal_offset;
    s16 faces, points;
} Submesh;

typedef struct {
    Submesh *submesh;
    Matrix *matrix;
    u8 pad[8];
} Entry;

struct DualTextureMesh {
    u32 unused;
    u16 count;
    u8 pad[10];
    Entry entries[0];
};

extern void *func_001038F8(void);
extern void *func_002DB6D8(int);
extern void func_002DBA28(void *, void *);
extern void func_002DA610(int, int);
extern void func_01B03AC0(Matrix, Matrix);
extern void func_01B00CF0(Vec *, Vec *, int);

#include "../../textured_mesh_matrix.h"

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

/* Both passes share the normal-based reflection and projected position. */
#define MUL_ROWS(out, a, b, c, d, src) do { \
    VU0_OP("vmulax.xyzw ACC, $vf" #a ", $vf" #src "x"); \
    VU0_OP("vmadday.xyzw ACC, $vf" #b ", $vf" #src "y"); \
    VU0_OP("vmaddaz.xyzw ACC, $vf" #c ", $vf" #src "z"); \
    VU0_OP("vmaddw.xyzw $vf" #out ", $vf" #d ", $vf" #src "w"); \
} while (0)
#define WRITE_VERTEX(vf, nr, pos) do { \
    VU0_LQC2(18, 0, nr); VU0_LQC2(30, 0, pos); \
    MUL_ROWS(31, 5,6,7,8,18); MUL_ROWS(29, 5,6,7,8,30); \
    VU0_OP("vadd.xy $vf31,$vf31,$vf25"); VU0_OP("vmul.xyzw $vf31,$vf31,$vf19"); \
    VU0_OP("vmul.xyzw $vf29,$vf29,$vf16"); VU0_OP("vadd.xy $vf28,$vf29,$vf17"); \
    VU0_OP("vadd.xy $vf28,$vf28,$vf31"); VU0_OP("vadd.zw $vf28,$vf0,$vf25"); \
    VU0_OP("vmulw.xyz $vf28,$vf28,$vf" #vf "w"); VU0_SQC2(28,0,packet); \
    MUL_ROWS(29, 9,10,11,12,30); VU0_OP("vmul.xyzw $vf29,$vf29,$vf16"); \
    VU0_OP("vadd.xy $vf28,$vf29,$vf15"); VU0_OP("vadd.xy $vf28,$vf28,$vf31"); \
    VU0_OP("vmulw.xy $vf28,$vf28,$vf" #vf "w"); VU0_SQC2(28,176,packet); \
    packet += 2; VU0_OP("vadd.z $vf" #vf ",$vf" #vf ",$vf17z"); \
    VU0_OP("vftoi4.xyzw $vf31,$vf" #vf); VU0_SQC2(31,0,packet); \
    VU0_SQC2(31,176,packet); packet++; \
} while (0)

/* Alternate two 8 KiB EE scratchpad pages for GIF DMA. */
static inline Qword *bank_address(int n)
{
    return (Qword *)(n ? 0x70002000 : 0x70000000);
}

void func_01B00D40(void *unused, DualTextureMesh *mesh, Matrix model, Matrix texture, Matrix texture2,
                     u64 tex0, u64 tex1, const MeshColor *color0, const MeshColor *color1,
                     float u0, float v0, float u1, float v1)
{
    Matrix screen, camera, transform;
    Vec bias, scale;
    Vec uv_scale;
    Vec normal;

    Entry *entry = mesh->entries;
    void *channel = func_002DB6D8(2);
    Qword *bank = bank_address(0);
    Qword *packet = bank;
    int i, j, bankIndex, used, left;

    for (i = 0; i < 2; i++) {
        TrianglePacket *triangle;
        bank = bank_address(i);
        bank->q = 0;
        bank->w[0] = 0x700001CC;
        triangle = (TrianglePacket *)(bank + 1);
        for (j = 0; j < 20; j++, triangle++) {
            triangle->gif_tag.q = 0;
            triangle->gif_tag.d[0] = 0xB02DC00000008002ULL;
            triangle->gif_tag.d[1] = 0x04124124126EULL;
            triangle->passes[0].alpha.d[0] = 0x8000000042ULL;
            triangle->passes[0].alpha.d[1] = 0x42;
            triangle->passes[0].tex0.d[0] = tex0;
            triangle->passes[0].tex0.d[1] = 6;
            triangle->passes[0].vertices[0].rgbaq.q = color0->quad;
            triangle->passes[0].vertices[1].rgbaq.q = color0->quad;
            triangle->passes[0].vertices[2].rgbaq.q = color0->quad;
            triangle->passes[1].alpha.d[0] = 0x8000000048ULL;
            triangle->passes[1].alpha.d[1] = 0x42;
            triangle->passes[1].tex0.d[0] = tex1;
            triangle->passes[1].tex0.d[1] = 6;
            triangle->passes[1].vertices[0].rgbaq.q = color1->quad;
            triangle->passes[1].vertices[1].rgbaq.q = color1->quad;
            triangle->passes[1].vertices[2].rgbaq.q = color1->quad;
        }
    }

    func_01B03AC0(screen, camera);
    bias[0] = bias[1] = bias[2] = 1.0f;
    bias[3] = 0.0f;
    scale[0] = scale[1] = 0.5f;
    scale[2] = scale[3] = 0.0f;
    uv_scale[0] = uv_scale[1] = 0.0003f;
    uv_scale[2] = uv_scale[3] = 0.0f;
    {
        u32 unit = 0x437F0000;
        VU0_CTC2(21, unit);
    }
    VU0_OP("vsub.xyzw $vf21, $vf0, $vf0");
    {
        float *one = bias;
        float *half = scale;
        VU0_LQC2(25, 0, one);
        VU0_LQC2(19, 0, half);
        VU0_LQC2(16, 0, uv_scale);
    }
    {
        u64 limit = 0x4580000045800000ULL;
        VU0_QMTC2(20, limit);
    }
    VU0_LQC2(5, 0, texture);
    VU0_LQC2(6, 16, texture);
    VU0_LQC2(7, 32, texture);
    VU0_LQC2(8, 48, texture);
    VU0_LQC2(9, 0, texture2);
    VU0_LQC2(10, 16, texture2);
    VU0_LQC2(11, 32, texture2);
    VU0_LQC2(12, 48, texture2);
    bias[0] = u0; bias[1] = v0; bias[2] = 100.0f; bias[3] = 0.0f;
    scale[0] = u1; scale[1] = v1; scale[2] = 100.0f; scale[3] = 0.0f;
    VU0_LQC2(17, 0, bias); VU0_LQC2(15, 0, scale);
    used = 0;
    bankIndex = 0;
    bank = bank_address(0);
    packet = bank + 1;
    for (i = 0; i < mesh->count; i++, entry++) {
        Submesh *sub = entry->submesh;
        Group *group = (Group *)((u8 *)sub + sub->group_offset);
        Vec *vertices = (Vec *)((u8 *)sub + sub->vertex_offset);
        Vec *normals = (Vec *)((u8 *)sub + sub->normal_offset);
        Vec *projected;

        Vec *combined = transform;
        multiply_matrix(combined, model, *entry->matrix);
        multiply_matrix(combined, camera, combined);
        multiply_matrix(combined, screen, combined);
        VU0_LOAD_MATRIX_ROWS(combined);
        projected = func_001038F8();
        func_01B00CF0(vertices, projected, sub->points);
        for (left = sub->faces; left > 0;) {
            Triangle *tri = (Triangle *)(group + 1);
            if (group->kind == 16) {
                for (j = 0; j < group->count; j++, tri++) {
                    {
                        float *a = projected[tri->vertex[0]];
                        float *b = projected[tri->vertex[1]];
                        float *c = projected[tri->vertex[2]];
                        VU0_LQC2(22, 0, a);
                        VU0_LQC2(23, 0, b);
                        VU0_LQC2(24, 0, c);
                    }
                    VU0_OP("vsub.xyz $vf31, $vf23, $vf22");
                    VU0_OP("vsub.xyz $vf30, $vf24, $vf22");
                    VU0_OP("vopmula.xyz ACC, $vf31, $vf30");
                    VU0_OP("vopmsub.xyz $vf30, $vf30, $vf31");
                    VU0_SQC2(30, 0, normal);
                    if (normal[2] > 0.0f || (clip_status() & 0xC0))
                        continue;
                    packet += 3;
                    WRITE_VERTEX(22, normals[tri->normal[0]], vertices[tri->vertex[0]]);
                    WRITE_VERTEX(23, normals[tri->normal[1]], vertices[tri->vertex[1]]);
                    WRITE_VERTEX(24, normals[tri->normal[2]], vertices[tri->vertex[2]]);
                    packet += 11;
                    if (++used >= 20) {
                        func_002DA610(0, 0);
                        func_002DBA28(channel, (void *)((u32)bank | 0x80000000));
                        bankIndex ^= 1;
                        bank = bank_address(bankIndex);
                        bank->q = 0;
                        bank->w[0] = 0x700001CC;
                        packet = bank + 1;
                        used = 0;
                    }
                }
            }
            if (used) {
                bank->q = 0;
                bank->w[0] = 0x70000000 | used * 23;
                func_002DA610(0, 0);
                func_002DBA28(channel, (void *)((u32)bank | 0x80000000));
                bankIndex ^= 1;
                bank = bank_address(bankIndex);
                bank->q = 0;
                bank->w[0] = 0x700001CC;
                packet = bank + 1;
                used = 0;
            }
            left -= group->count;
            group = (Group *)tri;
        }
    }
    func_002DA610(0, 0);
}
