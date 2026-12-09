/* EE GCC 2.9, -O2 -malign-loops=2 (four-byte loop alignment). */
#include "common.h"
#include "vu0.h"

typedef union {
    u_long128 q;
    unsigned long d[2];
    u32 w[4];
    s16 h[8];
    u8 b[16];
} PacketWord;

typedef struct {
    PacketWord position;
    PacketWord velocity;
} Particle;

typedef struct {
    int count;
    u8 pad04[12];
    Particle particles[1];
} Ring;

extern PacketWord *func_002B3888(int size);
extern void func_002B39C0(int size);
extern void func_002DA610(int, int);
extern void func_002DBA28(void *, void *);
extern void *D_003F395C;

static __inline__ void submit(PacketWord *buffer, int count)
{
    /* DEBT(REG): Keep channel in $2 for the update channel = (volatile u32 *)((u32)channel | 0xa000). */
    register volatile u32 *channel __asm__("$2") = (volatile u32 *)0x10000000;
    /* DEBT(REG): Use the architectural zero register for the constant zero operand without loading an immediate. */
    register u32 zero __asm__("$0");
    /* DEBT(REG): Keep busy in $3 for the assignment from channel[0]. */
    register u32 busy __asm__("$3");
    /* DEBT(ORDER): Keep channel live across this point. */
    __asm__ volatile("" : "+r"(channel));
    channel = (volatile u32 *)((u32)channel | 0xa000);
    do {
        busy = channel[0];
        /* DEBT(FAKE): MIPS_NOP explicitly selects the instruction at this position. */
        MIPS_NOP();
        /* DEBT(FAKE): MIPS_NOP explicitly selects the instruction at this position. */
        MIPS_NOP();
        /* DEBT(FAKE): MIPS_NOP explicitly selects the instruction at this position. */
        MIPS_NOP();
        /* DEBT(FAKE): MIPS_NOP explicitly selects the instruction at this position. */
        MIPS_NOP();
        busy &= 0x100;
        /* DEBT(FAKE): The empty template supplies zero without an instruction defining the output. */
        __asm__("" : "=r"(zero));
        buffer[1].b[0] = count;
    } while (zero != busy);
    /* DEBT(ORDER): Keep busy live across this point. */
    __asm__("" : "+r"(busy));
    {
        /* DEBT(REG): Keep words in $4 for the MIPS_ASM_DSLL_TO operands. */
        register u32 words __asm__("$4");
        /* DEBT(FAKE): MIPS_ASM_DSLL_TO explicitly selects the instruction for words, count, 1. */
        MIPS_ASM_DSLL_TO(words, count, 1);
        words++;
        /* DEBT(ORDER): Keep words live across this point. */
        __asm__("" : "+r"(words));
        buffer->b[0] = words;
    }
    {
        /* DEBT(REG): Keep end in $5 for the MIPS_ADDIU0 operands. */
        register int end __asm__("$5");
        /* DEBT(REG): Keep address in $4 for the update address = (u32)buffer | address. */
        register u32 address __asm__("$4") = 0x80000000;
        /* DEBT(ORDER): Keep address live across this point. */
        __asm__("" : "+r"(address));
        address = (u32)buffer | address;
        /* DEBT(ORDER): Keep address live across this point. */
        __asm__("" : "+r"(address));
        /* DEBT(FAKE): MIPS_ADDIU0 explicitly selects the instruction for end, -1. */
        MIPS_ADDIU0(end, -1);
        channel[12] = address;
    }

    {
        /* DEBT(REG): Keep clearMode in $4 for the assignment from busy. */
        register u32 clearMode __asm__("$4") = 0xFFFFFFF3;
        /* DEBT(ORDER): Keep clearMode live across this point. */
        __asm__("" : "+r"(clearMode));
        /* Clear the GIF DMA quadword count after preparing the control mask. */
        /* DEBT(FAKE): Handwritten template uses sw to control the emitted instructions. */
        __asm__ volatile("sw $0,32(%0)" : : "r"(channel), "r"(clearMode) : "memory");
        clearMode &= busy;
        /* DEBT(ORDER): Keep clearMode live across this point. */
        __asm__("" : "+r"(clearMode));
        channel[0] = clearMode | 0x105;
    }
}

