#ifndef FFX_OVL_P1_MD_VU0_H
#define FFX_OVL_P1_MD_VU0_H

#include "ffx/dma_channel.h"
#include "vu0.h"

/* Reconstructed VU0/MMI & GIF-DMA macros for the shared p1 battle-effect model renderers.
 * Raw .word encodings are VU0 instructions ee-as 2.9 cannot encode (vclipw with partial dest field);
 * each carries its mnemonic in a comment.
 */

typedef struct {
    u32 flags;
    s32 prim_off;
    s32 vtx_off;
    s32 nrm_off;
    u16 pad10;
    s16 vtx_cnt;
    s16 nrm_cnt;
    u8 alpha_lo;
    u8 alpha_hi;
} P1MdOmd;

typedef struct {
    u32 pad00;
    u8 *vtx_base;
    union {
        s16 half;
        struct {
            u8 lo;
            u8 hi;
        } b;
    } alpha;
    u16 pad0A;
    u16 tex_off_lo;
    u16 tex_off_hi;
    s32 uv_u;
    s32 uv_v;
    u32 color;
    u8 ambient[0x0C];
    void *m1;
    void *m2;
    u8 pad30[8];
    u8 *vtx_src;
    u8 *nrm_src;
    u8 pad40[0x0C];
    u8 fog_alpha;
    u8 pad4D[3];
} P1MdReq;

typedef struct {
    u8 pad00;
    s8 type;
    s16 tri_cnt;
    u32 color;
    u32 tex0_lo;
    u32 tex0_hi;
    u8 pad10[0x10];
} P1MdPrim;

typedef struct {
    u8 pad000[0x100];         /* 0x000 */
    unsigned long dma_tag;    /* 0x100 */
    unsigned long dma_pad;    /* 0x108 */
    unsigned long state_tag;  /* 0x110 */
    unsigned long state_regs; /* 0x118 */
    u32 tex0_lo;              /* 0x120 */
    u32 tex0_hi;              /* 0x124 */
    unsigned long tex0_reg;   /* 0x128 */
    u32 alpha_lo;             /* 0x130 */
    u32 alpha_hi;             /* 0x134 */
    unsigned long alpha_reg;  /* 0x138 */
    u_long128 envEntry;       /* 0x140 copied from the drawing environment */
    unsigned long clamp_val;  /* 0x150 */
    unsigned long clamp_reg;  /* 0x158 */
    u8 pad160[0x80];          /* 0x160 */
    unsigned long tag1;       /* 0x1E0 */
    unsigned long reglist1;   /* 0x1E8 */
    unsigned long tag0;       /* 0x1F0 */
    unsigned long reglist0;   /* 0x1F8 */
    u8 pad200[0xC0];          /* 0x200 */
    u8 mtx_dst[0x20];         /* 0x2C0 */
    u32 prim_col[4];          /* 0x2E0 */
    u8 pad2F0[0x10];          /* 0x2F0 */
    P1MdReq req;              /* 0x300 */
    u8 pad350[0x40];          /* 0x350 */
    u8 *nrm_buf;              /* 0x390 */
    u8 *vtx_buf;              /* 0x394 */
    u8 pad398[0x68];          /* 0x398 */
    u8 *uv_buf;               /* 0x400 */
    u8 pad404[0x0C];          /* 0x404 */
    u8 pad410[4];             /* 0x410 */
    float fadeMaxY;         /* 0x414 beyond this the weight of a vertex goes down */
    float fadeMaxZ;         /* 0x418 */
    u8 pad41C[8];             /* 0x41C */
    float fadeSlopeY;          /* 0x424 */
    float fadeSlopeZ;          /* 0x428 */
    u32 pad42C;               /* 0x42C */
    u16 lastFading;           /* 0x430 index of the last vertex that is partly faded */
} P1MdSpr;

/* The same slots in the renderer that fades around one height */
typedef struct {
    u8 pad000[0x410];         /* 0x000 */
    float lower;              /* 0x410 */
    float center;             /* 0x414 */
    float upper;              /* 0x418 */
    u32 pad41C;               /* 0x41C */
    float slope;              /* 0x420 */
    u32 pad424;               /* 0x424 */
    float halfHeight;         /* 0x428 */
} P1MdHeightFade;
#define P1_MD_HEIGHT_FADE(spr) ((P1MdHeightFade *)(spr))

typedef struct {
    u8 pad000[0x120];         /* 0x000 */
    unsigned long tex0;       /* 0x120 */
    u8 pad128[0xB8];          /* 0x128 */
    s32 tri_stat;             /* 0x1E0 */
    u8 pad1E4[0x0C];          /* 0x1E4 */
    unsigned long tag0;       /* 0x1F0 */
    unsigned long reglist0;   /* 0x1F8 */
    u8 pad200[0x190];         /* 0x200 */
    u8 *nrm_buf;              /* 0x390 */
    u8 *vtx_buf;              /* 0x394 */
    u8 pad398[0x68];          /* 0x398 */
    u8 *uv_buf;               /* 0x400 */
} P1MdSprTex;

typedef struct {
    u8 pad000[0x120];         /* 0x000 */
    u32 tex0_lo;              /* 0x120 */
    u32 tex0_hi;              /* 0x124 */
    u8 pad128[0xB8];          /* 0x128 */
    unsigned long tag1;       /* 0x1E0 */
    unsigned long reglist1;   /* 0x1E8 */
    unsigned long tag0;       /* 0x1F0 */
    unsigned long reglist0;   /* 0x1F8 */
    u8 pad200[0x190];         /* 0x200 */
    u8 *nrm_buf;              /* 0x390 */
    u8 *vtx_buf;              /* 0x394 */
    u8 pad398[0x68];          /* 0x398 */
    u8 *uv_buf;               /* 0x400 */
    u8 pad404[0x1C];          /* 0x404 */
    u32 pieceIndex;           /* 0x420 address of the piece number of every face: -1 whole, -2 gone */
    s32 face;                 /* 0x424 number of the next face */
    u8 pad428[8];             /* 0x428 */
    uptr pieces;              /* 0x430 address of the state of the pieces, for the drawing block */
} P1MdSprExt;

/* The registers that a drawing block saves */
typedef struct {
    u8 pad000[0x3D0];         /* 0x000 */
    u_long128 s2;             /* 0x3D0 */
    u_long128 s1;             /* 0x3E0 */
    u_long128 s0;             /* 0x3F0 */
} P1MdSavedRegs;
#define P1_MD_SAVED(spr) ((P1MdSavedRegs *)(spr))

/* Corners of the box around a model */
typedef struct {
    float min[4];
    float max[4];
} P1MdBounds;

/* A model that breaks into pieces */
typedef struct {
    u8 pad00[0x0C];
    u32 pieceIndex;           /* address of the piece number of every face */
    u8 pad10[0x20];
    u8 pieces[1];             /* 0x60 bytes each */
} P1MdBreakState;

/* The start of an Oef2Texture */
typedef struct {
    unsigned long tex0;
    u16 pad08;
    u8 width16;               /* size / 16 */
    u8 height16;
} P1MdEnvTexture;

typedef struct {
    u_long128 entries[4];
} P1MdEnv;

/* These are copies of the macros in src/game/op/op_md_vu0.h that the overlays carry, and variants of them:
 *   P1_MD_DRAW_TRIS_REFLECTION_FOG   lit triangles with a reflection map; vertices 1 << vtx_shift bytes apart
 *   P1_MD_DRAW_TRIS_REFLECTION   the same without light
 *   P1_MD_DRAW_TRIS_WEIGHT_FADE_VTX16   lit triangles that fade by the weights of their vertices (spr->uv_buf)
 *   P1_MD_DRAW_TRIS_WEIGHT_FADE   and with the colour of the group and fog
 *   P1_MD_DRAW_TRIS_DISSOLVE_VTX16   lit triangles that can be broken: per face an index into the pieces, -1 = whole, -2 = gone
 *   P1_MD_DRAW_TRIS_DISSOLVE   and with fog
 *   P1_MD_TRANSFORM_VERTS_5E50   projects the vertices, their weights go down with the height and the distance
 *   P1_MD_TRANSFORM_VERTS_5F98   and with fog */
#if VU0_ASM

/* INLINE_ASM: Unpack an RGBA8 colour into a float vector ($vf31) and store it at spr+0x350. Evidence: COP2 macro-mode
 * instructions, which ee-gcc never emits; MMI/128-bit instructions.
 * DEBT(REG): clobbers beyond the text: $4 $5 (all renderers of the p1_md files) */
#define P1_MD_STORE_COLOR(color, spr) \
    __asm__ volatile( \
        "daddu $2, %0, $0\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "qmtc2.ni $2, $vf31\n\t" \
        "lui $3, 0x3c00\n\t" \
        "pextlw $3, $3, $3\n\t" \
        "pextlw $3, $3, $3\n\t" \
        "qmtc2.ni $3, $vf30\n\t" \
        "vitof0.xyzw $vf31, $vf31\n\t" \
        "vmul.xyzw $vf31, $vf31, $vf30\n\t" \
        "sqc2 $vf31, 0x350(%1)\n\t" \
        : : "r"(color), "r"(spr) \
        : "$2", "$3", "$4", "$5", "memory")

/* INLINE_ASM: Blend ambient/specular fog colour into VU0 scratchpad slot 0x370. Evidence: COP2 macro-mode
 * instructions, which ee-gcc never emits; MMI/128-bit instructions. */
#define P1_MD_INIT_FOG_SPECULAR(spec_ptr, alpha, fog_val, spr) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lw $2, 0x0(%0)\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "qmtc2.ni $2, $vf31\n\t" \
        "vitof0.xyzw $vf31, $vf31\n\t" \
        "pextlb $2, $0, %2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "qmtc2.ni $2, $vf30\n\t" \
        "vitof0.xyzw $vf30, $vf30\n\t" \
        "pextlw $2, %1, %1\n\t" \
        "pextlw $2, $2, $2\n\t" \
        "lui $3, 0x3c00\n\t" \
        "qmtc2.ni $2, $vf29\n\t" \
        "qmtc2.ni $3, $vf28\n\t" \
        "vitof0.xyzw $vf29, $vf29\n\t" \
        "vmulx.xyzw $vf29, $vf29, $vf28x\n\t" \
        "vsub.w $vf29, $vf0, $vf29\n\t" \
        "vmulw.xyzw $vf31, $vf31, $vf29w\n\t" \
        "vmulx.xyzw $vf30, $vf30, $vf29x\n\t" \
        "vadd.xyzw $vf31, $vf31, $vf30\n\t" \
        "sqc2 $vf31, 0x370(%3)\n\t" \
        ".set reorder\n\t" \
        : : "r"(spec_ptr), "r"(alpha), "r"(fog_val), "r"(spr) \
        : "$2", "$3", "memory")

/* INLINE_ASM: Load the clip bounds into VU0 registers $vf27..$vf29. Evidence: COP2 macro-mode instructions,
 * which ee-gcc never emits. */
#define P1_MD_LOAD_CLIP_BOUNDS(clip_tab) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lqc2 $vf27, 0x30(%0)\n\t" \
        "lqc2 $vf28, 0x40(%0)\n\t" \
        "lqc2 $vf29, 0x50(%0)\n\t" \
        ".set reorder\n\t" \
        : : "r"(clip_tab))

/* INLINE_ASM: Unpack the primitive colour into a VU0 float vector at spr+0x2E0. Evidence: COP2 macro-mode
 * instructions, which ee-gcc never emits; MMI/128-bit instructions.
 * DEBT(REG): clobbers beyond the text: $3 (p1_md_4818, p1_md_4fd0, p1_md_7938) */
#define P1_MD_UNPACK_PRIM_COLOR(prim, spr) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lw $2, 0x4(%0)\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "qmtc2.ni $2, $vf31\n\t" \
        "vitof0.xyzw $vf31, $vf31\n\t" \
        "sqc2 $vf31, 0x2E0(%1)\n\t" \
        ".set reorder\n\t" \
        : : "r"(prim), "r"(spr) \
        : "$2", "$3", "memory")

/* INLINE_ASM: Scroll of the texture, in parts of its size, to spr+0x360. Evidence: MMI/128-bit instruction (sq); .set noreorder
 * with hand-filled delay slots; trapping add. The text writes to its operands uv_u and uv_v, as the original does. */
