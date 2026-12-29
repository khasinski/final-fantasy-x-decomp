/* Lit, fogged textured mesh renderer with a dark back: guard-band culls each triangle on VU0 and streams 20-triangle GIF packets
 * from two alternating scratchpad banks. The colours of the corners are in the mesh.
 * The including file defines DRAW_LIT_MESH, PROJECTION_MATRICES and DEPTH_PARAMS. */
#include "ffx/gs_prim.h"
#include "shared/draw/packet/gs_packet.h"
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"

typedef float Vec[4];
typedef Vec Matrix[4];
typedef struct { u32 unused, packets; u8 pad08[8]; s16 triangles; } Mesh;
typedef struct {
    u8 unused; s8 type; s16 count;
    u32 pad04, texture[2]; u8 alpha[2], pad12[14];
} Packet;
typedef struct { u8 colors[3][4]; u16 vertex[3], unused, uv[3][2]; } Triangle;

extern void PROJECTION_MATRICES(Matrix *, Matrix *);
extern void DEPTH_PARAMS(float *, void *);

#define PACKET_TRIANGLES 20
#define TRIANGLE_QWC 10
/* The scratchpad starts with the packet for the texture and the blending; the triangles are in the two banks behind it. */
#define SETUP_QWC 16
#define TRIANGLE_BANK(bank) SCRATCHPAD_BANK_AT(bank, SETUP_QWC)

/* Project one vertex, writing its perspective-correct STQ and packed XYZF. */
#define PROJECT_VERTEX(reg, index) { \
    stq[0] = tri->uv[index][0] * uv_scale; \
    stq[1] = tri->uv[index][1] * uv_scale; \
    OVL_PROJECT_CORNER(reg, &vertices[tri->vertex[index]], stq, out); \
    out++; \
    out[0].w[0] = tri->colors[index][0]; \
    out[0].w[1] = tri->colors[index][1]; \
    out[0].w[2] = tri->colors[index][2]; \
    out += 2; \
}

