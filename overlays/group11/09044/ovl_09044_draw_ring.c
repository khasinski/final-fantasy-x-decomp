/* EE GCC 2.9, -O2 -malign-loops=2 (four-byte loop alignment). */
#include "common.h"
#include "ffx/dma_channel.h"
#include "vu0.h"
#include "vu0_overlay.h"
#include "ffx/funcs.h"

typedef union {
    u_long128 q;
    unsigned long d[2];
    u32 w[4];
    s16 h[8];
    u8 b[16];
} PacketWord;

typedef struct {
    struct { float xyz[3]; u32 color; } position_09044_draw_ring;
    struct { float xyz[3]; s16 frame; s16 pad0E; } velocity;
} RingParticle;

typedef struct {
    u32 count, head;
    u8 pad08[8];
    RingParticle particles[0];
} Ring;


/* INLINE_ASM: Load the transform matrix into VU0 and advance/transform/double-buffer
 * GIF DMA-submit all active ring particles in batches of 16.
 * Evidence (docs/ASM_POLICY.md §6 rule 2): trapping add/addi/sub (`add $12,$2,%2`,
 * `addi $3,$6,-32`, `neg $3,$3`), branch into delay slot (`beqz $4` -> `addi` in
 * `b` delay slot), `.set noreorder` delay-slot loads (`blez` -> `lh`), explicit
 * 4-nop DMA wait padding, and fixed scratch registers ($2-$6, $10-$14) carried
 * across the batch/particle loops.
 * Consumes: particle (RingParticle *, updated in place as pointer advances),
 *           ring (Ring *), work (PacketWord *, 2x2KB DMA banks), matrix (float[4][4]).
 * Produces: updated particle positions/frames in *ring and completed GIF DMA transfers. */
#if VU0_ASM
#define DRAW_RING_LOOP(particle, ring, work, matrix) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lqc2    $vf16, 0(%3)\n\t" \
        "lqc2    $vf17, 16(%3)\n\t" \
        "lqc2    $vf18, 32(%3)\n\t" \
        "lqc2    $vf19, 48(%3)\n\t" \
        "lui     $2, 0x3d80\n\t" \
        "qmtc2   $2, $vf20\n\t" \
        "lwu     $10, 0(%1)\n\t" \
        "move    $14, $0\n" \
        "1:\n\t" \
        "andi    $2, $14, 1\n\t" \
        "dsll    $2, $2, 11\n\t" \
        "add     $12, $2, %2\n\t" \
        "addiu   $11, $12, 32\n\t" \
        "move    $13, $0\n" \
        "2:\n\t" \
        "blez    $10, 7f\n\t" \
        "lh      $6, 28(%0)\n\t" \
        "slti    $3, $6, 32\n\t" \
        "beqz    $3, 5f\n\t" \
        "slti    $4, $6, 16\n\t" \
        "beqz    $4, 3f\n\t" \
        "li      $4, 8\n\t" \
        "mult    $2, $6, $4\n\t" \
        "b       4f\n" \
        "3:\n\t" \
        "addi    $3, $6, -32\n\t" \
        "neg     $3, $3\n\t" \
        "li      $4, 8\n\t" \
        "mult    $2, $3, $4\n" \
        "4:\n\t" \
        "addiu   $6, $6, 1\n\t" \
        "sh      $6, 28(%0)\n\t" \
        "lqc2    $vf24, 0(%0)\n\t" \
        "lqc2    $vf31, 16(%0)\n\t" \
        "vadd.xyz $vf24xyz, $vf24xyz, $vf31xyz\n\t" \
        "vmulx.xyz $vf25xyz, $vf24xyz, $vf20x\n\t" \
        "sqc2    $vf24, 0(%0)\n\t" \
        "vmulax.xyzw ACC, $vf16, $vf25x\n\t" \
        "vmadday.xyzw ACC, $vf17, $vf25y\n\t" \
        "vmaddaz.xyzw ACC, $vf18, $vf25z\n\t" \
        "vmaddw.xyzw $vf31, $vf19, $vf0w\n\t" \
        "vdiv    Q, $vf0w, $vf31w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf31xyz, $vf31xyz, Q\n\t" \
        "vftoi4.xyz $vf31xyz, $vf31xyz\n\t" \
        "sqc2    $vf31, 16($11)\n\t" \
        "sw      $0, 28($11)\n\t" \
        "lw      $3, 12(%0)\n\t" \
        "pextlb  $3, $0, $3\n\t" \
        "pextlh  $3, $0, $3\n\t" \
        "sq      $3, 0($11)\n\t" \
        "sb      $2, 12($11)\n\t" \
        "addiu   $11, $11, 32\n\t" \
        "addiu   $13, $13, 1\n\t" \
        "slti    $2, $13, 16\n\t" \
        "beqz    $2, 6f\n\t" \
        "nop\n" \
        "5:\n\t" \
        "addiu   $10, $10, -1\n\t" \
        "b       2b\n\t" \
        "addiu   %0, %0, 32\n" \
        "6:\n\t" \
        "addiu   $10, $10, -1\n\t" \
        "addiu   %0, %0, 32\n\t" \
        "lui     $2, 0x1000\n\t" \
        "ori     $2, $2, 0xa000\n" \
        "10:\n\t" \
        "lw      $3, 0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi    $3, $3, 0x100\n\t" \
        "bne     $0, $3, 10b\n\t" \
        "sb      $13, 16($12)\n\t" \
        "dsll    $4, $13, 1\n\t" \
        "addiu   $4, $4, 1\n\t" \
        "sb      $4, 0($12)\n\t" \
        "lui     $4, 0x8000\n\t" \
        "or      $4, $12, $4\n\t" \
        "li      $5, -1\n\t" \
        "sw      $4, 48($2)\n\t" \
        "lui     $4, 0xffff\n\t" \
        "ori     $4, $4, 0xfff3\n\t" \
        "sw      $0, 32($2)\n\t" \
        "and     $4, $4, $3\n\t" \
        "ori     $4, $4, 0x105\n\t" \
        "sw      $4, 0($2)\n\t" \
        "b       1b\n\t" \
        "addiu   $14, $14, 1\n" \
        "7:\n\t" \
        "beqz    $13, 9f\n\t" \
        "lui     $2, 0x1000\n\t" \
        "ori     $2, $2, 0xa000\n" \
        "8:\n\t" \
        "lw      $3, 0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi    $3, $3, 0x100\n\t" \
        "bne     $0, $3, 8b\n\t" \
        "sb      $13, 16($12)\n\t" \
        "dsll    $4, $13, 1\n\t" \
        "addiu   $4, $4, 1\n\t" \
        "sb      $4, 0($12)\n\t" \
        "lui     $4, 0x8000\n\t" \
        "or      $4, $12, $4\n\t" \
        "li      $5, -1\n\t" \
        "sw      $4, 48($2)\n\t" \
        "lui     $4, 0xffff\n\t" \
        "ori     $4, $4, 0xfff3\n\t" \
        "sw      $0, 32($2)\n\t" \
        "and     $4, $4, $3\n\t" \
        "ori     $4, $4, 0x105\n\t" \
        "sw      $4, 0($2)\n" \
        "9:\n\t" \
        "nop\n\t" \
        ".set reorder" \
        : "+r"(particle) \
        : "r"(ring), "r"(work), "r"(matrix) \
        : "$2", "$3", "$4", "$5", "$6", "$10", "$11", "$12", "$13", "$14", "memory")