#define P1_MD_UV_SCROLL(spr, uv_tab, uv_u, uv_v) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        ".set noat\n\t" \
        "sq $0, 0x360(%0)\n\t" \
        "ld $2, 0x120(%0)\n\t" \
        "dsra $2, $2, 24\n\t" \
        "andi $3, $2, 0x3C\n\t" \
        "dsra $2, $2, 4\n\t" \
        "andi $4, $2, 0x3C\n\t" \
        "add $3, $3, %1\n\t" \
        "add $4, $4, %1\n\t" \
        "lw $3, 0x0($3)\n\t" \
        "lw $4, 0x0($4)\n\t" \
        "dsll $5, $3, 16\n\t" \
        "bnez $5, 1f\n\t" \
        "div $0, %2, $5\n\t" \
        "break 0, 7\n\t" \
        "1:\n\t" \
        "addiu $1, $0, -0x1\n\t" \
        "bne $5, $1, 2f\n\t" \
        "lui $1, 0x8000\n\t" \
        "bne %2, $1, 2f\n\t" \
        "nop\n\t" \
        "break 0, 6\n\t" \
        "2:\n\t" \
        "mflo %2\n\t" \
        "mfhi $5\n\t" \
        "dsra $5, $5, 4\n\t" \
        "bnez $3, 3f\n\t" \
        "div $0, $5, $3\n\t" \
        "break 0, 7\n\t" \
        "3:\n\t" \
        "addiu $1, $0, -0x1\n\t" \
        "bne $3, $1, 4f\n\t" \
        "lui $1, 0x8000\n\t" \
        "bne $5, $1, 4f\n\t" \
        "nop\n\t" \
        "break 0, 6\n\t" \
        "4:\n\t" \
        "mflo $5\n\t" \
        "mflo $5\n\t" \
        "sw $5, 0x360(%0)\n\t" \
        "dsll $5, $4, 16\n\t" \
        "bnez $5, 5f\n\t" \
        "div $0, %3, $5\n\t" \
        "break 0, 7\n\t" \
        "5:\n\t" \
        "addiu $1, $0, -0x1\n\t" \
        "bne $5, $1, 6f\n\t" \
        "lui $1, 0x8000\n\t" \
        "bne %3, $1, 6f\n\t" \
        "nop\n\t" \
        "break 0, 6\n\t" \
        "6:\n\t" \
        "mflo %3\n\t" \
        "mfhi $5\n\t" \
        "dsra $5, $5, 4\n\t" \
        "bnez $4, 7f\n\t" \
        "div $0, $5, $4\n\t" \
        "break 0, 7\n\t" \
        "7:\n\t" \
        "addiu $1, $0, -0x1\n\t" \
        "bne $4, $1, 8f\n\t" \
        "lui $1, 0x8000\n\t" \
        "bne $5, $1, 8f\n\t" \
        "nop\n\t" \
        "break 0, 6\n\t" \
        "8:\n\t" \
        "mflo $5\n\t" \
        "mflo $5\n\t" \
        "sw $5, 0x364(%0)\n\t" \
        ".set at\n\t" \
        ".set reorder\n\t" \
        : : "r"(spr), "r"(uv_tab), "r"(uv_u), "r"(uv_v) \
        : "$1", "$2", "$3", "$4", "$5", "memory")

/* INLINE_ASM: Send the GS state packet at spr+0x100 over GIF DMA. Evidence: .set noreorder with hand-filled delay slots;
 * trapping addi; explicit nop padding for GIF DMA polling.
 * DEBT(REG): clobbers beyond the text: $7 $10-$18 (all renderers of the p1_md files; p1_md_5f98 only $7) */
#define P1_MD_KICK_STATE(spr) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "1:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 1b\n\t" \
        "addi $4, %0, 0x100\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 2f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "2:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        ".set reorder\n\t" \
        : : "r"(spr) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory")

#define P1_MD_UV_SCROLL_AND_KICK_STATE(spr, uv_tab, uv_u, uv_v) \
    { \
        P1_MD_UV_SCROLL(spr, uv_tab, uv_u, uv_v); \
        P1_MD_KICK_STATE(spr); \
    }

/* INLINE_ASM: Head of the drawing blocks: they keep the vertices in $17 and the request flags in $18 and restore $16-$18 at
 * their end. Evidence: MMI/128-bit instructions (sq). */
#define P1_MD_SAVE_REGS(vtx_buf, spr) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "sq $16, %0\n\t" \
        "sq $17, %1\n\t" \
        "sq $18, %2\n\t" \
        "lw $18, 0x300(%4)\n\t" \
        "daddu $17, %3, $0\n\t" \
        ".set reorder\n\t" \
        : "=m"(P1_MD_SAVED(spr)->s0), "=m"(P1_MD_SAVED(spr)->s1), "=m"(P1_MD_SAVED(spr)->s2) \
        : "r"(vtx_buf), "r"(spr) \
        : "$17", "$18", "memory")

/* INLINE_ASM: Render a batch of lit textured triangles (ptype 0x10) with UV-table lookup, VU0 clip/cull,
 * and double-buffered GIF DMA kick. Evidence: COP2 macro-mode instructions; MMI/128-bit instructions;
 * vnop padding for VU0 pipeline hazards; .set noreorder with hand-filled delay slots; trapping add/addi. */
#define P1_MD_DRAW_TRIS_REFLECTION_FOG(prim, count, vtx_buf, nrm_buf, spr, vtx_shift) \
    { \
    P1_MD_SAVE_REGS(vtx_buf, spr); \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        "lbu $2, 0x1f7(%3)\n\t" \
        "srl $2, $2, 4\n\t" \
        "addiu $2, $2, 2\n\t" \
        "sh $2, 0x2c2(%3)\n\t" \
        "sll $2, $2, 4\n\t" \
        "sh $2, 0x2c0(%3)\n\t" \
        "daddu $13, $0, $0\n\t" \
        "lui $2, 0x100\n\t" \
        "lui $3, 0xffff\n\t" \
        "ori $3, $3, 0xffff\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "qmtc2.ni $2, $vf19\n\t" \
        "qmtc2.ni $3, $vf20\n\t" \
        "vitof0.xyzw $vf19, $vf19\n\t" \
        "vitof0.xyzw $vf20, $vf20\n\t" \
        "1:\n\t" \
        "beqz %1, 9f\n\t" \
        "addi $13, $13, 1\n\t" \
        "andi $13, $13, 1\n\t" \
        "lq $2, 0x1f0(%3)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %3, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        "lhu $2, 0x0(%0)\n\t" \
        "lhu $3, 0x2(%0)\n\t" \
        "lhu $4, 0x4(%0)\n\t" \
        "dsll $2, $2, " vtx_shift "\n\t" \
        "dsll $3, $3, " vtx_shift "\n\t" \
        "dsll $4, $4, " vtx_shift "\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "andi $2, $18, 0x10\n\t" \
        "beqz $2, 3f\n\t" \
        "nop\n\t" \
        "vsub.xyzw $vf7, $vf15, $vf16\n\t" \
        "vsub.xyzw $vf8, $vf17, $vf16\n\t" \
        "vopmula.xyz ACC, $vf7, $vf8\n\t" \
        "vopmsub.xyz $vf9, $vf8, $vf7\n\t" \
        "vftoi4.z $vf9, $vf9\n\t" \
        "qmfc2.ni $6, $vf9\n\t" \
        "pextuw $2, $0, $6\n\t" \
        "sll $2, $2, 0\n\t" \
        "blez $2, 5f\n\t" \
        "nop\n\t" \
        "3:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vnop\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        ".word 0x4b9c29ff # vclipw.xyz $vf5, $vf28\n\t" \
        ".word 0x4b9c31ff # vclipw.xyz $vf6, $vf28\n\t" \
        ".word 0x4b9d29ff # vclipw.xyz $vf5, $vf29\n\t" \
        ".word 0x4b9d31ff # vclipw.xyz $vf6, $vf29\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4a5b29ff # vclipw.z $vf5, $vf27\n\t" \
        ".word 0x4a5b31ff # vclipw.z $vf6, $vf27\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 5f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 5f\n\t" \
        "nop\n\t" \
        "lhu $2, 0x14(%0)\n\t" \
        "lhu $3, 0x16(%0)\n\t" \
        "lhu $4, 0x18(%0)\n\t" \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, %2\n\t" \
        "add $3, $3, %2\n\t" \
        "add $4, $4, %2\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        "lui $2, 0x8080\n\t" \
        "ori $2, $2, 0x8080\n\t" \
        "daddu $3, $2, $0\n\t" \
        "daddu $4, $2, $0\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "vitof0.xyzw $vf1, $vf1\n\t" \
        "vitof0.xyzw $vf2, $vf2\n\t" \
        "vitof0.xyzw $vf3, $vf3\n\t" \
        "lqc2 $vf9, 0x370(%3)\n\t" \
        "lqc2 $vf10, 0x350(%3)\n\t" \
        "vmul.xyz $vf1, $vf1, $vf22\n\t" \
        "vmul.xyz $vf2, $vf2, $vf23\n\t" \
        "vmul.xyz $vf3, $vf3, $vf24\n\t" \
        "vmul.xyzw $vf1, $vf1, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf2, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf3, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "sqc2 $vf1, 0x10($15)\n\t" \
        "sqc2 $vf2, 0x40($15)\n\t" \
        "sqc2 $vf3, 0x70($15)\n\t" \
        "lq $6, 0x360(%3)\n\t" \
        "lq $5, 0x400(%3)\n\t" \
        "lhu $2, 0x14(%0)\n\t" \
        "lhu $3, 0x16(%0)\n\t" \
        "lhu $4, 0x18(%0)\n\t" \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, $5\n\t" \
        "add $3, $3, $5\n\t" \
        "add $4, $4, $5\n\t" \
        "lq $2, 0x0($2)\n\t" \
        "lq $3, 0x0($3)\n\t" \
        "lq $4, 0x0($4)\n\t" \
        "pcpyld $2, $12, $2\n\t" \
        "pcpyld $3, $12, $3\n\t" \
        "pcpyld $4, $12, $4\n\t" \
        "paddw $2, $2, $6\n\t" \
        "paddw $3, $3, $6\n\t" \
        "paddw $4, $4, $6\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "vitof12.xyz $vf1, $vf1\n\t" \
        "vitof12.xyz $vf2, $vf2\n\t" \
        "vitof12.xyz $vf3, $vf3\n\t" \
        "vmulw.xyz $vf4, $vf1, $vf15w\n\t" \
        "vmulw.xyz $vf5, $vf2, $vf16w\n\t" \
        "vmulw.xyz $vf6, $vf3, $vf17w\n\t" \
        "sqc2 $vf4, 0x0($15)\n\t" \
        "sqc2 $vf5, 0x30($15)\n\t" \
        "sqc2 $vf6, 0x60($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "paddw $5, $0, $0\n\t" \
        "addiu $5, $0, 0x4000\n\t" \
        "prot3w $5, $5\n\t" \
        "paddw $2, $2, $5\n\t" \
        "paddw $3, $3, $5\n\t" \
        "paddw $4, $4, $5\n\t" \
        "sq $2, 0x20($15)\n\t" \
        "sq $3, 0x50($15)\n\t" \
        "sq $4, 0x80($15)\n\t" \
        "addi $15, $15, 0x90\n\t" \
        "addi $14, $14, 1\n\t" \
        "5:\n\t" \
        "addi %1, %1, -1\n\t" \
        "addi $2, $14, -8\n\t" \
        "addi %0, %0, 0x1c\n\t" \
        "bgez $2, 6f\n\t" \
        "addi $3, $3, 1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "6:\n\t" \
        "lw $2, 0x1e0(%3)\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, 0x1e0(%3)\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %3, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "7:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 7b\n\t" \
        "lbu $6, 0x17($4)\n\t" \
        "srl $6, $6, 4\n\t" \
        "multu $6, $14\n\t" \
        "sb $14, 0x10($4)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "mflo $6\n\t" \
        "addi $6, $6, 1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 8f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "8:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "9:\n\t" \
        "lq $18, 0x3d0(%3)\n\t" \
        "lq $17, 0x3e0(%3)\n\t" \
        "lq $16, 0x3f0(%3)\n\t" \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count) \
        : "r"(nrm_buf), "r"(spr) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", \
          "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: Unpack an RGBA8 ambient colour into VU0 scratchpad slot 0x370. Evidence: COP2 macro-mode
 * instructions, which ee-gcc never emits; MMI/128-bit instructions.
 * DEBT(REG): clobbers beyond the text: $3 (p1_md_4fd0) */
#define P1_MD_UNPACK_AMBIENT_COLOR(amb_ptr, spr) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lw $2, 0x0(%0)\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "qmtc2.ni $2, $vf31\n\t" \
        "vitof0.xyzw $vf31, $vf31\n\t" \
        "sqc2 $vf31, 0x370(%1)\n\t" \
        ".set reorder\n\t" \
        : : "r"(amb_ptr), "r"(spr) \
        : "$2", "$3", "memory")

/* INLINE_ASM: Transform model vertices through the VU0 projection matrix (optional dual-Z matrix at req+0x44)
 * without fog. Evidence: COP2 macro-mode instructions; vnop padding for VU0 pipeline hazards; .set noreorder
 * with hand-filled delay slots; trapping addi arithmetic. */
