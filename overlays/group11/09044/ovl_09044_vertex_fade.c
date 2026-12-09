#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x12];
    u16 vertexCount;
} FadeMesh;

typedef struct {
    u8 pad00[0x20];
    u32 source;
    u8 pad24[8];
    float *matrix;
    u8 pad30[8];
    float (*vertices)[4];
    u8 pad3C[8];
    u32 activeSource;
} FadePart;

typedef struct {
    u8 pad00[0x394];
    volatile u32 field394;
    u8 pad398[0x68];
    float (*output)[4];
    volatile u32 field404;
    u8 pad408[0x0C];
    float center;
    u8 pad418[8];
    float slope;
    u8 pad424[4];
    volatile float field428;
} FadeState;

void func_01B02E48(FadeMesh *meshArg, FadePart *partArg, FadeState *stateArg)
{
    /* DEBT(REG): Keep mesh in $16 for the assignment from meshArg. */
    register FadeMesh *mesh __asm__("$16");
    /* DEBT(REG): Keep part in $15 for the assignment from partArg. */
    register FadePart *part __asm__("$15");
    /* DEBT(REG): Keep state in $14 for the assignment from stateArg. */
    register FadeState *state __asm__("$14");
    /* DEBT(REG): Advance the destination weight cursor in t3 through the fade loop. */
    register float (*output)[4] __asm__("$11");
    /* DEBT(REG): Advance the source vertex cursor in t0 between VU loads. */
    register float (*vertex)[4] __asm__("$8");
    float *matrix;
    /* DEBT(REG): Keep center in $f12 for the update center = state->center. */
    register float center __asm__("$f12");
    /* DEBT(REG): Keep slope in $f13 for the update slope = state->slope. */
    register float slope __asm__("$f13");
    /* DEBT(REG): Keep count in $10 for the assignment from mesh->vertexCount. */
    register int count __asm__("$10");

    /* DEBT(REG): Keep field404 in $12 for the update field404 = state->field404. */
    register u32 field404 __asm__("$12");
    /* DEBT(REG): Keep field394 in $7 for the MIPS_ASM_LWU operands. */
    register unsigned long field394 __asm__("$7");
    /* DEBT(REG): Keep field428 in $f14 for the update field428 = state->field428. */
    register float field428 __asm__("$f14");
    /* DEBT(REG): Keep bits in $2 for the assignment from 0x3f800000. */
    register int bits __asm__("$2");
    /* DEBT(REG): Keep zero in $f0 for the MIPS_ASM_MTC1_ZERO operands. */
    register float zero __asm__("$f0");
    /* DEBT(REG): Keep one in $f1 for the MIPS_MTC1 operands. */
    register float one __asm__("$f1");
    /* DEBT(REG): Keep scale in $f2 for the MIPS_MTC1 operands. */
    register float scale __asm__("$f2");
    /* DEBT(REG): Keep scratch in $13 for the assignment from 0x70003f00. */
    register unsigned long scratch __asm__("$13");
    /* DEBT(REG): Keep wordMask in $9 for the assignment from 0xffffffffUL. */
    register unsigned long wordMask __asm__("$9");

    part = partArg;
    state = stateArg;
    mesh = meshArg;
    /* DEBT(ORDER): Keep mesh, part, state live across this point. */
    __asm__("" : "+r"(mesh), "+r"(part), "+r"(state));
    scratch = 0x70003f00;
    output = state->output;
    /* DEBT(ORDER): Require scratch at this point to constrain instruction scheduling. */
    __asm__("" : : "r"(scratch));
    field404 = state->field404;
    /* DEBT(ORDER): Require field404 at this point to constrain instruction scheduling. */
    __asm__("" : : "r"(field404));
    VU0_OP("vmove.xyzw $vf28, $vf0");
    wordMask = 0xffffffffUL;
    /* DEBT(ORDER): Require wordMask at this point to constrain instruction scheduling. */
    __asm__("" : : "r"(wordMask));
    matrix = part->matrix;
    VU0_LQC2(24, 0, matrix);
    VU0_LQC2(25, 16, matrix);
    VU0_LQC2(26, 32, matrix);
    VU0_LQC2(27, 48, matrix);
    count = mesh->vertexCount;
    /* DEBT(FAKE): MIPS_ASM_LWU explicitly selects the instruction for vertex, 0x38, part. */
    MIPS_ASM_LWU(vertex, 0x38, part);
    /* DEBT(FAKE): MIPS_ASM_LWU explicitly selects the instruction for field394, 0x394, state. */
    MIPS_ASM_LWU(field394, 0x394, state);
    /* DEBT(ORDER): Require field394 at this point to constrain instruction scheduling. */
    __asm__("" : : "r"(field394));
    center = state->center;
    slope = state->slope;
    field428 = state->field428;
    /* DEBT(ORDER): Require field428 at this point to constrain instruction scheduling. */
    __asm__("" : : "f"(field428));
    /* DEBT(FAKE): MIPS_ASM_MTC1_ZERO explicitly selects the instruction for zero. */
    MIPS_ASM_MTC1_ZERO(zero);
    bits = 0x3f800000;
    /* DEBT(FAKE): MIPS_MTC1 explicitly selects the instruction for one, bits. */
    MIPS_MTC1(one, bits);
    bits = 0x43800000;
    /* DEBT(FAKE): MIPS_MTC1 explicitly selects the instruction for scale, bits. */
    MIPS_MTC1(scale, bits);
    /* DEBT(ORDER): Keep zero, one, scale live across this point. */
    __asm__("" : "+f"(zero), "+f"(one), "+f"(scale));
    part->activeSource = part->source;
    /* DEBT(ORDER): Keep count live across this point. The memory clobber also constrains loads and stores. */
    __asm__ volatile("" : "+r"(count) : : "memory");
    while (count > 0) {
        unsigned long transformed;
        union { u32 bits; float y; } coordinate;
        /* DEBT(REG): Keep weight in $f15 for the assignment from coordinate.y. */
        register float weight __asm__("$f15");
        /* DEBT(REG): Keep scaled in $f16 for the assignment from weight * scale. */
        register float scaled __asm__("$f16");

        VU0_LQC2(28, 0, vertex);
        VU0_OP("vmulax.xyzw ACC, $vf24, $vf28x");
        VU0_OP("vmadday.xyzw ACC, $vf25, $vf28y");
        VU0_OP("vmaddaz.xyzw ACC, $vf26, $vf28z");
        VU0_OP("vmaddw.xyzw $vf31, $vf27, $vf0w");
        VU0_QMFC2(transformed, 31);
        coordinate.bits = transformed >> 32;
        weight = coordinate.y;
        /* DEBT(ORDER): Keep weight live across this point. */
        __asm__("" : "+f"(weight));
        if (weight <= center) {
            /* DEBT(ORDER): Keep weight live across this point. */
            __asm__ volatile("" : "+f"(weight));
            weight = one + (weight - center) * slope;
            if (weight <= zero) {
                /* DEBT(FAKE): MIPS_ASM_MTC1_ZERO explicitly selects the instruction for weight. */
                MIPS_ASM_MTC1_ZERO(weight);
            }
            /* DEBT(ORDER): Keep weight live across this point. */
            __asm__("" : "+f"(weight));
            scaled = weight * scale;
            /* DEBT(ORDER): Keep scaled live across this point. */
            __asm__ volatile("" : "+f"(scaled));
        } else {
            /* DEBT(ORDER): Keep weight live across this point. */
            __asm__ volatile("" : "+f"(weight));
            weight = one + (center - weight) * slope;
            if (weight <= zero) {
                /* DEBT(FAKE): MIPS_ASM_MTC1_ZERO explicitly selects the instruction for weight. */
                MIPS_ASM_MTC1_ZERO(weight);
            }
            /* DEBT(ORDER): Keep weight live across this point. */
            __asm__("" : "+f"(weight));
            scaled = weight * scale;
            /* DEBT(ORDER): Keep scaled live across this point. */
            __asm__ volatile("" : "+f"(scaled));
            weight = zero + one;
        }
        /* DEBT(ORDER): Keep weight, scaled live across this point. The memory clobber also constrains loads and stores. */
        __asm__ volatile("" : "+f"(weight), "+f"(scaled) : : "memory");
        (*output)[0] = weight;
        (*output)[1] = scaled;
        /* DEBT(FAKE): MIPS_ADDI explicitly selects the instruction for count, -1. */
        MIPS_ADDI(count, -1);
        vertex++;
        output++;
        /* DEBT(ORDER): Keep output, vertex, count live across this point. */
        __asm__ volatile("" : "+r"(output), "+r"(vertex), "+r"(count));
    }
    /* DEBT(ORDER): Require mesh at this point to constrain instruction scheduling. The memory clobber also constrains loads and stores. */
    __asm__ volatile("" : : "r"(mesh) : "memory");
}
