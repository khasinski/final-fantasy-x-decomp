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
    /* DEBT(REG): retail reads the clip flags into a3. */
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

/* DEBT(REG): retail packs the texture coordinates through a3..t1 in one block. */
static inline void load_uv(const u16 uv[2]) {
    __asm__ volatile("li $9, 4096\n\tlh $7, 0(%0)\n\tlh $8, 2(%0)\n\t"
                     "pextlw $7, $9, $7\n\tpextlw $9, $0, $8\n\tpextlw $7, $9, $7\n\tqmtc2 $7, $vf31"
                     : : "r"(uv) : "$7", "$8", "$9");
    VU0_OP("vitof12.xyzw $vf31,$vf31");
}

/* DEBT(REG): retail copies the colour quadword through a3. */
static inline void copy_qword(void *dst, void *src)
{
    __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(dst), "r"(src) : "$7", "memory");
}
/* Wraps an angle into [-pi, pi] and stores it; retail stores through the passed address. */
static inline void add_angle(float *dst, float d) {
    float a = *dst + d;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    *dst = a;
}
extern void func_002DA610(int, int);
extern void *func_002DB6D8(int);
extern void func_002DBA28(void *, int);
extern void func_01B04988(Matrix, Matrix);
extern void func_002DD128(Matrix);
extern void func_002DD318(Matrix, Matrix, float);
extern void func_002DD270(Matrix, Matrix, float);
static inline void add_xyz(float *d, float *a, float *b) {
    __asm__ volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1, 0(%0)"
                     : : "r"(d), "r"(a), "r"(b) : "memory");
}
/* DEBT(REG): retail packs the vertex through a3..t2 in one block. */
static inline void load_vertex(Vertex *v) {
    __asm__ volatile("li $10, 1\n\tlh $7, 0(%0)\n\tlh $8, 2(%0)\n\tlh $9, 4(%0)\n\t"
                     "pextlw $7, $9, $7\n\tpextlw $9, $10, $8\n\tpextlw $7, $9, $7\n\tqmtc2 $7, $vf31"
                     : : "r"(v) : "$7", "$8", "$9", "$10");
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
        VU0_SQC2(31, 0, p);                                                                                \
        p++;                                                                                               \
        copy_qword(p, col);                                                                                  \
        p++;                                                                                               \
        VU0_OP("vftoi4.xyzw $vf31,$vf" #vf);                                                                 \
        VU0_SQC2(31, 0, p);                                                                                \
        p++;                                                                                               \
    } while (0)
#define LOAD_PROJECTION(m)                                                                                   \
    {                                                                                                        \
        VU0_LQC2(10, 0, m);                                                                                  \
        VU0_LQC2(11, 16, m);                                                                                 \
        VU0_LQC2(12, 32, m);                                                                                 \
        VU0_LQC2(13, 48, m);                                                                                 \
    }
/* Draw the live triangle particles of a mesh: each one moves, spins and fades, then its triangle is
 * projected and packed into the double-buffered scratchpad banks.  Returns the triangles drawn. */
int func_01B01AD0(Mesh *mesh, Particle *part, Matrix model, int alpha)
{
    Matrix screen, view, combined, identity, local;
    u32 color[4];
    Group *grp;
    Triangle *tri;
    Qword *p;
    Qword *pkt;
    int i, k, next;
    unsigned long tex;
    void *ch;
    Vertex *vertices;
    int left, info, cnt, drawn;
    float *pos;
    u32 *col;
    u32 tag, bank;

    {
        /* DEBT(FAKE): a dead cycle that flow deletes; its insns size the GCSE hash table. */
        int d1, d2, d3, d4, d5, d6, d7, d8, d9, d10;
        d1 = d2 ^ alpha;
        d2 = d1 + alpha;
        d3 = d4 ^ alpha;
        d4 = d3 + alpha;
        d5 = d6 ^ alpha;
        d6 = d5 + alpha;
        d7 = d8 ^ alpha;
        d8 = d7 + alpha;
        d9 = d10 ^ alpha;
        d10 = d9 + alpha;
    }
    func_002DA610(0, 0);
    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000002;
    p++;
    p->q = 0;
    p->d[0] = 0x1000000000008001ULL;
    p->d[1] = 14;
    color[0] = 128;
    color[1] = 128;
    color[2] = 128;
    color[3] = alpha;

    /* Prefill both scratchpad banks with the triangle GIF tags and the base color. */
    for (i = 0; i < 2; i = next) {
        next = i + 1;
        p = (Qword *)((i & 1) == 0 ? 0x70000100 : 0x70002100);
        p->q = 0;
        p->w[0] = 0x700000C8;
        p++;
        for (k = 19; k >= 0; k--) {
            p->q = 0;
            p->d[0] = 0x302DC00000008003ULL;
            p->d[1] = 0x412;
            copy_qword(&p[2], color);
            copy_qword(&p[5], color);
            copy_qword(&p[8], color);
            p += 10;
        }
    }

    info = 0;
    ch = func_002DB6D8(2);
    cnt = 0;
    func_01B04988(screen, view);
    func_002DD128(identity);
    {
        /* DEBT(REG): retail builds I = 255.0f in a3. */
        register u32 unit __asm__("$7") = 0x437F0000;
        VU0_CTC2(21, unit);
    }
    VU0_OP("vsub.xyzw $vf21, $vf0, $vf0");
    {
        /* DEBT(REG): retail builds the 4096,4096 guard band in a3. */
        register unsigned long guard __asm__("$7") = 0x4580000045800000ULL;
        VU0_QMTC2(20, guard);
    }
    grp = (Group *)((u8 *)mesh + mesh->groups);
    vertices = (Vertex *)((u8 *)mesh + mesh->vertices);
    pkt = (Qword *)0x70000100;
    p = (Qword *)0x70000110;
    drawn = 0;
    multiply_matrix(combined, view, model);
    multiply_matrix(combined, screen, combined);
    LOAD_PROJECTION(combined);
    for (left = mesh->count; left > 0; left -= grp->count, grp = (Group *)tri) {
        bank = 0x70000100;
        tag = 0x700000C8;
        tex = ((unsigned long)grp->tex0[1] << 32) | grp->tex0[0];
        ((Qword *)0x70000020)->d[1] = 6;
        ((Qword *)0x70000020)->d[0] = tex;
        tri = (Triangle *)(grp + 1);
        func_002DA610(0, 0);
        func_002DBA28(ch, 0xF0000000);
        if (grp->type == 2) {
            pos = local[3];
            col = color;
            for (i = 0; i < grp->count; i++, tri++, part++) {
                if (part->remaining <= 0) {
                    continue;
                }
                part->remaining--;
                color[3] = alpha * part->remaining / part->lifetime;
                do { add_xyz(part->velocity, part->velocity, part->acceleration); } while (0);
                add_xyz(part->offset, part->offset, part->velocity);
                add_xyz(part->spin, part->spin, part->damping);
                add_xyz(part->angles, part->angles, part->spin);
                add_angle(&part->angles[0], part->spin[0]);
                add_angle(&part->angles[1], part->spin[1]);
                func_002DD318(local, identity, part->angles[1]);
                func_002DD270(local, local, part->angles[0]);
                add_xyz(pos, part->center, part->offset);
                multiply_matrix(local, combined, local);
                LOAD_PROJECTION(local);
                VU0_LQC2(19, 0, part->center);
                PROJECT(0, 22);
                PROJECT(1, 23);
                PROJECT(2, 24);
                if (clip_status() & 0xC0) {
                    continue;
                }
                p++;
                EMIT(0, 22);
                EMIT(1, 23);
                EMIT(2, 24);
                if (++cnt < 20) {
                    continue;
                }
                func_002DA610(0, 0);
                func_002DBA28(ch, (u32)pkt | 0x80000000);
                info ^= 1;
                p = (Qword *)(info == 0 ? bank : 0x70002100);
                pkt = p;
                p->q = 0;
                p->w[0] = tag;
                cnt = 0;
                p++;
                drawn += 20;
            }
        }
        if (cnt != 0) {
            pkt->q = 0;
            pkt->w[0] = (cnt * 10) | 0x70000000;
            info ^= 1;
            drawn += cnt;
            p = (Qword *)(info == 0 ? bank : 0x70002100);
            cnt = 0;
            func_002DA610(0, 0);
            func_002DBA28(ch, (u32)pkt | 0x80000000);
            pkt = p;
            p->q = 0;
            p->w[0] = tag;
            p++;
        }
    }
    func_002DA610(0, 0);
    return drawn;
}
