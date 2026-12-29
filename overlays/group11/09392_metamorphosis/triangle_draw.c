#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/dma_channel.h"
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"
#include "shared/math/effect_interpolation.h"

#include "triangle_particle_mesh.h"
#include "shared/draw/mesh/textured_mesh_matrix.h"
#include "shared/draw/packet/gs_primitive.h"
#include "shared/battle/effect_api.h"
typedef float Matrix[4][4];

static inline int clip_status(void) {
    int status;
    OVL_OFF_SCREEN_BLOCK(status);
    return status;
}

/* DEBT(REG): retail copies the colour quadword through a3. */
static inline void copy_qword(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}
static inline void add_xyz(float *d, float *a, float *b) {
    VU0_ADD_XYZ(d, a, b);
}
#define PROJECT(v, vf) OVL_PROJECT_S16_VF31(vf, v)
#define EMIT(k, vf) \
    { \
        OVL_PUT_STQ_S16(vf, p, tri->uv[k]); \
        p++; \
        copy_qword(p, col); \
        p++; \
        OVL_PUT_XYZF(vf, p); \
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
    int i, k;
    unsigned long tex;
    DmaChannel *ch;
    Vertex *vertices;
    int left, info, cnt, drawn;
    float *pos;
    u32 *col;
    u32 tag;
    Qword *bank;

    sceGsSyncPath(0, 0);
    GS_PACKET_BEGIN(p, 1);
    color[0] = 128;
    color[1] = 128;
    color[2] = 128;
    color[3] = alpha;

    /* Prefill both scratchpad banks with the triangle GIF tags and the base color. */
    for (i = 0; i < 2; i++) {
        p = SCRATCHPAD_BANK_AT(i & 1, 16);
        p->q = 0;
        p->w[0] = 0x70000000 | 200;
        p++;
        for (k = 19; k >= 0; k--) {
            p->q = 0;
            p->d[0] = SCE_GIF_SET_TAG(3, 1, 1, GS_PRIM_TRIANGLE | GS_PRIM_GOURAUD | GS_PRIM_TEXTURED | GS_PRIM_BLEND, 0, 3);
            p->d[1] = GIF_REGS3(GIF_REG_ST, GIF_REG_RGBAQ, GIF_REG_XYZF2);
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
    pkt = SCRATCHPAD_BANK_AT(0, 16);
    p = SCRATCHPAD_BANK_AT(0, 17);
    drawn = 0;
    multiply_matrix(combined, view, model);
    multiply_matrix(combined, screen, combined);
    OVL_LOAD_ROWS4(10, 11, 12, 13, combined);
    for (left = mesh->count; left > 0; left -= grp->count, grp = (Group *)tri) {
        bank = SCRATCHPAD_BANK_AT(0, 16);
        tag = 0x70000000 | 200;
        tex = ((unsigned long)grp->tex0[1] << 32) | grp->tex0[0];
        (GS_PACKET + 2)->d[1] = GS_REG_TEX0_1;
        (GS_PACKET + 2)->d[0] = tex;
        tri = (Triangle *)(grp + 1);
        sceGsSyncPath(0, 0);
        sceDmaSend(ch, GS_PACKET_DMA);
        if (grp->type == 2) {
            for (i = 0; i < grp->count; i++, tri++, part++) {
                if (part->remaining <= 0) {
                    continue;
                }
                part->remaining--;
                color[3] = alpha * part->remaining / part->lifetime;
                add_xyz(part->velocity, part->velocity, part->acceleration);
                add_xyz(part->offset, part->offset, part->velocity);
                add_xyz(part->spin, part->spin, part->damping);
                add_xyz(part->angles, part->angles, part->spin);
                wrap_angle(&part->angles[0], part->spin[0]);
                wrap_angle(&part->angles[1], part->spin[1]);
                pos = local[3];
                sceVu0RotMatrixY(local, identity, part->angles[1]);
                sceVu0RotMatrixX(local, local, part->angles[0]);
                add_xyz(pos, part->center, part->offset);
                multiply_matrix(local, combined, local);
                OVL_LOAD_ROWS4(10, 11, 12, 13, local);
                VU0_LQC2(19, 0, part->center);
                PROJECT(&vertices[tri->index[0]], 22);
                PROJECT(&vertices[tri->index[1]], 23);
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