#define P1_MD_TRANSFORM_VERTS_NOFOG(omd, req, spr) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "vmove.xyzw $vf28, $vf0\n\t" \
        "lui $9, 0xffff\n\t" \
        "dsrl32 $9, $9, 0\n\t" \
        "lw $2, 0x20(%1)\n\t" \
        "lqc2 $vf24, 0x0($2)\n\t" \
        "lqc2 $vf25, 0x10($2)\n\t" \
        "lqc2 $vf26, 0x20($2)\n\t" \
        "lqc2 $vf27, 0x30($2)\n\t" \
        "lhu $10, 0x12(%0)\n\t" \
        "lwu $8, 0x38(%1)\n\t" \
        "lw $2, 0x44(%1)\n\t" \
        "bnez $2, 4f\n\t" \
        "lwu $7, 0x394(%2)\n\t" \
        "lw $2, 0x20(%1)\n\t" \
        "sw $2, 0x44(%1)\n\t" \
        "blez $10, 9f\n\t" \
        "1:\n\t" \
        "lqc2 $vf28, 0x0($8)\n\t" \
        "vmove.w $vf28, $vf0\n\t" \
        "vmulax.xyzw ACC, $vf24, $vf28x\n\t" \
        "vmadday.xyzw ACC, $vf25, $vf28y\n\t" \
        "vmaddaz.xyzw ACC, $vf26, $vf28z\n\t" \
        "vmaddw.xyzw $vf31, $vf27, $vf28w\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vdiv Q, $vf0w, $vf31w\n\t" \
        "cfc2.ni $2, $vi17\n\t" \
        "andi $2, $2, 0x11\n\t" \
        "beqz $2, 2f\n\t" \
        "sqc2 $vf0, 0x0($7)\n\t" \
        "b 3f\n\t" \
        "2:\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf29, $vf31, Q\n\t" \
        "vmulq.w $vf29, $vf0, Q\n\t" \
        "sqc2 $vf29, 0x0($7)\n\t" \
        "3:\n\t" \
        "addi $10, $10, -1\n\t" \
        "addiu $8, $8, 0x10\n\t" \
        "bgtz $10, 1b\n\t" \
        "addiu $7, $7, 0x10\n\t" \
        "b 9f\n\t" \
        "nop\n\t" \
        "4:\n\t" \
        "lqc2 $vf20, 0x0($2)\n\t" \
        "lqc2 $vf21, 0x10($2)\n\t" \
        "lqc2 $vf22, 0x20($2)\n\t" \
        "lqc2 $vf23, 0x30($2)\n\t" \
        "blez $10, 9f\n\t" \
        "5:\n\t" \
        "lqc2 $vf28, 0x0($8)\n\t" \
        "vmove.w $vf28, $vf0\n\t" \
        "vmulax.xyzw ACC, $vf24, $vf28x\n\t" \
        "vmadday.xyzw ACC, $vf25, $vf28y\n\t" \
        "vmaddaz.xyzw ACC, $vf26, $vf28z\n\t" \
        "vmaddw.xyzw $vf31, $vf27, $vf28w\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vdiv Q, $vf0w, $vf31w\n\t" \
        "cfc2.ni $2, $vi17\n\t" \
        "andi $2, $2, 0x11\n\t" \
        "beqz $2, 6f\n\t" \
        "sqc2 $vf0, 0x0($7)\n\t" \
        "b 7f\n\t" \
        "6:\n\t" \
        "vmulax.xyzw ACC, $vf20, $vf28x\n\t" \
        "vmadday.xyzw ACC, $vf21, $vf28y\n\t" \
        "vmaddaz.xyzw ACC, $vf22, $vf28z\n\t" \
        "vmaddw.xyzw $vf30, $vf23, $vf28w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf29, $vf31, Q\n\t" \
        "vmulq.w $vf29, $vf0, Q\n\t" \
        "vdiv Q, $vf0w, $vf30w\n\t" \
        "vwaitq\n\t" \
        "vmulq.z $vf29, $vf30, Q\n\t" \
        "sqc2 $vf29, 0x0($7)\n\t" \
        "7:\n\t" \
        "addi $10, $10, -1\n\t" \
        "addiu $8, $8, 0x10\n\t" \
        "bgtz $10, 5b\n\t" \
        "addiu $7, $7, 0x10\n\t" \
        "9:\n\t" \
        ".set reorder\n\t" \
        : : "r"(omd), "r"(req), "r"(spr) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "memory")

/* INLINE_ASM: Render a batch of unlit textured triangles (ptype 0x10) with UV-table lookup, VU0 clip/cull,
 * and double-buffered GIF DMA kick. Evidence: COP2 macro-mode instructions; MMI/128-bit instructions;
 * vnop padding for VU0 pipeline hazards; .set noreorder with hand-filled delay slots; trapping add/addi.
 * DEBT(REG): nrm_buf is not read here; P1_MD_DRAW_TRIS_REFLECTION_FOG, the lit form of the same block, reads it. */
#define P1_MD_DRAW_TRIS_REFLECTION(prim, count, vtx_buf, nrm_buf, spr, vtx_shift) \
    { \
    P1_MD_SAVE_REGS(vtx_buf, spr); \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        "lbu $2, 0x1f7(%3)\n\t" \
        "srl $2, $2, 4\n\t" \
        "addiu $2, $2, 2\n\t" \
        "sh $2, 0x2c2(%3)\n\t" \
        "sll $2, $2, 4\n\t" \
        "sh $2, 0x2c0(%3)\n\t" \
        "daddu $13, $0, $0\n\t" \
        "lui $2, 0x100\n\t" \
        "lui $3, 0xffff\n\t" \
        "ori $3, $3, 0xffff\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "qmtc2.ni $2, $vf19\n\t" \
        "qmtc2.ni $3, $vf20\n\t" \
        "vitof0.xyzw $vf19, $vf19\n\t" \
        "vitof0.xyzw $vf20, $vf20\n\t" \
        "1:\n\t" \
        "beqz %1, 9f\n\t" \
        "addi $13, $13, 1\n\t" \
        "andi $13, $13, 1\n\t" \
        "lq $2, 0x1f0(%3)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %3, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        "lhu $2, 0x0(%0)\n\t" \
        "lhu $3, 0x2(%0)\n\t" \
        "lhu $4, 0x4(%0)\n\t" \
        "dsll $2, $2, " vtx_shift "\n\t" \
        "dsll $3, $3, " vtx_shift "\n\t" \
        "dsll $4, $4, " vtx_shift "\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "andi $2, $18, 0x10\n\t" \
        "beqz $2, 3f\n\t" \
        "nop\n\t" \
        "vsub.xyzw $vf7, $vf15, $vf16\n\t" \
        "vsub.xyzw $vf8, $vf17, $vf16\n\t" \
        "vopmula.xyz ACC, $vf7, $vf8\n\t" \
        "vopmsub.xyz $vf9, $vf8, $vf7\n\t" \
        "vftoi4.z $vf9, $vf9\n\t" \
        "qmfc2.ni $6, $vf9\n\t" \
        "pextuw $2, $0, $6\n\t" \
        "sll $2, $2, 0\n\t" \
        "blez $2, 5f\n\t" \
        "nop\n\t" \
        "3:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vnop\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        ".word 0x4b9c29ff # vclipw.xyz $vf5, $vf28\n\t" \
        ".word 0x4b9c31ff # vclipw.xyz $vf6, $vf28\n\t" \
        ".word 0x4b9d29ff # vclipw.xyz $vf5, $vf29\n\t" \
        ".word 0x4b9d31ff # vclipw.xyz $vf6, $vf29\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4a5b29ff # vclipw.z $vf5, $vf27\n\t" \
        ".word 0x4a5b31ff # vclipw.z $vf6, $vf27\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 5f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 5f\n\t" \
        "nop\n\t" \
        "lui $2, 0x8080\n\t" \
        "ori $2, $2, 0x8080\n\t" \
        "daddu $3, $2, $0\n\t" \
        "daddu $4, $2, $0\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "vitof0.xyzw $vf1, $vf1\n\t" \
        "vitof0.xyzw $vf2, $vf2\n\t" \
        "vitof0.xyzw $vf3, $vf3\n\t" \
        "lqc2 $vf9, 0x370(%3)\n\t" \
        "lqc2 $vf10, 0x350(%3)\n\t" \
        "vmul.xyzw $vf1, $vf1, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf2, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf3, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "sqc2 $vf1, 0x10($15)\n\t" \
        "sqc2 $vf2, 0x40($15)\n\t" \
        "sqc2 $vf3, 0x70($15)\n\t" \
        "lq $6, 0x360(%3)\n\t" \
        "lq $5, 0x400(%3)\n\t" \
        "lhu $2, 0x14(%0)\n\t" \
        "lhu $3, 0x16(%0)\n\t" \
        "lhu $4, 0x18(%0)\n\t" \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, $5\n\t" \
        "add $3, $3, $5\n\t" \
        "add $4, $4, $5\n\t" \
        "lq $2, 0x0($2)\n\t" \
        "lq $3, 0x0($3)\n\t" \
        "lq $4, 0x0($4)\n\t" \
        "pcpyld $2, $12, $2\n\t" \
        "pcpyld $3, $12, $3\n\t" \
        "pcpyld $4, $12, $4\n\t" \
        "paddw $2, $2, $6\n\t" \
        "paddw $3, $3, $6\n\t" \
        "paddw $4, $4, $6\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "vitof12.xyz $vf1, $vf1\n\t" \
        "vitof12.xyz $vf2, $vf2\n\t" \
        "vitof12.xyz $vf3, $vf3\n\t" \
        "vmulw.xyz $vf4, $vf1, $vf15w\n\t" \
        "vmulw.xyz $vf5, $vf2, $vf16w\n\t" \
        "vmulw.xyz $vf6, $vf3, $vf17w\n\t" \
        "sqc2 $vf4, 0x0($15)\n\t" \
        "sqc2 $vf5, 0x30($15)\n\t" \
        "sqc2 $vf6, 0x60($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "paddw $5, $0, $0\n\t" \
        "addiu $5, $0, 0x4000\n\t" \
        "prot3w $5, $5\n\t" \
        "paddw $2, $2, $5\n\t" \
        "paddw $3, $3, $5\n\t" \
        "paddw $4, $4, $5\n\t" \
        "sq $2, 0x20($15)\n\t" \
        "sq $3, 0x50($15)\n\t" \
        "sq $4, 0x80($15)\n\t" \
        "addi $15, $15, 0x90\n\t" \
        "addi $14, $14, 1\n\t" \
        "5:\n\t" \
        "addi %1, %1, -1\n\t" \
        "addi $2, $14, -8\n\t" \
        "addi %0, %0, 0x1c\n\t" \
        "bgez $2, 6f\n\t" \
        "addi $3, $3, 1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "6:\n\t" \
        "lw $2, 0x1e0(%3)\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, 0x1e0(%3)\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %3, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "7:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 7b\n\t" \
        "lbu $6, 0x17($4)\n\t" \
        "srl $6, $6, 4\n\t" \
        "multu $6, $14\n\t" \
        "sb $14, 0x10($4)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "mflo $6\n\t" \
        "addi $6, $6, 1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 8f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "8:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "9:\n\t" \
        "lq $18, 0x3d0(%3)\n\t" \
        "lq $17, 0x3e0(%3)\n\t" \
        "lq $16, 0x3f0(%3)\n\t" \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count) \
        : "r"(nrm_buf), "r"(spr) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", \
          "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: Copy one quadword through $v0. Evidence: both addresses are materialised as zero-offset base
 * registers, as asm operands require; a plain C quadword copy folds offsets into lq/sq. */
#define P1_MD_COPY_QW(dst, src) \
    __asm__ volatile( \
        "lq $2, 0x0(%1)\n\t" \
        "sq $2, 0x0(%0)\n\t" \
        : : "r"(dst), "r"(src) \
        : "$2", "memory")