void func_01B06D28(Ring *ring, float *matrix)
{
    /* DEBT(REG): Keep syncMode in $4 for the assignment from 0. */
    /* DEBT(REG): Keep syncArg in $5 for the assignment from 0. */
    register int syncMode __asm__("$4"), syncArg __asm__("$5");
    /* DEBT(REG): Keep batch in $14 for the assignment from 0. */
    register int batch __asm__("$14");
    /* DEBT(REG): Keep remaining in $10 for the MIPS_ASM_LWU operands. */
    register int remaining __asm__("$10");
    /* DEBT(REG): Keep setupRegisterList in $3 for the assignment from 0xEEEEEEEEULL. */
    register unsigned long setupRegisterList __asm__("$3");
    /* DEBT(REG): Keep setupGifTag in $2 for the assignment from 0x1000000000008001ULL. */
    register unsigned long setupGifTag __asm__("$2");
    PacketWord *setup;
    /* DEBT(REG): Keep alphaValue in $7 for the assignment from 0x48. */
    register unsigned long alphaValue __asm__("$7");
    /* DEBT(REG): Keep setupDmaTag in $2 for the assignment from 0x70000002. */
    register unsigned long setupDmaTag __asm__("$2");
    /* DEBT(REG): Keep transform in $19 for the assignment from matrix. */
    register float *transform __asm__("$19");
    /* DEBT(REG): Keep work in $17 for the assignment from func_002B3888(0x1100). */
    register PacketWord *work __asm__("$17");
    /* DEBT(REG): Keep particle in $7 for the assignment from ring->particles. */
    register Particle *particle __asm__("$7");
    /* DEBT(REG): Keep alphaRegister in $6 for the assignment from 0x42. */
    register unsigned long alphaRegister __asm__("$6");

    /* DEBT(ORDER): Keep ring live across this point. */
    __asm__("" : "+r"(ring));
    transform = matrix;
    work = func_002B3888(0x1100);
    /* DEBT(ORDER): Keep work live across this point with transform available. */
    __asm__("" : "+r"(work) : "r"(transform));
    setupRegisterList = 0xEEEEEEEEULL;
    /* DEBT(ORDER): Keep setupRegisterList live across this point. */
    __asm__("" : "+r"(setupRegisterList));
    setupDmaTag = 0x70000002;
    /* DEBT(ORDER): Keep setupDmaTag live across this point. */
    __asm__("" : "+r"(setupDmaTag));
    setup = work + 256;
    setup->d[0] = setupDmaTag;
    alphaValue = 0x48;
    alphaRegister = 0x42;
    setupGifTag = 0x1000000000008001ULL;
    /* DEBT(ORDER): Keep setupGifTag live across this point. */
    __asm__("" : "+r"(setupGifTag));
    setup->d[1] = 0;
    syncMode = 0;
    setup[2].w[1] = 0;
    syncArg = 0;
    setup[1].d[0] = setupGifTag;
    setup[1].d[1] = setupRegisterList;
    setup[2].w[0] = alphaValue;
    setup[2].d[1] = alphaRegister;
    func_002DA610(syncMode, syncArg);
    {
        /* DEBT(REG): Keep segment in $5 for the func_002DBA28 operands. */
        register u32 segment __asm__("$5") = 0x80000000;
        /* DEBT(REG): Keep slot in $3 for the MIPS_LUI_HI operands. */
        register void **slot __asm__("$3");
        void *context;
        /* DEBT(FAKE): MIPS_LUI_HI explicitly selects the instruction for slot, D_003F395C. */
        MIPS_LUI_HI(slot, D_003F395C);
        /* DEBT(FAKE): Handwritten template uses lw to control the emitted instructions. */
        __asm__("lw %0,%%lo(D_003F395C)(%1)" : "=r"(context) : "r"(slot) : "memory");
        /* DEBT(ORDER): Keep segment live across this point. */
        __asm__ volatile("" : "+r"(segment));
        func_002DBA28(context, (void *)((u32)setup | segment));
    }
    {
        /* DEBT(REG): Keep dmaTag in $2 for the assignment to work[0].d[0]. */
        register unsigned long dmaTag __asm__("$2") = 0x70000000;
        /* DEBT(REG): Keep gifTag in $3 for the assignment to work[1].d[0]. */
        register unsigned long gifTag __asm__("$3") = 0x2024400000008000ULL;
        /* DEBT(REG): Keep gifReg in $4 for the assignment to work[1].d[1]. */
        register unsigned long gifReg __asm__("$4") = 0x41;
        work[0].d[0] = dmaTag;
        work[1].d[0] = gifTag;
        work[1].d[1] = gifReg;
    }
    /* DEBT(ORDER): Prevent memory operations from moving across this point. */
    __asm__ volatile("" : : : "memory");
    work[128].q = work[0].q;
    /* DEBT(ORDER): Prevent memory operations from moving across this point. */
    __asm__ volatile("" : : : "memory");
    work[129].q = work[1].q;

    /* DEBT(ORDER): Prevent memory operations from moving across this point. */
    __asm__ volatile("" : : : "memory");
    particle = ring->particles;
    VU0_LQC2(16, 0, transform);
    VU0_LQC2(17, 16, transform);
    VU0_LQC2(18, 32, transform);
    VU0_LQC2(19, 48, transform);
    VU0_QMTC2(20, 0x3D800000);
    /* LWU zero-extends the initial count for BLEZ. Subsequent 32-bit
       decrements sign-extend it before the next iteration. */
    /* DEBT(FAKE): MIPS_ASM_LWU explicitly selects the instruction for remaining, 0, ring. */
    MIPS_ASM_LWU(remaining, 0, ring);
    /* DEBT(ORDER): Keep particle, remaining live across this point. */
    __asm__("" : "+r"(particle), "+r"(remaining));
    {
        /* DEBT(REG): Keep buffer in $12 for the MIPS_ADD operands. */
        register PacketWord *buffer __asm__("$12");
        /* DEBT(REG): Keep out in $11 for the assignment from buffer + 2. */
        register PacketWord *out __asm__("$11");
        /* DEBT(REG): Keep count in $13 for the assignment from 0. */
        register int count __asm__("$13");
        /* DEBT(REG): Keep offset in $2 for the assignment from batch & 1. */
        register unsigned long offset __asm__("$2");
        batch = 0;
    next_batch:
        offset = batch & 1;
        /* DEBT(FAKE): MIPS_ASM_DSLL explicitly selects the instruction for offset, 11. */
        MIPS_ASM_DSLL(offset, 11);
        /* DEBT(FAKE): MIPS_ADD explicitly selects the instruction for buffer, offset, work. */
        MIPS_ADD(buffer, offset, work);
        out = buffer + 2;
        /* DEBT(ORDER): Keep out live across this point. */
        __asm__("" : "+r"(out));
        count = 0;
        /* DEBT(ORDER): Keep count, out live across this point. */
        __asm__("" : "+r"(count), "+r"(out));
        for (;;) {
            /* DEBT(REG): Keep frame in $6 for the assignment from particle->velocity.h[6]. */
            register int frame __asm__("$6");
            /* DEBT(REG): Keep active in $3 for the assignment from frame < 32. */
            register int active __asm__("$3");

            /* The EE also reads the frame in the exit branch delay slot. */
            frame = particle->velocity.h[6];
            if (remaining <= 0) goto partial;
            active = frame < 32;
            /* DEBT(ORDER): Keep active live across this point. */
            __asm__("" : "+r"(active));
            if (active) {
                /* DEBT(REG): Keep alpha in $2 for the assignment from frame * factor. */
                register int alpha __asm__("$2");
                /* DEBT(REG): Keep color in $3 for the MMI_OP2Z operands. */
                register u_long128 color __asm__("$3");
                /* DEBT(REG): Keep factor in $4 for the assignment from frame < 16. */
                register int factor __asm__("$4");
                factor = frame < 16;
                /* DEBT(ORDER): Keep factor live across this point. */
                __asm__("" : "+r"(factor));
                if (factor) {
                    factor = 8;
                    /* DEBT(ORDER): Keep factor live across this point. */
                    __asm__("" : "+r"(factor));
                    alpha = frame * factor;
                } else {
                    /* DEBT(REG): Keep distance in $3 for the assignment to alpha. */
                    register int distance __asm__("$3");
                    /* DEBT(FAKE): Handwritten template uses addi to control the emitted instructions. */
                    __asm__("addi %0,%1,-32" : "=r"(distance) : "r"(frame));
                    /* DEBT(FAKE): Handwritten template uses neg to control the emitted instructions. */
                    __asm__ volatile("neg %0,%0" : "+r"(distance));
                    factor = 8;
                    /* DEBT(ORDER): Keep factor live across this point. */
                    __asm__("" : "+r"(factor));
                    alpha = distance * factor;
                }
                particle->velocity.h[6] = frame + 1;
                VU0_LQC2(24, 0, particle);
                VU0_LQC2(31, 16, particle);
                VU0_OP("vadd.xyz $vf24, $vf24, $vf31");
                VU0_OP("vmulx.xyz $vf25, $vf24, $vf20x");
                VU0_SQC2(24, 0, particle);
                VU0_OP("vmulax.xyzw ACC, $vf16, $vf25x");
                VU0_OP("vmadday.xyzw ACC, $vf17, $vf25y");
                VU0_OP("vmaddaz.xyzw ACC, $vf18, $vf25z");
                VU0_OP("vmaddw.xyzw $vf31, $vf19, $vf0w");
                VU0_OP("vdiv Q, $vf0w, $vf31w");
                VU0_OP("vwaitq");
                VU0_OP("vmulq.xyz $vf31, $vf31, Q");
                VU0_OP("vftoi4.xyz $vf31, $vf31");
                VU0_SQC2(31, 16, out);
                out[1].w[3] = 0;
                MMI_OP2Z("pextlb", color, particle->position.w[3]);
                __asm__("pextlh %0, $0, %0" : "+r"(color));
                out->q = color;
                out->b[12] = alpha;
                out += 2;
                /* DEBT(ORDER): Keep count, out live across this point. */
                __asm__("" : "+r"(count), "+r"(out));
                count++;
                if (count >= 16) goto full;
            }
            remaining--;
            particle++;
        }
    full:
        /* DEBT(ORDER): Keep remaining, particle live across this point. */
        __asm__ volatile("" : "+r"(remaining), "+r"(particle));
        remaining--;
        particle++;
        submit(buffer, count);
        /* DEBT(ORDER): Keep batch live across this point. The memory clobber also constrains loads and stores. */
        __asm__ volatile("" : "+r"(batch) : : "memory");
        batch++;
        goto next_batch;
    partial:
        if (count) submit(buffer, count);
    }
    /* DEBT(FAKE): MIPS_NOP explicitly selects the instruction at this position. */
    MIPS_NOP();
    func_002DA610(0, 0);
    func_002B39C0(0x1100);
}
