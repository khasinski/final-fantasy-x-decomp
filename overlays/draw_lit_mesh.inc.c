#include "ffx/dma_channel.h"
#include "vu0.h"

typedef float Vec[4];
typedef Vec Matrix[4];
typedef union { u_long128 q; unsigned long d[2]; u32 w[4]; } Word;
typedef struct { u32 unused, packets; u8 pad08[8]; s16 triangles; } Mesh;
typedef struct {
    u8 unused; s8 type; s16 count;
    u32 pad04, texture[2]; u8 alpha[2], pad12[14];
} Packet;
typedef struct { u8 colors[3][4]; u16 vertex[3], unused, uv[3][2]; } Triangle;

extern int func_002DA610(int, int);
extern void sceVu0MulMatrix(void *, void *, void *);
extern void PROJECTION_MATRICES(Matrix *, Matrix *);
extern void DEPTH_PARAMS(float *, void *);

#define SETUP ((Word *)0x70000000)

/* Project one vertex, writing its perspective-correct STQ and packed XYZF. */
#define PROJECT_VERTEX(reg, index) { \
    stq[0] = tri->uv[index][0] * uv_scale; \
    stq[1] = tri->uv[index][1] * uv_scale; \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%0)\n\t" \
        "lqc2 $vf30, 0(%1)\n\t" \
        "vmulax.xyzw ACC, $vf1, $vf31x\n\t" \
        "vmadday.xyzw ACC, $vf2, $vf31y\n\t" \
        "vmaddaz.xyzw ACC, $vf3, $vf31z\n\t" \
        "vmaddw.xyzw $vf" #reg ", $vf4, $vf31w\n\t" \
        "vdiv Q, $vf0w, $vf" #reg "w\n\t" \
        "vmulx.w $vf29, $vf" #reg ", $vf17x\n\t" \
        "vaddi.w $vf29, $vf29, I\n\t" \
        "vminii.w $vf29, $vf29, I\n\t" \
        "vmaxy.w $vf29, $vf29, $vf17y\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf30, $vf30, Q\n\t" \
        "sqc2 $vf30, 0(%2)\n\t" \
        "vmulq.xyz $vf" #reg ", $vf" #reg ", Q\n\t" \
        "vftoi4.xyz $vf29, $vf" #reg "\n\t" \
        "vftoi4.w $vf29, $vf29\n\t" \
        "sqc2 $vf29, 32(%2)" \
        : : "r"(&vertices[tri->vertex[index]]), "r"(stq), "r"(out) : "memory"); \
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
    Word back_color;
    Word *bank, *out;
    Vec normal __attribute__((aligned(16)));
    DmaChannel *channel;
    int remaining;
    float *normal_ptr;
    u32 full_tag;
    Word *base_bank;
    Packet *packet;
    float uv_scale;
    int side, i, count;
    Word *setup;

    setup = SETUP;
    func_002DA610(0, 0);
    setup->q = 0;
    setup->w[0] = 0x70000003;
    setup++;
    setup->q = 0;
    setup->d[0] = 0x1000000000008002ULL;
    setup->d[1] = 0xE;
    for (i = 0; i < 2; i++) {
        int slots;
        setup = ((i & 1) == 0) ? (Word *)0x70000100 : (Word *)0x70002100;
        setup++;
        for (slots = 0; slots < 20; slots++) {
            setup->q = 0;
            setup->d[0] = 0x903DC00000008001ULL;
            setup->d[1] = 0x412412412ULL;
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
    __asm__ volatile(
        "lui      $7, 0x437f\n\t"
        "ctc2     $7, $vi21\n\t"
        "dli      $7, 0x4580000045800000\n\t"
        "qmtc2    $7, $vf20\n\t"
        "vsub.xyzw $vf21, $vf0, $vf0\n\t"
        "lqc2     $vf17, 0(%0)\n\t"
        "lqc2     $vf1, 0(%1)\n\t"
        "lqc2     $vf2, 16(%1)\n\t"
        "lqc2     $vf3, 32(%1)\n\t"
        "lqc2     $vf4, 48(%1)"
        : : "r"(fog_params), "r"(&transform) : "$7", "memory");

    out = (Word *)0x70000100;
    out->q = 0;
    out->w[0] = 0x700000c8;
    bank = (Word *)0x70000100;
    out = (Word *)0x70000110;
    side = 0;
    count = 0;
    remaining = mesh->triangles;
    if (remaining > 0) {
        base_bank = (Word *)0x70000100;
        full_tag = 0x700000c8;
        normal_ptr = normal;
        do {
            Triangle *tri = (Triangle *)(packet + 1);
            Word *addr;
            {
                unsigned long hi, lo, gs;
                addr = SETUP + 2;
                hi = packet->texture[1];
                lo = packet->texture[0];
                gs = 6;
                addr->d[1] = gs;
                addr->d[0] = (hi << 32) | lo;
            }
            {
                unsigned long hi, lo, gs;
                addr = SETUP + 3;
                hi = packet->alpha[1];
                lo = packet->alpha[0];
                gs = 66;
                addr->d[1] = gs;
                addr->d[0] = (hi << 32) | lo;
            }
            func_002DA610(0, 0);
            sceDmaSend(channel, (void *)((uptr)SETUP | 0x80000000U));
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
                        __asm__ volatile(
                            "vnop\n\t"
                            "ctc2.ni  $0, $vi16\n\t"
                            "vsub.xyw $vf30, $vf22, $vf21\n\t"
                            "vsub.xy  $vf30, $vf20, $vf22\n\t"
                            "vsub.xyw $vf30, $vf23, $vf21\n\t"
                            "vsub.xy  $vf30, $vf20, $vf23\n\t"
                            "vsub.xyw $vf30, $vf24, $vf21\n\t"
                            "vsub.xy  $vf30, $vf20, $vf24\n\t"
                            "vnop\n\t"
                            "vnop\n\t"
                            "vnop\n\t"
                            "vnop\n\t"
                            "vnop\n\t"
                            "cfc2     $7, $vi16\n\t"
                            "andi     %0, $7, 0xc0"
                            : "=r"(clipped) : : "$7");
                        if (clipped) {
                            out -= 10;
                        } else {
                            __asm__ volatile(
                                "vsub.xyz $vf31, $vf23, $vf22\n\t"
                                "vsub.xyz $vf30, $vf24, $vf22\n\t"
                                "vopmula.xyz ACC, $vf31, $vf30\n\t"
                                "vopmsub.xyz $vf30, $vf30, $vf31\n\t"
                                "sqc2     $vf30, 0(%0)"
                                : : "r"(normal_ptr) : "memory");
                            if (normal[2] > 0.0f) {
                                Word *p;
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
                            if (++count >= 20) {
                                func_002DA610(0, 0);
                                side ^= 1;
                                sceDmaSend(channel, (void *)((uptr)bank | 0x80000000U));
                                out = !side ? base_bank : (Word *)0x70002100;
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
                bank->w[0] = 0x70000000 | (count * 10);
                side ^= 1;
                out = !side ? base_bank : (Word *)0x70002100;
                func_002DA610(0, 0);
                sceDmaSend(channel, (void *)((uptr)bank | 0x80000000U));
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
    func_002DA610(0, 0);
}
