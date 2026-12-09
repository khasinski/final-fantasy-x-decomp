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
    Qword xyz2;
} PackedVertex;

typedef struct {
    Qword gif_tag;
    PackedVertex vertices[3];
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

typedef struct {
    u32 unused;
    u16 count;
    u8 pad[10];
    Entry entries[0];
} Mesh;

extern void *func_001038F8(void);
extern void *func_002DB6D8(int);
extern void func_002DBA28(void *, void *);
extern void func_002DA610(int, int);
extern void func_01B05078(Matrix, Matrix);
extern void func_01B00CA8(Vec *, Vec *, int);

/* Multiply a column by the four matrix vectors already loaded in vf28..vf31. */
#define TRANSFORM_COLUMN(offset) \
    "lqc2 $vf27, " #offset "(%2)\n\t" \
    "vmulax.xyzw ACC, $vf31, $vf27x\n\t" \
    "vmadday.xyzw ACC, $vf30, $vf27y\n\t" \
    "vmaddaz.xyzw ACC, $vf29, $vf27z\n\t" \
    "vmaddw.xyzw $vf26, $vf28, $vf27w\n\t" \
    "sqc2 $vf26, " #offset "(%0)\n\t"

static inline void multiply_matrix(Matrix out, Matrix left, Matrix right)
{
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tlqc2 $vf30, 16(%1)\n\t"
                     "lqc2 $vf29, 32(%1)\n\tlqc2 $vf28, 48(%1)\n\t"
                     TRANSFORM_COLUMN(0) TRANSFORM_COLUMN(16)
                     TRANSFORM_COLUMN(32) TRANSFORM_COLUMN(48)
                     : : "r"(out), "r"(left), "r"(right) : "memory");
}

