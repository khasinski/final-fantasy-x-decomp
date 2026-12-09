#include "vu0.h"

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
    Qword gif_tag;
    PackedVertex vertices[3];
} TrianglePacket;

#include "textured_mesh_geometry.h"

extern void *func_001038F8(void);
extern void *func_002DB6D8(int);
extern void func_002DBA28(void *, void *);
extern void func_002DA610(int, int);
extern void GET_PROJECTION_MATRICES(Matrix, Matrix);
extern void PROJECT_VERTICES(Vec *, Vec *, int);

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

#define WRITE_XYZF2(vf) \
    packet += 2; \
    VU0_OP("vadd.z $vf" #vf ", $vf" #vf ", $vf17z"); \
    VU0_OP("vftoi4.xyzw $vf31, $vf" #vf); \
    VU0_SQC2(31, 0, packet); \
    packet++

#ifdef MATERIAL_POSITION_SCALE
/* Add the transformed object-space position to the normal-based reflection. */
#define MUL_ROWS(out, a, b, c, d, src) do { \
    VU0_OP("vmulax.xyzw ACC, $vf" #a ", $vf" #src "x"); \
    VU0_OP("vmadday.xyzw ACC, $vf" #b ", $vf" #src "y"); \
    VU0_OP("vmaddaz.xyzw ACC, $vf" #c ", $vf" #src "z"); \
    VU0_OP("vmaddw.xyzw $vf" #out ", $vf" #d ", $vf" #src "w"); \
} while (0)
#define WRITE_VERTEX(vf, normal, position) do { \
    VU0_LQC2(18, 0, normal); \
    VU0_LQC2(30, 0, position); \
    MUL_ROWS(31, 5, 6, 7, 8, 18); \
    MUL_ROWS(29, 5, 6, 7, 8, 30); \
    VU0_OP("vadd.xy $vf31,$vf31,$vf25"); \
    VU0_OP("vmul.xyzw $vf31,$vf31,$vf19"); \
    VU0_OP("vmul.xyzw $vf29,$vf29,$vf16"); \
    VU0_OP("vadd.xy $vf28,$vf29,$vf17"); \
    VU0_OP("vadd.xy $vf28,$vf28,$vf31"); \
    VU0_OP("vadd.zw $vf28,$vf0,$vf25"); \
    VU0_OP("vmulw.xyz $vf28,$vf28,$vf" #vf "w"); \
    VU0_SQC2(28, 0, packet); \
    WRITE_XYZF2(vf); \
} while (0)
#else
#define WRITE_VERTEX(vf, normal, position) do { \
    VU0_LQC2(18, 0, normal); \
    VU0_OP("vmulax.xyzw ACC, $vf5, $vf18x"); \
    VU0_OP("vmadday.xyzw ACC, $vf6, $vf18y"); \
    VU0_OP("vmaddaz.xyzw ACC, $vf7, $vf18z"); \
    VU0_OP("vmaddw.xyzw $vf31, $vf8, $vf18w"); \
    VU0_OP("vadd.xy $vf31, $vf31, $vf25"); \
    VU0_OP("vmul.xyzw $vf31, $vf31, $vf19"); \
    VU0_OP("vadd.xy $vf31, $vf31, $vf17"); \
    VU0_OP("vadd.z $vf31, $vf0, $vf25"); \
    VU0_OP("vmulw.xyz $vf31, $vf31, $vf" #vf "w"); \
    VU0_SQC2(31, 0, packet); \
    WRITE_XYZF2(vf); \
} while (0)
#endif

static inline Qword *bank_address(int n)
{
    return (Qword *)(n ? 0x70002000 : 0x70000000);
}

#ifndef MATERIAL_UV_ALPHA_ARGS
#define MATERIAL_UV_ALPHA_ARGS float u, int alpha, float v
#endif
void DRAW_TEXTURED_MESH(int unused, Mesh *mesh, Matrix model, Matrix texture, u64 tex0, MATERIAL_UV_ALPHA_ARGS)
{
    Matrix screen, camera, transform;
    Vec bias, scale;
#ifdef MATERIAL_POSITION_SCALE
    Vec positionScale;
#endif
    Qword color;
    Vec normal;

    Entry *entry = mesh->entries;
    void *channel;
    Qword *packet = bank_address(0);
    Qword *bank;
    int i, j, bankIndex, used, left;

    func_002DA610(0, 0);
    channel = func_002DB6D8(2);

    packet->q = 0;
    packet->w[0] = 0x70000003;
    packet++;
    packet->q = 0;
    packet->d[0] = 0x1000000000008002ULL;
    packet->d[1] = 14;
    packet++;
    packet->d[0] = MATERIAL_BLEND;
    packet->d[1] = 0x42;
    packet++;
    packet->d[0] = tex0;
    packet->d[1] = 6;
    func_002DBA28(channel, (void *)((u32)bank_address(0) | 0x80000000));
    func_002DA610(0, 0);
    color.w[0] = MATERIAL_RED;
    color.w[1] = MATERIAL_GREEN;
    color.w[2] = 128;
    {
        int divisor = color.w[2];
        color.w[3] = (int)((u32)alpha << 7) / divisor;
    }
    for (i = 0; i < 2; i++) {
        TrianglePacket *triangle;
        packet = bank_address(i);
        packet->q = 0;
        packet->w[0] = 0x700000C8;
        packet++;
        triangle = (TrianglePacket *)packet;
        for (j = 19; j >= 0; j--, triangle++) {
            triangle->gif_tag.q = 0;
            triangle->gif_tag.d[0] = 0x302DC00000008003ULL;
            triangle->gif_tag.d[1] = 0x412;
            MMI_COPY_LQ_A3(&triangle->vertices[0].rgbaq, &color);
            MMI_COPY_SQ_A3(&triangle->vertices[0].rgbaq);
            MMI_COPY_LQ_A3(&triangle->vertices[1].rgbaq, &color);
            MMI_COPY_SQ_A3(&triangle->vertices[1].rgbaq);
            MMI_COPY_LQ_A3(&triangle->vertices[2].rgbaq, &color);
            MMI_COPY_SQ_A3(&triangle->vertices[2].rgbaq);
        }
    }

    GET_PROJECTION_MATRICES(screen, camera);
    bias[0] = bias[1] = bias[2] = 1.0f;
    bias[3] = 0.0f;
    scale[0] = scale[1] = MATERIAL_UV_SCALE;
    scale[2] = scale[3] = 0.0f;
#ifdef MATERIAL_POSITION_SCALE
    positionScale[0] = positionScale[1] = MATERIAL_POSITION_SCALE;
    positionScale[2] = positionScale[3] = 0.0f;
#endif
    {
        u32 unit = 0x437F0000;
        VU0_CTC2(21, unit);
    }
    VU0_OP("vsub.xyzw $vf21, $vf0, $vf0");
    {
        float *one = bias;
        float *uvScale = scale;
        VU0_LQC2(25, 0, one);
        VU0_LQC2(19, 0, uvScale);
#ifdef MATERIAL_POSITION_SCALE
        VU0_LQC2(16, 0, positionScale);
#endif
    }
    {
        u64 limit = 0x4580000045800000ULL;
        VU0_QMTC2(20, limit);
    }
    VU0_LQC2(5, 0, texture);
    VU0_LQC2(6, 16, texture);
    VU0_LQC2(7, 32, texture);
    VU0_LQC2(8, 48, texture);
    bias[0] = u;
    bias[1] = v;
    bias[2] = 100.0f;
    bias[3] = 0.0f;
    VU0_LQC2(17, 0, bias);
    used = 0;
    bankIndex = 0;
    bank = bank_address(0);
    packet = bank + 1;
#ifdef DRAW_FIRST_ENTRY_ONLY
    /* 09716 renders the first entry without reading the mesh count. */
    for (i = 0; i < 1; i++, entry++) {
#else
    for (i = 0; i < mesh->count; i++, entry++) {
#endif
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
        PROJECT_VERTICES(vertices, projected, sub->points);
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
                    packet++;
                    WRITE_VERTEX(22, normals[tri->normal[0]], vertices[tri->vertex[0]]);
                    WRITE_VERTEX(23, normals[tri->normal[1]], vertices[tri->vertex[1]]);
                    WRITE_VERTEX(24, normals[tri->normal[2]], vertices[tri->vertex[2]]);
                    if (++used >= 20) {
                        func_002DA610(0, 0);
                        func_002DBA28(channel, (void *)((u32)bank | 0x80000000));
                        bankIndex ^= 1;
                        bank = bank_address(bankIndex);
                        bank->q = 0;
                        bank->w[0] = 0x700000C8;
                        packet = bank + 1;
                        used = 0;
                    }
                }
            }
            if (used) {
                bank->q = 0;
                bank->w[0] = 0x70000000 | used * (sizeof(TrianglePacket) / sizeof(Qword));
                func_002DA610(0, 0);
                func_002DBA28(channel, (void *)((u32)bank | 0x80000000));
                bankIndex ^= 1;
                bank = bank_address(bankIndex);
                bank->q = 0;
                bank->w[0] = 0x700000C8;
                packet = bank + 1;
                used = 0;
            }
            left -= group->count;
            group = (Group *)tri;
        }
    }
    func_002DA610(0, 0);
}