/* Tier 1 (docs/ASM_POLICY.md section 4): one sq $0 instruction. */
#define P1_MD_ZERO_QW(off, base) \
    __asm__ volatile("sq $0, " #off "(%0)" : : "r"(base) : "memory")

/* INLINE_ASM: Render a batch of lit textured triangles (ptype 0x10) with per-vertex alpha/fade weight at
 * spr+0x400, inline 16-bit UV unpacking, VU0 clip/cull, fog-in-Z copy, and double-buffered GIF DMA kick.
 * Evidence: COP2 macro-mode instructions; MMI/128-bit instructions; vnop padding for VU0 pipeline hazards;
 * .set noreorder with hand-filled delay slots; trapping add/addi. */
#define P1_MD_DRAW_TRIS_WEIGHT_FADE(prim, count, vtx_buf, nrm_buf, spr) \
    { \
    P1_MD_SAVE_REGS(vtx_buf, spr); \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        "lbu $2, 0x1f7(%3)\n\t" \
        "srl $2, $2, 4\n\t" \
        "addiu $2, $2, 2\n\t" \
        "sh $2, 0x2c2(%3)\n\t" \
        "sll $2, $2, 4\n\t" \
        "sh $2, 0x2c0(%3)\n\t" \
        "daddu $13, $0, $0\n\t" \
        "daddu $2, $0, $0\n\t" \
        "lui $3, 0xffff\n\t" \
        "ori $3, $3, 0xffff\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "qmtc2.ni $2, $vf19\n\t" \
        "qmtc2.ni $3, $vf20\n\t" \
        "vitof0.xyzw $vf19, $vf19\n\t" \
        "vitof0.xyzw $vf20, $vf20\n\t" \
        "1:\n\t" \
        "beqz %1, 9f\n\t" \
        "addi $13, $13, 1\n\t" \
        "andi $13, $13, 1\n\t" \
        "lq $2, 0x1f0(%3)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %3, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        "lhu $2, 0x0(%0)\n\t" \
        "lhu $3, 0x2(%0)\n\t" \
        "lhu $4, 0x4(%0)\n\t" \
        "dsll $2, $2, 5\n\t" \
        "dsll $3, $3, 5\n\t" \
        "dsll $4, $4, 5\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "andi $2, $18, 0x10\n\t" \
        "beqz $2, 3f\n\t" \
        "nop\n\t" \
        "vsub.xyzw $vf7, $vf15, $vf16\n\t" \
        "vsub.xyzw $vf8, $vf17, $vf16\n\t" \
        "vopmula.xyz ACC, $vf7, $vf8\n\t" \
        "vopmsub.xyz $vf9, $vf8, $vf7\n\t" \
        "vftoi4.z $vf9, $vf9\n\t" \
        "qmfc2.ni $6, $vf9\n\t" \
        "pextuw $2, $0, $6\n\t" \
        "sll $2, $2, 0\n\t" \
        "blez $2, 5f\n\t" \
        "nop\n\t" \
        "3:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vnop\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        ".word 0x4b9c29ff # vclipw.xyz $vf5, $vf28\n\t" \
        ".word 0x4b9c31ff # vclipw.xyz $vf6, $vf28\n\t" \
        ".word 0x4b9d29ff # vclipw.xyz $vf5, $vf29\n\t" \
        ".word 0x4b9d31ff # vclipw.xyz $vf6, $vf29\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4a5b29ff # vclipw.z $vf5, $vf27\n\t" \
        ".word 0x4a5b31ff # vclipw.z $vf6, $vf27\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 5f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 5f\n\t" \
        "nop\n\t" \
        "lw $5, 0x400(%3)\n\t" \
        "lhu $2, 0x0(%0)\n\t" \
        "lhu $3, 0x2(%0)\n\t" \
        "lhu $4, 0x4(%0)\n\t" \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, $5\n\t" \
        "add $3, $3, $5\n\t" \
        "add $4, $4, $5\n\t" \
        "lqc2 $vf6, 0x0($2)\n\t" \
        "lqc2 $vf7, 0x0($3)\n\t" \
        "lqc2 $vf8, 0x0($4)\n\t" \
        "lhu $2, 0x14(%0)\n\t" \
        "lhu $3, 0x16(%0)\n\t" \
        "lhu $4, 0x18(%0)\n\t" \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, %2\n\t" \
        "add $3, $3, %2\n\t" \
        "add $4, $4, %2\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        "lqc2 $vf1, 0x2e0(%3)\n\t" \
        "lqc2 $vf2, 0x2e0(%3)\n\t" \
        "lqc2 $vf3, 0x2e0(%3)\n\t" \
        "lqc2 $vf9, 0x370(%3)\n\t" \
        "lqc2 $vf10, 0x350(%3)\n\t" \
        "vmul.xyz $vf1, $vf1, $vf22\n\t" \
        "vmul.xyz $vf2, $vf2, $vf23\n\t" \
        "vmul.xyz $vf3, $vf3, $vf24\n\t" \
        "vmul.xyzw $vf1, $vf1, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf2, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf3, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vmulx.xyzw $vf1, $vf1, $vf6x\n\t" \
        "vmulx.xyzw $vf2, $vf2, $vf7x\n\t" \
        "vmulx.xyzw $vf3, $vf3, $vf8x\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "sqc2 $vf1, 0x10($15)\n\t" \
        "sqc2 $vf2, 0x40($15)\n\t" \
        "sqc2 $vf3, 0x70($15)\n\t" \
        "lq $6, 0x360(%3)\n\t" \
        "lw $2, 0x8(%0)\n\t" \
        "lw $3, 0xc(%0)\n\t" \
        "lw $4, 0x10(%0)\n\t" \
        "and $2, $2, $10\n\t" \
        "and $3, $3, $10\n\t" \
        "and $4, $4, $10\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "psllw $2, $2, 16\n\t" \
        "psllw $3, $3, 16\n\t" \
        "psllw $4, $4, 16\n\t" \
        "psraw $2, $2, 16\n\t" \
        "psraw $3, $3, 16\n\t" \
        "psraw $4, $4, 16\n\t" \
        "pcpyld $2, $12, $2\n\t" \
        "pcpyld $3, $12, $3\n\t" \
        "pcpyld $4, $12, $4\n\t" \
        "paddw $2, $2, $6\n\t" \
        "paddw $3, $3, $6\n\t" \
        "paddw $4, $4, $6\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "vitof12.xyz $vf1, $vf1\n\t" \
        "vitof12.xyz $vf2, $vf2\n\t" \
        "vitof12.xyz $vf3, $vf3\n\t" \
        "vmulw.xyz $vf4, $vf1, $vf15w\n\t" \
        "vmulw.xyz $vf5, $vf2, $vf16w\n\t" \
        "vmulw.xyz $vf6, $vf3, $vf17w\n\t" \
        "sqc2 $vf4, 0x0($15)\n\t" \
        "sqc2 $vf5, 0x30($15)\n\t" \
        "sqc2 $vf6, 0x60($15)\n\t" \
        "vftoi4.xyzw $vf15, $vf15\n\t" \
        "vftoi4.xyzw $vf16, $vf16\n\t" \
        "vftoi4.xyzw $vf17, $vf17\n\t" \
        "sqc2 $vf15, 0x20($15)\n\t" \
        "sqc2 $vf16, 0x50($15)\n\t" \
        "sqc2 $vf17, 0x80($15)\n\t" \
        "lhu $2, 0x0(%0)\n\t" \
        "lhu $3, 0x2(%0)\n\t" \
        "lhu $4, 0x4(%0)\n\t" \
        "dsll $2, $2, 5\n\t" \
        "dsll $3, $3, 5\n\t" \
        "dsll $4, $4, 5\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "lw $2, 0x1c($2)\n\t" \
        "lw $3, 0x1c($3)\n\t" \
        "lw $4, 0x1c($4)\n\t" \
        "sw $2, 0x2c($15)\n\t" \
        "sw $3, 0x5c($15)\n\t" \
        "sw $4, 0x8c($15)\n\t" \
        "addi $15, $15, 0x90\n\t" \
        "addi $14, $14, 1\n\t" \
        "5:\n\t" \
        "addi %1, %1, -1\n\t" \
        "addi $2, $14, -8\n\t" \
        "addi %0, %0, 0x1c\n\t" \
        "bgez $2, 6f\n\t" \
        "addi $3, $3, 1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "6:\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %3, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "7:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 7b\n\t" \
        "lbu $6, 0x17($4)\n\t" \
        "srl $6, $6, 4\n\t" \
        "multu $6, $14\n\t" \
        "sb $14, 0x10($4)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "mflo $6\n\t" \
        "addi $6, $6, 1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 8f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "8:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "9:\n\t" \
        "lq $18, 0x3d0(%3)\n\t" \
        "lq $17, 0x3e0(%3)\n\t" \
        "lq $16, 0x3f0(%3)\n\t" \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count) \
        : "r"(nrm_buf), "r"(spr) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", \
          "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: 09335 variant of P1_MD_DRAW_TRIS_WEIGHT_FADE (16-byte vertex stride, constant 0x80808080 base
 * colour, and masked XYZ output without fog-in-Z copy). Evidence: COP2 macro-mode instructions; MMI/128-bit
 * instructions; vnop padding for VU0 pipeline hazards; .set noreorder with hand-filled delay slots; trapping
 * add/addi. */
#define P1_MD_DRAW_TRIS_WEIGHT_FADE_VTX16(prim, count, vtx_buf, nrm_buf, spr) \
    { \
    P1_MD_SAVE_REGS(vtx_buf, spr); \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        "lbu $2, 0x1f7(%3)\n\t" \
        "srl $2, $2, 4\n\t" \
        "addiu $2, $2, 2\n\t" \
        "sh $2, 0x2c2(%3)\n\t" \
        "sll $2, $2, 4\n\t" \
        "sh $2, 0x2c0(%3)\n\t" \
        "daddu $13, $0, $0\n\t" \
        "daddu $2, $0, $0\n\t" \
        "lui $3, 0xffff\n\t" \
        "ori $3, $3, 0xffff\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "qmtc2.ni $2, $vf19\n\t" \
        "qmtc2.ni $3, $vf20\n\t" \
        "vitof0.xyzw $vf19, $vf19\n\t" \
        "vitof0.xyzw $vf20, $vf20\n\t" \
        "1:\n\t" \
        "beqz %1, 9f\n\t" \
        "addi $13, $13, 1\n\t" \
        "andi $13, $13, 1\n\t" \
        "lq $2, 0x1f0(%3)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %3, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        "lhu $2, 0x0(%0)\n\t" \
        "lhu $3, 0x2(%0)\n\t" \
        "lhu $4, 0x4(%0)\n\t" \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "andi $2, $18, 0x10\n\t" \
        "beqz $2, 3f\n\t" \
        "nop\n\t" \
        "vsub.xyzw $vf7, $vf15, $vf16\n\t" \
        "vsub.xyzw $vf8, $vf17, $vf16\n\t" \
        "vopmula.xyz ACC, $vf7, $vf8\n\t" \
        "vopmsub.xyz $vf9, $vf8, $vf7\n\t" \
        "vftoi4.z $vf9, $vf9\n\t" \
        "qmfc2.ni $6, $vf9\n\t" \
        "pextuw $2, $0, $6\n\t" \
        "sll $2, $2, 0\n\t" \
        "blez $2, 5f\n\t" \
        "nop\n\t" \
        "3:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vnop\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        ".word 0x4b9c29ff # vclipw.xyz $vf5, $vf28\n\t" \
        ".word 0x4b9c31ff # vclipw.xyz $vf6, $vf28\n\t" \
        ".word 0x4b9d29ff # vclipw.xyz $vf5, $vf29\n\t" \
        ".word 0x4b9d31ff # vclipw.xyz $vf6, $vf29\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4a5b29ff # vclipw.z $vf5, $vf27\n\t" \
        ".word 0x4a5b31ff # vclipw.z $vf6, $vf27\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 5f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 5f\n\t" \
        "nop\n\t" \
        "lw $5, 0x400(%3)\n\t" \
        "lhu $2, 0x0(%0)\n\t" \
        "lhu $3, 0x2(%0)\n\t" \
        "lhu $4, 0x4(%0)\n\t" \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, $5\n\t" \
        "add $3, $3, $5\n\t" \
        "add $4, $4, $5\n\t" \
        "lqc2 $vf6, 0x0($2)\n\t" \
        "lqc2 $vf7, 0x0($3)\n\t" \
        "lqc2 $vf8, 0x0($4)\n\t" \
        "lhu $2, 0x14(%0)\n\t" \
        "lhu $3, 0x16(%0)\n\t" \
        "lhu $4, 0x18(%0)\n\t" \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, %2\n\t" \
        "add $3, $3, %2\n\t" \
        "add $4, $4, %2\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        "lui $2, 0x8080\n\t" \
        "ori $2, $2, 0x8080\n\t" \
        "daddu $3, $2, $0\n\t" \
        "daddu $4, $2, $0\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "vitof0.xyzw $vf1, $vf1\n\t" \
        "vitof0.xyzw $vf2, $vf2\n\t" \
        "vitof0.xyzw $vf3, $vf3\n\t" \
        "lqc2 $vf9, 0x370(%3)\n\t" \
        "lqc2 $vf10, 0x350(%3)\n\t" \
        "vmul.xyz $vf1, $vf1, $vf22\n\t" \
        "vmul.xyz $vf2, $vf2, $vf23\n\t" \
        "vmul.xyz $vf3, $vf3, $vf24\n\t" \
        "vmul.xyzw $vf1, $vf1, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf2, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf3, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vmulx.xyzw $vf1, $vf1, $vf6x\n\t" \
        "vmulx.xyzw $vf2, $vf2, $vf7x\n\t" \
        "vmulx.xyzw $vf3, $vf3, $vf8x\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "sqc2 $vf1, 0x10($15)\n\t" \
        "sqc2 $vf2, 0x40($15)\n\t" \
        "sqc2 $vf3, 0x70($15)\n\t" \
        "lq $6, 0x360(%3)\n\t" \
        "lw $2, 0x8(%0)\n\t" \
        "lw $3, 0xc(%0)\n\t" \
        "lw $4, 0x10(%0)\n\t" \
        "and $2, $2, $10\n\t" \
        "and $3, $3, $10\n\t" \
        "and $4, $4, $10\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "psllw $2, $2, 16\n\t" \
        "psllw $3, $3, 16\n\t" \
        "psllw $4, $4, 16\n\t" \
        "psraw $2, $2, 16\n\t" \
        "psraw $3, $3, 16\n\t" \
        "psraw $4, $4, 16\n\t" \
        "pcpyld $2, $12, $2\n\t" \
        "pcpyld $3, $12, $3\n\t" \
        "pcpyld $4, $12, $4\n\t" \
        "paddw $2, $2, $6\n\t" \
        "paddw $3, $3, $6\n\t" \
        "paddw $4, $4, $6\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "vitof12.xyz $vf1, $vf1\n\t" \
        "vitof12.xyz $vf2, $vf2\n\t" \
        "vitof12.xyz $vf3, $vf3\n\t" \
        "vmulw.xyz $vf4, $vf1, $vf15w\n\t" \
        "vmulw.xyz $vf5, $vf2, $vf16w\n\t" \
        "vmulw.xyz $vf6, $vf3, $vf17w\n\t" \
        "sqc2 $vf4, 0x0($15)\n\t" \
        "sqc2 $vf5, 0x30($15)\n\t" \
        "sqc2 $vf6, 0x60($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "sq $2, 0x20($15)\n\t" \
        "sq $3, 0x50($15)\n\t" \
        "sq $4, 0x80($15)\n\t" \
        "addi $15, $15, 0x90\n\t" \
        "addi $14, $14, 1\n\t" \
        "5:\n\t" \
        "addi %1, %1, -1\n\t" \
        "addi $2, $14, -8\n\t" \
        "addi %0, %0, 0x1c\n\t" \
        "bgez $2, 6f\n\t" \
        "addi $3, $3, 1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "6:\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %3, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "7:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 7b\n\t" \
        "lbu $6, 0x17($4)\n\t" \
        "srl $6, $6, 4\n\t" \
        "multu $6, $14\n\t" \
        "sb $14, 0x10($4)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "mflo $6\n\t" \
        "addi $6, $6, 1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 8f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "8:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "9:\n\t" \
        "lq $18, 0x3d0(%3)\n\t" \
        "lq $17, 0x3e0(%3)\n\t" \
        "lq $16, 0x3f0(%3)\n\t" \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count) \
        : "r"(nrm_buf), "r"(spr) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", \
          "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: Transform model vertices with dual-plane fade weights (spr+0x400) and fog-in-Z (32-byte
 * stride) using VU0 + COP1 FPU. Evidence: COP2 macro-mode instructions; MMI/128-bit pexew; vnop padding for
 * VU0 pipeline hazards; .set noreorder with hand-filled delay slots; trapping addi. */
#define P1_MD_TRANSFORM_VERTS_5F98(omd, req, spr) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lui $14, %%hi(g_OpFogParam)\n\t" \
        "lui $13, 0x7000\n\t" \
        "addiu $14, $14, %%lo(g_OpFogParam)\n\t" \
        "ori $13, $13, 0x3f00\n\t" \
        "lw $11, 0x400(%2)\n\t" \
        "vmove.xyzw $vf28, $vf0\n\t" \
        "lui $9, 0xffff\n\t" \
        "dsrl32 $9, $9, 0\n\t" \
        "lw $2, 0x20(%1)\n\t" \
        "lqc2 $vf24, 0x0($2)\n\t" \
        "lqc2 $vf25, 0x10($2)\n\t" \
        "lqc2 $vf26, 0x20($2)\n\t" \
        "lqc2 $vf27, 0x30($2)\n\t" \
        "lw $2, 0x2c(%1)\n\t" \
        "lqc2 $vf20, 0x0($2)\n\t" \
        "lqc2 $vf21, 0x10($2)\n\t" \
        "lqc2 $vf22, 0x20($2)\n\t" \
        "lqc2 $vf23, 0x30($2)\n\t" \
        "lhu $10, 0x12(%0)\n\t" \
        "lwu $8, 0x38(%1)\n\t" \
        "lwu $7, 0x394(%2)\n\t" \
        "lwc1 $f12, 0x414(%2)\n\t" \
        "lwc1 $f13, 0x418(%2)\n\t" \
        "lwc1 $f14, 0x424(%2)\n\t" \
        "lwc1 $f15, 0x428(%2)\n\t" \
        "mtc1 $0, $f0\n\t" \
        "lui $2, 0x3f80\n\t" \
        "mtc1 $2, $f1\n\t" \
        "lui $2, 0x4380\n\t" \
        "mtc1 $2, $f2\n\t" \
        "lqc2 $vf12, 0x10($14)\n\t" \
        "daddu $12, $0, $0\n\t" \
        "sh $0, 0x430(%2)\n\t" \
        "lw $2, 0x20(%1)\n\t" \
        "sw $2, 0x44(%1)\n\t" \
        "blez $10, 9f\n\t" \
        "nop\n\t" \
        "1:\n\t" \
        "lqc2 $vf28, 0x0($8)\n\t" \
        "vmove.w $vf28, $vf0\n\t" \
        "vmulax.xyzw ACC, $vf20, $vf28x\n\t" \
        "vmadday.xyzw ACC, $vf21, $vf28y\n\t" \
        "vmaddaz.xyzw ACC, $vf22, $vf28z\n\t" \
        "vmaddw.xyzw $vf31, $vf23, $vf28w\n\t" \
        "qmfc2.ni $2, $vf31\n\t" \
        "pexew $2, $2\n\t" \
        "mtc1 $2, $f16\n\t" \
        "c.le.s $f16, $f13\n\t" \
        "bc1f 2f\n\t" \
        "nop\n\t" \
        "add.s $f16, $f1, $f0\n\t" \
        "b 4f\n\t" \
        "nop\n\t" \
        "2:\n\t" \
        "sub.s $f16, $f13, $f16\n\t" \
        "mul.s $f16, $f16, $f15\n\t" \
        "add.s $f16, $f1, $f16\n\t" \
        "c.le.s $f16, $f0\n\t" \
        "bc1t 3f\n\t" \
        "nop\n\t" \
        "sh $12, 0x430(%2)\n\t" \
        "b 4f\n\t" \
        "nop\n\t" \
        "3:\n\t" \
        "mtc1 $0, $f16\n\t" \
        "4:\n\t" \
        "dsrl32 $3, $2, 0\n\t" \
        "mtc1 $3, $f17\n\t" \
        "c.le.s $f17, $f12\n\t" \
        "bc1f 5f\n\t" \
        "nop\n\t" \
        "add.s $f17, $f1, $f0\n\t" \
        "b 7f\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "sub.s $f17, $f12, $f17\n\t" \
        "mul.s $f17, $f17, $f14\n\t" \
        "add.s $f17, $f1, $f17\n\t" \
        "c.le.s $f17, $f0\n\t" \
        "bc1t 6f\n\t" \
        "nop\n\t" \
        "sh $12, 0x430(%2)\n\t" \
        "b 7f\n\t" \
        "nop\n\t" \
        "6:\n\t" \
        "mtc1 $0, $f17\n\t" \
        "7:\n\t" \
        "mul.s $f16, $f16, $f17\n\t" \
        "swc1 $f16, 0x0($11)\n\t" \
        "vmulax.xyzw ACC, $vf24, $vf28x\n\t" \
        "vmadday.xyzw ACC, $vf25, $vf28y\n\t" \
        "vmaddaz.xyzw ACC, $vf26, $vf28z\n\t" \
        "vmaddw.xyzw $vf31, $vf27, $vf28w\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vdiv Q, $vf0w, $vf31w\n\t" \
        "cfc2.ni $2, $vi17\n\t" \
        "andi $2, $2, 0x11\n\t" \
        "beqz $2, 8f\n\t" \
        "sqc2 $vf0, 0x0($7)\n\t" \
        "b 10f\n\t" \
        "8:\n\t" \
        "vmulx.w $vf14, $vf31, $vf12x\n\t" \
        "vadd.w $vf14, $vf14, $vf12\n\t" \
        "vminiw.w $vf14, $vf14, $vf12w\n\t" \
        "vmaxy.w $vf14, $vf14, $vf12y\n\t" \
        "vftoi4.xyzw $vf14, $vf14\n\t" \
        "sqc2 $vf14, 0x10($7)\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf29, $vf31, Q\n\t" \
        "vmulq.w $vf29, $vf0, Q\n\t" \
        "sqc2 $vf29, 0x0($7)\n\t" \
        "10:\n\t" \
        "addiu $12, $12, 1\n\t" \
        "addi $10, $10, -1\n\t" \
        "addiu $8, $8, 0x10\n\t" \
        "addiu $11, $11, 0x10\n\t" \
        "bgtz $10, 1b\n\t" \
        "addiu $7, $7, 0x20\n\t" \
        "b 9f\n\t" \
        "nop\n\t" \
        "9:\n\t" \
        ".set reorder\n\t" \
        : : "r"(omd), "r"(req), "r"(spr) \
        : "$2", "$3", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", \
          "$f0", "$f1", "$f2", "$f12", "$f13", "$f14", "$f15", "$f16", "$f17", "memory")

/* INLINE_ASM: 09335 variant of P1_MD_TRANSFORM_VERTS_5F98 (16-byte vertex stride, no fog-in-Z). Evidence:
 * COP2 macro-mode instructions; MMI/128-bit pexew; vnop padding for VU0 pipeline hazards; .set noreorder
 * with hand-filled delay slots; trapping addi. */
#define P1_MD_TRANSFORM_VERTS_5E50(omd, req, spr) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lui $13, 0x7000\n\t" \
        "ori $13, $13, 0x3f00\n\t" \
        "lw $11, 0x400(%2)\n\t" \
        "vmove.xyzw $vf28, $vf0\n\t" \
        "lui $9, 0xffff\n\t" \
        "dsrl32 $9, $9, 0\n\t" \
        "lw $2, 0x20(%1)\n\t" \
        "lqc2 $vf24, 0x0($2)\n\t" \
        "lqc2 $vf25, 0x10($2)\n\t" \
        "lqc2 $vf26, 0x20($2)\n\t" \
        "lqc2 $vf27, 0x30($2)\n\t" \
        "lw $2, 0x2c(%1)\n\t" \
        "lqc2 $vf20, 0x0($2)\n\t" \
        "lqc2 $vf21, 0x10($2)\n\t" \
        "lqc2 $vf22, 0x20($2)\n\t" \
        "lqc2 $vf23, 0x30($2)\n\t" \
        "lhu $10, 0x12(%0)\n\t" \
        "lwu $8, 0x38(%1)\n\t" \
        "lwu $7, 0x394(%2)\n\t" \
        "lwc1 $f12, 0x414(%2)\n\t" \
        "lwc1 $f13, 0x418(%2)\n\t" \
        "lwc1 $f14, 0x424(%2)\n\t" \
        "lwc1 $f15, 0x428(%2)\n\t" \
        "mtc1 $0, $f0\n\t" \
        "lui $2, 0x3f80\n\t" \
        "mtc1 $2, $f1\n\t" \
        "lui $2, 0x4380\n\t" \
        "mtc1 $2, $f2\n\t" \
        "daddu $12, $0, $0\n\t" \
        "sh $0, 0x430(%2)\n\t" \
        "lw $2, 0x20(%1)\n\t" \
        "sw $2, 0x44(%1)\n\t" \
        "blez $10, 9f\n\t" \
        "nop\n\t" \
        "1:\n\t" \
        "lqc2 $vf28, 0x0($8)\n\t" \
        "vmove.w $vf28, $vf0\n\t" \
        "vmulax.xyzw ACC, $vf20, $vf28x\n\t" \
        "vmadday.xyzw ACC, $vf21, $vf28y\n\t" \
        "vmaddaz.xyzw ACC, $vf22, $vf28z\n\t" \
        "vmaddw.xyzw $vf31, $vf23, $vf28w\n\t" \
        "qmfc2.ni $2, $vf31\n\t" \
        "pexew $2, $2\n\t" \
        "mtc1 $2, $f16\n\t" \
        "c.le.s $f16, $f13\n\t" \
        "bc1f 2f\n\t" \
        "nop\n\t" \
        "add.s $f16, $f1, $f0\n\t" \
        "b 4f\n\t" \
        "nop\n\t" \
        "2:\n\t" \
        "sub.s $f16, $f13, $f16\n\t" \
        "mul.s $f16, $f16, $f15\n\t" \
        "add.s $f16, $f1, $f16\n\t" \
        "c.le.s $f16, $f0\n\t" \
        "bc1t 3f\n\t" \
        "nop\n\t" \
        "sh $12, 0x430(%2)\n\t" \
        "b 4f\n\t" \
        "nop\n\t" \
        "3:\n\t" \
        "mtc1 $0, $f16\n\t" \
        "4:\n\t" \
        "dsrl32 $3, $2, 0\n\t" \
        "mtc1 $3, $f17\n\t" \
        "c.le.s $f17, $f12\n\t" \
        "bc1f 5f\n\t" \
        "nop\n\t" \
        "add.s $f17, $f1, $f0\n\t" \
        "b 7f\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "sub.s $f17, $f12, $f17\n\t" \
        "mul.s $f17, $f17, $f14\n\t" \
        "add.s $f17, $f1, $f17\n\t" \
        "c.le.s $f17, $f0\n\t" \
        "bc1t 6f\n\t" \
        "nop\n\t" \
        "sh $12, 0x430(%2)\n\t" \
        "b 7f\n\t" \
        "nop\n\t" \
        "6:\n\t" \
        "mtc1 $0, $f17\n\t" \
        "7:\n\t" \
        "mul.s $f16, $f16, $f17\n\t" \
        "swc1 $f16, 0x0($11)\n\t" \
        "vmulax.xyzw ACC, $vf24, $vf28x\n\t" \
        "vmadday.xyzw ACC, $vf25, $vf28y\n\t" \
        "vmaddaz.xyzw ACC, $vf26, $vf28z\n\t" \
        "vmaddw.xyzw $vf31, $vf27, $vf28w\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vdiv Q, $vf0w, $vf31w\n\t" \
        "cfc2.ni $2, $vi17\n\t" \
        "andi $2, $2, 0x11\n\t" \
        "beqz $2, 8f\n\t" \
        "sqc2 $vf0, 0x0($7)\n\t" \
        "b 10f\n\t" \
        "8:\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf29, $vf31, Q\n\t" \
        "vmulq.w $vf29, $vf0, Q\n\t" \
        "sqc2 $vf29, 0x0($7)\n\t" \
        "10:\n\t" \
        "addiu $12, $12, 1\n\t" \
        "addi $10, $10, -1\n\t" \
        "addiu $8, $8, 0x10\n\t" \
        "addiu $11, $11, 0x10\n\t" \
        "bgtz $10, 1b\n\t" \
        "addiu $7, $7, 0x10\n\t" \
        "b 9f\n\t" \
        "nop\n\t" \
        "9:\n\t" \
        ".set reorder\n\t" \
        : : "r"(omd), "r"(req), "r"(spr) \
        : "$2", "$3", "$7", "$8", "$9", "$10", "$11", "$12", "$13", \
          "$f0", "$f1", "$f2", "$f12", "$f13", "$f14", "$f15", "$f16", "$f17", "memory")

/* INLINE_ASM: Render lit textured triangles (ptype 0x10) with per-triangle shatter/shard dispatch table
 * (spr+0x420/0x424/0x430), VU0 clip/cull, fog-in-Z copy, and double-buffered GIF DMA kick.
 * Evidence: COP2 macro-mode instructions; MMI/128-bit instructions; vnop padding for VU0 pipeline hazards;
 * .set noreorder with hand-filled delay slots; trapping add/addi. */
#define P1_MD_DRAW_TRIS_DISSOLVE(prim, count, vtx_buf, nrm_buf, spr, tail_branch) \
    { \
    P1_MD_SAVE_REGS(vtx_buf, spr); \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        "lbu $2, 0x1f7(%3)\n\t" \
        "srl $2, $2, 4\n\t" \
        "addiu $2, $2, 2\n\t" \
        "sh $2, 0x2c2(%3)\n\t" \
        "sll $2, $2, 4\n\t" \
        "sh $2, 0x2c0(%3)\n\t" \
        "daddu $13, $0, $0\n\t" \
        "lui $2, 0x100\n\t" \
        "lui $3, 0xffff\n\t" \
        "ori $3, $3, 0xffff\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "qmtc2.ni $2, $vf19\n\t" \
        "qmtc2.ni $3, $vf20\n\t" \
        "vitof0.xyzw $vf19, $vf19\n\t" \
        "vitof0.xyzw $vf20, $vf20\n\t" \
        "1:\n\t" \
        "beqz %1, 11f\n\t" \
        "addi $13, $13, 1\n\t" \
        "andi $13, $13, 1\n\t" \
        "lq $2, 0x1f0(%3)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %3, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "lw $2, 0x420(%3)\n\t" \
        "lw $3, 0x424(%3)\n\t" \
        "dsll $4, $3, 1\n\t" \
        "add $2, $2, $4\n\t" \
        "lh $4, 0x0($2)\n\t" \
        "addiu $3, $3, 1\n\t" \
        "bgez $4, 10f\n\t" \
        "sh $3, 0x424(%3)\n\t" \
        "addiu $2, $0, -2\n\t" \
        "beq $4, $2, 5f\n\t" \
        "nop\n\t" \
        "daddu $8, $0, $0\n\t" \
        "lhu $2, 0x0(%0)\n\t" \
        "lhu $3, 0x2(%0)\n\t" \
        "lhu $4, 0x4(%0)\n\t" \
        "dsll $2, $2, 5\n\t" \
        "dsll $3, $3, 5\n\t" \
        "dsll $4, $4, 5\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "andi $2, $18, 0x10\n\t" \
        "beqz $2, 3f\n\t" \
        "nop\n\t" \
        "vsub.xyzw $vf7, $vf15, $vf16\n\t" \
        "vsub.xyzw $vf8, $vf17, $vf16\n\t" \
        "vopmula.xyz ACC, $vf7, $vf8\n\t" \
        "vopmsub.xyz $vf9, $vf8, $vf7\n\t" \
        "vftoi4.z $vf9, $vf9\n\t" \
        "qmfc2.ni $6, $vf9\n\t" \
        "pextuw $2, $0, $6\n\t" \
        "sll $2, $2, 0\n\t" \
        "blez $2, 5f\n\t" \
        "nop\n\t" \
        "3:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vnop\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        ".word 0x4b9c29ff # vclipw.xyz $vf5, $vf28\n\t" \
        ".word 0x4b9c31ff # vclipw.xyz $vf6, $vf28\n\t" \
        ".word 0x4b9d29ff # vclipw.xyz $vf5, $vf29\n\t" \
        ".word 0x4b9d31ff # vclipw.xyz $vf6, $vf29\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4a5b29ff # vclipw.z $vf5, $vf27\n\t" \
        ".word 0x4a5b31ff # vclipw.z $vf6, $vf27\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 5f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 5f\n\t" \
        "nop\n\t" \
        "lhu $2, 0x14(%0)\n\t" \
        "lhu $3, 0x16(%0)\n\t" \
        "lhu $4, 0x18(%0)\n\t" \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, %2\n\t" \
        "add $3, $3, %2\n\t" \
        "add $4, $4, %2\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        "lqc2 $vf1, 0x2e0(%3)\n\t" \
        "lqc2 $vf2, 0x2e0(%3)\n\t" \
        "lqc2 $vf3, 0x2e0(%3)\n\t" \
        "lqc2 $vf9, 0x370(%3)\n\t" \
        "lqc2 $vf10, 0x350(%3)\n\t" \
        "vmul.xyz $vf1, $vf1, $vf22\n\t" \
        "vmul.xyz $vf2, $vf2, $vf23\n\t" \
        "vmul.xyz $vf3, $vf3, $vf24\n\t" \
        "vmul.xyzw $vf1, $vf1, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf2, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf3, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "sqc2 $vf1, 0x10($15)\n\t" \
        "sqc2 $vf2, 0x40($15)\n\t" \
        "sqc2 $vf3, 0x70($15)\n\t" \
        "lq $6, 0x360(%3)\n\t" \
        "lw $2, 0x8(%0)\n\t" \
        "lw $3, 0xc(%0)\n\t" \
        "lw $4, 0x10(%0)\n\t" \
        "and $2, $2, $10\n\t" \
        "and $3, $3, $10\n\t" \
        "and $4, $4, $10\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "psllw $2, $2, 16\n\t" \
        "psllw $3, $3, 16\n\t" \
        "psllw $4, $4, 16\n\t" \
        "psraw $2, $2, 16\n\t" \
        "psraw $3, $3, 16\n\t" \
        "psraw $4, $4, 16\n\t" \
        "pcpyld $2, $12, $2\n\t" \
        "pcpyld $3, $12, $3\n\t" \
        "pcpyld $4, $12, $4\n\t" \
        "paddw $2, $2, $6\n\t" \
        "paddw $3, $3, $6\n\t" \
        "paddw $4, $4, $6\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "vitof12.xyz $vf1, $vf1\n\t" \
        "vitof12.xyz $vf2, $vf2\n\t" \
        "vitof12.xyz $vf3, $vf3\n\t" \
        "vmulw.xyz $vf4, $vf1, $vf15w\n\t" \
        "vmulw.xyz $vf5, $vf2, $vf16w\n\t" \
        "vmulw.xyz $vf6, $vf3, $vf17w\n\t" \
        "sqc2 $vf4, 0x0($15)\n\t" \
        "sqc2 $vf5, 0x30($15)\n\t" \
        "sqc2 $vf6, 0x60($15)\n\t" \
        "vftoi4.xyzw $vf15, $vf15\n\t" \
        "vftoi4.xyzw $vf16, $vf16\n\t" \
        "vftoi4.xyzw $vf17, $vf17\n\t" \
        "sqc2 $vf15, 0x20($15)\n\t" \
        "sqc2 $vf16, 0x50($15)\n\t" \
        "sqc2 $vf17, 0x80($15)\n\t" \
        "lhu $2, 0x0(%0)\n\t" \
        "lhu $3, 0x2(%0)\n\t" \
        "lhu $4, 0x4(%0)\n\t" \
        "dsll $2, $2, 5\n\t" \
        "dsll $3, $3, 5\n\t" \
        "dsll $4, $4, 5\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "lw $2, 0x1c($2)\n\t" \
        "lw $3, 0x1c($3)\n\t" \
        "lw $4, 0x1c($4)\n\t" \
        "sw $2, 0x2c($15)\n\t" \
        "sw $3, 0x5c($15)\n\t" \
        "sw $4, 0x8c($15)\n\t" \
        "addi $15, $15, 0x90\n\t" \
        "addi $14, $14, 1\n\t" \
        "5:\n\t" \
        "addi %1, %1, -1\n\t" \
        "addi $2, $14, -8\n\t" \
        "addi %0, %0, 0x1c\n\t" \
        "bgez $2, 6f\n\t" \
        "addi $3, $3, 1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "6:\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %3, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "7:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 7b\n\t" \
        "lbu $6, 0x17($4)\n\t" \
        "srl $6, $6, 4\n\t" \
        "multu $6, $14\n\t" \
        "sb $14, 0x10($4)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "mflo $6\n\t" \
        "addi $6, $6, 1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 8f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "8:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "10:\n\t" \
        "addiu $2, $0, 0x60\n\t" \
        "mult $3, $4, $2\n\t" \
        "lw $2, 0x430(%3)\n\t" \
        "add $3, $3, $2\n\t" \
        "sw $3, 0x434(%3)\n\t" \
        "lhu $2, 0x0(%0)\n\t" \
        "lhu $3, 0x2(%0)\n\t" \
        "lhu $4, 0x4(%0)\n\t" \
        "dsll $2, $2, 5\n\t" \
        "dsll $3, $3, 5\n\t" \
        "dsll $4, $4, 5\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vnop\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        ".word 0x4b9c29ff # vclipw.xyz $vf5, $vf28\n\t" \
        ".word 0x4b9c31ff # vclipw.xyz $vf6, $vf28\n\t" \
        ".word 0x4b9d29ff # vclipw.xyz $vf5, $vf29\n\t" \
        ".word 0x4b9d31ff # vclipw.xyz $vf6, $vf29\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4a5b29ff # vclipw.z $vf5, $vf27\n\t" \
        ".word 0x4a5b31ff # vclipw.z $vf6, $vf27\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 5b\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 5b\n\t" \
        "nop\n\t" \
        "lhu $2, 0x14(%0)\n\t" \
        "lhu $3, 0x16(%0)\n\t" \
        "lhu $4, 0x18(%0)\n\t" \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, %2\n\t" \
        "add $3, $3, %2\n\t" \
        "add $4, $4, %2\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        "lqc2 $vf1, 0x2e0(%3)\n\t" \
        "lqc2 $vf2, 0x2e0(%3)\n\t" \
        "lqc2 $vf3, 0x2e0(%3)\n\t" \
        "lqc2 $vf10, 0x350(%3)\n\t" \
        "lw $2, 0x434(%3)\n\t" \
        "lhu $3, 0x5e($2)\n\t" \
        "qmtc2.ni $3, $vf9\n\t" \
        "vitof12.xyzw $vf9, $vf9\n\t" \
        "vmr32.xyzw $vf9, $vf9\n\t" \
        "vmove.w $vf10, $vf9\n\t" \
        "lqc2 $vf9, 0x370(%3)\n\t" \
        "vmul.xyz $vf1, $vf1, $vf22\n\t" \
        "vmul.xyz $vf2, $vf2, $vf23\n\t" \
        "vmul.xyz $vf3, $vf3, $vf24\n\t" \
        "vmul.xyzw $vf1, $vf1, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf2, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf3, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "sqc2 $vf1, 0x10($15)\n\t" \
        "sqc2 $vf2, 0x40($15)\n\t" \
        "sqc2 $vf3, 0x70($15)\n\t" \
        "lq $6, 0x360(%3)\n\t" \
        "lw $2, 0x8(%0)\n\t" \
        "lw $3, 0xc(%0)\n\t" \
        "lw $4, 0x10(%0)\n\t" \
        "and $2, $2, $10\n\t" \
        "and $3, $3, $10\n\t" \
        "and $4, $4, $10\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "psllw $2, $2, 16\n\t" \
        "psllw $3, $3, 16\n\t" \
        "psllw $4, $4, 16\n\t" \
        "psraw $2, $2, 16\n\t" \
        "psraw $3, $3, 16\n\t" \
        "psraw $4, $4, 16\n\t" \
        "pcpyld $2, $12, $2\n\t" \
        "pcpyld $3, $12, $3\n\t" \
        "pcpyld $4, $12, $4\n\t" \
        "paddw $2, $2, $6\n\t" \
        "paddw $3, $3, $6\n\t" \
        "paddw $4, $4, $6\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "vitof12.xyz $vf1, $vf1\n\t" \
        "vitof12.xyz $vf2, $vf2\n\t" \
        "vitof12.xyz $vf3, $vf3\n\t" \
        "vmulw.xyz $vf4, $vf1, $vf15w\n\t" \
        "vmulw.xyz $vf5, $vf2, $vf16w\n\t" \
        "vmulw.xyz $vf6, $vf3, $vf17w\n\t" \
        "sqc2 $vf4, 0x0($15)\n\t" \
        "sqc2 $vf5, 0x30($15)\n\t" \
        "sqc2 $vf6, 0x60($15)\n\t" \
        "vftoi4.xyzw $vf15, $vf15\n\t" \
        "vftoi4.xyzw $vf16, $vf16\n\t" \
        "vftoi4.xyzw $vf17, $vf17\n\t" \
        "sqc2 $vf15, 0x20($15)\n\t" \
        "sqc2 $vf16, 0x50($15)\n\t" \
        "sqc2 $vf17, 0x80($15)\n\t" \
        "lhu $2, 0x0(%0)\n\t" \
        "lhu $3, 0x2(%0)\n\t" \
        "lhu $4, 0x4(%0)\n\t" \
        "dsll $2, $2, 5\n\t" \
        "dsll $3, $3, 5\n\t" \
        "dsll $4, $4, 5\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "lw $2, 0x1c($2)\n\t" \
        "lw $3, 0x1c($3)\n\t" \
        "lw $4, 0x1c($4)\n\t" \
        "sw $2, 0x2c($15)\n\t" \
        "sw $3, 0x5c($15)\n\t" \
        "sw $4, 0x8c($15)\n\t" \
        "addi $15, $15, 0x90\n\t" \
        tail_branch \
        "nop\n\t" \
        "11:\n\t" \
        "lq $18, 0x3d0(%3)\n\t" \
        "lq $17, 0x3e0(%3)\n\t" \
        "lq $16, 0x3f0(%3)\n\t" \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count) \
        : "r"(nrm_buf), "r"(spr) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", \
          "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: 09335 variant of P1_MD_DRAW_TRIS_DISSOLVE (16-byte vertex stride, masked XYZ output without
 * fog-in-Z copy). Evidence: COP2 macro-mode instructions; MMI/128-bit instructions; vnop padding for VU0
 * pipeline hazards; .set noreorder with hand-filled delay slots; trapping add/addi. */
#define P1_MD_DRAW_TRIS_DISSOLVE_VTX16(prim, count, vtx_buf, nrm_buf, spr) \
    { \
    P1_MD_SAVE_REGS(vtx_buf, spr); \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        "lbu $2, 0x1f7(%3)\n\t" \
        "srl $2, $2, 4\n\t" \
        "addiu $2, $2, 2\n\t" \
        "sh $2, 0x2c2(%3)\n\t" \
        "sll $2, $2, 4\n\t" \
        "sh $2, 0x2c0(%3)\n\t" \
        "daddu $13, $0, $0\n\t" \
        "lui $2, 0x100\n\t" \
        "lui $3, 0xffff\n\t" \
        "ori $3, $3, 0xffff\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "qmtc2.ni $2, $vf19\n\t" \
        "qmtc2.ni $3, $vf20\n\t" \
        "vitof0.xyzw $vf19, $vf19\n\t" \
        "vitof0.xyzw $vf20, $vf20\n\t" \
        "1:\n\t" \
        "beqz %1, 11f\n\t" \
        "addi $13, $13, 1\n\t" \
        "andi $13, $13, 1\n\t" \
        "lq $2, 0x1f0(%3)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %3, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "lw $2, 0x420(%3)\n\t" \
        "lw $3, 0x424(%3)\n\t" \
        "dsll $4, $3, 1\n\t" \
        "add $2, $2, $4\n\t" \
        "lh $4, 0x0($2)\n\t" \
        "addiu $3, $3, 1\n\t" \
        "bgez $4, 10f\n\t" \
        "sh $3, 0x424(%3)\n\t" \
        "addiu $2, $0, -2\n\t" \
        "beq $4, $2, 5f\n\t" \
        "nop\n\t" \
        "daddu $8, $0, $0\n\t" \
        "lhu $2, 0x0(%0)\n\t" \
        "lhu $3, 0x2(%0)\n\t" \
        "lhu $4, 0x4(%0)\n\t" \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "andi $2, $18, 0x10\n\t" \
        "beqz $2, 3f\n\t" \
        "nop\n\t" \
        "vsub.xyzw $vf7, $vf15, $vf16\n\t" \
        "vsub.xyzw $vf8, $vf17, $vf16\n\t" \
        "vopmula.xyz ACC, $vf7, $vf8\n\t" \
        "vopmsub.xyz $vf9, $vf8, $vf7\n\t" \
        "vftoi4.z $vf9, $vf9\n\t" \
        "qmfc2.ni $6, $vf9\n\t" \
        "pextuw $2, $0, $6\n\t" \
        "sll $2, $2, 0\n\t" \
        "blez $2, 5f\n\t" \
        "nop\n\t" \
        "3:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vnop\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        ".word 0x4b9c29ff # vclipw.xyz $vf5, $vf28\n\t" \
        ".word 0x4b9c31ff # vclipw.xyz $vf6, $vf28\n\t" \
        ".word 0x4b9d29ff # vclipw.xyz $vf5, $vf29\n\t" \
        ".word 0x4b9d31ff # vclipw.xyz $vf6, $vf29\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4a5b29ff # vclipw.z $vf5, $vf27\n\t" \
        ".word 0x4a5b31ff # vclipw.z $vf6, $vf27\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 5f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 5f\n\t" \
        "nop\n\t" \
        "lhu $2, 0x14(%0)\n\t" \
        "lhu $3, 0x16(%0)\n\t" \
        "lhu $4, 0x18(%0)\n\t" \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, %2\n\t" \
        "add $3, $3, %2\n\t" \
        "add $4, $4, %2\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        "lqc2 $vf1, 0x2e0(%3)\n\t" \
        "lqc2 $vf2, 0x2e0(%3)\n\t" \
        "lqc2 $vf3, 0x2e0(%3)\n\t" \
        "lqc2 $vf9, 0x370(%3)\n\t" \
        "lqc2 $vf10, 0x350(%3)\n\t" \
        "vmul.xyz $vf1, $vf1, $vf22\n\t" \
        "vmul.xyz $vf2, $vf2, $vf23\n\t" \
        "vmul.xyz $vf3, $vf3, $vf24\n\t" \
        "vmul.xyzw $vf1, $vf1, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf2, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf3, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "sqc2 $vf1, 0x10($15)\n\t" \
        "sqc2 $vf2, 0x40($15)\n\t" \
        "sqc2 $vf3, 0x70($15)\n\t" \
        "lq $6, 0x360(%3)\n\t" \
        "lw $2, 0x8(%0)\n\t" \
        "lw $3, 0xc(%0)\n\t" \
        "lw $4, 0x10(%0)\n\t" \
        "and $2, $2, $10\n\t" \
        "and $3, $3, $10\n\t" \
        "and $4, $4, $10\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "psllw $2, $2, 16\n\t" \
        "psllw $3, $3, 16\n\t" \
        "psllw $4, $4, 16\n\t" \
        "psraw $2, $2, 16\n\t" \
        "psraw $3, $3, 16\n\t" \
        "psraw $4, $4, 16\n\t" \
        "pcpyld $2, $12, $2\n\t" \
        "pcpyld $3, $12, $3\n\t" \
        "pcpyld $4, $12, $4\n\t" \
        "paddw $2, $2, $6\n\t" \
        "paddw $3, $3, $6\n\t" \
        "paddw $4, $4, $6\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "vitof12.xyz $vf1, $vf1\n\t" \
        "vitof12.xyz $vf2, $vf2\n\t" \
        "vitof12.xyz $vf3, $vf3\n\t" \
        "vmulw.xyz $vf4, $vf1, $vf15w\n\t" \
        "vmulw.xyz $vf5, $vf2, $vf16w\n\t" \
        "vmulw.xyz $vf6, $vf3, $vf17w\n\t" \
        "sqc2 $vf4, 0x0($15)\n\t" \
        "sqc2 $vf5, 0x30($15)\n\t" \
        "sqc2 $vf6, 0x60($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "sq $2, 0x20($15)\n\t" \
        "sq $3, 0x50($15)\n\t" \
        "sq $4, 0x80($15)\n\t" \
        "addi $15, $15, 0x90\n\t" \
        "addi $14, $14, 1\n\t" \
        "5:\n\t" \
        "addi %1, %1, -1\n\t" \
        "addi $2, $14, -8\n\t" \
        "addi %0, %0, 0x1c\n\t" \
        "bgez $2, 6f\n\t" \
        "addi $3, $3, 1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "6:\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %3, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "7:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 7b\n\t" \
        "lbu $6, 0x17($4)\n\t" \
        "srl $6, $6, 4\n\t" \
        "multu $6, $14\n\t" \
        "sb $14, 0x10($4)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "mflo $6\n\t" \
        "addi $6, $6, 1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 8f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "8:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "10:\n\t" \
        "addiu $2, $0, 0x60\n\t" \
        "mult $3, $4, $2\n\t" \
        "lw $2, 0x430(%3)\n\t" \
        "add $3, $3, $2\n\t" \
        "sw $3, 0x434(%3)\n\t" \
        "lhu $2, 0x0(%0)\n\t" \
        "lhu $3, 0x2(%0)\n\t" \
        "lhu $4, 0x4(%0)\n\t" \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vnop\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        ".word 0x4b9c29ff # vclipw.xyz $vf5, $vf28\n\t" \
        ".word 0x4b9c31ff # vclipw.xyz $vf6, $vf28\n\t" \
        ".word 0x4b9d29ff # vclipw.xyz $vf5, $vf29\n\t" \
        ".word 0x4b9d31ff # vclipw.xyz $vf6, $vf29\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4a5b29ff # vclipw.z $vf5, $vf27\n\t" \
        ".word 0x4a5b31ff # vclipw.z $vf6, $vf27\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 5b\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 5b\n\t" \
        "nop\n\t" \
        "lhu $2, 0x14(%0)\n\t" \
        "lhu $3, 0x16(%0)\n\t" \
        "lhu $4, 0x18(%0)\n\t" \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, %2\n\t" \
        "add $3, $3, %2\n\t" \
        "add $4, $4, %2\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        "lqc2 $vf1, 0x2e0(%3)\n\t" \
        "lqc2 $vf2, 0x2e0(%3)\n\t" \
        "lqc2 $vf3, 0x2e0(%3)\n\t" \
        "lqc2 $vf10, 0x350(%3)\n\t" \
        "lw $2, 0x434(%3)\n\t" \
        "lhu $3, 0x5e($2)\n\t" \
        "qmtc2.ni $3, $vf9\n\t" \
        "vitof12.xyzw $vf9, $vf9\n\t" \
        "vmr32.xyzw $vf9, $vf9\n\t" \
        "vmove.w $vf10, $vf9\n\t" \
        "lqc2 $vf9, 0x370(%3)\n\t" \
        "vmul.xyz $vf1, $vf1, $vf22\n\t" \
        "vmul.xyz $vf2, $vf2, $vf23\n\t" \
        "vmul.xyz $vf3, $vf3, $vf24\n\t" \
        "vmul.xyzw $vf1, $vf1, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf2, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf3, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "sqc2 $vf1, 0x10($15)\n\t" \
        "sqc2 $vf2, 0x40($15)\n\t" \
        "sqc2 $vf3, 0x70($15)\n\t" \
        "lq $6, 0x360(%3)\n\t" \
        "lw $2, 0x8(%0)\n\t" \
        "lw $3, 0xc(%0)\n\t" \
        "lw $4, 0x10(%0)\n\t" \
        "and $2, $2, $10\n\t" \
        "and $3, $3, $10\n\t" \
        "and $4, $4, $10\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "psllw $2, $2, 16\n\t" \
        "psllw $3, $3, 16\n\t" \
        "psllw $4, $4, 16\n\t" \
        "psraw $2, $2, 16\n\t" \
        "psraw $3, $3, 16\n\t" \
        "psraw $4, $4, 16\n\t" \
        "pcpyld $2, $12, $2\n\t" \
        "pcpyld $3, $12, $3\n\t" \
        "pcpyld $4, $12, $4\n\t" \
        "paddw $2, $2, $6\n\t" \
        "paddw $3, $3, $6\n\t" \
        "paddw $4, $4, $6\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "vitof12.xyz $vf1, $vf1\n\t" \
        "vitof12.xyz $vf2, $vf2\n\t" \
        "vitof12.xyz $vf3, $vf3\n\t" \
        "vmulw.xyz $vf4, $vf1, $vf15w\n\t" \
        "vmulw.xyz $vf5, $vf2, $vf16w\n\t" \
        "vmulw.xyz $vf6, $vf3, $vf17w\n\t" \
        "sqc2 $vf4, 0x0($15)\n\t" \
        "sqc2 $vf5, 0x30($15)\n\t" \
        "sqc2 $vf6, 0x60($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "sq $2, 0x20($15)\n\t" \
        "sq $3, 0x50($15)\n\t" \
        "sq $4, 0x80($15)\n\t" \
        "addi $15, $15, 0x90\n\t" \
        "addi $14, $14, 1\n\t" \
        "b 5b\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "11:\n\t" \
        "lq $18, 0x3d0(%3)\n\t" \
        "lq $17, 0x3e0(%3)\n\t" \
        "lq $16, 0x3f0(%3)\n\t" \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count) \
        : "r"(nrm_buf), "r"(spr) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", \
          "$16", "$17", "$18", "memory"); \
    }
#else
#include "vu0_overlay.h"
#include "../../../src/game/op/op_md_c.h"

enum {
    P1_MD_LIT = 0x1,        /* light colours per normal */
    P1_MD_PRIM_COLOR = 0x2, /* colour of the group, else 0x80 */
    P1_MD_FADE = 0x4,       /* table[vertex].x scales the colour */
    P1_MD_ENV = 0x8,        /* table[normal] = texture coordinates of the reflection map */
    P1_MD_FOG = 0x10,       /* the vertices are 0x20 bytes, with the fog value in the last word */
};

/* The pieces of a model that breaks */
typedef struct {
    const s16 *index; /* per face: the piece, -1 = not broken, -2 = not drawn */
    s32 *face;        /* number of the next face */
    const u8 *pieces; /* 0x60 bytes each, the last halfword is the alpha, 4.12 */
} P1MdPieces;

/* The packet of one face behind out, unless it is not visible. Returns the end of the packet, or 0. */
static inline u8 *p1MdWriteFace(u8 *out, const u8 *record, const ModelRenderScratch *scratch, const u8 *vertices, int shift,
                                const Vu0Vec *lights, const Vu0Vec *table, const u8 *piece, int form)
{
    Vu0Vec p[3];
    OpMdFace face;
    int k;

    opMdReadFace(record, MD_FLAT, &face);
    for (k = 0; k < 3; k++) {
        p[k] = vu0m_load(vertices + (face.v[k] << shift));
    }
    if ((piece == 0 && opMdBackFace(scratch, MD_CLOCKWISE, p)) || opMdOutside(p, 3, &vu0_regs.vf[27])) {
        return 0;
    }
    for (k = 0; k < 3; k++, out += 0x30) {
        Vu0Vec color = form & P1_MD_PRIM_COLOR ? vu0m_load(&scratch->adTag) : opMdBytes(0x80808080U);
        Vu0Vec scale = vu0m_load(&scratch->state.shading.color);
        Vu0Vec uv = opMdFaceUv(scratch, 0, &face, k, 1), xyz = vu0m_ftoiv(p[k], 4, 3);

        if (form & P1_MD_LIT) {
            color = vu0m_mulv(color, vu0m_load(&lights[face.n[k]]), 3);
        }
        if (piece != 0) {
            u16 alpha;

            __builtin_memcpy(&alpha, piece + 0x5E, sizeof(alpha));
            scale.f[3] = alpha / 4096.0f;
        }
        color = vu0m_addv(vu0m_mulv(color, scale, 4), vu0m_load(&scratch->state.shading.specular), 4);
        if (form & P1_MD_FADE) {
            color = vu0m_scalev(color, vu0m_load(&table[face.v[k]]).f[0], 4);
        }
        color = vu0m_clampv(color, 0.0f, 255.0f, 4);
        if (!(form & P1_MD_FADE) && color.f[3] < 1.0f) {
            color.f[3] = 1.0f;
        }
        xyz.i[3] = 0;
        if (form & P1_MD_ENV) {
            uv = vu0m_load(&table[face.n[k]]);
            uv.i[0] += scratch->state.shading.uvScroll[0];
            uv.i[1] += scratch->state.shading.uvScroll[1];
            uv.i[2] = 0x1000 + scratch->state.shading.uvScroll[2];
            uv.i[3] = 0;
            uv = vu0m_itofv(uv, 12, 3);
            xyz.i[2] += 0x4000;
        }
        if (form & P1_MD_FOG) {
            __builtin_memcpy(&xyz.i[3], vertices + (face.v[k] << shift) + 0x1C, sizeof(s32));
        }
        vu0m_store(out, vu0m_scalev(uv, p[k].f[3], 3));
        vu0m_store(out + 0x10, vu0m_ftoiv(color, 0, 4));
        vu0m_store(out + 0x20, xyz);
    }
    return out;
}

/* Draws the faces of one group, up to eight per packet. The two packet buffers are at 0x800 and 0x1000 of the scratchpad
 * block. Returns the record behind the last face. */
static inline const void *p1MdDrawTriangles(const void *records, s32 count, const void *vertices, int shift, const void *lights,
                                            void *spr, const void *table, const P1MdPieces *pieces, int form)
{
    ModelRenderScratch *scratch = spr;
    const u8 *record = records;
    int buffer = 0;

    while (count > 0) {
        u8 *packet, *out;
        int faces = 0;

        buffer ^= 1;
        packet = (u8 *)spr + 0x800 + buffer * 0x800;
        vu0m_copy(packet + 0x10, &scratch->primitiveTag);
        out = packet + 0x20;
        do {
            const u8 *piece = 0;
            u8 *end = 0;
            int index = -1;

            if (pieces != 0) {
                index = pieces->index[*pieces->face];
                *pieces->face = (*pieces->face & ~0xFFFF) | ((*pieces->face + 1) & 0xFFFF);
                if (index >= 0) {
                    piece = pieces->pieces + index * 0x60;
                }
            }
            if (index != -2) {
                end = p1MdWriteFace(out, record, scratch, vertices, shift, lights, table, piece, form);
            }
            if (end != 0) {
                out = end;
                faces++;
            }
            record += sizeof(OmdFlatTriangle);
            count--;
        } while (faces < 8 && count > 0);
        if (form & P1_MD_ENV) {
            scratch->triangles += faces;
        }
        if (faces != 0) {
            u32 control = opMdWaitDma(DMA_GIF_CHANNEL);
            u32 tag = 0x70000000 | ((packet[0x17] >> 4) * faces + 1);

            packet[0x10] = faces;
            vu0m_zero(packet, 16);
            __builtin_memcpy(packet, &tag, sizeof(tag));
            opMdStartGif(packet, control);
        }
    }
    return record;
}

/* 1 up to the limit, then it goes down to 0 */
static inline float p1MdWeight(float v, float limit, float slope)
{
    float weight = v <= limit ? 1.0f : 1.0f + (limit - v) * slope;

    return weight <= 0.0f ? 0.0f : weight;
}

/* The transform without a second matrix. weights[i].x = the product of the weights of the height y and the distance z in the
 * space of localMatrix; *last = the last vertex that is on one of the slopes. fog: the curve, for vertices of 0x20 bytes. */
static inline void p1MdTransformFaded(const P1MdOmd *omd, OpMdDrawReq *req, void *vertices, Vu0Vec *weights, u16 *last,
                                      float maxY, float maxZ, float slopeY, float slopeZ, const Vu0Vec *fog)
{
    Vu0Vec matrix[4], local[4];
    u8 *out = vertices;
    int i;

    vu0m_load4(matrix, req->matrix);
    vu0m_load4(local, req->localMatrix);
    *last = 0;
    req->secondMatrix = req->matrix;
    for (i = 0; i < (u16)omd->vtx_cnt; i++, out += fog != 0 ? 0x20 : 0x10) {
        Vu0Vec v = opMdPoint(req->geometry.points, i, 0);
        Vu0Vec p = vu0m_xform(local, v.f[0], v.f[1], v.f[2], v.f[3]);
        float y = p1MdWeight(p.f[1], maxY, slopeY), z = p1MdWeight(p.f[2], maxZ, slopeZ);

        if ((p.f[1] > maxY && y > 0.0f) || (p.f[2] > maxZ && z > 0.0f)) {
            *last = i;
        }
        weights[i].f[0] = z * y;
        p = vu0m_xform(matrix, v.f[0], v.f[1], v.f[2], v.f[3]);
        if (!(p.f[3] > 0.0f)) {
            vu0m_unit_w(out);
            continue;
        }
        if (fog != 0) {
            s32 value = vu0m_ftoi(opMdLimit(p.f[3] * fog->f[0] + fog->f[3], fog->f[3], fog->f[1]) * 16.0f);

            __builtin_memcpy(out + 0x1C, &value, sizeof(value));
        }
        vu0m_store(out, ovl_perspective(p));
    }
}

#define P1_MD_STORE_COLOR(color, spr) (OP_MD_UNPACK_COLOR(color), OP_MD_STORE_COLOR(spr))
#define dmaWaitGif() OP_MD_WAIT_GIF_DMA()
#define P1_MD_INIT_FOG_SPECULAR(spec_ptr, alpha, fog_val, spr) OP_MD_INIT_FOG_SPECULAR(spec_ptr, alpha, fog_val, spr)
#define P1_MD_LOAD_CLIP_BOUNDS(clip_tab) OP_MD_LOAD_CLIP_BOUNDS(clip_tab)
#define P1_MD_UNPACK_PRIM_COLOR(prim, spr) OP_MD_UNPACK_PRIM_COLOR(prim, spr)
#define P1_MD_UV_SCROLL_AND_KICK_STATE(spr, uv_tab, uv_u, uv_v) \
    OP_MD_ENV_UV_SCROLL_AND_KICK(spr, (const u32 *)(uv_tab), uv_u, uv_v)
#define P1_MD_UNPACK_AMBIENT_COLOR(amb_ptr, spr) OP_MD_UNPACK_SPECULAR(amb_ptr, spr)
#define P1_MD_TRANSFORM_VERTS_NOFOG(omd, req, spr) OP_MD_TRANSFORM_VERTS_DUAL((const OmdH *)(omd), req, spr)
#define P1_MD_COPY_QW(dst, src) vu0m_copy(dst, src)
#define P1_MD_ZERO_QW(off, base) MMI_SQ_ZERO(off, base)
#define P1_MD_KICK_STATE(spr) OP_MD_KICK_STATE(spr)

#define P1_MD_RUN(prim, count, vtx, shift, nrm, spr, pieces, form) \
    ((prim) = (void *)(uptr)p1MdDrawTriangles(prim, count, vtx, shift, nrm, spr, (const Vu0Vec *)(spr)->uv_buf, pieces, form), \
     (count) = 0)
#define P1_MD_DRAW_TRIS_REFLECTION_FOG(prim, count, vtx_buf, nrm_buf, spr, vtx_shift) \
    P1_MD_RUN(prim, count, vtx_buf, (vtx_shift)[0] - '0', nrm_buf, spr, 0, P1_MD_LIT | P1_MD_ENV)
#define P1_MD_DRAW_TRIS_REFLECTION(prim, count, vtx_buf, nrm_buf, spr, vtx_shift) \
    ((void)(nrm_buf), P1_MD_RUN(prim, count, vtx_buf, (vtx_shift)[0] - '0', 0, spr, 0, P1_MD_ENV))
#define P1_MD_DRAW_TRIS_WEIGHT_FADE_VTX16(prim, count, vtx_buf, nrm_buf, spr) \
    P1_MD_RUN(prim, count, vtx_buf, 4, nrm_buf, spr, 0, P1_MD_LIT | P1_MD_FADE)
#define P1_MD_DRAW_TRIS_WEIGHT_FADE(prim, count, vtx_buf, nrm_buf, spr) \
    P1_MD_RUN(prim, count, vtx_buf, 5, nrm_buf, spr, 0, P1_MD_LIT | P1_MD_FADE | P1_MD_PRIM_COLOR | P1_MD_FOG)
#define P1_MD_DRAW_BREAKING(prim, count, vtx, shift, nrm, spr, form) \
    do { \
        P1MdPieces _pieces; \
        _pieces.index = (const s16 *)(uptr)(spr)->pieceIndex; \
        _pieces.face = &(spr)->face; \
        _pieces.pieces = (u8 *)(spr)->pieces; \
        P1_MD_RUN(prim, count, vtx, shift, nrm, spr, &_pieces, form); \
    } while (0)
#define P1_MD_DRAW_TRIS_DISSOLVE_VTX16(prim, count, vtx_buf, nrm_buf, spr) \
    P1_MD_DRAW_BREAKING(prim, count, vtx_buf, 4, nrm_buf, spr, P1_MD_LIT | P1_MD_PRIM_COLOR)
#define P1_MD_DRAW_TRIS_DISSOLVE(prim, count, vtx_buf, nrm_buf, spr, tail_branch) \
    P1_MD_DRAW_BREAKING(prim, count, vtx_buf, 5, nrm_buf, spr, P1_MD_LIT | P1_MD_PRIM_COLOR | P1_MD_FOG)

#define P1_MD_TRANSFORM_FADED(omd, req, spr, fog) \
    p1MdTransformFaded(omd, (OpMdDrawReq *)(req), (spr)->vtx_buf, (Vu0Vec *)(spr)->uv_buf, &(spr)->lastFading, \
                       (spr)->fadeMaxY, (spr)->fadeMaxZ, (spr)->fadeSlopeY, (spr)->fadeSlopeZ, fog)
#define P1_MD_TRANSFORM_VERTS_5E50(omd, req, spr) P1_MD_TRANSFORM_FADED(omd, req, spr, 0)
#define P1_MD_TRANSFORM_VERTS_5F98(omd, req, spr) \
    do { \
        extern u8 g_OpFogParam[]; \
        P1_MD_TRANSFORM_FADED(omd, req, spr, (const Vu0Vec *)g_OpFogParam + 1); \
    } while (0)
#endif

#endif