/* Check the projected triangle against the screen limits in vf20 and vf21. */
static inline int clip_status(void)
{
    /* DEBT(REG): Keep status in $7 for the VU0_CFC2 operands. */
    register int status __asm__("$7");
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

/* Generate STQ from a transformed normal and pack the projected XYZ for one vertex. */
#define WRITE_VERTEX(vf, normal) do { \
    VU0_LQC2(18, 0, normal); \
    VU0_OP("vmulax.xyzw ACC, $vf5, $vf18x"); \
    VU0_OP("vmadday.xyzw ACC, $vf6, $vf18y"); \
    VU0_OP("vmaddaz.xyzw ACC, $vf7, $vf18z"); \
    VU0_OP("vmaddw.xyzw $vf31, $vf8, $vf18w"); \
    VU0_OP("vadd.xy $vf31, $vf31, $vf25"); \
    VU0_OP("vmul.xyzw $vf31, $vf31, $vf12"); \
    VU0_OP("vadd.z $vf31, $vf0, $vf25"); \
    VU0_OP("vmulw.xyz $vf31, $vf31, $vf" #vf "w"); \
    VU0_SQC2(31, 0, packet); \
    packet += 2; \
    VU0_OP("vftoi4.xy $vf31, $vf" #vf); \
    VU0_OP("vftoi0.zw $vf31, $vf" #vf); \
    VU0_SQC2(31, 0, packet); \
    packet++; \
} while (0)

static inline Qword *bank_address(int n)
{
    return (Qword *)(n ? 0x70002000 : 0x70000000);
}

void ovl_09475_textured_mesh(void *unused, Mesh *mesh, Matrix model, Matrix texture, u64 tex0, int alpha)
{
    Matrix screen, camera, transform;
    Vec bias, scale;
    Qword color;
    Vec normal;
    /* DEBT(REG): Keep entry in $22 for the test (i = 0; i < mesh->count; i++, entry++). */
    register Entry *entry __asm__("$22") = mesh->entries;
    void *channel = func_002DB6D8(2);
    Qword *bank = bank_address(0);
    Qword *packet = bank;
    int i, j, bankIndex, used, left;

    /* DEBT(ORDER): Keep packet live across this point. */
    __asm__("" : "+r"(packet));
    packet->q = 0;
    packet->w[0] = 0x70000003;
    packet++;
    packet->q = 0;
    packet->d[0] = 0x1000000000008002ULL;
    packet->d[1] = 14;
    packet++;
    packet->d[0] = 0x0000008000000048ULL;
    packet->d[1] = 0x42;
    packet++;
    packet->d[0] = tex0;
    packet->d[1] = 6;
    func_002DBA28(channel, (void *)((u32)bank | 0x80000000));
    func_002DA610(0, 0);
    color.w[0] = color.w[1] = color.w[2] = 128;
    {
        int divisor = color.w[0];
        color.w[3] = (int)((u32)alpha << 7) / divisor;
    }
    for (i = 0; i < 2; i++) {
        packet = bank_address(i);
        packet->q = 0;
        packet->w[0] = 0x700000C8;
        packet++;
        for (j = 19; j >= 0; j--, packet += sizeof(TrianglePacket) / sizeof(Qword)) {
            TrianglePacket *triangle;
            /* DEBT(ORDER): Keep packet live across this point. */
            __asm__("" : "+r"(packet));
            triangle = (TrianglePacket *)packet;
            triangle->gif_tag.q = 0;
            triangle->gif_tag.d[0] = 0x302DC00000008003ULL;
            triangle->gif_tag.d[1] = 0x512;
            MMI_COPY_LQ_A3(&triangle->vertices[0].rgbaq, &color);
            MMI_COPY_SQ_A3(&triangle->vertices[0].rgbaq);
            MMI_COPY_LQ_A3(&triangle->vertices[1].rgbaq, &color);
            MMI_COPY_SQ_A3(&triangle->vertices[1].rgbaq);
            MMI_COPY_LQ_A3(&triangle->vertices[2].rgbaq, &color);
            MMI_COPY_SQ_A3(&triangle->vertices[2].rgbaq);
        }
    }

    func_01B05078(screen, camera);
    bias[0] = bias[1] = bias[2] = 1.0f;
    bias[3] = 0.0f;
    scale[0] = scale[1] = 0.5f;
    scale[2] = scale[3] = 0.0f;
    {
        /* DEBT(REG): Keep unit in $7 for the VU0_CTC2 operands. */
        register u32 unit __asm__("$7") = 0x437F0000;
        VU0_CTC2(21, unit);
    }
    VU0_OP("vsub.xyzw $vf21, $vf0, $vf0");
    {
        /* DEBT(REG): Keep one in $20 for the VU0_LQC2 operands. */
        register float *one __asm__("$20") = bias;
        /* DEBT(REG): Keep half in $17 for the VU0_LQC2 operands. */
        register float *half __asm__("$17") = scale;
        VU0_LQC2(25, 0, one);
        VU0_LQC2(12, 0, half);
    }
    {
        /* DEBT(REG): Keep limit in $7 for the VU0_QMTC2 operands. */
        register u64 limit __asm__("$7") = 0x4580000045800000ULL;
        VU0_QMTC2(20, limit);
    }
    VU0_LQC2(5, 0, texture);
    VU0_LQC2(6, 16, texture);
    VU0_LQC2(7, 32, texture);
    VU0_LQC2(8, 48, texture);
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
        /* DEBT(REG): Keep combined in $5 for the multiply_matrix operands. */
        register Vec *combined __asm__("$5") = transform;
        multiply_matrix(combined, model, *entry->matrix);
        multiply_matrix(combined, camera, combined);
        multiply_matrix(combined, screen, combined);
        VU0_LOAD_MATRIX_ROWS(combined);
        projected = func_001038F8();
        func_01B00CA8(vertices, projected, sub->points);
        for (left = sub->faces; left > 0;) {
            Triangle *tri = (Triangle *)(group + 1);
            if (group->kind == 16) {
                for (j = 0; j < group->count; j++, tri++) {
                    {
                        /* DEBT(REG): Keep a in $4 for the value projected[tri->vertex[0]]. */
                        register float *a __asm__("$4") = projected[tri->vertex[0]];
                        /* DEBT(REG): Keep b in $3 for the value projected[tri->vertex[1]]. */
                        register float *b __asm__("$3") = projected[tri->vertex[1]];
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
                    WRITE_VERTEX(22, normals[tri->normal[0]]);
                    WRITE_VERTEX(23, normals[tri->normal[1]]);
                    WRITE_VERTEX(24, normals[tri->normal[2]]);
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
                bank->w[0] = 0x70000000 | used * 10;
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
