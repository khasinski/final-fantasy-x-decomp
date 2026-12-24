#include "common.h"
#include "ffx/dma_channel.h"
#include "vu0.h"
#include "vu0_overlay.h"

#include "../../triangle_particle_mesh.h"
#include "../../textured_mesh_matrix.h"
#include "ovl_qword.h"
#include "ovl_resident.h"
typedef float Matrix[4][4];

static inline int clip_status(void) {
    /* DEBT(REG): retail reads the clip flags through a3 and masks them into v1 inside the block. */
    register int status __asm__("$3");
    OVL_OFF_SCREEN_SPLIT(status);
    return status;
}

/* DEBT(REG): retail copies the colour quadword through a3. */
static inline void copy_qword(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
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
extern void effect_copy_screen_camera_mtx(Matrix, Matrix);
static inline void add_xyz(float *d, float *a, float *b) {
    VU0_ADD_XYZ(d, a, b);
}
#define PROJECT(v, vf) \
    { \
        OVL_LOAD_S16_VF31(v); \
        OVL_PROJECT_VF31(vf); \
    }
#define EMIT(k, vf) \
    { \
        OVL_LOAD_UV_VF31(tri->uv[k]); \
        OVL_STQ_VF31(vf); \
        VU0_SQC2(31, 0, p); \
        p++; \
        copy_qword(p, col); \
        p++; \
        OVL_XYZF_VF31(vf); \
        VU0_SQC2(31, 0, p); \
        p++; \
    }
/* Draw the live triangle particles of a mesh: each one moves, spins and fades, then its triangle is
 * projected and packed into the double-buffered scratchpad banks.  Returns the triangles drawn. */
int triangle_particles_update_draw(Mesh *mesh, Particle *part, Matrix model, int alpha)
{
    Matrix screen, view, combined, identity, local;
    u32 color[4];
    Group *grp;
    Triangle *tri;
    Qword *p;
    Qword *pkt;
    int i, k, next;
    unsigned long tex;
    DmaChannel *ch;
    Vertex *vertices;
    int left, info, cnt, drawn;
    float *pos;
    u32 *col;
    float *acc;
    /* DEBT(REG): retail loads the middle vertex index into v1. */
    register u32 idx __asm__("$3");
    u32 tag;
    Qword *bank;

    sceGsSyncPath(0, 0);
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
        p = (i & 1) == 0 ? (Qword *)0x70000100 : (Qword *)0x70002100;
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
    ch = sceDmaGetChan(2);
    cnt = 0;
    effect_copy_screen_camera_mtx(screen, view);
    sceVu0UnitMatrix(identity);
    VU0_SET_I_255();
    OVL_ZERO_VF21();
    VU0_SET_GUARD_BAND(20);
    grp = (Group *)((u8 *)mesh + mesh->groups);
    vertices = (Vertex *)((u8 *)mesh + mesh->vertices);
    pkt = (Qword *)0x70000100;
    p = (Qword *)0x70000110;
    drawn = 0;
    multiply_matrix(combined, view, model);
    multiply_matrix(combined, screen, combined);
    OVL_LOAD_ROWS4_PAIRS(10, 11, 12, 13, combined);
    for (left = mesh->count; left > 0; left -= grp->count, grp = (Group *)tri) {
        bank = (Qword *)0x70000100;
        tag = 0x700000C8;
        tex = ((unsigned long)grp->tex0[1] << 32) | grp->tex0[0];
        ((Qword *)0x70000020)->d[1] = 6;
        ((Qword *)0x70000020)->d[0] = tex;
        tri = (Triangle *)(grp + 1);
        sceGsSyncPath(0, 0);
        sceDmaSend(ch, (void *)0xF0000000U);
        if (grp->type == 2) {
            for (i = 0; i < grp->count; i++, tri++, part++) {
                if (part->remaining <= 0) {
                    continue;
                }
                part->remaining--;
                color[3] = alpha * part->remaining / part->lifetime;
                acc = part->acceleration;
                /* DEBT(REG): the loop scope weights these references so the allocator ranks them as retail. */
                do { add_xyz(part->velocity, part->velocity, acc); } while (0);
                add_xyz(part->offset, part->offset, part->velocity);
                add_xyz(part->spin, part->spin, part->damping);
                add_xyz(part->angles, part->angles, part->spin);
                add_angle(&part->angles[0], part->spin[0]);
                add_angle(&part->angles[1], part->spin[1]);
                pos = local[3];
                sceVu0RotMatrixY(local, identity, part->angles[1]);
                sceVu0RotMatrixX(local, local, part->angles[0]);
                add_xyz(pos, part->center, part->offset);
                multiply_matrix(local, combined, local);
                OVL_LOAD_ROWS4_PAIRS(10, 11, 12, 13, local);
                VU0_LQC2(19, 0, part->center);
                PROJECT(&vertices[tri->index[0]], 22);
                idx = tri->index[1];
                PROJECT(&vertices[idx], 23);
                PROJECT(&vertices[tri->index[2]], 24);
                if (clip_status() != 0) {
                    continue;
                }
                p++;
                col = color;
                EMIT(0, 22);
                EMIT(1, 23);
                EMIT(2, 24);
                if (++cnt < 20) {
                    continue;
                }
                sceGsSyncPath(0, 0);
                sceDmaSend(ch, DMA_SCRATCHPAD_CHAIN(pkt));
                info ^= 1;
                p = info == 0 ? bank : (Qword *)0x70002100;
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
            p = info == 0 ? bank : (Qword *)0x70002100;
            cnt = 0;
            sceGsSyncPath(0, 0);
            sceDmaSend(ch, DMA_SCRATCHPAD_CHAIN(pkt));
            pkt = p;
            p->q = 0;
            p->w[0] = tag;
            p++;
        }
    }
    sceGsSyncPath(0, 0);
    return drawn;
}
