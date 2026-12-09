#include "vu0.h"

typedef unsigned long u64;
typedef float Vec[4];
typedef Vec Matrix[4];
typedef union {
    u_long128 q;
    u64 d[2];
    u32 w[4];
} Qword;

/* One GIFtag drives two eleven-qword passes, each carrying ALPHA, TEX0 and three ST/RGBAQ/XYZF2 vertices. */
enum { QWORDS_PER_FACE = 23, FACES_PER_BANK = 20 };
#include "textured_mesh_geometry.h"

extern void *Sg_PacketGetPtr(void);
extern void *func_002DB6D8(int);
extern void func_002DBA28(void *, void *);
extern void func_002DA610(int, int);
extern void GET_PROJECTION_MATRICES(Matrix, Matrix);
extern void PROJECT_VERTICES(Vec *, Vec *, int);

#include "textured_mesh_matrix.h"

/* Check the projected triangle against the screen limits in vf20 and vf21. */
static inline int clip_status(void) {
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

static inline Qword *bank_address(int n) { return (Qword *)(n ? 0x70002000 : 0x70000000); }

static inline void load_uv(const u16 uv[2]) {
    int s = (s16)uv[0], t = (s16)uv[1];
    u_long128 sq, tq, packed;
    MMI_OP3("pextlw", sq, 4096, s);
    MMI_OP3Z("pextlw", tq, t);
    MMI_OP3("pextlw", packed, tq, sq);
    VU0_QMTC2(31, packed);
    VU0_OP("vitof12.xyzw $vf31,$vf31");
}
extern unsigned long *op_oef2_a_get(void *, int, int);
extern char TEXTURE_TABLE[];
extern void LIGHT_MATRIX(Matrix);
#define EMIT(vf, k)                                                                                          \
    do {                                                                                                     \
        Qword *first = packet + 3 + 3 * k, *second = packet + 14 + 3 * k;                                    \
        load_uv(tri->uv[k]);                                                                                 \
        VU0_OP("vmulw.xyz $vf31,$vf31,$vf" #vf "w");                                                         \
        VU0_SQC2(31, 0, first);                                                                              \
        VU0_LQC2(18, 0, normals[tri->normal[k]]);                                                            \
        VU0_OP("vmulax.xyzw ACC,$vf5,$vf18x");                                                               \
        VU0_OP("vmadday.xyzw ACC,$vf6,$vf18y");                                                              \
        VU0_OP("vmaddaz.xyzw ACC,$vf7,$vf18z");                                                              \
        VU0_OP("vmaddw.xyzw $vf31,$vf8,$vf18w");                                                             \
        VU0_OP("vadd.xy $vf31,$vf31,$vf25");                                                                 \
        VU0_OP("vmul.xyzw $vf31,$vf31,$vf12");                                                               \
        VU0_OP("vadd.z $vf31,$vf0,$vf25");                                                                   \
        VU0_OP("vmulw.xyz $vf31,$vf31,$vf" #vf "w");                                                         \
        VU0_SQC2(31, 0, second);                                                                             \
        VU0_OP("vmulax.xyzw ACC,$vf9,$vf18x");                                                               \
        VU0_OP("vmadday.xyzw ACC,$vf10,$vf18y");                                                             \
        VU0_OP("vmaddz.xyzw $vf30,$vf11,$vf18z");                                                            \
        VU0_OP("vmaxx.xyz $vf30,$vf30,$vf0x");                                                               \
        VU0_OP("vmulax.xyzw ACC,$vf13,$vf30x");                                                              \
        VU0_OP("vmadday.xyzw ACC,$vf14,$vf30y");                                                             \
        VU0_OP("vmaddaz.xyzw ACC,$vf15,$vf30z");                                                             \
        VU0_OP("vmaddw.xyzw $vf30,$vf16,$vf0w");                                                             \
        VU0_OP("vmul.xyzw $vf30,$vf30,$vf19");                                                               \
        VU0_OP("vmaxx.xyz $vf30,$vf30,$vf0x");                                                               \
        VU0_OP("vminii.xyz $vf30,$vf30,I");                                                                  \
        VU0_OP("vftoi0.xyzw $vf30,$vf30");                                                                   \
        VU0_SQC2(30, 16, first);                                                                             \
        first[1].w[3] = litAlpha;                                                                            \
        VU0_OP("vftoi4.xyzw $vf31,$vf" #vf);                                                                 \
        VU0_SQC2(31, 32, first);                                                                             \
        VU0_SQC2(31, 32, second);                                                                            \
    } while (0)
void DRAW_TWO_PASS_MESH(int unused, Mesh *mesh, Matrix model, Matrix normalMatrix, Matrix light,
                        Matrix texture, int litAlpha, int secondAlpha, int winding) {
    Matrix screen, camera, transform, lighting;
    Vec normal, bias, scale, neutral;
    Qword color, *bank, *packet;
    Entry *entry = mesh->entries;
    int i, j, left, used = 0, bankIndex = 0;
    void *channel;
    unsigned long tex;
    func_002DA610(0, 0);
    color.w[0] = color.w[1] = color.w[2] = 128;
    color.w[3] = (int)((unsigned)secondAlpha << 7) / 128;
    tex = *op_oef2_a_get(TEXTURE_TABLE, 2, 14);
    for (i = 0; i < 2; i++) {
        bank = bank_address(i);
        bank->q = 0;
        bank->w[0] = (0x70000000 | QWORDS_PER_FACE * FACES_PER_BANK);
        for (j = 0; j < FACES_PER_BANK; j++) {
            packet = bank + 1 + j * QWORDS_PER_FACE;
            packet[0].q = 0;
            packet[0].d[0] = 0xb02dc00000008002UL;
            packet[0].d[1] = 0x04124124126eUL;
            packet[1].d[0] = 0x8000000044UL;
            packet[1].d[1] = 66;
            packet[12].d[0] = 0x8000000048UL;
            packet[12].d[1] = 66;
            packet[13].d[0] = tex;
            packet[15].q = packet[18].q = packet[21].q = color.q;
        }
    }
    channel = func_002DB6D8(2);
    GET_PROJECTION_MATRICES(screen, camera);
    LIGHT_MATRIX(lighting);
    litAlpha = (int)((unsigned)litAlpha << 7) / 128;
    bias[0] = bias[1] = bias[2] = 1;
    bias[3] = 0;
    scale[0] = scale[1] = 0.5f;
    scale[2] = scale[3] = 0;
    VU0_CTC2(21, 0x437f0000);
    VU0_OP("vsub.xyzw $vf21,$vf0,$vf0");
    VU0_LQC2(25, 0, bias);
    VU0_LQC2(12, 0, scale);
    VU0_QMTC2(20, 0x4580000045800000UL);
    VU0_LQC2(5, 0, texture);
    VU0_LQC2(6, 16, texture);
    VU0_LQC2(7, 32, texture);
    VU0_LQC2(8, 48, texture);
    VU0_LQC2(13, 0, light);
    VU0_LQC2(14, 16, light);
    VU0_LQC2(15, 32, light);
    VU0_LQC2(16, 48, light);
    neutral[0] = neutral[1] = neutral[2] = neutral[3] = 128;
    VU0_LQC2(19, 0, neutral);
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
        projected = Sg_PacketGetPtr();
        PROJECT_VERTICES(vertices, projected, sub->points);
        multiply_matrix(combined, normalMatrix, *entry->matrix);
        multiply_matrix(combined, lighting, combined);
        VU0_LQC2(9, 0, combined);
        VU0_LQC2(10, 16, combined);
        VU0_LQC2(11, 32, combined);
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
                    if ((winding == 1 ? normal[2] > 0.0f : normal[2] < 0.0f) || (clip_status() & 0xC0))
                        continue;
                    packet[2].d[0] = group->tex0[0] | ((unsigned long)group->tex0[1] << 32);
                    EMIT(22, 0);
                    EMIT(23, 1);
                    EMIT(24, 2);
                    packet += QWORDS_PER_FACE;
                    if (++used >= FACES_PER_BANK) {
                        func_002DA610(0, 0);
                        func_002DBA28(channel, (void *)((u32)bank | 0x80000000));
                        bankIndex ^= 1;
                        bank = bank_address(bankIndex);
                        bank->q = 0;
                        bank->w[0] = (0x70000000 | QWORDS_PER_FACE * FACES_PER_BANK);
                        packet = bank + 1;
                        used = 0;
                    }
                }
            }
            if (used) {
                bank->q = 0;
                bank->w[0] = 0x70000000 | used * QWORDS_PER_FACE;
                func_002DA610(0, 0);
                func_002DBA28(channel, (void *)((u32)bank | 0x80000000));
                bankIndex ^= 1;
                bank = bank_address(bankIndex);
                bank->q = 0;
                bank->w[0] = (0x70000000 | QWORDS_PER_FACE * FACES_PER_BANK);
                packet = bank + 1;
                used = 0;
            }
            left -= group->count;
            group = (Group *)tri;
        }
    }
    func_002DA610(0, 0);
}
