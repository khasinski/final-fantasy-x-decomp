#ifndef FFX_OP_DEFERRED_H
#define FFX_OP_DEFERRED_H

/* Korean International can queue the request itself for a later PATH3 draw.
 * The queue entry holds a copy of the transforms, so callers may reuse them. */
void op_packet_add_ot_deferred(void *pkt, s32 depth, int unused, int isShape, int kind);
enum { OP_DRAW_DEFERRED = 1 };

/* The model or shape request follows this header. The interrupt handler
 * consumes the same pair when the GIF reaches the selected bucket. */
typedef struct OpDeferredPacket {
    OpChain10 chain;
    u16 isShape, kind;
    struct OpDeferredPacket *next;
    u32 reserved;
    void *object;
    u_long128 request[0];
} OpDeferredPacket;

#if VU0_ASM
typedef char OpDeferredLayout[offsetof(OpDeferredPacket, object) == 28 &&
                              sizeof(OpDeferredPacket) == 32 ? 1 : -1];
#endif

#if VU0_ASM
/* INLINE_ASM: retain the last matrix in vf28..vf31 to project the origin.
 * Trapping addi computes the in-packet matrix pointers. */
#define OP_STORE_MATRIX(src, dst) \
    "lqc2 $vf28, 0(" src ")\n\t" \
    "lqc2 $vf29, 16(" src ")\n\t" \
    "lqc2 $vf30, 32(" src ")\n\t" \
    "lqc2 $vf31, 48(" src ")\n\t" \
    "sqc2 $vf28, " #dst "(%0)\n\t" \
    "sqc2 $vf29, " #dst "+16(%0)\n\t" \
    "sqc2 $vf30, " #dst "+32(%0)\n\t" \
    "sqc2 $vf31, " #dst "+48(%0)\n\t"
#define OP_SAVE_TRANSFORMS(copy, req, secondMatrixArg, first, second, field, field2) \
    { \
        if ((secondMatrixArg) == 0) { \
            __asm__ volatile(OP_STORE_MATRIX("%1", first) \
                             "addi $2, %0, " #first "\n\t" \
                             "sw $2, " #field "(%0)" \
                             : : "r"(copy), "r"((req)->matrix) : "$2", "$3", "memory"); \
        } else { \
            __asm__ volatile(OP_STORE_MATRIX("%1", first) OP_STORE_MATRIX("%2", second) \
                             "addi $2, %0, " #first "\n\t" \
                             "addi $3, %0, " #second "\n\t" \
                             "sw $2, " #field "(%0)\n\t" \
                             "sw $3, " #field2 "(%0)" \
                             : : "r"(copy), "r"((req)->matrix), "r"(secondMatrixArg) : "$2", "$3", "memory"); \
        } \
    }
/* Project the origin, convert the Z component to 12.4 fixed point and
 * extract the upper word. DEBT(REG): keep the bucket divisor live across
 * the VU0 block in the same register as the original code. */
#define OP_DRAW_DEPTH(depth, copy, scale) \
    __asm__ volatile("vmulax.xyzw ACC, $vf28, $vf0x\n\t" \
                     "vmadday.xyzw ACC, $vf29, $vf0y\n\t" \
                     "vmaddaz.xyzw ACC, $vf30, $vf0z\n\t" \
                     "vmaddw.xyzw $vf27, $vf31, $vf0w\n\t" \
                     "vdiv Q, $vf0w, $vf27w\n\t" \
                     "vwaitq\n\t" \
                     "vmulq.xyz $vf27, $vf27, Q\n\t" \
                     "vftoi4.xyzw $vf27, $vf27\n\t" \
                     "qmfc2.ni %0, $vf27\n\t" \
                     "pextuw %0, $0, %0" : "=r"(depth), "+r"(scale) : : "$2", "$3")
#else
#define OP_SAVE_TRANSFORMS(copy, req, secondMatrixArg, first, second, field, field2) \
    do { \
        (copy)->matrix = __builtin_memcpy((u8 *)(copy) + (first), (req)->matrix, 64); \
        if ((req)->secondMatrix) \
            (copy)->secondMatrix = __builtin_memcpy((u8 *)(copy) + (second), (req)->secondMatrix, 64); \
    } while (0)
#define OP_DRAW_DEPTH(depth, copy, scale) \
    do { \
        const float *m = (copy)->secondMatrix ? (copy)->secondMatrix : (copy)->matrix; \
        (depth) = (int)(m[14] * (1.0f / m[15]) * 16.0f); \
    } while (0)
#endif
#endif
