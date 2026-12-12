#include "point_projection.h"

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
extern u32 *func_002DB6D8(int);
extern void func_002DBA28(void *, int);
extern void func_002DCE38(void *, void *, void *);
extern void PROJECTION_MATRICES(Matrix *, Matrix *);
extern void DEPTH_PARAMS(float *, void *);

#define SETUP ((Word *)0x70000000)
static inline Word *packet_bank(int index)
{
    return (Word *)(index ? 0x70002100 : 0x70000100);
}

/* Project one vertex, writing its perspective-correct STQ and packed XYZF. */
#define PROJECT_VERTEX(reg, index) { \
    stq[0] = tri->uv[index][0] * uv_scale; \
    stq[1] = tri->uv[index][1] * uv_scale; \
    VU0_LQC2(31, 0, &vertices[tri->vertex[index]]); \
    VU0_LQC2(30, 0, coords); \
    PROJECT_ACCUMULATE_XYZ(); \
    VU0_OP("vmaddw.xyzw $vf" #reg ", $vf4, $vf31w"); \
    VU0_OP("vdiv Q, $vf0w, $vf" #reg "w"); \
    VU0_OP("vmulx.w $vf29, $vf" #reg ", $vf17x"); \
    VU0_OP("vaddi.w $vf29, $vf29, I"); \
    VU0_OP("vminii.w $vf29, $vf29, I"); \
    VU0_OP("vmaxy.w $vf29, $vf29, $vf17y"); \
    VU0_OP("vwaitq"); \
    VU0_OP("vmulq.xyz $vf30, $vf30, Q"); \
    VU0_SQC2(30, 0, out); \
    VU0_OP("vmulq.xyz $vf" #reg ", $vf" #reg ", Q"); \
    VU0_OP("vftoi4.xyz $vf29, $vf" #reg); \
    VU0_OP("vftoi4.w $vf29, $vf29"); \
    VU0_SQC2(29, 32, out); \
    out++; \
    /* DEBT(ORDER): Keep out live across this point. */ \
    __asm__("" : "+r"(out)); \
    out[0].w[0] = tri->colors[index][0]; \
    out[0].w[1] = tri->colors[index][1]; \
    out[0].w[2] = tri->colors[index][2]; \
    out += 2; \
}

/* Accumulate the VU status flags for the three projected vertices. */
static inline unsigned clip_flags(void)
{
    /* DEBT(REG): Keep flags in $7 for the VU0_CFC2 operands. */
    register unsigned flags __asm__("$7");
    VU0_OP("vnop");
    VU0_CTC2_NI_ZERO(16);
#define CHECK_VERTEX(reg) { \
    VU0_OP("vsub.xyw $vf30, $vf" #reg ", $vf21"); \
    VU0_OP("vsub.xy $vf30, $vf20, $vf" #reg); \
}
    CHECK_VERTEX(22);
    CHECK_VERTEX(23);
    CHECK_VERTEX(24);
#undef CHECK_VERTEX
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_CFC2(flags, 16);
    return flags;
}

/* A back-facing vertex gets a flat color and a bias in its packed depth. */
static inline void shade_back(Word *rgba, const Word *color)
{
    /* DEBT(REG): Keep back in $30 for the assignment to shade. */
    register const Word *back __asm__("$30") = color;
    /* DEBT(REG): Keep dst in $3 for the assignment from shade. */
    register Word *dst __asm__("$3") = rgba;
    /* DEBT(REG): Keep shade in $7 for the assignment from back->q. */
    register u_long128 shade __asm__("$7");
    /* DEBT(REG): Keep depth in $2 for the assignment from dst->w[2]. */
    register u32 depth __asm__("$2");
    /* DEBT(ORDER): Keep dst live across this point. */
    __asm__("" : "+r"(dst));
    /* DEBT(ORDER): Require color at this point to constrain instruction scheduling. */
    __asm__("" : : "r"(color));
    /* DEBT(ORDER): Keep back live across this point. */
    __asm__("" : "+r"(back));
    shade = back->q;
    dst->q = shade;
    dst = rgba + 1;
    /* DEBT(ORDER): Keep dst live across this point. */
    __asm__("" : "+r"(dst));
    depth = dst->w[2];
    dst->w[2] = depth - 4096;
}

void DRAW_LIT_MESH(Mesh *mesh, Matrix *world, Vec *vertices, int alpha)
{
    Matrix projection, view, transform;
    Vec stq __attribute__((aligned(16))), fog_params;
    int fog_color[4];
    Word back_color;
    /* DEBT(REG): Keep the active light bank in $19 across the mesh loop. */
    /* DEBT(REG): Hold the draw output pointer in $16 while writing the packet. */
    register Word *bank __asm__("$19"), *out __asm__("$16");
    Vec normal __attribute__((aligned(16)));
    void *channel;
    int remaining;
    float *normal_ptr;
    u32 full_tag;
    /* DEBT(REG): Keep first_base in $6 for the assignment from 0x70000000. */
    register u32 first_base __asm__("$6");
    Word *base_bank;
    Word *back_addr;
    /* DEBT(REG): Keep bank_index in $21 for the assignment to next. */
    register int bank_index __asm__("$21") = 0;
    Packet *packet;
    float uv_scale;
    /* DEBT(REG): Keep the active packet bank index in s7 across both flush paths. */
    register int side __asm__("$23");
    /* DEBT(REG): Carry the element index in $21 through the draw loop. */
    /* DEBT(REG): Keep the mesh element count in $22 during iteration. */
    register int i __asm__("$21"), count __asm__("$22");

    /* DEBT(ORDER): Keep vertices live across this point. */
    __asm__("" : "+r"(vertices));
    {
        /* DEBT(REG): Keep model in $20 for the assignment to mesh. */
        register Mesh *model __asm__("$20") = mesh;
        /* DEBT(ORDER): Keep model live across this point. */
        __asm__("" : "+r"(model));
        mesh = model;
    }
    /* DEBT(ORDER): Keep bank_index live across this point. */
    __asm__("" : "+r"(bank_index));
    func_002DA610(0, 0);
    {
        /* DEBT(REG): Keep setup in $16 for the assignment from empty. */
        register Word *setup __asm__("$16") = SETUP;
        /* DEBT(REG): Keep empty in $3 for the assignment from 0. */
        register u_long128 empty __asm__("$3");
        u32 endTag;
        /* DEBT(REG): Keep gifTag in $4 for the assignment from 0x1000000000008002ULL. */
        register unsigned long gifTag __asm__("$4");
        /* DEBT(REG): Keep emptyGif in $9 for the assignment from 0. */
        register u_long128 emptyGif __asm__("$9");
        endTag = 0x70000000;
        /* DEBT(ORDER): Keep endTag live across this point. */
        __asm__("" : "+r"(endTag));
        empty = 0;
        /* DEBT(ORDER): Require empty at this point to constrain instruction scheduling. */
        __asm__("" : "+r"(empty));
        setup->q = empty;
        endTag |= 3;
        setup->w[0] = endTag;
        setup++;
        gifTag = 0x1000000000008002ULL;
        emptyGif = 0;
        /* DEBT(ORDER): Keep emptyGif live across this point. */
        __asm__("" : "+r"(emptyGif));
        /* DEBT(ORDER): Prepare the GIF tag as the setup pointer advances. */
        __asm__("" : "+r"(gifTag) : "r"(setup));
        setup->q = emptyGif;
        {
            /* DEBT(REG): Keep ad in $5 for the assignment to setup->d[1]. */
            register unsigned long ad __asm__("$5") = 14;
            /* DEBT(ORDER): Keep the AD register code after the blank tag and GIF constant. */
            __asm__("" : "+r"(ad) : "m"(*setup), "r"(gifTag));
            first_base = 0x70000000;
            /* DEBT(ORDER): Keep the bank base and AD code ready before the tag store. */
            __asm__("" : "+r"(gifTag) : "r"(first_base), "r"(ad));
            setup->d[1] = ad;
        }
        setup->d[0] = gifTag;
        /* DEBT(ORDER): Finish the setup word before preparing the packet header. */
        __asm__("" : "+m"(*setup));
    }
    {
        /* DEBT(REG): Keep header in $8 for the assignment to gif_tag->d[0]. */
        register unsigned long header __asm__("$8") = 0x903DC00000008001ULL;
        /* DEBT(REG): Keep regs in $7 for the assignment to gif_tag->d[1]. */
        register unsigned long regs __asm__("$7") = 0x412412412ULL;
        /* DEBT(REG): Keep first in $6 for the assignment to start. */
        register Word *first __asm__("$6") = (Word *)(first_base | 0x100);
        /* DEBT(REG): Keep next in $5 for the assignment from bank_index + 1. */
        register int next __asm__("$5");
        /* DEBT(ORDER): Require &view, &fog_params, &fog_color, &transform at this point to constrain instruction scheduling. */
        __asm__("" : "+r"(header) : "r"(&view), "r"(&fog_params), "r"(&fog_color), "r"(&transform));
        /* DEBT(ORDER): Keep header live across this point with *SETUP available. */
        __asm__("" : "+r"(header) : "m"(*SETUP));
        do {
            int slots;
            /* DEBT(REG): Keep start in $16 for the assignment from first. */
            register Word *start __asm__("$16") = (Word *)0x70002100;
            /* DEBT(ORDER): Keep start live across this point. */
            __asm__("" : "+r"(start));
            next = bank_index + 1;
            /* DEBT(ORDER): Keep next live across this point. */
            __asm__("" : "+r"(next));
            if (!(bank_index & 1))
                start = first;
            {
                /* Cursor starts at the first RGBAQ in each ten-word triangle. */
                typedef struct {
                    Word rgba0, xyz0, stq1, rgba1, xyz1, stq2, rgba2, xyz2;
                    Word next_tag, next_stq0;
                } PacketSlot;
                /* DEBT(REG): Keep row in $3 for the assignment to address. */
                register PacketSlot *row __asm__("$3") = (PacketSlot *)(start + 3);
                /* DEBT(REG): Keep address in $2 for the assignment from (u32)row. */
                register u32 address __asm__("$2");
                /* DEBT(ORDER): Keep row live across this point. */
                __asm__("" : "+r"(row));
                address = (u32)row;
                /* DEBT(ORDER): Keep address live across this point. */
                __asm__("" : "+r"(address));
                slots = 19;
                do {
                    Word *gif_tag;
                    slots--;
                    /* DEBT(ORDER): Keep slots live across this point with row, address available. */
                    __asm__("" : "+r"(slots) : "r"(row), "r"(address));
                    gif_tag = (Word *)(address - 2 * sizeof(Word));
                    gif_tag->q = 0;
                    gif_tag->d[0] = header;
                    gif_tag->d[1] = regs;
                    row->rgba0.w[3] = alpha;
                    row->rgba1.w[3] = alpha;
                    ((PacketSlot *)address)->rgba2.w[3] = alpha;
                    /* DEBT(ORDER): Keep address live across this point. */
                    __asm__("" : "+r"(address) : "m"(((PacketSlot *)address)->rgba2));
                    address += sizeof(*row);
                    row = (PacketSlot *)address;
                } while (slots >= 0);
                /* DEBT(ORDER): Keep next live across this point with row, slots available. */
                __asm__("" : "+r"(next) : "r"(row), "r"(slots));
            }
            bank_index = next;
        } while (bank_index < 2);
    }
    back_color.w[0] = 32;
    back_color.w[1] = 32;
    back_color.w[2] = 32;
    back_color.w[3] = alpha;
    {
        /* DEBT(REG): Keep acquired in $2 for the assignment to channel. */
        register void *acquired __asm__("$2") = func_002DB6D8(2);
        /* DEBT(REG): Keep view_arg in $5 for the PROJECTION_MATRICES operands. */
        register Matrix *view_arg __asm__("$5") = &view;
        uv_scale = 1.0f / 4096.0f;
        /* DEBT(ORDER): Require uv_scale at this point to constrain instruction scheduling. */
        __asm__ volatile("" : : "f"(uv_scale));
        channel = acquired;
        PROJECTION_MATRICES(&projection, view_arg);
    }
    DEPTH_PARAMS(fog_params, fog_color);
    packet = (Packet *)((u8 *)mesh + mesh->packets);
    func_002DCE38(&transform, &view, world);
    func_002DCE38(&transform, &projection, &transform);
    stq[2] = 1.0f;
    stq[3] = 0.0f;
    /* DEBT(ORDER): Require stq[2] at this point to constrain instruction scheduling. */
    __asm__ volatile("" : : "m"(stq[2]) : "$7");
    /* DEBT(REG): Keep scale in $7 for the value 0x437f0000. */
    { register u32 scale __asm__("$7") = 0x437f0000; VU0_CTC2(21, scale); }
    /* DEBT(REG): Keep limits_xy in $7 for the value 0x4580000045800000ULL. */
    { register unsigned long limits_xy __asm__("$7") = 0x4580000045800000ULL; VU0_QMTC2(20, limits_xy); }
    VU0_OP("vsub.xyzw $vf21, $vf0, $vf0");
    VU0_LQC2(17, 0, fog_params);
    VU0_LQC2(1, 0, &transform);
    VU0_LQC2(2, 16, &transform);
    VU0_LQC2(3, 32, &transform);
    VU0_LQC2(4, 48, &transform);

    out = packet_bank(0);
    /* DEBT(ORDER): Keep out live across this point. */
    __asm__("" : "+r"(out));
    {
        u32 tag = 0x70000000;
        u_long128 clear = 0;
        /* DEBT(ORDER): Keep tag live across this point. */
        __asm__("" : "+r"(tag));
        out->q = clear;
        out->w[0] = tag | 200;
    }
    bank = packet_bank(0);
    out = packet_bank(0) + 1;
    side = 0;
    count = 0;
    remaining = mesh->triangles;
    if (remaining <= 0)
        goto done;
    {
        /* DEBT(REG): Keep base in $4 for the assignment to base_bank. */
        register u32 base __asm__("$4") = 0x70000000;
        /* DEBT(REG): Keep tag in $5 for the assignment from 0xc8. */
        register u32 tag __asm__("$5") = 0x70000000;
        /* DEBT(ORDER): Materialize both scratchpad bases before the normal pointer. */
        __asm__ volatile("" : "+r"(base), "+r"(tag));
        base_bank = (Word *)base;
        /* DEBT(FAKE): Retain the intermediate bank base in the stack slot before adding the offset. */
        __asm__("" : "+r"(base) : "g"(base_bank));
        full_tag = tag;
        /* DEBT(FAKE): Preserve the initial tag spill before merging the packet length. */
        __asm__("" : "+r"(tag) : "g"(full_tag));
        normal_ptr = normal;
        /* DEBT(ORDER): Keep the unmodified bank and tag available until both spills are complete. */
        __asm__("" : "+r"(tag) : "g"(base_bank), "g"(full_tag));
        base |= 0x100;
        /* DEBT(ORDER): Finalize the first packet address before publishing the tag. */
        __asm__("" : "+r"(base));
        base_bank = (Word *)base;
        tag |= 0xc8;
        full_tag = tag;
        back_addr = &back_color;
        /* DEBT(ORDER): Prepare back-face shading after the bank and tag are ready. */
        __asm__("" : "+r"(back_addr) : "g"(base_bank), "r"(tag));
    }
    do {
        Triangle *tri = (Triangle *)(packet + 1);
        {
            /* DEBT(REG): Keep addr in $7 for the assignment from gs. */
            register Word *addr __asm__("$7") = SETUP + 2;
            unsigned long hi = packet->texture[1];
            unsigned long lo = packet->texture[0];
            unsigned long gs = 6;
            addr->d[1] = gs;
            addr->d[0] = (hi << 32) | lo;
        }
        {
            /* DEBT(REG): Keep addr in $7 for the assignment from gs. */
            register Word *addr __asm__("$7") = SETUP + 3;
            unsigned long hi = packet->alpha[1];
            unsigned long lo = packet->alpha[0];
            unsigned long gs = 66;
            addr->d[1] = gs;
            addr->d[0] = (hi << 32) | lo;
        }
        func_002DA610(0, 0);
        {
            /* DEBT(REG): Keep chain in $5 for the func_002DBA28 operands. */
            register int chain __asm__("$5") = (int)((u32)SETUP | 0x80000000);
            /* DEBT(ORDER): Require chain at this point to constrain instruction scheduling. */
            __asm__("" : : "r"(chain));
            func_002DBA28(channel, chain);
        }
        if (packet->type == 16) {
            /* DEBT(REG): Keep limit in $2 for the assignment from packet->count. */
            register int limit __asm__("$2");
            float *coords;
            i = 0;
            limit = packet->count;
            if (i < limit) {
                coords = stq;
                do {
                    /* DEBT(REG): Keep clipped in $2 for the assignment from clip_flags() & 0xC0. */
                    register unsigned clipped __asm__("$2");
                    out++;
                    PROJECT_VERTEX(22, 0);
                    PROJECT_VERTEX(23, 1);
                    PROJECT_VERTEX(24, 2);
                    clipped = clip_flags() & 0xC0;
                    if (clipped) {
                        out -= 10;
                    } else {
                        /* DEBT(ORDER): Require normal_ptr at this point to constrain instruction scheduling. */
                        __asm__("" : : "r"(normal_ptr));
                        VU0_OP("vsub.xyz $vf31, $vf23, $vf22");
                        VU0_OP("vsub.xyz $vf30, $vf24, $vf22");
                        VU0_OP("vopmula.xyz ACC, $vf31, $vf30");
                        VU0_OP("vopmsub.xyz $vf30, $vf30, $vf31");
                        VU0_SQC2(30, 0, normal_ptr);
                        if (normal[2] > 0.0f) {
                            shade_back(out - 8, back_addr);
                            shade_back(out - 5, back_addr);
                            shade_back(out - 2, back_addr);
                        }
                        if (++count >= 20) {
                            func_002DA610(0, 0);
                            {
                                /* DEBT(REG): Keep mask in $3 for the func_002DBA28 operands. */
                                register u32 mask __asm__("$3") = 0x80000000;
                                out = SETUP;
                                /* DEBT(ORDER): Keep out live across this point. */
                                __asm__("" : "+r"(out));
                                /* DEBT(ORDER): Keep mask live across this point with out available. */
                                __asm__("" : "+r"(mask) : "r"(out));
                                out = (Word *)((u32)out | 0x2100);
                                side ^= 1;
                                /* DEBT(ORDER): Keep side live across this point. */
                                __asm__("" : "+r"(side));
                                func_002DBA28(channel, (int)((u32)bank | mask));
                                {
                                    /* DEBT(REG): Clear the next packet with the quadword in t1. */
                                    register u_long128 empty __asm__("$9") = 0;
                                    count = 0;
                                    /* DEBT(FAKE): Handwritten movz reproduces the bank selection.
                                     * Exclude v1 to reload the first bank in a0 and have the
                                     * empty quadword ready before selecting the destination. */
                                    __asm__("movz %0,%1,%2" : "+r"(out)
                                            : "r"(base_bank), "r"(side), "r"(empty) : "$3");
                                    out->q = empty;
                                }
                            }
                            bank = out;
                            out->w[0] = full_tag;
                            out++;
                        }
                    }
                    limit = packet->count;
                    i++;
                    tri++;
                } while (i < limit);
            }
        }
        if (count) {
            /* DEBT(REG): Keep size in $2 for the assignment from type. */
            register u32 size __asm__("$2") = count * 10;
            /* DEBT(REG): Keep zero in $4 for the assignment to bank->q. */
            register u_long128 zero __asm__("$4") = 0;
            /* DEBT(REG): Keep wait_arg in $4 for the func_002DA610 operands. */
            register int wait_arg __asm__("$4");
            int wait_mode = 0;
            /* DEBT(ORDER): Prepare the packet length before clearing the partial bank. */
            __asm__("" : "+r"(size) : "r"(out));
            /* DEBT(ORDER): Keep zero live across this point. */
            __asm__("" : "+r"(zero));
            bank->q = zero;
            /* DEBT(FAKE): The empty template supplies wait_arg through the constrained inputs zero. */
            __asm__("" : "=r"(wait_arg) : "0"(zero));
            {
                /* DEBT(REG): Keep type in $3 for the assignment to size |. */
                register u32 type __asm__("$3") = 0x70000000;
                /* DEBT(REG): Keep first in $9 for the test (!side) out = first;. */
                register Word *first __asm__("$9") = base_bank;
                out = SETUP;
                /* DEBT(ORDER): Keep out live across this point with type available. */
                __asm__("" : "+r"(out) : "r"(type));
                /* DEBT(ORDER): Keep first live across this point with wait_arg available. */
                __asm__("" : "+r"(first) : "r"(wait_arg));
                side ^= 1;
                /* DEBT(ORDER): Toggle banks before forming the partial packet tag. */
                __asm__("" : "+r"(side));
                out = (Word *)((u32)out | 0x2100);
                /* DEBT(ORDER): Keep the bank selection ahead of the tag merge. */
                __asm__ volatile("" : : "r"(side));
                /* DEBT(ORDER): Keep wait_mode live across this point. */
                __asm__("" : "+r"(wait_mode));
                size |= type;
                if (!side) out = first;
                bank->w[0] = size;
            }
            func_002DA610(wait_arg, wait_mode);
            {
                /* DEBT(REG): Keep mask in $10 for the func_002DBA28 operands. */
                register u32 mask __asm__("$10") = 0x80000000;
                func_002DBA28(channel, (int)((u32)bank | mask));
            }
            out->q = 0;
            bank = out;
            out->w[0] = full_tag;
            out++;
            count = 0;
        }
        remaining -= packet->count;
        packet = (Packet *)tri;
    } while (remaining > 0);
done:
    func_002DA610(0, 0);
}
