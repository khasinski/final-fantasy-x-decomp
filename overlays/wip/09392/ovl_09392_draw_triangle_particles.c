#include "common.h"
#include "vu0.h"

#include "../../triangle_particle_mesh.h"
#include "../../textured_mesh_matrix.h"
typedef float Matrix[4][4];
typedef union {
    u_long128 q;
    unsigned long d[2];
    u32 w[4];
} Qword;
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

static inline void load_uv(const u16 uv[2]) {
    int s = (s16)uv[0], t = (s16)uv[1];
    u_long128 sq, tq, packed;
    MMI_OP3("pextlw", sq, 4096, s);
    MMI_OP3Z("pextlw", tq, t);
    MMI_OP3("pextlw", packed, tq, sq);
    VU0_QMTC2(31, packed);
    VU0_OP("vitof12.xyzw $vf31,$vf31");
}

extern void func_002DA610(int, int);
extern void *func_002DB6D8(int);
extern void func_002DBA28(void *, int);
extern void func_01B04988(Matrix, Matrix);
extern void func_002DD128(Matrix);
extern void func_002DD318(Matrix, Matrix, float);
extern void func_002DD270(Matrix, Matrix, float);
static inline void add_xyz(float *d, float *a, float *b) {
    VU0_LQC2(1, 0, a);
    VU0_LQC2(2, 0, b);
    VU0_OP("vadd.xyz $vf1,$vf1,$vf2");
    VU0_SQC2(1, 0, d);
}
static inline float wrap_angle(float angle) {
    if (angle > 3.1415927f)
        return angle - 6.2831855f;
    if (angle < -3.1415927f)
        return angle + 6.2831855f;
    return angle;
}
static inline void load_vertex(Vertex *v) {
    u_long128 xz, yw, packed;
    MMI_OP3("pextlw", xz, (int)v->z, (int)v->x);
    MMI_OP3("pextlw", yw, 1, (int)v->y);
    MMI_OP3("pextlw", packed, yw, xz);
    VU0_QMTC2(31, packed);
    VU0_OP("vitof0.xyzw $vf31,$vf31");
}
#define PROJECT(k, vf)                                                                                       \
    do {                                                                                                     \
        load_vertex(&vertices[tri->index[k]]);                                                               \
        VU0_OP("vsub.xyz $vf31,$vf31,$vf19");                                                                \
        VU0_OP("vmulax.xyzw ACC,$vf10,$vf31x");                                                              \
        VU0_OP("vmadday.xyzw ACC,$vf11,$vf31y");                                                             \
        VU0_OP("vmaddaz.xyzw ACC,$vf12,$vf31z");                                                             \
        VU0_OP("vmaddw.xyzw $vf" #vf ",$vf13,$vf31w");                                                       \
        VU0_OP("vdiv Q,$vf0w,$vf" #vf "w");                                                                  \
        VU0_OP("vwaitq");                                                                                    \
        VU0_OP("vmulq.xyz $vf" #vf ",$vf" #vf ",Q");                                                         \
        VU0_OP("vmulq.w $vf" #vf ",$vf" #vf ",Q");                                                           \
    } while (0)
#define EMIT(k, vf)                                                                                          \
    do {                                                                                                     \
        load_uv(tri->uv[k]);                                                                                 \
        VU0_OP("vmulw.xyz $vf31,$vf31,$vf" #vf "w");                                                         \
        VU0_SQC2(31, 0, out);                                                                                \
        out++;                                                                                               \
        out->q = color.q;                                                                                    \
        out++;                                                                                               \
        VU0_OP("vftoi4.xyzw $vf31,$vf" #vf);                                                                 \
        VU0_SQC2(31, 0, out);                                                                                \
        out++;                                                                                               \
    } while (0)
static inline Qword *bank(int n) { return (Qword *)(n ? 0x70002100 : 0x70000100); }
#define LOAD_PROJECTION(m)                                                                                   \
    do {                                                                                                     \
        VU0_LQC2(10, 0, m);                                                                                  \
        VU0_LQC2(11, 16, m);                                                                                 \
        VU0_LQC2(12, 32, m);                                                                                 \
        VU0_LQC2(13, 48, m);                                                                                 \
    } while (0)
int func_01B01AD0(Mesh *mesh, Particle *p, Matrix model, int alpha) {
    Matrix screen, view, combined, identity, local;
    Qword color, *setup = (Qword *)0x70000000, *base, *out;
    int i, j, n = 0, which = 0, drawn = 0, left;
    void *channel;
    Group *group;
    Vertex *vertices;
    func_002DA610(0, 0);
    setup[0].q = 0;
    setup[0].w[0] = 0x70000002;
    setup[1].q = 0;
    setup[1].d[0] = 0x1000000000008001UL;
    setup[1].d[1] = 14;
    color.w[0] = color.w[1] = color.w[2] = 128;
    color.w[3] = alpha;
    for (i = 0; i < 2; i++) {
        base = bank(i);
        base->q = 0;
        base->w[0] = 0x700000c8;
        for (j = 0; j < 20; j++) {
            out = base + 1 + 10 * j;
            out->q = 0;
            out->d[0] = 0x302dc00000008003UL;
            out->d[1] = 0x412;
            out[2].q = color.q;
            out[5].q = color.q;
            out[8].q = color.q;
        }
    }
    channel = func_002DB6D8(2);
    func_01B04988(screen, view);
    func_002DD128(identity);
    VU0_CTC2(21, 0x437f0000);
    VU0_OP("vsub.xyzw $vf21,$vf0,$vf0");
    VU0_QMTC2(20, 0x4580000045800000UL);
    group = (Group *)((u8 *)mesh + mesh->groups);
    vertices = (Vertex *)((u8 *)mesh + mesh->vertices);
    base = bank(0);
    out = base + 1;
    multiply_matrix(combined, view, model);
    multiply_matrix(combined, screen, combined);
    LOAD_PROJECTION(combined);
    for (left = mesh->count; left > 0;) {
        Triangle *tri = (Triangle *)(group + 1);
        setup[2].d[0] = group->tex0[0] | ((unsigned long)group->tex0[1] << 32);
        setup[2].d[1] = 6;
        func_002DA610(0, 0);
        func_002DBA28(channel, 0xf0000000);
        if (group->type == 2)
            for (j = 0; j < group->count; j++, p++, tri++) {
                if (p->remaining <= 0)
                    continue;
                p->remaining--;
                color.w[3] = (int)((unsigned)alpha * p->remaining) / p->lifetime;
                add_xyz(p->velocity, p->velocity, p->acceleration);
                add_xyz(p->offset, p->offset, p->velocity);
                add_xyz(p->spin, p->spin, p->damping);
                add_xyz(p->angles, p->angles, p->spin);
                /* Retail applies spin a second time to X and Y, then wraps each angle once. */
                p->angles[0] = wrap_angle(p->angles[0] + p->spin[0]);
                p->angles[1] = wrap_angle(p->angles[1] + p->spin[1]);
                func_002DD318(local, identity, p->angles[1]);
                func_002DD270(local, local, p->angles[0]);
                add_xyz(local[3], p->center, p->offset);
                multiply_matrix(local, combined, local);
                LOAD_PROJECTION(local);
                VU0_LQC2(19, 0, p->center);
                PROJECT(0, 22);
                PROJECT(1, 23);
                PROJECT(2, 24);
                if (clip_status() & 192)
                    continue;
                out++;
                EMIT(0, 22);
                EMIT(1, 23);
                EMIT(2, 24);
                if (++n == 20) {
                    func_002DA610(0, 0);
                    func_002DBA28(channel, (u32)base | 0x80000000);
                    which ^= 1;
                    base = bank(which);
                    base->q = 0;
                    base->w[0] = 0x700000c8;
                    out = base + 1;
                    n = 0;
                    drawn += 20;
                }
            }
        if (n) {
            base->q = 0;
            base->w[0] = 0x70000000 | n * 10;
            drawn += n;
            func_002DA610(0, 0);
            func_002DBA28(channel, (u32)base | 0x80000000);
            which ^= 1;
            base = bank(which);
            base->q = 0;
            base->w[0] = 0x700000c8;
            out = base + 1;
            n = 0;
        }
        left -= group->count;
        group = (Group *)tri;
    }
    func_002DA610(0, 0);
    return drawn;
}
