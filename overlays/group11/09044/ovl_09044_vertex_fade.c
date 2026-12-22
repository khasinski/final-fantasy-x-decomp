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
    u32 field394;
    u8 pad398[0x68];
    float (*output)[4];
    u32 field404;
    u8 pad408[0x0C];
    float center;
    u8 pad418[8];
    float slope;
    u8 pad424[4];
    float field428;
} FadeState_09044_vertex_fade;

/* INLINE_ASM: Transform model vertices by part->matrix in VU0 and compute per-vertex
 * planar Y-fade weights (weight, weight * 256.0f) into state->output.
 * Evidence (docs/ASM_POLICY.md §6 rule 2): COP2 macro-mode instructions; handwritten lwu
 * pointer loads; lui+mtc1 float constant materialization; unused scratchpad/mask loads
 * ($13=0x70003f00, $9=0xffffffff, $12, $7, $f14) from the shared transform-macro template;
 * .set noreorder with explicit nop delay slots on every branch; trapping addi $10, $10, -1;
 * and fixed scratch registers ($2, $7-$13, $f0-$f2, $f12-$f16) carried across the loop.
 * Consumes: mesh (FadeMesh *), part (FadePart *), state (FadeState_09044_vertex_fade *).
 * Produces: updated part->activeSource and per-vertex fade pairs in state->output. */
#define TRANSFORM_VERTEX_FADE(mesh, part, state) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lui      $13, 0x7000\n\t" \
        "ori      $13, $13, 0x3f00\n\t" \
        "lw       $11, 0x400(%2)\n\t" \
        "lw       $12, 0x404(%2)\n\t" \
        "vmove.xyzw $vf28, $vf0\n\t" \
        "lui      $9, 0xffff\n\t" \
        "dsrl32   $9, $9, 0\n\t" \
        "lw       $2, 0x2c(%1)\n\t" \
        "lqc2     $vf24, 0x0($2)\n\t" \
        "lqc2     $vf25, 0x10($2)\n\t" \
        "lqc2     $vf26, 0x20($2)\n\t" \
        "lqc2     $vf27, 0x30($2)\n\t" \
        "lhu      $10, 0x12(%0)\n\t" \
        "lwu      $8, 0x38(%1)\n\t" \
        "lwu      $7, 0x394(%2)\n\t" \
        "lwc1     $f12, 0x414(%2)\n\t" \
        "lwc1     $f13, 0x420(%2)\n\t" \
        "lwc1     $f14, 0x428(%2)\n\t" \
        "mtc1     $0, $f0\n\t" \
        "lui      $2, 0x3f80\n\t" \
        "mtc1     $2, $f1\n\t" \
        "lui      $2, 0x4380\n\t" \
        "mtc1     $2, $f2\n\t" \
        "lw       $2, 0x20(%1)\n\t" \
        "sw       $2, 0x44(%1)\n\t" \
        "blez     $10, 9f\n\t" \
        "nop\n" \
        "0:\n\t" \
        "lqc2     $vf28, 0x0($8)\n\t" \
        "vmulax.xyzw ACC, $vf24, $vf28x\n\t" \
        "vmadday.xyzw ACC, $vf25, $vf28y\n\t" \
        "vmaddaz.xyzw ACC, $vf26, $vf28z\n\t" \
        "vmaddw.xyzw $vf31, $vf27, $vf0w\n\t" \
        "qmfc2    $2, $vf31\n\t" \
        "dsra32   $2, $2, 0\n\t" \
        "mtc1     $2, $f15\n\t" \
        "c.le.s   $f15, $f12\n\t" \
        "bc1f     2f\n\t" \
        "nop\n\t" \
        "sub.s    $f15, $f15, $f12\n\t" \
        "mul.s    $f15, $f15, $f13\n\t" \
        "add.s    $f15, $f1, $f15\n\t" \
        "c.le.s   $f15, $f0\n\t" \
        "bc1f     1f\n\t" \
        "nop\n\t" \
        "mtc1     $0, $f15\n" \
        "1:\n\t" \
        "mul.s    $f16, $f15, $f2\n\t" \
        "b        4f\n\t" \
        "nop\n" \
        "2:\n\t" \
        "sub.s    $f15, $f12, $f15\n\t" \
        "mul.s    $f15, $f15, $f13\n\t" \
        "add.s    $f15, $f1, $f15\n\t" \
        "c.le.s   $f15, $f0\n\t" \
        "bc1f     3f\n\t" \
        "nop\n\t" \
        "mtc1     $0, $f15\n" \
        "3:\n\t" \
        "mul.s    $f16, $f15, $f2\n\t" \
        "add.s    $f15, $f0, $f1\n" \
        "4:\n\t" \
        "swc1     $f15, 0x0($11)\n\t" \
        "swc1     $f16, 0x4($11)\n\t" \
        "addi     $10, $10, -1\n\t" \
        "addiu    $8, $8, 0x10\n\t" \
        "addiu    $11, $11, 0x10\n\t" \
        "bgtz     $10, 0b\n\t" \
        "nop\n" \
        "9:\n\t" \
        ".set reorder" \
        : \
        : "r"(mesh), "r"(part), "r"(state) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", \
          "$f0", "$f1", "$f2", "$f12", "$f13", "$f14", "$f15", "$f16", "memory")

void opus_md_vertex_y_fade(FadeMesh *mesh, FadePart *part, FadeState_09044_vertex_fade *state)
{
    TRANSFORM_VERTEX_FADE(mesh, part, state);
}