#else
/* sends the n vertices behind the two tags at bank */
static inline void sendRingBank(PacketWord *bank, int n)
{
    while (DMA_GIF_CHANNEL->chcr.word & 0x100) {
    }
    bank[1].b[0] = n;
    bank[0].b[0] = n * 2 + 1;
    OVL_GIF_DMA_KICK(bank);
}

static inline void drawRingLoop(RingParticle *p, int count, PacketWord *work, const void *matrix)
{
    PacketWord *bank = work, *out = bank + 2;
    int n = 0, batch = 0;

    OVL_LOAD_ROWS4(16, 17, 18, 19, matrix);
    for (; count > 0; count--, p++) {
        int frame = p->velocity.frame;
        Vu0Vec v;

        if (frame >= 32) {
            continue;
        }
        v = vu0m_addv(vu0m_load(&p->position_09044_draw_ring), vu0m_load(&p->velocity), 3);
        p->velocity.frame = frame + 1;
        vu0m_store(&p->position_09044_draw_ring, v);
        ovl_put_rgb_alpha(out, p->position_09044_draw_ring.color, (frame < 16 ? frame : 32 - frame) * 8);
        ovl_put_screen_point(out + 1, ovl_screen_point(vu0m_scalev(v, 1.0f / 16.0f, 3)));
        out += 2;
        if (++n == 16) {
            sendRingBank(bank, n);
            bank = work + (++batch & 1) * 128;
            out = bank + 2;
            n = 0;
        }
    }
    if (n) {
        sendRingBank(bank, n);
    }
}
#define DRAW_RING_LOOP(particle, ring, work, matrix) drawRingLoop(particle, (ring)->count, work, matrix)
#endif

void opus_dissolve_sparks_draw(Ring *ring, float matrix[4][4])
{
    PacketWord *work;
    PacketWord *setup;
    RingParticle *particle;

    work = op_spr_alloc(0x1100);
    setup = work + 256;
    setup->d[0] = 0x70000002;
    setup->d[1] = 0;
    setup[1].d[0] = 0x1000000000008001ULL;
    setup[1].d[1] = 0xEEEEEEEEULL;
    setup[2].w[0] = 0x48;
    setup[2].w[1] = 0;
    setup[2].d[1] = 0x42;
    func_002DA610(0, 0);
    sceDmaSend(g_OpDmaGif, (void *)((uptr)setup | 0x80000000));

    work[0].d[0] = 0x70000000;
    work[1].d[0] = 0x2024400000008000ULL;
    work[1].d[1] = 0x41;
    OVL_REPEAT_2(work, 0x800, 0x810);

    particle = ring->particles;
    DRAW_RING_LOOP(particle, ring, work, matrix);

    func_002DA610(0, 0);
    op_spr_free(0x1100);
}
