#ifndef COMMON_H
#define COMMON_H

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

/* An address held in an integer. The EE has 32-bit pointers, so here it is u32/s32; a 64-bit host needs
 * the full width. Use it wherever a pointer is cast to an integer and back (tools/lp64check.py lists the rest). */
#if defined(__LP64__) || defined(_WIN64)
typedef unsigned long long uptr;
typedef signed long long sptr;
#else
typedef unsigned int uptr;
typedef signed int sptr;
#endif

/* The period compiler bundle has no stddef.h. */
#ifndef offsetof
#define offsetof(type, member) ((u32)(uptr)&((type *)0)->member)
#endif

#include "asm_include.h"

/* 128-bit integer (one GPR, moved with lq/sq). Assigning (u_long128)0 gives `por rt,zero,zero; sq`. */
typedef unsigned int u_long128 __attribute__((mode(TI)));

/* U128(hi, lo): two 16-digit hex halves without 0x. Only the period compiler accepts a literal over 64 bits. */
#if defined(_R5900) || defined(__R5900__)
#define U128(hi, lo) ((u_long128)0x##hi##lo)
#define TEXT_SECTION __attribute__((section(".text"))) /* constant tables that the original keeps between functions */
#define PAL_DATA(name) __attribute__((section(".data." name))) /* input section in config/c_data.tsv */
#else
#define U128(hi, lo) (((u_long128)0x##hi##ULL << 64) | 0x##lo##ULL)
#define TEXT_SECTION
#define PAL_DATA(name)
#endif

/* Single-instruction inline asm (see docs/ASM_POLICY.md for when asm is allowed at all).
 * sync == sync.l (encoding 0x0000000f); sync.p is the pipeline barrier (0x0000040f). */
#if defined(_R5900) || defined(__R5900__)
#define SYNC() __asm__ volatile("sync")
#define SYNC_P() __asm__ volatile("sync.p")
#define EI() __asm__ volatile("ei")
#define DI() __asm__ volatile("di")
#define BREAK() __asm__ volatile("break 0") /* assert-style trap (encoding 0x0000000d); gcc's own div-by-zero checks are `break 0,7` and need no macro */
#define VU0_STORE_VF0(p) __asm__ volatile("sqc2 $vf0, 0(%0)" : : "r"(p) : "memory") /* store the constant vector (0,0,0,1); a single cop2 store, no C form */
#define SYNC_DMA() __asm__ volatile("sync.l; sync.p") /* wait for stores and the pipeline before starting a DMA */
#else
#define SYNC() __sync_synchronize()
#define SYNC_P() __sync_synchronize()
#define EI() ((void)0)
#define DI() ((void)0)
#define BREAK() __builtin_trap()
#define VU0_STORE_VF0(p) __builtin_memcpy(p, ((const float[4]){ 0.0f, 0.0f, 0.0f, 1.0f }), 16)
#define SYNC_DMA() __sync_synchronize()
#endif

/* Assembler directives that shape the PS2 build only; no code.
 *   TEXT_PADDING(n)            n zero bytes in .text at file scope, in front of a table that the original keeps there
 *   ASM_EXTERN_SIZE(sym, n)    tells the assembler that the undefined symbol has n bytes, so that it is not small data
 *   ASM_SET_MIPS3(), _MIPS4()  instruction set for the statements that follow: under MIPS III gas puts a nop between a
 *                              floating point compare and its branch
 *   ASM_SET_MIPS3_NOP_BC1TL()  the same, and the next bc1tl gets one more nop in front (the macro removes itself) */
#if defined(_R5900) || defined(__R5900__)
#define TEXT_PADDING(n) __asm__(".text\n.space " #n)
#define ASM_EXTERN_SIZE(sym, n) __asm__(".extern " #sym ", " #n)
#define ASM_SET_MIPS3() __asm__(".set mips3")
#define ASM_SET_MIPS4() __asm__(".set mips4")
#define ASM_SET_MIPS3_NOP_BC1TL() __asm__(".set mips3\n.macro bc1tl, lbl\n.purgem bc1tl\nnop\nbc1tl \\lbl\n.endm")
#else
#define TEXT_PADDING(n) struct TextPaddingUnused
#define ASM_EXTERN_SIZE(sym, n) struct AsmExternUnused
#define ASM_SET_MIPS3() ((void)0)
#define ASM_SET_MIPS4() ((void)0)
#define ASM_SET_MIPS3_NOP_BC1TL() ((void)0)
#endif

/* Calls that only fit the EE calling convention. The original calls some functions through another prototype than their
 * definition, or without one. That shows in its code: a result register that is reserved but not used, an argument too many
 * or too few, a float passed as double.
 *   EE_PROTO(type, f)  f seen through the function pointer type `type`; other compilers use the real prototype
 *   EE_ONLY(x)         text for the EE only, such as an argument that the function does not read
 *   HOST_ONLY(x)       text for the others only: an argument that the original leaves out, or a `return` for a value that
 *                      the original only happens to leave in $v0
 *   NO_RESULT          end of a function that is compiled as int but returns nothing that a caller uses */
#if defined(_R5900) || defined(__R5900__)
#define EE_PROTO(type, f) ((type)f)
#define EE_ONLY(x...) x
#define HOST_ONLY(x...)
#define NO_RESULT return
#else
#define EE_PROTO(type, f) (f)
#define EE_ONLY(x...)
#define HOST_ONLY(x...) x
#define NO_RESULT return 0
#endif

#endif /* COMMON_H */