void DRAW_LIT_MESH(Mesh *mesh, Matrix *world, Vec *vertices, int alpha)
{
    Matrix projection, view, transform;
    Vec stq __attribute__((aligned(16))), fog_params;
    int fog_color[4];
    Qword back_color;
    Qword *bank, *out;
    Vec normal __attribute__((aligned(16)));
    DmaChannel *channel;
    int remaining;
    float *normal_ptr;
    u32 full_tag;
    Qword *base_bank;
    Packet *packet;
    float uv_scale;
    int side, i, count;
    Qword *setup;

    setup = GS_PACKET;
    sceGsSyncPath(0, 0);
    setup->q = 0;
    setup->w[0] = DMA_TAG_END(3);
    setup++;
    setup->q = 0;
    setup->d[0] = SCE_GIF_SET_TAG(2, 1, 0, 0, 0, 1);
    setup->d[1] = GIF_REG_AD;
    for (i = 0; i < 2; i++) {
        int slots;
        setup = TRIANGLE_BANK(i & 1);
        setup++;
        for (slots = 0; slots < PACKET_TRIANGLES; slots++) {
            setup->q = 0;
            setup->d[0] = SCE_GIF_SET_TAG(1, 1, 1, SCE_GS_SET_PRIM(GS_PRIM_TRIANGLE, 1, 1, 1, 1, 0, 0, 0, 0), 0, 9);
            setup->d[1] = GIF_REGS_TRIANGLE(GIF_REG_ST, GIF_REG_RGBAQ, GIF_REG_XYZF2);
            setup += 2;
            setup->w[3] = alpha;
            setup += 3;
            setup->w[3] = alpha;
            setup += 3;
            setup->w[3] = alpha;
            setup += 2;
        }
    }
    back_color.w[0] = 32;
    back_color.w[1] = 32;
    back_color.w[2] = 32;
    back_color.w[3] = alpha;
    uv_scale = 1.0f / 4096.0f;
    channel = sceDmaGetChan(2);
    PROJECTION_MATRICES(&projection, &view);
    DEPTH_PARAMS(fog_params, fog_color);
    packet = (Packet *)((u8 *)mesh + mesh->packets);
    sceVu0MulMatrix(&transform, &view, world);
    sceVu0MulMatrix(&transform, &projection, &transform);
    stq[2] = 1.0f;
    stq[3] = 0.0f;
    OVL_LIT_MESH_SETUP(fog_params, &transform);

    out = TRIANGLE_BANK(0);
    out->q = 0;
    out->w[0] = DMA_TAG_END(PACKET_TRIANGLES * TRIANGLE_QWC);
    bank = TRIANGLE_BANK(0);
    out = TRIANGLE_BANK(0) + 1;
    side = 0;
    count = 0;
    remaining = mesh->triangles;
    if (remaining > 0) {
        base_bank = TRIANGLE_BANK(0);
        full_tag = DMA_TAG_END(PACKET_TRIANGLES * TRIANGLE_QWC);
        normal_ptr = normal;
        do {
            Triangle *tri = (Triangle *)(packet + 1);
            Qword *addr;
            {
                unsigned long hi, lo, gs;
                addr = GS_PACKET + 2;
                hi = packet->texture[1];
                lo = packet->texture[0];
                gs = GS_REG_TEX0_1;
                addr->d[1] = gs;
                addr->d[0] = (hi << 32) | lo;
            }
            {
                unsigned long hi, lo, gs;
                addr = GS_PACKET + 3;
                hi = packet->alpha[1];
                lo = packet->alpha[0];
                gs = GS_REG_ALPHA_1;
                addr->d[1] = gs;
                addr->d[0] = (hi << 32) | lo;
            }
            sceGsSyncPath(0, 0);
            sceDmaSend(channel, GS_PACKET_DMA);
            if (packet->type == 16) {
                int limit = packet->count;
                i = 0;
                if (i < limit) {
                    do {
                        unsigned long clipped;
                        out++;
                        PROJECT_VERTEX(22, 0);
                        PROJECT_VERTEX(23, 1);
                        PROJECT_VERTEX(24, 2);
                        OVL_OFF_SCREEN_BLOCK(clipped);
                        if (clipped) {
                            out -= TRIANGLE_QWC;
                        } else {
                            OVL_FACE_NORMAL_LOADED(normal_ptr);
                            if (normal[2] > 0.0f) {
                                Qword *p;
                                p = out - 8;
                                MMI_COPY_VEC_A3(p, &back_color);
                                p = out - 7;
                                p->w[2] -= 4096;
                                p = out - 5;
                                MMI_COPY_VEC_A3(p, &back_color);
                                p = out - 4;
                                p->w[2] -= 4096;
                                p = out - 2;
                                MMI_COPY_VEC_A3(p, &back_color);
                                p = out - 1;
                                p->w[2] -= 4096;
                            }
                            if (++count >= PACKET_TRIANGLES) {
                                sceGsSyncPath(0, 0);
                                side ^= 1;
                                sceDmaSend(channel, DMA_SCRATCHPAD_CHAIN(bank));
                                out = !side ? base_bank : TRIANGLE_BANK(1);
                                out->q = 0;
                                bank = out;
                                out->w[0] = full_tag;
                                out++;
                                count = 0;
                            }
                        }
                        limit = packet->count;
                        i++;
                        tri++;
                    } while (i < limit);
                }
            }
            if (count) {
                bank->q = 0;
                bank->w[0] = DMA_TAG_END(count * TRIANGLE_QWC);
                side ^= 1;
                out = !side ? base_bank : TRIANGLE_BANK(1);
                sceGsSyncPath(0, 0);
                sceDmaSend(channel, DMA_SCRATCHPAD_CHAIN(bank));
                out->q = 0;
                bank = out;
                out->w[0] = full_tag;
                out++;
                count = 0;
            }
            remaining -= packet->count;
            packet = (Packet *)tri;
        } while (remaining > 0);
    }
    sceGsSyncPath(0, 0);
}
