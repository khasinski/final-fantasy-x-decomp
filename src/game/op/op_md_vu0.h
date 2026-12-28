#ifndef FFX_OP_MD_VU0_H
#define FFX_OP_MD_VU0_H

/* Model renderer blocks of op_2B6B50.c. The asm needs the EE layout of ModelRenderScratch; op_md_c.h has the same
 * macros in C, working on its members. */
#include "vu0.h"
#include "op_md_scratch.h"
#include "ffx/model_draw.h"

#if !VU0_ASM
#include "op_md_c.h"
#else

/* Draw loops exhaust the ee-gcc operand budget. Keep their remaining
 * scratch displacements in one table checked against the C layout. */
#define OP_MD_STRING_INNER(x) #x
#define OP_MD_STRING(x) OP_MD_STRING_INNER(x)
#define OP_MD_SPR(field) OP_MD_STRING(OP_MD_OFFSET_##field)
#define OP_MD_OFFSET_chainTag 0x100
#define OP_MD_OFFSET_tex0 0x120
#define OP_MD_OFFSET_blend 0x130
#define OP_MD_OFFSET_clamp 0x160 /* ModelFullDraw */
#define OP_MD_OFFSET_orderingTable 0x180
#define OP_MD_OFFSET_triangles 0x1E0
#define OP_MD_OFFSET_quads 0x1E4
#define OP_MD_OFFSET_primitiveTag 0x1F0
#define OP_MD_OFFSET_modelMatrix 0x240
#define OP_MD_OFFSET_clipTag 0x280
#define OP_MD_OFFSET_activeTag 0x290
#define OP_MD_OFFSET_packetBytes 0x2C0
#define OP_MD_OFFSET_packetQwords 0x2C2
#define OP_MD_OFFSET_dmaStart 0x2D0
#define OP_MD_OFFSET_primitiveStart 0x2D4
#define OP_MD_OFFSET_bucket 0x2D8
#define OP_MD_OFFSET_adTag 0x2E0
#define OP_MD_OFFSET_primColor 0x2E0 /* op_md_chara_path3 has no adTag and keeps the colour of the group there */
#define OP_MD_OFFSET_flags 0x300
#define OP_MD_OFFSET_packet 0x334
#define OP_MD_OFFSET_shadingColor 0x350
#define OP_MD_OFFSET_vertices 0x394
#define OP_MD_OFFSET_clip 0x398
#define OP_MD_OFFSET_savedS2 0x3D0

typedef char ModelDrawOffsetCheck[
    (offsetof(ModelDrawScratch, dma) == OP_MD_OFFSET_chainTag &&
     offsetof(ModelDrawScratch, tex0) == OP_MD_OFFSET_tex0 &&
     offsetof(ModelDrawScratch, blend) == OP_MD_OFFSET_blend &&
     offsetof(ModelFullDraw, clamp) == OP_MD_OFFSET_clamp &&
     offsetof(ModelRenderScratch, modelMatrix) == OP_MD_OFFSET_modelMatrix &&
     offsetof(ModelRenderScratch, clipTag) == OP_MD_OFFSET_clipTag &&
     offsetof(ModelRenderScratch, adTag) == OP_MD_OFFSET_adTag &&
     offsetof(ModelRenderScratch, orderingTable) == OP_MD_OFFSET_orderingTable &&
     offsetof(ModelRenderScratch, triangles) == OP_MD_OFFSET_triangles &&
     offsetof(ModelRenderScratch, quads) == OP_MD_OFFSET_quads &&
     offsetof(ModelRenderScratch, primitiveTag) == OP_MD_OFFSET_primitiveTag &&
     offsetof(ModelRenderScratch, activeTag) == OP_MD_OFFSET_activeTag &&
     offsetof(ModelRenderScratch, packetBytes) == OP_MD_OFFSET_packetBytes &&
     offsetof(ModelRenderScratch, packetQwords) == OP_MD_OFFSET_packetQwords &&
     offsetof(ModelRenderScratch, dmaStart) == OP_MD_OFFSET_dmaStart &&
     offsetof(ModelRenderScratch, primitiveStart) == OP_MD_OFFSET_primitiveStart &&
     offsetof(ModelRenderScratch, bucket) == OP_MD_OFFSET_bucket &&
     offsetof(ModelRenderScratch, state.request.flags) == OP_MD_OFFSET_flags &&
     offsetof(ModelRenderScratch, state.request.packet) == OP_MD_OFFSET_packet &&
     offsetof(ModelRenderScratch, state.shading.color) == OP_MD_OFFSET_shadingColor &&
     offsetof(ModelRenderScratch, savedS2) == OP_MD_OFFSET_savedS2 &&
     offsetof(ModelRenderScratch, vertices) == OP_MD_OFFSET_vertices &&
     offsetof(ModelRenderScratch, clip) == OP_MD_OFFSET_clip) ? 1 : -1];

/* The upper nibble of GIFtag byte 7 is NREG. Some paths include two
 * extra quadwords in the packet stride. */
#define OP_MD_PACKET_SIZE_FROM_ASM(base, extra) \
    "lbu $2, " OP_MD_SPR(primitiveTag) "+7(" #base ")\n\t" \
    "srl $2, $2, 4\n\t" \
    extra \
    "sh $2, " OP_MD_SPR(packetQwords) "(" #base ")\n\t" \
    "sll $2, $2, 4\n\t" \
    "sh $2, " OP_MD_SPR(packetBytes) "(" #base ")\n\t"
#define OP_MD_PACKET_SIZE_ASM(extra) OP_MD_PACKET_SIZE_FROM_ASM(%2, extra)
/* The same for a block that has the results as operands: qwords and bytes are the texts of the two addresses. */
#define OP_MD_PACKET_SIZE_TO_ASM(base, qwords, bytes, extra) \
    "lbu $2, " OP_MD_SPR(primitiveTag) "+7(" #base ")\n\t" \
    "srl $2, $2, 4\n\t" \
    extra \
    "sh $2, " qwords "\n\t" \
    "sll $2, $2, 4\n\t" \
    "sh $2, " bytes "\n\t"

/* Primitive operands share %0. Verify the immediate strides and load
 * locations here since the draw loops have no free operand slots. */
#define OP_MD_SIZE_OmdG3 0x14
#define OP_MD_SIZE_OmdGT3 0x20
#define OP_MD_SIZE_OmdG4 0x18
#define OP_MD_SIZE_OmdGT4 0x28
#define OP_MD_SIZE_OmdG3L 0x1C
#define OP_MD_SIZE_OmdGT3L 0x28
#define OP_MD_SIZE_OmdG4L 0x20
#define OP_MD_SIZE_OmdGT4L 0x30
#define OP_MD_SIZE_OmdFlatTriangle 0x1C
#define OP_MD_SIZE_OmdTriangle20 0x20
#define OP_MD_NEXT_FACE(type) "addi %0, %0, " OP_MD_STRING(OP_MD_SIZE_##type) "\n\t"

typedef char OmdDrawRecordCheck[
    (sizeof(OmdG3) == OP_MD_SIZE_OmdG3 &&
     sizeof(OmdGT3) == OP_MD_SIZE_OmdGT3 &&
     sizeof(OmdG4) == OP_MD_SIZE_OmdG4 &&
     sizeof(OmdGT4) == OP_MD_SIZE_OmdGT4 &&
     sizeof(OmdG3L) == OP_MD_SIZE_OmdG3L &&
     sizeof(OmdGT3L) == OP_MD_SIZE_OmdGT3L &&
     sizeof(OmdG4L) == OP_MD_SIZE_OmdG4L &&
     sizeof(OmdGT4L) == OP_MD_SIZE_OmdGT4L &&
     sizeof(OmdFlatTriangle) == OP_MD_SIZE_OmdFlatTriangle &&
     sizeof(OmdTriangle20) == OP_MD_SIZE_OmdTriangle20 &&
     offsetof(OmdFlatTriangle, v) == 0x0 && sizeof(((OmdFlatTriangle *)0)->v[0]) == 2 &&
     offsetof(OmdG3, v) == 0xC && sizeof(((OmdG3 *)0)->v[0]) == 2 &&
     offsetof(OmdGT3, v) == 0xC && sizeof(((OmdGT3 *)0)->v[0]) == 2 &&
     offsetof(OmdG4, v) == 0x10 && sizeof(((OmdG4 *)0)->v[0]) == 2 &&
     offsetof(OmdGT4, v) == 0x10 && sizeof(((OmdGT4 *)0)->v[0]) == 2 &&
     offsetof(OmdG3L, n) == 0x14 && sizeof(((OmdG3L *)0)->n[0]) == 2 &&
     offsetof(OmdFlatTriangle, n) == 0x14 && sizeof(((OmdFlatTriangle *)0)->n[0]) == 2 &&
     offsetof(OmdGT3L, vi) == offsetof(OmdGT3, v) &&
     offsetof(OmdGT3L, uv) == offsetof(OmdGT3, st) &&
     offsetof(OmdGT3L, ni) == 0x20 && sizeof(((OmdGT3L *)0)->ni[0]) == 2 &&
     offsetof(OmdG4L, n) == 0x18 && sizeof(((OmdG4L *)0)->n[0]) == 2 &&
     offsetof(OmdGT4L, vertex) == offsetof(OmdGT4, v) &&
     offsetof(OmdGT4L, uv) == offsetof(OmdGT4, uv) &&
     offsetof(OmdGT4L, normal) == 0x28 && sizeof(((OmdGT4L *)0)->normal[0]) == 2 &&
     offsetof(OmdG3, col) == 0x0 && sizeof(((OmdG3 *)0)->col[0]) == 4 &&
     offsetof(OmdGT3, normal) == 0x0 && sizeof(((OmdGT3 *)0)->normal[0]) == 4 &&
     offsetof(OmdG4, col) == 0x0 && sizeof(((OmdG4 *)0)->col[0]) == 4 &&
     offsetof(OmdGT4, col) == 0x0 && sizeof(((OmdGT4 *)0)->col[0]) == 4 &&
     offsetof(OmdFlatTriangle, uv) == 0x8 && sizeof(((OmdFlatTriangle *)0)->uv[0]) == 4 &&
     offsetof(OmdGT3, st) == 0x14 && sizeof(((OmdGT3 *)0)->st[0]) == 4 &&
     offsetof(OmdGT4, uv) == 0x18 && sizeof(((OmdGT4 *)0)->uv[0]) == 4) ? 1 : -1];

#define OP_MD_LOAD_QUAD_VERTICES \
    "lhu $2, 0x10(%0)\n\t" \
    "lhu $3, 0x12(%0)\n\t" \
    "lhu $4, 0x14(%0)\n\t" \
    "lhu $5, 0x16(%0)\n\t"
#define OP_MD_LOAD_QUAD_NORMALS \
    "lhu $2, 0x18(%0)\n\t" \
    "lhu $3, 0x1A(%0)\n\t" \
    "lhu $4, 0x1C(%0)\n\t" \
    "lhu $5, 0x1E(%0)\n\t"
#define OP_MD_LOAD_TEX_QUAD_NORMALS \
    "lhu $2, 0x28(%0)\n\t" \
    "lhu $3, 0x2A(%0)\n\t" \
    "lhu $4, 0x2C(%0)\n\t" \
    "lhu $5, 0x2E(%0)\n\t"
#define OP_MD_LOAD_QUAD_UV \
    "lw $2, 0x18(%0)\n\t" \
    "lw $3, 0x1C(%0)\n\t" \
    "lw $4, 0x20(%0)\n\t" \
    "lw $5, 0x24(%0)\n\t"
#define OP_MD_LOAD_QUAD_COLORS \
    "lw $2, 0x0(%0)\n\t" \
    "lw $3, 0x4(%0)\n\t" \
    "lw $4, 0x8(%0)\n\t" \
    "lw $5, 0xC(%0)\n\t"
#define OP_MD_LOAD_TRI_NORMALS \
    "lhu $2, 0x14(%0)\n\t" \
    "lhu $3, 0x16(%0)\n\t" \
    "lhu $4, 0x18(%0)\n\t"
#define OP_MD_LOAD_TEX_TRI_NORMALS \
    "lhu $2, 0x20(%0)\n\t" \
    "lhu $3, 0x22(%0)\n\t" \
    "lhu $4, 0x24(%0)\n\t"
#define OP_MD_LOAD_TRI_VERTICES \
    "lhu $2, 0xC(%0)\n\t" \
    "lhu $3, 0xE(%0)\n\t" \
    "lhu $4, 0x10(%0)\n\t"
#define OP_MD_LOAD_FLAT_VERTICES \
    "lhu $2, 0x0(%0)\n\t" \
    "lhu $3, 0x2(%0)\n\t" \
    "lhu $4, 0x4(%0)\n\t"
#define OP_MD_LOAD_TRI_UV \
    "lw $2, 0x14(%0)\n\t" \
    "lw $3, 0x18(%0)\n\t" \
    "lw $4, 0x1C(%0)\n\t"
#define OP_MD_LOAD_FLAT_UV \
    "lw $2, 0x8(%0)\n\t" \
    "lw $3, 0xC(%0)\n\t" \
    "lw $4, 0x10(%0)\n\t"
#define OP_MD_LOAD_TRI_COLORS \
    "lw $2, 0x0(%0)\n\t" \
    "lw $3, 0x4(%0)\n\t" \
    "lw $4, 0x8(%0)\n\t"

/* Keep the draw loops within ee-gcc's ten-operand limit. Each group
 * occupies three consecutive quadwords checked by ModelRenderSlotCheck.
 * The loops that need the room take the offsets by name instead: they name spr once for each use, as far as ten operands
 * go. That weight gives spr its register in op_md_draw_zbuf, op_md_path3_fog, op_md_path3_clip, op_md_one8, op_md_one8_fog
 * and op_md_chara_path3. */
#define OP_MD_DRAW_OFFSETS \
    "i"(offsetof(ModelRenderScratch, savedS2)), \
    "i"(offsetof(ModelRenderScratch, state.shading.color)), \
    "i"(offsetof(ModelRenderScratch, state.request.packet))
#define OP_MD_SAVE_S012_ASM(base, slot) \
    "sq $16, " #slot "+32(" #base ")\n\t" \
    "sq $17, " #slot "+16(" #base ")\n\t" \
    "sq $18, " #slot "(" #base ")\n\t"
#define OP_MD_LOAD_S012_ASM(base, slot) \
    "lq $18, " OP_MD_STRING(slot) "(" #base ")\n\t" \
    "lq $17, " OP_MD_STRING(slot) "+16(" #base ")\n\t" \
    "lq $16, " OP_MD_STRING(slot) "+32(" #base ")\n\t"
#define OP_MD_LOAD_SHADING_FROM_ASM(base, slot) \
    "lqc2 $vf9, " OP_MD_STRING(slot) "+32(" #base ")\n\t" \
    "lqc2 $vf10, " OP_MD_STRING(slot) "(" #base ")\n\t"
#define OP_MD_LOAD_SHADING_ASM(slot) OP_MD_LOAD_SHADING_FROM_ASM(%2, slot)

/* Reconstructed VU0/MMI & GIF-DMA macros for the op_2B6B50.c model renderers.
 * Raw .word encodings are VU0 instructions ee-as 2.9 cannot encode (vclipw with a partial dest field, vsqrt Q);
 * each carries its mnemonic in a comment.
 */

/* INLINE_ASM: Copy one quadword through $v0. Evidence: both addresses are materialised as zero-offset base registers,
 * as asm operands require; a plain C quadword copy folds the offsets into lq/sq (LEV 21 in op_md_chara_path3). */
#define OP_MD_COPY_QW(dst, src) \
    __asm__ volatile( \
        "lq $2, 0x0(%1)\n\t" \
        "sq $2, 0x0(%0)\n\t" \
        : : "r"(dst), "r"(src) \
        : "$2", "memory")
/* Row 0..4 of the draw request */
#define OP_MD_COPY_REQUEST(dst, src, row) OP_MD_COPY_QW(dst, src)

/* Tier 1 (docs/ASM_POLICY.md section 4): one sqc2 instruction. */
#define OP_MD_STORE_COLOR(base) \
    __asm__ volatile("sqc2 $vf31, %1(%0)" : : "r"(base), "i"(offsetof(ModelRenderScratch, state.shading.color)))

/* The colour in %0, scaled by 1/128, to $vf31 */
#define OP_MD_UNPACK_COLOR_INSNS \
    "daddu $2, %0, $0\n\t" \
    "pextlb $2, $0, $2\n\t" \
    "pextlh $2, $0, $2\n\t" \
    "qmtc2.ni $2, $vf31\n\t" \
    "lui $3, 0x3c00\n\t" \
    "pextlw $3, $3, $3\n\t" \
    "pextlw $3, $3, $3\n\t" \
    "qmtc2.ni $3, $vf30\n\t" \
    "vitof0.xyzw $vf31, $vf31\n\t" \
    "vmul.xyzw $vf31, $vf31, $vf30\n\t"

/* INLINE_ASM: Unpack an RGBA8 colour into a VU0 float vector. Evidence: COP2 macro-mode instructions, which ee-gcc
 * never emits; MMI/128-bit instructions. */
#define OP_MD_UNPACK_COLOR(color) \
    __asm__ volatile(OP_MD_UNPACK_COLOR_INSNS : : "r"(color) : "$2", "$3")

/* INLINE_ASM: The same with the store into the shading slot. Evidence: as above. op_md_path3_clip and the overlays use the
 * two statements OP_MD_UNPACK_COLOR and OP_MD_STORE_COLOR.
 * DEBT(REG): clobbers beyond the text: $4, $5 (op_md_chara_path3, users of OP_MD_SETUP_COLOR_SPECULAR) */
#define OP_MD_UNPACK_COLOR_STORE(rgba, spr) \
    __asm__ volatile(OP_MD_UNPACK_COLOR_INSNS \
        "sqc2 $vf31, %2(%1)\n\t" \
        : : "r"(rgba), "r"(spr), "i"(offsetof(ModelRenderScratch, state.shading.color)) \
        : "$2", "$3", "$4", "$5", "memory")

/* INLINE_ASM: Load fog and specular parameters into VU0 registers. Evidence: COP2 macro-mode instructions, which
 * ee-gcc never emits; MMI/128-bit instructions. */
#define OP_MD_INIT_FOG_SPECULAR(spec_ptr, alpha, fog_val, spr) \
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
        "sqc2 $vf31, %4(%3)\n\t" \
        ".set reorder\n\t" \
        : : "r"(spec_ptr), "r"(alpha), "r"(fog_val), "r"(spr), \
            "i"(offsetof(ModelRenderScratch, state.shading.specular)) \
        : "$2", "$3", "memory")

/* INLINE_ASM: Transform the model vertices through the VU0 matrix into the scratchpad buffer. Evidence: vnop padding
 * for VU0 pipeline hazards; COP2 macro-mode instructions, which ee-gcc never emits; .set noreorder with hand-filled
 * delay slots; trapping add/addi arithmetic.
 * DEBT(REG): clobbers beyond the text: $3-$6 (op_md_chara_path3) */
#define OP_MD_TRANSFORM_VERTS(omd, req, spr) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lui $11, %%hi(g_OpFogParamScale)\n\t" \
        "addiu $11, $11, %%lo(g_OpFogParamScale)\n\t" \
        "vmove.xyzw $vf28, $vf0\n\t" \
        "lui $9, 0xffff\n\t" \
        "dsrl32 $9, $9, 0\n\t" \
        "lw $2, %4(%1)\n\t" \
        "lqc2 $vf24, 0x0($2)\n\t" \
        "lqc2 $vf25, 0x10($2)\n\t" \
        "lqc2 $vf26, 0x20($2)\n\t" \
        "lqc2 $vf27, 0x30($2)\n\t" \
        "lhu $10, %3(%0)\n\t" \
        "lwu $8, %5(%1)\n\t" \
        "lwu $7, %7(%2)\n\t" \
        "lqc2 $vf20, 0x0($11)\n\t" \
        "lw $2, %4(%1)\n\t" \
        "sw $2, %6(%1)\n\t" \
        "blez $10, 99f\n\t" \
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
        "vmulx.w $vf30, $vf31, $vf20x\n\t" \
        "vadd.w $vf30, $vf30, $vf20\n\t" \
        "vminiw.w $vf30, $vf30, $vf20w\n\t" \
        "vmaxy.w $vf30, $vf30, $vf20y\n\t" \
        "vftoi4.xyzw $vf30, $vf30\n\t" \
        "sqc2 $vf30, 0x10($7)\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf29, $vf31, Q\n\t" \
        "vmulq.w $vf29, $vf0, Q\n\t" \
        "sqc2 $vf29, 0x0($7)\n\t" \
        "3:\n\t" \
        "addi $10, $10, -0x1\n\t" \
        "addiu $8, $8, 0x10\n\t" \
        "bgtz $10, 1b\n\t" \
        "addiu $7, $7, 0x20\n\t" \
        "b 99f\n\t" \
        "nop\n\t" \
        "99:\n\t" \
        ".set reorder\n\t" \
        : : "r"(omd), "r"(req), "r"(spr), \
            "i"(offsetof(OmdH, vc)), \
            "i"(offsetof(OpMdDrawReq, matrix)), \
            "i"(offsetof(OpMdDrawReq, geometry.points)), \
            "i"(offsetof(OpMdDrawReq, secondMatrix)), \
            "i"(offsetof(ModelRenderScratch, vertices)) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "memory")

/* INLINE_ASM: Load the clip bounds into VU0 registers. Evidence: COP2 macro-mode instructions, which ee-gcc never
 * emits. */
#define OP_MD_LOAD_CLIP_BOUNDS(clip_tab) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lqc2 $vf27, %1(%0)\n\t" \
        "lqc2 $vf28, %2(%0)\n\t" \
        "lqc2 $vf29, %3(%0)\n\t" \
        ".set reorder\n\t" \
        : : "r"(clip_tab), \
            "i"(offsetof(ModelClipData, bounds[0])), \
            "i"(offsetof(ModelClipData, bounds[1])), \
            "i"(offsetof(ModelClipData, bounds[2])))

/* INLINE_ASM: Unpack the primitive colour into a VU0 float vector. Evidence: COP2 macro-mode instructions, which
 * ee-gcc never emits; MMI/128-bit instructions.
 * DEBT(REG): clobbers beyond the text: $3 (op_md_chara_path3) */
#define OP_MD_UNPACK_PRIM_COLOR(prim, spr) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lw $2, 0x4(%0)\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "qmtc2.ni $2, $vf31\n\t" \
        "vitof0.xyzw $vf31, $vf31\n\t" \
        "sqc2 $vf31, " OP_MD_SPR(primColor) "(%1)\n\t" \
        ".set reorder\n\t" \
        : : "r"(prim), "r"(spr) \
        : "$2", "$3", "memory")

/* INLINE_ASM: Scroll the texture UVs and kick the GS state packet over GIF DMA. Evidence: MMI/128-bit instructions;
 * .set noreorder with hand-filled delay slots; trapping add/addi arithmetic; explicit nop padding. */
#define OP_MD_UV_SCROLL_AND_KICK_STATE(req, spr) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        ".set noat\n\t" \
        "lui $8, %%hi(g_OpTexSizeTable)\n\t" \
        "lw $19, 0x10(%0)\n\t" \
        "addiu $8, $8, %%lo(g_OpTexSizeTable)\n\t" \
        "lw $9, 0x14(%0)\n\t" \
        "sq $0, %2(%1)\n\t" \
        "ld $2, " OP_MD_SPR(tex0) "(%1)\n\t" \
        "dsra $2, $2, 24\n\t" \
        "andi $3, $2, 0x3C\n\t" \
        "dsra $2, $2, 4\n\t" \
        "andi $4, $2, 0x3C\n\t" \
        "add $3, $3, $8\n\t" \
        "add $4, $4, $8\n\t" \
        "lw $3, 0x0($3)\n\t" \
        "lw $4, 0x0($4)\n\t" \
        "dsll $5, $3, 16\n\t" \
        "bnez $5, 1f\n\t" \
        "div $0, $19, $5\n\t" \
        "break 0, 7\n\t" \
        "1:\n\t" \
        "addiu $1, $0, -0x1\n\t" \
        "bne $5, $1, 2f\n\t" \
        "lui $1, 0x8000\n\t" \
        "bne $19, $1, 2f\n\t" \
        "nop\n\t" \
        "break 0, 6\n\t" \
        "2:\n\t" \
        "mflo $19\n\t" \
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
        "sw $5, %2(%1)\n\t" \
        "dsll $5, $4, 16\n\t" \
        "bnez $5, 5f\n\t" \
        "div $0, $9, $5\n\t" \
        "break 0, 7\n\t" \
        "5:\n\t" \
        "addiu $1, $0, -0x1\n\t" \
        "bne $5, $1, 6f\n\t" \
        "lui $1, 0x8000\n\t" \
        "bne $9, $1, 6f\n\t" \
        "nop\n\t" \
        "break 0, 6\n\t" \
        "6:\n\t" \
        "mflo $9\n\t" \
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
        "sw $5, %3(%1)\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "9:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 9b\n\t" \
        "addi $4, %1, " OP_MD_SPR(chainTag) "\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 10f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "10:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        ".set at\n\t" \
        ".set reorder\n\t" \
        : : "r"(req), "r"(spr), \
            "i"(offsetof(ModelRenderScratch, state.shading.uvScroll[0])), \
            "i"(offsetof(ModelRenderScratch, state.shading.uvScroll[1])) \
        : "$1", "$2", "$3", "$4", "$5", "$6", "$8", "$9", "$19", "memory")

/* INLINE_ASM: Clip, project and emit unlit triangles as GIF packets. Evidence: vnop padding for VU0 pipeline hazards;
 * COP2 macro-mode instructions, which ee-gcc never emits; MMI/128-bit instructions; .set noreorder with hand-filled
 * delay slots; trapping add/addi arithmetic; explicit nop padding. Borrows callee-saved $16-$18 as extra scratch:
 * saved to the scratchpad on entry and restored on exit. */
#define OP_MD_DRAW_TRI_UNLIT(prim, count, spr, vtx_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%2)\n\t" \
        "daddu $17, %3, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_ASM("addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 8f\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%2)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %2, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_FLAT_VERTICES \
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
        "blez $2, 4f\n\t" \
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
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "lqc2 $vf1, " OP_MD_SPR(primColor) "(%2)\n\t" \
        "lqc2 $vf2, " OP_MD_SPR(primColor) "(%2)\n\t" \
        "lqc2 $vf3, " OP_MD_SPR(primColor) "(%2)\n\t" \
        OP_MD_LOAD_SHADING_ASM(OP_MD_OFFSET_shadingColor) \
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
        "lq $6, " OP_MD_SPR(shadingColor) "+16(%2)\n\t" \
        OP_MD_LOAD_FLAT_UV \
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
        OP_MD_LOAD_FLAT_VERTICES \
        "dsll $2, $2, 5\n\t" \
        "dsll $3, $3, 5\n\t" \
        "dsll $4, $4, 5\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "lw $2, 0x1C($2)\n\t" \
        "lw $3, 0x1C($3)\n\t" \
        "lw $4, 0x1C($4)\n\t" \
        "sw $2, 0x2C($15)\n\t" \
        "sw $3, 0x5C($15)\n\t" \
        "sw $4, 0x8C($15)\n\t" \
        "addi $15, $15, 0x90\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "4:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdFlatTriangle) \
        "bgez $2, 5f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "lw $2, " OP_MD_SPR(triangles) "(%4)\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, " OP_MD_SPR(triangles) "(%5)\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %6, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "6:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 6b\n\t" \
        "lbu $6, 0x17($4)\n\t" \
        "srl $6, $6, 4\n\t" \
        "multu $6, $14\n\t" \
        "sb $14, 0x10($4)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "mflo $6\n\t" \
        "addi $6, $6, 0x1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 7f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "7:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "8:\n\t" \
        OP_MD_LOAD_S012_ASM(%7, OP_MD_OFFSET_savedS2) \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count) : "r"(spr), "r"(vtx_buf), "r"(spr), "r"(spr), "r"(spr), "r"(spr) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: Clip, project, light and emit triangles as GIF packets. Evidence: vnop padding for VU0 pipeline
 * hazards; COP2 macro-mode instructions, which ee-gcc never emits; MMI/128-bit instructions; .set noreorder with
 * hand-filled delay slots; trapping add/addi arithmetic; explicit nop padding. Borrows callee-saved $16-$18 as extra
 * scratch: saved to the scratchpad on entry and restored on exit. */
#define OP_MD_DRAW_TRI_LIT(prim, count, spr, vtx_buf, norm_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%2)\n\t" \
        "daddu $17, %3, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_ASM("addiu $2, $2, 0x2\n\t") \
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
        "2:\n\t" \
        "beqz %1, 9f\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%2)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %2, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "3:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_FLAT_VERTICES \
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
        "beqz $2, 4f\n\t" \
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
        "4:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vnop\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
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
        OP_MD_LOAD_TRI_NORMALS \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, %4\n\t" \
        "add $3, $3, %4\n\t" \
        "add $4, $4, %4\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        "lqc2 $vf1, " OP_MD_SPR(primColor) "(%2)\n\t" \
        "lqc2 $vf2, " OP_MD_SPR(primColor) "(%2)\n\t" \
        "lqc2 $vf3, " OP_MD_SPR(primColor) "(%2)\n\t" \
        OP_MD_LOAD_SHADING_ASM(OP_MD_OFFSET_shadingColor) \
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
        "lq $6, " OP_MD_SPR(shadingColor) "+16(%2)\n\t" \
        OP_MD_LOAD_FLAT_UV \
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
        OP_MD_LOAD_FLAT_VERTICES \
        "dsll $2, $2, 5\n\t" \
        "dsll $3, $3, 5\n\t" \
        "dsll $4, $4, 5\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "lw $2, 0x1C($2)\n\t" \
        "lw $3, 0x1C($3)\n\t" \
        "lw $4, 0x1C($4)\n\t" \
        "sw $2, 0x2C($15)\n\t" \
        "sw $3, 0x5C($15)\n\t" \
        "sw $4, 0x8C($15)\n\t" \
        "addi $15, $15, 0x90\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "5:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdFlatTriangle) \
        "bgez $2, 6f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 3b\n\t" \
        "nop\n\t" \
        "6:\n\t" \
        "lw $2, " OP_MD_SPR(triangles) "(%2)\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, " OP_MD_SPR(triangles) "(%5)\n\t" \
        "beqz $14, 2b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %6, $4\n\t" \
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
        "addi $6, $6, 0x1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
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
        "b 2b\n\t" \
        "nop\n\t" \
        "9:\n\t" \
        OP_MD_LOAD_S012_ASM(%7, OP_MD_OFFSET_savedS2) \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count) : "r"(spr), "r"(vtx_buf), "r"(norm_buf), "r"(spr), "r"(spr), "r"(spr) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: Spin until GIF DMA (D2_CHCR.STR) is idle. Evidence: the D2_CHCR address is rebuilt inside the loop and
 * the delay slot holds an explicit nop; C hoists the address out of the loop (LEV 7/14). */
#define OP_MD_WAIT_GIF_DMA() \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "1:\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "nop\n\t" \
        "bnez $3, 1b\n\t" \
        "nop\n\t" \
        ".set reorder\n\t" \
        : : \
        : "$2", "$3", "memory")

/* --- op_md_ref_nolight (env-mapped model renderer) --- */

/* INLINE_ASM: Unpack the specular colour into a VU0 float vector. Evidence: COP2 macro-mode instructions, which
 * ee-gcc never emits; MMI/128-bit instructions.
 * DEBT(REG): clobbers beyond the text: $3 (op_md_prim_ot, op_md_ref_nolight) */
#define OP_MD_UNPACK_SPECULAR(spec_ptr, spr) \
    __asm__ volatile( \
        "lw $2, 0x0(%0)\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "qmtc2.ni $2, $vf31\n\t" \
        "vitof0.xyzw $vf31, $vf31\n\t" \
        "sqc2 $vf31, %2(%1)\n\t" \
        : : "r"(spec_ptr), "r"(spr), \
            "i"(offsetof(ModelRenderScratch, state.shading.specular)) \
        : "$2", "$3", "memory")

/* INLINE_ASM: Unpack the colour (scaled by 1/128) and the specular colour of a draw request into the shading slots.
 * Evidence: COP2 macro-mode instructions, which ee-gcc never emits; MMI/128-bit instructions. In retail the whole block
 * is adjacent, the addiu for the specular address included; the load of the colour in front of it is C. As one
 * statement, the block explains why no variable after it is in $3 and why the address is in $7. */
#define OP_MD_UNPACK_COLOR_SPECULAR(req, rgba, spr) \
    __asm__ volatile( \
        "daddu $2, %1, $0\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "qmtc2.ni $2, $vf31\n\t" \
        "lui $3, 0x3c00\n\t" \
        "pextlw $3, $3, $3\n\t" \
        "pextlw $3, $3, $3\n\t" \
        "qmtc2.ni $3, $vf30\n\t" \
        "vitof0.xyzw $vf31, $vf31\n\t" \
        "vmul.xyzw $vf31, $vf31, $vf30\n\t" \
        "sqc2 $vf31, %4(%2)\n\t" \
        "addiu $7, %0, %3\n\t" \
        "lw $2, 0x0($7)\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "qmtc2.ni $2, $vf31\n\t" \
        "vitof0.xyzw $vf31, $vf31\n\t" \
        "sqc2 $vf31, %5(%2)\n\t" \
        : : "r"(req), "r"(rgba), "r"(spr), "i"(offsetof(OpMdDrawReq, specular)), \
            "i"(offsetof(ModelRenderScratch, state.shading.color)), \
            "i"(offsetof(ModelRenderScratch, state.shading.specular)) \
        : "$2", "$3", "$7", "memory")

/* INLINE_ASM: Transform the model vertices through two VU0 matrices into the scratchpad buffers. Evidence: vnop
 * padding for VU0 pipeline hazards; COP2 macro-mode instructions, which ee-gcc never emits; .set noreorder with
 * hand-filled delay slots; trapping add/addi arithmetic. */
#define OP_MD_TRANSFORM_VERTS_DUAL(omd, req, spr) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "vmove.xyzw $vf28, $vf0\n\t" \
        "lui $9, 0xffff\n\t" \
        "dsrl32 $9, $9, 0\n\t" \
        "lw $2, %4(%1)\n\t" \
        "lqc2 $vf24, 0x0($2)\n\t" \
        "lqc2 $vf25, 0x10($2)\n\t" \
        "lqc2 $vf26, 0x20($2)\n\t" \
        "lqc2 $vf27, 0x30($2)\n\t" \
        "lhu $10, %3(%0)\n\t" \
        "lwu $8, %5(%1)\n\t" \
        "lw $2, %6(%1)\n\t" \
        "bnez $2, 4f\n\t" \
        "lwu $7, %7(%2)\n\t" \
        "lw $2, %4(%1)\n\t" \
        "sw $2, %6(%1)\n\t" \
        "blez $10, 99f\n\t" \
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
        "addi $10, $10, -0x1\n\t" \
        "addiu $8, $8, 0x10\n\t" \
        "bgtz $10, 1b\n\t" \
        "addiu $7, $7, 0x10\n\t" \
        "b 99f\n\t" \
        "nop\n\t" \
        "4:\n\t" \
        "lqc2 $vf20, 0x0($2)\n\t" \
        "lqc2 $vf21, 0x10($2)\n\t" \
        "lqc2 $vf22, 0x20($2)\n\t" \
        "lqc2 $vf23, 0x30($2)\n\t" \
        "blez $10, 99f\n\t" \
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
        "addi $10, $10, -0x1\n\t" \
        "addiu $8, $8, 0x10\n\t" \
        "bgtz $10, 5b\n\t" \
        "addiu $7, $7, 0x10\n\t" \
        "99:\n\t" \
        ".set reorder\n\t" \
        : : "r"(omd), "r"(req), "r"(spr), \
            "i"(offsetof(OmdH, vc)), \
            "i"(offsetof(OpMdDrawReq, matrix)), \
            "i"(offsetof(OpMdDrawReq, geometry.points)), \
            "i"(offsetof(OpMdDrawReq, secondMatrix)), \
            "i"(offsetof(ModelRenderScratch, vertices)) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "memory")

/* Scroll the environment-map UVs and kick the GS state packet over GIF DMA. */
#define OP_MD_ENV_UV_SCROLL_AND_KICK(spr, tex_tab, scroll_u, scroll_v) \
    { \
        OP_MD_OT_UV_SCROLL(spr, tex_tab, scroll_u, scroll_v); \
        OP_MD_KICK_STATE(spr); \
    }

/* INLINE_ASM: Clip, project and emit environment-mapped vertex-coloured triangles. Evidence: vnop padding for VU0
 * pipeline hazards; COP2 macro-mode instructions, which ee-gcc never emits; MMI/128-bit instructions; .set noreorder
 * with hand-filled delay slots; trapping add/addi arithmetic; explicit nop padding. Borrows callee-saved $16-$18 as
 * extra scratch: saved to the scratchpad on entry and restored on exit.
 * DEBT(REG): norm_buf is an operand that the text does not read; without it op_md_ref_nolight is 16 instructions off */
#define OP_MD_DRAW_ENV_TRI_VCOL(prim, count, spr, vtx_buf, norm_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%2)\n\t" \
        "daddu $17, %3, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_ASM("addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 8f\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%2)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %2, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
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
        "bgez $2, 4f\n\t" \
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
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_TRI_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "qmtc2.ni $2, $vf4\n\t" \
        "qmtc2.ni $3, $vf5\n\t" \
        "qmtc2.ni $4, $vf6\n\t" \
        OP_MD_LOAD_SHADING_ASM(%6) \
        "vitof0.xyzw $vf4, $vf4\n\t" \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vmul.xyzw $vf1, $vf4, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf6, $vf10\n\t" \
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
        "lq $6, %6+16(%2)\n\t" \
        "lq $5, 0x400(%2)\n\t" \
        OP_MD_LOAD_TEX_TRI_NORMALS \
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
        "addi $14, $14, 0x1\n\t" \
        "4:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdGT3L) \
        "bgez $2, 5f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "lw $2, " OP_MD_SPR(triangles) "(%2)\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, " OP_MD_SPR(triangles) "(%2)\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %2, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "6:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 6b\n\t" \
        "lbu $6, 0x17($4)\n\t" \
        "srl $6, $6, 4\n\t" \
        "multu $6, $14\n\t" \
        "sb $14, 0x10($4)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "mflo $6\n\t" \
        "addi $6, $6, 0x1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 7f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "7:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "8:\n\t" \
        OP_MD_LOAD_S012_ASM(%2, %5) \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count) : "r"(spr), "r"(vtx_buf), "r"(norm_buf), OP_MD_DRAW_OFFSETS \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: Clip, project and emit environment-mapped vertex-coloured quads. Evidence: vnop padding for VU0
 * pipeline hazards; COP2 macro-mode instructions, which ee-gcc never emits; MMI/128-bit instructions; .set noreorder
 * with hand-filled delay slots; trapping add/addi arithmetic; explicit nop padding. Borrows callee-saved $16-$18 as
 * extra scratch: saved to the scratchpad on entry and restored on exit.
 * DEBT(REG): norm_buf is an operand that the text does not read; without it op_md_ref_nolight is 16 instructions off */
#define OP_MD_DRAW_ENV_QUAD_VCOL(prim, count, spr, vtx_buf, norm_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%2)\n\t" \
        "daddu $17, %3, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_ASM("addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 8f\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%2)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %2, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "add $5, $5, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "lqc2 $vf18, 0x0($5)\n\t" \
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
        "bgez $2, 4f\n\t" \
        "nop\n\t" \
        "3:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vsub.xyz $vf4, $vf18, $vf27\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmax.xyz $vf5, $vf5, $vf4\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        "vmini.xyz $vf6, $vf6, $vf4\n\t" \
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_QUAD_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlb $5, $0, $5\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "qmtc2.ni $2, $vf5\n\t" \
        "qmtc2.ni $3, $vf6\n\t" \
        "qmtc2.ni $4, $vf7\n\t" \
        "qmtc2.ni $5, $vf8\n\t" \
        OP_MD_LOAD_SHADING_ASM(%6) \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vitof0.xyzw $vf7, $vf7\n\t" \
        "vitof0.xyzw $vf8, $vf8\n\t" \
        "vmul.xyzw $vf1, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf6, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf7, $vf10\n\t" \
        "vmul.xyzw $vf4, $vf8, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vadd.xyzw $vf4, $vf4, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmini.xyzw $vf4, $vf4, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vmax.xyzw $vf4, $vf4, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "vftoi0.xyzw $vf4, $vf4\n\t" \
        "sqc2 $vf1, 0x10($15)\n\t" \
        "sqc2 $vf2, 0x40($15)\n\t" \
        "sqc2 $vf3, 0x70($15)\n\t" \
        "sqc2 $vf4, 0xA0($15)\n\t" \
        "lq $6, %6+16(%2)\n\t" \
        "lq $7, 0x400(%2)\n\t" \
        OP_MD_LOAD_TEX_QUAD_NORMALS \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, $7\n\t" \
        "add $3, $3, $7\n\t" \
        "add $4, $4, $7\n\t" \
        "add $5, $5, $7\n\t" \
        "lq $2, 0x0($2)\n\t" \
        "lq $3, 0x0($3)\n\t" \
        "lq $4, 0x0($4)\n\t" \
        "lq $5, 0x0($5)\n\t" \
        "pcpyld $2, $12, $2\n\t" \
        "pcpyld $3, $12, $3\n\t" \
        "pcpyld $4, $12, $4\n\t" \
        "pcpyld $5, $12, $4\n\t" \
        "paddw $2, $2, $6\n\t" \
        "paddw $3, $3, $6\n\t" \
        "paddw $4, $4, $6\n\t" \
        "paddw $5, $5, $6\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "qmtc2.ni $5, $vf4\n\t" \
        "vitof12.xyz $vf1, $vf1\n\t" \
        "vitof12.xyz $vf2, $vf2\n\t" \
        "vitof12.xyz $vf3, $vf3\n\t" \
        "vitof12.xyz $vf4, $vf4\n\t" \
        "vmulw.xyz $vf5, $vf1, $vf15w\n\t" \
        "vmulw.xyz $vf6, $vf2, $vf16w\n\t" \
        "vmulw.xyz $vf7, $vf3, $vf17w\n\t" \
        "vmulw.xyz $vf8, $vf4, $vf18w\n\t" \
        "sqc2 $vf5, 0x0($15)\n\t" \
        "sqc2 $vf6, 0x30($15)\n\t" \
        "sqc2 $vf7, 0x60($15)\n\t" \
        "sqc2 $vf8, 0x90($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "vftoi4.xyz $vf18, $vf18\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "qmfc2.ni $5, $vf18\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "pand $5, $5, $11\n\t" \
        "paddw $6, $0, $0\n\t" \
        "addiu $6, $0, 0x4000\n\t" \
        "prot3w $6, $6\n\t" \
        "paddw $2, $2, $6\n\t" \
        "paddw $3, $3, $6\n\t" \
        "paddw $4, $4, $6\n\t" \
        "paddw $5, $5, $6\n\t" \
        "sq $2, 0x20($15)\n\t" \
        "sq $3, 0x50($15)\n\t" \
        "sq $4, 0x80($15)\n\t" \
        "sq $5, 0xB0($15)\n\t" \
        "addi $15, $15, 0xC0\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "4:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdGT4L) \
        "bgez $2, 5f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "lw $2, " OP_MD_SPR(quads) "(%2)\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, " OP_MD_SPR(quads) "(%2)\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %2, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "6:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 6b\n\t" \
        "lbu $6, 0x17($4)\n\t" \
        "srl $6, $6, 4\n\t" \
        "multu $6, $14\n\t" \
        "sb $14, 0x10($4)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "mflo $6\n\t" \
        "addi $6, $6, 0x1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 7f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "7:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "8:\n\t" \
        OP_MD_LOAD_S012_ASM(%2, %5) \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count) : "r"(spr), "r"(vtx_buf), "r"(norm_buf), OP_MD_DRAW_OFFSETS \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: Clip, project and emit environment-mapped flat triangles. Evidence: vnop padding for VU0 pipeline
 * hazards; COP2 macro-mode instructions, which ee-gcc never emits; MMI/128-bit instructions; .set noreorder with
 * hand-filled delay slots; trapping add/addi arithmetic; explicit nop padding. Borrows callee-saved $16-$18 as extra
 * scratch: saved to the scratchpad on entry and restored on exit. The block does not read the
 * normals (norm_buf): norm_buf only keeps the parameters like those of the other blocks. */
#define OP_MD_DRAW_ENV_TRI_FLAT(prim, count, spr, vtx_buf, norm_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%2)\n\t" \
        "daddu $17, %3, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_ASM("addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 8f\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%2)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %2, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_FLAT_VERTICES \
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
        "blez $2, 4f\n\t" \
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
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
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
        OP_MD_LOAD_SHADING_ASM(%5) \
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
        "lq $6, %5+16(%2)\n\t" \
        "lq $5, 0x400(%2)\n\t" \
        OP_MD_LOAD_TRI_NORMALS \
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
        "addi $14, $14, 0x1\n\t" \
        "4:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdFlatTriangle) \
        "bgez $2, 5f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "lw $2, " OP_MD_SPR(triangles) "(%2)\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, " OP_MD_SPR(triangles) "(%2)\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %2, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "6:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 6b\n\t" \
        "lbu $6, 0x17($4)\n\t" \
        "srl $6, $6, 4\n\t" \
        "multu $6, $14\n\t" \
        "sb $14, 0x10($4)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "mflo $6\n\t" \
        "addi $6, $6, 0x1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 7f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "7:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "8:\n\t" \
        OP_MD_LOAD_S012_ASM(%2, %4) \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count) : "r"(spr), "r"(vtx_buf), OP_MD_DRAW_OFFSETS \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* --- op_md_draw_zbuf (planar shadow model renderer) --- */

/* INLINE_ASM: Transform s16 model vertices through two VU0 matrices into the scratchpad buffers. Evidence: vnop
 * padding for VU0 pipeline hazards; COP2 macro-mode instructions, which ee-gcc never emits; MMI/128-bit instructions;
 * .set noreorder with hand-filled delay slots; trapping add/addi arithmetic. */
#define OP_MD_TRANSFORM_VERTS_S16_DUAL(omd, req, spr) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "1:\n\t" \
        "vmove.xyzw $vf28, $vf0\n\t" \
        "lui $9, 0xffff\n\t" \
        "dsrl32 $9, $9, 0\n\t" \
        "lw $2, %4(%1)\n\t" \
        "lqc2 $vf24, 0x0($2)\n\t" \
        "lqc2 $vf25, 0x10($2)\n\t" \
        "lqc2 $vf26, 0x20($2)\n\t" \
        "lqc2 $vf27, 0x30($2)\n\t" \
        "lhu $10, %3(%0)\n\t" \
        "lwu $8, %5(%1)\n\t" \
        "lw $2, %6(%1)\n\t" \
        "bnez $2, 5f\n\t" \
        "lwu $7, %7(%2)\n\t" \
        "lw $2, %4(%1)\n\t" \
        "sw $2, %6(%1)\n\t" \
        "blez $10, 99f\n\t" \
        "2:\n\t" \
        "lh $2, 0x4($8)\n\t" \
        "and $2, $2, $9\n\t" \
        "lh $3, 0x2($8)\n\t" \
        "lh $4, 0x0($8)\n\t" \
        "and $4, $4, $9\n\t" \
        "dsll32 $3, $3, 0\n\t" \
        "or $3, $3, $4\n\t" \
        "pcpyld $2, $2, $3\n\t" \
        "qmtc2.ni $2, $vf29\n\t" \
        "vitof0.xyz $vf28, $vf29\n\t" \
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
        "beqz $2, 3f\n\t" \
        "sqc2 $vf0, 0x0($7)\n\t" \
        "b 4f\n\t" \
        "3:\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf29, $vf31, Q\n\t" \
        "vmulq.w $vf29, $vf0, Q\n\t" \
        "sqc2 $vf29, 0x0($7)\n\t" \
        "4:\n\t" \
        "addi $10, $10, -0x1\n\t" \
        "addiu $8, $8, 0x6\n\t" \
        "bgtz $10, 2b\n\t" \
        "addiu $7, $7, 0x10\n\t" \
        "b 99f\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "lqc2 $vf20, 0x0($2)\n\t" \
        "lqc2 $vf21, 0x10($2)\n\t" \
        "lqc2 $vf22, 0x20($2)\n\t" \
        "lqc2 $vf23, 0x30($2)\n\t" \
        "blez $10, 99f\n\t" \
        "6:\n\t" \
        "lh $2, 0x4($8)\n\t" \
        "and $2, $2, $9\n\t" \
        "lh $3, 0x2($8)\n\t" \
        "lh $4, 0x0($8)\n\t" \
        "and $4, $4, $9\n\t" \
        "dsll32 $3, $3, 0\n\t" \
        "or $3, $3, $4\n\t" \
        "pcpyld $2, $2, $3\n\t" \
        "qmtc2.ni $2, $vf29\n\t" \
        "vitof0.xyz $vf28, $vf29\n\t" \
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
        "beqz $2, 7f\n\t" \
        "sqc2 $vf0, 0x0($7)\n\t" \
        "b 8f\n\t" \
        "7:\n\t" \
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
        "8:\n\t" \
        "addi $10, $10, -0x1\n\t" \
        "addiu $8, $8, 0x6\n\t" \
        "bgtz $10, 6b\n\t" \
        "addiu $7, $7, 0x10\n\t" \
        "99:\n\t" \
        ".set reorder\n\t" \
        : : "r"(omd), "r"(req), "r"(spr), \
            "i"(offsetof(OmdH, vc)), \
            "i"(offsetof(OpMdDrawReq, matrix)), \
            "i"(offsetof(OpMdDrawReq, geometry.points)), \
            "i"(offsetof(OpMdDrawReq, secondMatrix)), \
            "i"(offsetof(ModelRenderScratch, vertices)) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "memory")

/* INLINE_ASM: Wait for GIF DMA and kick the GS state packet. Evidence: .set noreorder with hand-filled delay slots;
 * trapping add/addi arithmetic; explicit nop padding.
 * DEBT(REG): clobbers beyond the text: $7, $10-$18 (op_md_path3_fog, op_md_ref_nolight) */
#define OP_MD_KICK_STATE(spr) \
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
        "addi $4, %0, " OP_MD_SPR(chainTag) "\n\t" \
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
        : "$2", "$3", "$4", "$5", "$6", "$7", \
            "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory")

/* INLINE_ASM: Clip, project and emit untextured planar-shadow triangles. Evidence: vnop padding for VU0 pipeline
 * hazards; COP2 macro-mode instructions, which ee-gcc never emits; MMI/128-bit instructions; .set noreorder with
 * hand-filled delay slots; trapping add/addi arithmetic; explicit nop padding. Borrows callee-saved $16-$18 as extra
 * scratch: saved to the scratchpad on entry and restored on exit. */
#define OP_MD_DRAW_SHADOW_TRI_UNTEX(prim, count, spr, vtx_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
        ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%2)\n\t" \
        "daddu $17, %3, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_ASM("addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 8f\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%2)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %2, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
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
        "bgez $2, 4f\n\t" \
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
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_TRI_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "qmtc2.ni $2, $vf4\n\t" \
        "qmtc2.ni $3, $vf5\n\t" \
        "qmtc2.ni $4, $vf6\n\t" \
        OP_MD_LOAD_SHADING_ASM(OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf4, $vf4\n\t" \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vmul.xyzw $vf1, $vf4, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf6, $vf10\n\t" \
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
        "sqc2 $vf1, 0x0($15)\n\t" \
        "sqc2 $vf2, 0x20($15)\n\t" \
        "sqc2 $vf3, 0x40($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "sq $2, 0x10($15)\n\t" \
        "sq $3, 0x30($15)\n\t" \
        "sq $4, 0x50($15)\n\t" \
        "addi $15, $15, 0x60\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "4:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdG3) \
        "bgez $2, 5f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "lw $2, " OP_MD_SPR(triangles) "(%4)\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, " OP_MD_SPR(triangles) "(%5)\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %6, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "6:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 6b\n\t" \
        "lbu $6, 0x17($4)\n\t" \
        "srl $6, $6, 4\n\t" \
        "multu $6, $14\n\t" \
        "sb $14, 0x10($4)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "mflo $6\n\t" \
        "addi $6, $6, 0x1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 7f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "7:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "8:\n\t" \
        OP_MD_LOAD_S012_ASM(%7, OP_MD_OFFSET_savedS2) \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count) : "r"(spr), "r"(vtx_buf), "r"(spr), "r"(spr), "r"(spr), "r"(spr) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: Clip, project and emit textured planar-shadow triangles. Evidence: vnop padding for VU0 pipeline
 * hazards; COP2 macro-mode instructions, which ee-gcc never emits; MMI/128-bit instructions; .set noreorder with
 * hand-filled delay slots; trapping add/addi arithmetic; explicit nop padding. Borrows callee-saved $16-$18 as extra
 * scratch: saved to the scratchpad on entry and restored on exit. */
#define OP_MD_DRAW_SHADOW_TRI_TEX(prim, count, spr, vtx_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
        ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%2)\n\t" \
        "daddu $17, %3, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_ASM("addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 8f\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%2)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %2, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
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
        "bgez $2, 4f\n\t" \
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
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_TRI_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "qmtc2.ni $2, $vf4\n\t" \
        "qmtc2.ni $3, $vf5\n\t" \
        "qmtc2.ni $4, $vf6\n\t" \
        OP_MD_LOAD_SHADING_ASM(OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf4, $vf4\n\t" \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vmul.xyzw $vf1, $vf4, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf6, $vf10\n\t" \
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
        "lq $6, " OP_MD_SPR(shadingColor) "+16(%2)\n\t" \
        OP_MD_LOAD_TRI_UV \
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
        "addi $14, $14, 0x1\n\t" \
        "4:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdGT3) \
        "bgez $2, 5f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "lw $2, " OP_MD_SPR(triangles) "(%4)\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, " OP_MD_SPR(triangles) "(%5)\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %6, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "6:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 6b\n\t" \
        "lbu $6, 0x17($4)\n\t" \
        "srl $6, $6, 4\n\t" \
        "multu $6, $14\n\t" \
        "sb $14, 0x10($4)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "mflo $6\n\t" \
        "addi $6, $6, 0x1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 7f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "7:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "8:\n\t" \
        OP_MD_LOAD_S012_ASM(%7, OP_MD_OFFSET_savedS2) \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count) : "r"(spr), "r"(vtx_buf), "r"(spr), "r"(spr), "r"(spr), "r"(spr) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: Clip, project and emit untextured planar-shadow quads. Evidence: vnop padding for VU0 pipeline hazards;
 * COP2 macro-mode instructions, which ee-gcc never emits; MMI/128-bit instructions; .set noreorder with hand-filled
 * delay slots; trapping add/addi arithmetic; explicit nop padding. Borrows callee-saved $16-$18 as extra scratch:
 * saved to the scratchpad on entry and restored on exit. */
#define OP_MD_DRAW_SHADOW_QUAD_UNTEX(prim, count, spr, vtx_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
        ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%2)\n\t" \
        "daddu $17, %3, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_ASM("addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 8f\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%2)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %2, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "add $5, $5, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "lqc2 $vf18, 0x0($5)\n\t" \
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
        "bgez $2, 4f\n\t" \
        "nop\n\t" \
        "3:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vsub.xyz $vf4, $vf18, $vf27\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmax.xyz $vf5, $vf5, $vf4\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        "vmini.xyz $vf6, $vf6, $vf4\n\t" \
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_QUAD_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlb $5, $0, $5\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "qmtc2.ni $2, $vf5\n\t" \
        "qmtc2.ni $3, $vf6\n\t" \
        "qmtc2.ni $4, $vf7\n\t" \
        "qmtc2.ni $5, $vf8\n\t" \
        OP_MD_LOAD_SHADING_ASM(OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vitof0.xyzw $vf7, $vf7\n\t" \
        "vitof0.xyzw $vf8, $vf8\n\t" \
        "vmul.xyzw $vf1, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf6, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf7, $vf10\n\t" \
        "vmul.xyzw $vf4, $vf8, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vadd.xyzw $vf4, $vf4, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmini.xyzw $vf4, $vf4, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vmax.xyzw $vf4, $vf4, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "vftoi0.xyzw $vf4, $vf4\n\t" \
        "sqc2 $vf1, 0x0($15)\n\t" \
        "sqc2 $vf2, 0x20($15)\n\t" \
        "sqc2 $vf3, 0x40($15)\n\t" \
        "sqc2 $vf4, 0x60($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "vftoi4.xyz $vf18, $vf18\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "qmfc2.ni $5, $vf18\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "pand $5, $5, $11\n\t" \
        "ori $6, $0, 0x8000\n\t" \
        "sq $2, 0x10($15)\n\t" \
        "sq $3, 0x30($15)\n\t" \
        "sq $4, 0x50($15)\n\t" \
        "sq $5, 0x70($15)\n\t" \
        "sw $6, 0x1C($15)\n\t" \
        "sw $6, 0x3C($15)\n\t" \
        "addi $15, $15, 0x80\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "4:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdG4) \
        "bgez $2, 5f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "lw $2, " OP_MD_SPR(quads) "(%4)\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, " OP_MD_SPR(quads) "(%5)\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %6, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "6:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 6b\n\t" \
        "lbu $6, 0x17($4)\n\t" \
        "srl $6, $6, 4\n\t" \
        "multu $6, $14\n\t" \
        "sb $14, 0x10($4)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "mflo $6\n\t" \
        "addi $6, $6, 0x1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 7f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "7:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "8:\n\t" \
        OP_MD_LOAD_S012_ASM(%7, OP_MD_OFFSET_savedS2) \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count) : "r"(spr), "r"(vtx_buf), "r"(spr), "r"(spr), "r"(spr), "r"(spr) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: Clip, project and emit textured planar-shadow quads. Evidence: vnop padding for VU0 pipeline hazards;
 * COP2 macro-mode instructions, which ee-gcc never emits; MMI/128-bit instructions; .set noreorder with hand-filled
 * delay slots; trapping add/addi arithmetic; explicit nop padding. Borrows callee-saved $16-$18 as extra scratch:
 * saved to the scratchpad on entry and restored on exit.
 * DEBT(REG): norm_buf is an operand that the text does not read. op_md_draw_zbuf loads normBuf in retail and no instruction uses it, so
 * one of the four SHADOW blocks has to name it (which one, the bytes do not say). */
#define OP_MD_DRAW_SHADOW_QUAD_TEX(prim, count, spr, vtx_buf, norm_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
        ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%2)\n\t" \
        "daddu $17, %3, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_ASM("addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 8f\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%2)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %2, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "add $5, $5, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "lqc2 $vf18, 0x0($5)\n\t" \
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
        "bgez $2, 4f\n\t" \
        "nop\n\t" \
        "3:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vsub.xyz $vf4, $vf18, $vf27\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmax.xyz $vf5, $vf5, $vf4\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        "vmini.xyz $vf6, $vf6, $vf4\n\t" \
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_QUAD_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlb $5, $0, $5\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "qmtc2.ni $2, $vf5\n\t" \
        "qmtc2.ni $3, $vf6\n\t" \
        "qmtc2.ni $4, $vf7\n\t" \
        "qmtc2.ni $5, $vf8\n\t" \
        OP_MD_LOAD_SHADING_ASM(OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vitof0.xyzw $vf7, $vf7\n\t" \
        "vitof0.xyzw $vf8, $vf8\n\t" \
        "vmul.xyzw $vf1, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf6, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf7, $vf10\n\t" \
        "vmul.xyzw $vf4, $vf8, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vadd.xyzw $vf4, $vf4, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmini.xyzw $vf4, $vf4, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vmax.xyzw $vf4, $vf4, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "vftoi0.xyzw $vf4, $vf4\n\t" \
        "sqc2 $vf1, 0x10($15)\n\t" \
        "sqc2 $vf2, 0x40($15)\n\t" \
        "sqc2 $vf3, 0x70($15)\n\t" \
        "sqc2 $vf4, 0xA0($15)\n\t" \
        "lq $6, " OP_MD_SPR(shadingColor) "+16(%2)\n\t" \
        OP_MD_LOAD_QUAD_UV \
        "and $2, $2, $10\n\t" \
        "and $3, $3, $10\n\t" \
        "and $4, $4, $10\n\t" \
        "and $5, $5, $10\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "psllw $2, $2, 16\n\t" \
        "psllw $3, $3, 16\n\t" \
        "psllw $4, $4, 16\n\t" \
        "psllw $5, $5, 16\n\t" \
        "psraw $2, $2, 16\n\t" \
        "psraw $3, $3, 16\n\t" \
        "psraw $4, $4, 16\n\t" \
        "psraw $5, $5, 16\n\t" \
        "pcpyld $2, $12, $2\n\t" \
        "pcpyld $3, $12, $3\n\t" \
        "pcpyld $4, $12, $4\n\t" \
        "pcpyld $5, $12, $5\n\t" \
        "paddw $2, $2, $6\n\t" \
        "paddw $3, $3, $6\n\t" \
        "paddw $4, $4, $6\n\t" \
        "paddw $5, $5, $6\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "qmtc2.ni $5, $vf4\n\t" \
        "vitof12.xyz $vf1, $vf1\n\t" \
        "vitof12.xyz $vf2, $vf2\n\t" \
        "vitof12.xyz $vf3, $vf3\n\t" \
        "vitof12.xyz $vf4, $vf4\n\t" \
        "vmulw.xyz $vf5, $vf1, $vf15w\n\t" \
        "vmulw.xyz $vf6, $vf2, $vf16w\n\t" \
        "vmulw.xyz $vf7, $vf3, $vf17w\n\t" \
        "vmulw.xyz $vf8, $vf4, $vf18w\n\t" \
        "sqc2 $vf5, 0x0($15)\n\t" \
        "sqc2 $vf6, 0x30($15)\n\t" \
        "sqc2 $vf7, 0x60($15)\n\t" \
        "sqc2 $vf8, 0x90($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "vftoi4.xyz $vf18, $vf18\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "qmfc2.ni $5, $vf18\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "pand $5, $5, $11\n\t" \
        "ori $6, $0, 0x8000\n\t" \
        "sq $2, 0x20($15)\n\t" \
        "sq $3, 0x50($15)\n\t" \
        "sq $4, 0x80($15)\n\t" \
        "sq $5, 0xB0($15)\n\t" \
        "sw $6, 0x2C($15)\n\t" \
        "sw $6, 0x5C($15)\n\t" \
        "addi $15, $15, 0xC0\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "4:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdGT4) \
        "bgez $2, 5f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "lw $2, " OP_MD_SPR(quads) "(%2)\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, " OP_MD_SPR(quads) "(%5)\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %6, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "6:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 6b\n\t" \
        "lbu $6, 0x17($4)\n\t" \
        "srl $6, $6, 4\n\t" \
        "multu $6, $14\n\t" \
        "sb $14, 0x10($4)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "mflo $6\n\t" \
        "addi $6, $6, 0x1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 7f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "7:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "8:\n\t" \
        OP_MD_LOAD_S012_ASM(%7, OP_MD_OFFSET_savedS2) \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count) : "r"(spr), "r"(vtx_buf), "r"(norm_buf), "r"(spr), "r"(spr), "r"(spr) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: Transform model vertices (f32 or s16) and compute per-vertex fog into scratchpad buffers. Evidence: vnop
 * padding for VU0 pipeline hazards; .set noreorder with hand-filled delay slots; trapping addi; MMI/128-bit and COP2
 * macro-mode instructions. */
#define OP_MD_TRANSFORM_VERTS_S16_FOG(omd, req, spr, fog_tab) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "vmove.xyzw $vf28, $vf0\n\t" \
        "lui $9, 0xffff\n\t" \
        "dsrl32 $9, $9, 0\n\t" \
        "lw $2, %5(%1)\n\t" \
        "lqc2 $vf24, 0x0($2)\n\t" \
        "lqc2 $vf25, 0x10($2)\n\t" \
        "lqc2 $vf26, 0x20($2)\n\t" \
        "lqc2 $vf27, 0x30($2)\n\t" \
        "lhu $10, %4(%0)\n\t" \
        "lwu $8, %6(%1)\n\t" \
        "lw $2, 0x0(%1)\n\t" \
        "lqc2 $vf16, 0x10(%3)\n\t" \
        "andi $3, $2, 0x200\n\t" \
        "bnez $3, 1f\n\t" \
        "nop\n\t" \
        "lqc2 $vf16, 0x30(%3)\n\t" \
        "1:\n\t" \
        "lqc2 $vf17, 0x20(%3)\n\t" \
        "andi $3, $2, 0x100\n\t" \
        "bnez $3, 2f\n\t" \
        "nop\n\t" \
        "lqc2 $vf17, 0x40(%3)\n\t" \
        "2:\n\t" \
        "lui $2, 0x3c00\n\t" \
        "qmtc2.ni $2, $vf18\n\t" \
        "lwu $7, %8(%2)\n\t" \
        "lw $2, %7(%1)\n\t" \
        "bnez $2, 6f\n\t" \
        "lwu $6, %9(%2)\n\t" \
        "lw $2, %5(%1)\n\t" \
        "sw $2, %7(%1)\n\t" \
        "blez $10, 99f\n\t" \
        "3:\n\t" \
        "lh $2, 0x4($8)\n\t" \
        "and $2, $2, $9\n\t" \
        "lh $3, 0x2($8)\n\t" \
        "lh $4, 0x0($8)\n\t" \
        "and $4, $4, $9\n\t" \
        "dsll32 $3, $3, 0\n\t" \
        "or $3, $3, $4\n\t" \
        "pcpyld $2, $2, $3\n\t" \
        "qmtc2.ni $2, $vf29\n\t" \
        "vitof0.xyz $vf28, $vf29\n\t" \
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
        "beqz $2, 4f\n\t" \
        "sqc2 $vf0, 0x0($7)\n\t" \
        "b 5f\n\t" \
        "4:\n\t" \
        "vmulx.w $vf2, $vf31, $vf17x\n\t" \
        "vmulx.w $vf1, $vf31, $vf16x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf29, $vf31, Q\n\t" \
        "vmulq.w $vf29, $vf0, Q\n\t" \
        "vadd.w $vf1, $vf1, $vf16\n\t" \
        "vminiw.w $vf1, $vf1, $vf16w\n\t" \
        "vmaxy.w $vf1, $vf1, $vf16y\n\t" \
        "vaddz.w $vf2, $vf2, $vf17z\n\t" \
        "vminiw.w $vf2, $vf2, $vf17w\n\t" \
        "vmaxx.w $vf2, $vf2, $vf0x\n\t" \
        "vmulx.w $vf2, $vf2, $vf18x\n\t" \
        "vmr32.z $vf1, $vf2\n\t" \
        "sqc2 $vf29, 0x0($7)\n\t" \
        "sqc2 $vf1, 0x0($6)\n\t" \
        "5:\n\t" \
        "addi $10, $10, -0x1\n\t" \
        "addiu $8, $8, 0x6\n\t" \
        "addiu $6, $6, 0x10\n\t" \
        "bgtz $10, 3b\n\t" \
        "addiu $7, $7, 0x10\n\t" \
        "b 99f\n\t" \
        "nop\n\t" \
        "6:\n\t" \
        "lqc2 $vf20, 0x0($2)\n\t" \
        "lqc2 $vf21, 0x10($2)\n\t" \
        "lqc2 $vf22, 0x20($2)\n\t" \
        "lqc2 $vf23, 0x30($2)\n\t" \
        "blez $10, 99f\n\t" \
        "7:\n\t" \
        "lh $2, 0x4($8)\n\t" \
        "and $2, $2, $9\n\t" \
        "lh $3, 0x2($8)\n\t" \
        "lh $4, 0x0($8)\n\t" \
        "and $4, $4, $9\n\t" \
        "dsll32 $3, $3, 0\n\t" \
        "or $3, $3, $4\n\t" \
        "pcpyld $2, $2, $3\n\t" \
        "qmtc2.ni $2, $vf29\n\t" \
        "vitof0.xyz $vf28, $vf29\n\t" \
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
        "b 9f\n\t" \
        "8:\n\t" \
        "vmulx.w $vf2, $vf31, $vf17x\n\t" \
        "vmulx.w $vf1, $vf31, $vf16x\n\t" \
        "vmulax.xyzw ACC, $vf20, $vf28x\n\t" \
        "vmadday.xyzw ACC, $vf21, $vf28y\n\t" \
        "vmaddaz.xyzw ACC, $vf22, $vf28z\n\t" \
        "vmaddw.xyzw $vf30, $vf23, $vf28w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf29, $vf31, Q\n\t" \
        "vmulq.w $vf29, $vf0, Q\n\t" \
        "vdiv Q, $vf0w, $vf30w\n\t" \
        "vadd.w $vf1, $vf1, $vf16\n\t" \
        "vminiw.w $vf1, $vf1, $vf16w\n\t" \
        "vmaxy.w $vf1, $vf1, $vf16y\n\t" \
        "vwaitq\n\t" \
        "vmulq.z $vf29, $vf30, Q\n\t" \
        "vaddz.w $vf2, $vf2, $vf17z\n\t" \
        "vminiw.w $vf2, $vf2, $vf17w\n\t" \
        "vmaxx.w $vf2, $vf2, $vf0x\n\t" \
        "vmulx.w $vf2, $vf2, $vf18x\n\t" \
        "vmr32.z $vf1, $vf2\n\t" \
        "sqc2 $vf29, 0x0($7)\n\t" \
        "sqc2 $vf1, 0x0($6)\n\t" \
        "9:\n\t" \
        "addi $10, $10, -0x1\n\t" \
        "addiu $8, $8, 0x6\n\t" \
        "addiu $6, $6, 0x10\n\t" \
        "bgtz $10, 7b\n\t" \
        "addiu $7, $7, 0x10\n\t" \
        "99:\n\t" \
        ".set reorder\n\t" \
        : : "r"(omd), "r"(req), "r"(spr), "r"(fog_tab), \
            "i"(offsetof(OmdH, vc)), \
            "i"(offsetof(OpMdDrawReq, matrix)), \
            "i"(offsetof(OpMdDrawReq, geometry.points)), \
            "i"(offsetof(OpMdDrawReq, secondMatrix)), \
            "i"(offsetof(ModelRenderScratch, vertices)), \
            "i"(offsetof(ModelRenderScratch, fog)) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "memory")

/* INLINE_ASM: Clip, project and emit fogged untextured triangles as GIF packets. Evidence: vnop padding for VU0
 * pipeline hazards; .set noreorder with hand-filled delay slots; trapping add/addi; MMI/128-bit and COP2 macro-mode
 * instructions. Borrows $16-$18 across the loop and saves/restores them at 0x3D0-0x3F0(spr).
 * The counter of drawn faces is an operand of the four fog blocks: their text loads it, adds the faces of the packet and stores it. */
#define OP_MD_DRAW_FOG_TRI_UNTEX(prim, count, spr, vtx_buf, fog_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%3)\n\t" \
        "daddu $17, %4, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_FROM_ASM(%3, "addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 8f\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %3, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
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
        "bgez $2, 4f\n\t" \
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
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_TRI_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "qmtc2.ni $2, $vf4\n\t" \
        "qmtc2.ni $3, $vf5\n\t" \
        "qmtc2.ni $4, $vf6\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, %5\n\t" \
        "add $3, $3, %5\n\t" \
        "add $4, $4, %5\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        OP_MD_LOAD_SHADING_FROM_ASM(%3, OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf4, $vf4\n\t" \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vmul.xyzw $vf1, $vf4, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf6, $vf10\n\t" \
        "vmulz.xyzw $vf1, $vf1, $vf22z\n\t" \
        "vmulz.xyzw $vf2, $vf2, $vf23z\n\t" \
        "vmulz.xyzw $vf3, $vf3, $vf24z\n\t" \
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
        "sqc2 $vf1, 0x0($15)\n\t" \
        "sqc2 $vf2, 0x20($15)\n\t" \
        "sqc2 $vf3, 0x40($15)\n\t" \
        "vmove.w $vf15, $vf22\n\t" \
        "vmove.w $vf16, $vf23\n\t" \
        "vmove.w $vf17, $vf24\n\t" \
        "vftoi4.xyzw $vf15, $vf15\n\t" \
        "vftoi4.xyzw $vf16, $vf16\n\t" \
        "vftoi4.xyzw $vf17, $vf17\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "sqc2 $vf15, 0x10($15)\n\t" \
        "sqc2 $vf16, 0x30($15)\n\t" \
        "sqc2 $vf17, 0x50($15)\n\t" \
        "addi $15, $15, 0x60\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "4:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdG3) \
        "bgez $2, 5f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %3, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "6:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 6b\n\t" \
        "lbu $6, 0x17($4)\n\t" \
        "srl $6, $6, 4\n\t" \
        "multu $6, $14\n\t" \
        "sb $14, 0x10($4)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "mflo $6\n\t" \
        "addi $6, $6, 0x1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 7f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "7:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "8:\n\t" \
        OP_MD_LOAD_S012_ASM(%3, OP_MD_OFFSET_savedS2) \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->triangles) : "r"(spr), "r"(vtx_buf), "r"(fog_buf) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: Clip, project and emit fogged textured triangles as GIF packets. Evidence: vnop padding for VU0 pipeline
 * hazards; .set noreorder with hand-filled delay slots; trapping add/addi; MMI/128-bit and COP2 macro-mode
 * instructions. Borrows $16-$18 across the loop and saves/restores them at 0x3D0-0x3F0(spr). */
#define OP_MD_DRAW_FOG_TRI_TEX(prim, count, spr, vtx_buf, fog_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%3)\n\t" \
        "daddu $17, %4, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_FROM_ASM(%3, "addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 8f\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %3, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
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
        "bgez $2, 4f\n\t" \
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
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_TRI_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "qmtc2.ni $2, $vf4\n\t" \
        "qmtc2.ni $3, $vf5\n\t" \
        "qmtc2.ni $4, $vf6\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, %5\n\t" \
        "add $3, $3, %5\n\t" \
        "add $4, $4, %5\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        OP_MD_LOAD_SHADING_FROM_ASM(%3, OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf4, $vf4\n\t" \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vmul.xyzw $vf1, $vf4, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf6, $vf10\n\t" \
        "vmulz.xyzw $vf1, $vf1, $vf22z\n\t" \
        "vmulz.xyzw $vf2, $vf2, $vf23z\n\t" \
        "vmulz.xyzw $vf3, $vf3, $vf24z\n\t" \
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
        "lq $6, " OP_MD_SPR(shadingColor) "+16(%3)\n\t" \
        OP_MD_LOAD_TRI_UV \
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
        "vmove.w $vf15, $vf22\n\t" \
        "vmove.w $vf16, $vf23\n\t" \
        "vmove.w $vf17, $vf24\n\t" \
        "vftoi4.xyzw $vf15, $vf15\n\t" \
        "vftoi4.xyzw $vf16, $vf16\n\t" \
        "vftoi4.xyzw $vf17, $vf17\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "sqc2 $vf15, 0x20($15)\n\t" \
        "sqc2 $vf16, 0x50($15)\n\t" \
        "sqc2 $vf17, 0x80($15)\n\t" \
        "addi $15, $15, 0x90\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "4:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdGT3) \
        "bgez $2, 5f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %3, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "6:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 6b\n\t" \
        "lbu $6, 0x17($4)\n\t" \
        "srl $6, $6, 4\n\t" \
        "multu $6, $14\n\t" \
        "sb $14, 0x10($4)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "mflo $6\n\t" \
        "addi $6, $6, 0x1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 7f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "7:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "8:\n\t" \
        OP_MD_LOAD_S012_ASM(%3, OP_MD_OFFSET_savedS2) \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->triangles) : "r"(spr), "r"(vtx_buf), "r"(fog_buf) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: Clip, project and emit fogged untextured quads as GIF packets. Evidence: vnop padding for VU0 pipeline
 * hazards; .set noreorder with hand-filled delay slots; trapping add/addi; MMI/128-bit and COP2 macro-mode
 * instructions. Borrows $16-$18 across the loop and saves/restores them at 0x3D0-0x3F0(spr). */
#define OP_MD_DRAW_FOG_QUAD_UNTEX(prim, count, spr, vtx_buf, fog_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%3)\n\t" \
        "daddu $17, %4, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_FROM_ASM(%3, "addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 8f\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %3, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "add $5, $5, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "lqc2 $vf18, 0x0($5)\n\t" \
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
        "bgez $2, 4f\n\t" \
        "nop\n\t" \
        "3:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vsub.xyz $vf4, $vf18, $vf27\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmax.xyz $vf5, $vf5, $vf4\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        "vmini.xyz $vf6, $vf6, $vf4\n\t" \
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_QUAD_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlb $5, $0, $5\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "qmtc2.ni $2, $vf5\n\t" \
        "qmtc2.ni $3, $vf6\n\t" \
        "qmtc2.ni $4, $vf7\n\t" \
        "qmtc2.ni $5, $vf8\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, %5\n\t" \
        "add $3, $3, %5\n\t" \
        "add $4, $4, %5\n\t" \
        "add $5, $5, %5\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        "lqc2 $vf25, 0x0($5)\n\t" \
        OP_MD_LOAD_SHADING_FROM_ASM(%3, OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vitof0.xyzw $vf7, $vf7\n\t" \
        "vitof0.xyzw $vf8, $vf8\n\t" \
        "vmul.xyzw $vf1, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf6, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf7, $vf10\n\t" \
        "vmul.xyzw $vf4, $vf8, $vf10\n\t" \
        "vmulz.xyzw $vf1, $vf1, $vf22z\n\t" \
        "vmulz.xyzw $vf2, $vf2, $vf23z\n\t" \
        "vmulz.xyzw $vf3, $vf3, $vf24z\n\t" \
        "vmulz.xyzw $vf4, $vf4, $vf25z\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vadd.xyzw $vf4, $vf4, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmini.xyzw $vf4, $vf4, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vmax.xyzw $vf4, $vf4, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "vftoi0.xyzw $vf4, $vf4\n\t" \
        "sqc2 $vf1, 0x0($15)\n\t" \
        "sqc2 $vf2, 0x20($15)\n\t" \
        "sqc2 $vf3, 0x40($15)\n\t" \
        "sqc2 $vf4, 0x60($15)\n\t" \
        "vmove.w $vf15, $vf22\n\t" \
        "vmove.w $vf16, $vf23\n\t" \
        "vmove.w $vf17, $vf24\n\t" \
        "vmove.w $vf18, $vf25\n\t" \
        "vftoi4.xyzw $vf15, $vf15\n\t" \
        "vftoi4.xyzw $vf16, $vf16\n\t" \
        "vftoi4.xyzw $vf17, $vf17\n\t" \
        "vftoi4.xyzw $vf18, $vf18\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "qmfc2.ni $5, $vf18\n\t" \
        "sqc2 $vf15, 0x10($15)\n\t" \
        "sqc2 $vf16, 0x30($15)\n\t" \
        "sqc2 $vf17, 0x50($15)\n\t" \
        "sqc2 $vf18, 0x70($15)\n\t" \
        "lw $6, 0x1C($15)\n\t" \
        "lw $7, 0x3C($15)\n\t" \
        "ori $6, $6, 0x8000\n\t" \
        "ori $7, $7, 0x8000\n\t" \
        "sw $6, 0x1C($15)\n\t" \
        "sw $7, 0x3C($15)\n\t" \
        "addi $15, $15, 0x80\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "4:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdG4) \
        "bgez $2, 5f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %3, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "6:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 6b\n\t" \
        "lbu $6, 0x17($4)\n\t" \
        "srl $6, $6, 4\n\t" \
        "multu $6, $14\n\t" \
        "sb $14, 0x10($4)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "mflo $6\n\t" \
        "addi $6, $6, 0x1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 7f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "7:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "8:\n\t" \
        OP_MD_LOAD_S012_ASM(%3, OP_MD_OFFSET_savedS2) \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->quads) : "r"(spr), "r"(vtx_buf), "r"(fog_buf) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: Clip, project and emit fogged textured quads as GIF packets. Evidence: vnop padding for VU0 pipeline
 * hazards; .set noreorder with hand-filled delay slots; trapping add/addi; MMI/128-bit and COP2 macro-mode
 * instructions. Borrows $16-$18 across the loop and saves/restores them at 0x3D0-0x3F0(spr). */
#define OP_MD_DRAW_FOG_QUAD_TEX(prim, count, spr, vtx_buf, fog_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%3)\n\t" \
        "daddu $17, %4, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_FROM_ASM(%3, "addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 8f\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %3, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "add $5, $5, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "lqc2 $vf18, 0x0($5)\n\t" \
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
        "bgez $2, 4f\n\t" \
        "nop\n\t" \
        "3:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vsub.xyz $vf4, $vf18, $vf27\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmax.xyz $vf5, $vf5, $vf4\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        "vmini.xyz $vf6, $vf6, $vf4\n\t" \
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_QUAD_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlb $5, $0, $5\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "qmtc2.ni $2, $vf5\n\t" \
        "qmtc2.ni $3, $vf6\n\t" \
        "qmtc2.ni $4, $vf7\n\t" \
        "qmtc2.ni $5, $vf8\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, %5\n\t" \
        "add $3, $3, %5\n\t" \
        "add $4, $4, %5\n\t" \
        "add $5, $5, %5\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        "lqc2 $vf25, 0x0($5)\n\t" \
        OP_MD_LOAD_SHADING_FROM_ASM(%3, OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vitof0.xyzw $vf7, $vf7\n\t" \
        "vitof0.xyzw $vf8, $vf8\n\t" \
        "vmul.xyzw $vf1, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf6, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf7, $vf10\n\t" \
        "vmul.xyzw $vf4, $vf8, $vf10\n\t" \
        "vmulz.xyzw $vf1, $vf1, $vf22z\n\t" \
        "vmulz.xyzw $vf2, $vf2, $vf23z\n\t" \
        "vmulz.xyzw $vf3, $vf3, $vf24z\n\t" \
        "vmulz.xyzw $vf4, $vf4, $vf25z\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vadd.xyzw $vf4, $vf4, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmini.xyzw $vf4, $vf4, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vmax.xyzw $vf4, $vf4, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "vftoi0.xyzw $vf4, $vf4\n\t" \
        "sqc2 $vf1, 0x10($15)\n\t" \
        "sqc2 $vf2, 0x40($15)\n\t" \
        "sqc2 $vf3, 0x70($15)\n\t" \
        "sqc2 $vf4, 0xA0($15)\n\t" \
        "lq $6, " OP_MD_SPR(shadingColor) "+16(%3)\n\t" \
        OP_MD_LOAD_QUAD_UV \
        "and $2, $2, $10\n\t" \
        "and $3, $3, $10\n\t" \
        "and $4, $4, $10\n\t" \
        "and $5, $5, $10\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "psllw $2, $2, 16\n\t" \
        "psllw $3, $3, 16\n\t" \
        "psllw $4, $4, 16\n\t" \
        "psllw $5, $5, 16\n\t" \
        "psraw $2, $2, 16\n\t" \
        "psraw $3, $3, 16\n\t" \
        "psraw $4, $4, 16\n\t" \
        "psraw $5, $5, 16\n\t" \
        "pcpyld $2, $12, $2\n\t" \
        "pcpyld $3, $12, $3\n\t" \
        "pcpyld $4, $12, $4\n\t" \
        "pcpyld $5, $12, $5\n\t" \
        "paddw $2, $2, $6\n\t" \
        "paddw $3, $3, $6\n\t" \
        "paddw $4, $4, $6\n\t" \
        "paddw $5, $5, $6\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "qmtc2.ni $5, $vf4\n\t" \
        "vitof12.xyz $vf1, $vf1\n\t" \
        "vitof12.xyz $vf2, $vf2\n\t" \
        "vitof12.xyz $vf3, $vf3\n\t" \
        "vitof12.xyz $vf4, $vf4\n\t" \
        "vmulw.xyz $vf5, $vf1, $vf15w\n\t" \
        "vmulw.xyz $vf6, $vf2, $vf16w\n\t" \
        "vmulw.xyz $vf7, $vf3, $vf17w\n\t" \
        "vmulw.xyz $vf8, $vf4, $vf18w\n\t" \
        "sqc2 $vf5, 0x0($15)\n\t" \
        "sqc2 $vf6, 0x30($15)\n\t" \
        "sqc2 $vf7, 0x60($15)\n\t" \
        "sqc2 $vf8, 0x90($15)\n\t" \
        "vmove.w $vf15, $vf22\n\t" \
        "vmove.w $vf16, $vf23\n\t" \
        "vmove.w $vf17, $vf24\n\t" \
        "vmove.w $vf18, $vf25\n\t" \
        "vftoi4.xyzw $vf15, $vf15\n\t" \
        "vftoi4.xyzw $vf16, $vf16\n\t" \
        "vftoi4.xyzw $vf17, $vf17\n\t" \
        "vftoi4.xyzw $vf18, $vf18\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "qmfc2.ni $5, $vf18\n\t" \
        "sqc2 $vf15, 0x20($15)\n\t" \
        "sqc2 $vf16, 0x50($15)\n\t" \
        "sqc2 $vf17, 0x80($15)\n\t" \
        "sqc2 $vf18, 0xB0($15)\n\t" \
        "lw $6, 0x2C($15)\n\t" \
        "lw $7, 0x5C($15)\n\t" \
        "ori $6, $6, 0x8000\n\t" \
        "ori $7, $7, 0x8000\n\t" \
        "sw $6, 0x2C($15)\n\t" \
        "sw $7, 0x5C($15)\n\t" \
        "addi $15, $15, 0xC0\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "4:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdGT4) \
        "bgez $2, 5f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %3, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "6:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 6b\n\t" \
        "lbu $6, 0x17($4)\n\t" \
        "srl $6, $6, 4\n\t" \
        "multu $6, $14\n\t" \
        "sb $14, 0x10($4)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "mflo $6\n\t" \
        "addi $6, $6, 0x1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 7f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "7:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "8:\n\t" \
        OP_MD_LOAD_S012_ASM(%3, OP_MD_OFFSET_savedS2) \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->quads) : "r"(spr), "r"(vtx_buf), "r"(fog_buf) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: Scroll texture UVs for OT-buffered model primitives. Evidence: MMI/128-bit instructions (sq, dsll/dsra),
 * trapping add, and hand-scheduled 64-bit division sequence. */
#define OP_MD_OT_UV_SCROLL(spr, tex_tab, scroll_u, scroll_v) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        ".set noat\n\t" \
        "sq $0, %5(%0)\n\t" \
        "ld $2, " OP_MD_SPR(tex0) "(%0)\n\t" \
        "dsra $2, $2, 24\n\t" \
        "andi $3, $2, 0x3C\n\t" \
        "dsra $2, $2, 4\n\t" \
        "andi $4, $2, 0x3C\n\t" \
        "add $3, $3, %1\n\t" \
        "add $4, $4, %2\n\t" \
        "lw $3, 0x0($3)\n\t" \
        "lw $4, 0x0($4)\n\t" \
        "dsll $5, $3, 16\n\t" \
        "bnez $5, 1f\n\t" \
        "div $0, %3, $5\n\t" \
        "break 0, 7\n\t" \
        "1:\n\t" \
        "addiu $1, $0, -0x1\n\t" \
        "bne $5, $1, 2f\n\t" \
        "lui $1, 0x8000\n\t" \
        "bne %3, $1, 2f\n\t" \
        "nop\n\t" \
        "break 0, 6\n\t" \
        "2:\n\t" \
        "mflo %3\n\t" \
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
        "sw $5, %5(%0)\n\t" \
        "dsll $5, $4, 16\n\t" \
        "bnez $5, 5f\n\t" \
        "div $0, %4, $5\n\t" \
        "break 0, 7\n\t" \
        "5:\n\t" \
        "addiu $1, $0, -0x1\n\t" \
        "bne $5, $1, 6f\n\t" \
        "lui $1, 0x8000\n\t" \
        "bne %4, $1, 6f\n\t" \
        "nop\n\t" \
        "break 0, 6\n\t" \
        "6:\n\t" \
        "mflo %4\n\t" \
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
        "sw $5, %6(%0)\n\t" \
        ".set at\n\t" \
        ".set reorder\n\t" \
        : : "r"(spr), "r"(tex_tab), "r"(tex_tab), "r"(scroll_u), "r"(scroll_v), \
            "i"(offsetof(ModelRenderScratch, state.shading.uvScroll[0])), \
            "i"(offsetof(ModelRenderScratch, state.shading.uvScroll[1])) \
        : "$1", "$2", "$3", "$4", "$5", "memory")

/* INLINE_ASM: Initialise scratchpad OT buffers and kick the initial GS state packet over SPR-to-RAM DMA. Evidence:
 * .set noreorder with hand-filled delay slots, trapping add/addi, and MMI/128-bit lq/sq. */
#define OP_MD_INIT_ONE8_OT(spr) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "1:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 1b\n\t" \
        "addiu $3, $0, 0x7\n\t" \
        "sw $3, 0x20($2)\n\t" \
        "lw $4, %1(%0)\n\t" \
        "sw $4, 0x10($2)\n\t" \
        "addiu $5, %3, " OP_MD_SPR(chainTag) "\n\t" \
        "sw $5, 0x80($2)\n\t" \
        "addiu $6, $0, 0x100\n\t" \
        "sw $6, 0x0($2)\n\t" \
        "sq $0, " OP_MD_SPR(dmaStart) "(%4)\n\t" \
        "sw $4, " OP_MD_SPR(dmaStart) "(%5)\n\t" \
        "sll $3, $3, 4\n\t" \
        "add $3, $3, $4\n\t" \
        "sw $3, %1(%6)\n\t" \
        "lw $2, %2(%7)\n\t" \
        "lqc2 $vf1, 0x30($2)\n\t" \
        "vdiv Q, $vf0w, $vf1w\n\t" \
        "vwaitq\n\t" \
        "vmulq.z $vf2, $vf1, Q\n\t" \
        "vftoi4.z $vf2, $vf2\n\t" \
        "qmfc2.ni $2, $vf2\n\t" \
        "pexew $2, $2\n\t" \
        "addiu $3, $0, 0x3000\n\t" \
        "pdivw $2, $3\n\t" \
        "lw $7, " OP_MD_SPR(orderingTable) "(%8)\n\t" \
        "pmflo $2\n\t" \
        "sltiu $3, $2, 0x1000\n\t" \
        "bnez $3, 3f\n\t" \
        "slt $4, $2, $0\n\t" \
        "bnez $4, 2f\n\t" \
        "addiu $2, $0, 0xFFF\n\t" \
        "b 3f\n\t" \
        "nop\n\t" \
        "2:\n\t" \
        "daddu $2, $0, $0\n\t" \
        "3:\n\t" \
        "sll $2, $2, 4\n\t" \
        "add $7, $7, $2\n\t" \
        "sw $7, " OP_MD_SPR(bucket) "(%9)\n\t" \
        ".set reorder\n\t" \
        : : "r"(spr), \
            "i"(offsetof(ModelRenderScratch, state.request.packet)), \
            "i"(offsetof(ModelRenderScratch, state.request.secondMatrix)), \
            "r"(spr), "r"(spr), "r"(spr), "r"(spr), "r"(spr), "r"(spr), "r"(spr) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "memory")

/* INLINE_ASM: Flush remaining OT-buffered primitives and wait for SPR-to-RAM DMA completion. Evidence: .set noreorder
 * with hand-filled delay slots, trapping add/addi, and MMI/128-bit lq/sq. */
#define OP_MD_FLUSH_ONE8_OT(spr) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        ".set noat\n\t" \
        "lw $6, %1(%0)\n\t" \
        "lw $5, " OP_MD_SPR(primitiveStart) "(%0)\n\t" \
        "sub $2, $6, $5\n\t" \
        "lhu $7, " OP_MD_SPR(packetBytes) "(%0)\n\t" \
        "bnez $7, 1f\n\t" \
        "div $0, $2, $7\n\t" \
        "break 0, 7\n\t" \
        "1:\n\t" \
        "addiu $1, $0, -0x1\n\t" \
        "bne $7, $1, 2f\n\t" \
        "lui $1, 0x8000\n\t" \
        "bne $2, $1, 2f\n\t" \
        "nop\n\t" \
        "break 0, 6\n\t" \
        "2:\n\t" \
        "mflo $2\n\t" \
        "mflo $2\n\t" \
        "beq $0, $2, 4f\n\t" \
        "lui $7, 0x1000\n\t" \
        "ori $7, $7, 0xd000\n\t" \
        "3:\n\t" \
        "lw $3, 0x0($7)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 3b\n\t" \
        "lw $4, " OP_MD_SPR(dmaStart) "(%0)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "sub $2, $6, $4\n\t" \
        "srl $2, $2, 4\n\t" \
        "addi $2, $2, -0x1\n\t" \
        "sw $2, 0x0($4)\n\t" \
        "addiu $2, $0, 0x2000\n\t" \
        "sh $2, 0x2($4)\n\t" \
        "lw $2, " OP_MD_SPR(bucket) "(%0)\n\t" \
        "lw $3, 0x8($2)\n\t" \
        "sw $4, 0x8($2)\n\t" \
        "addiu $2, $2, 0x10\n\t" \
        "sw $4, 0x4($3)\n\t" \
        "sw $2, 0x4($4)\n\t" \
        "4:\n\t" \
        "nop\n\t" \
        ".set at\n\t" \
        ".set reorder\n\t" \
        : : "r"(spr), \
            "i"(offsetof(ModelRenderScratch, state.request.packet)) \
        : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "memory")

/* INLINE_ASM: Clip, project and emit fogged untextured triangles into OT buffers. Evidence: vnop padding for VU0
 * pipeline hazards; .set noreorder with hand-filled delay slots; trapping add/addi; MMI/128-bit and COP2 macro-mode
 * instructions. Borrows $16-$18 across the loop and saves/restores them at 0x3D0-0x3F0(spr).
 * The counter of drawn faces is an operand: the text loads it, adds the faces of the packet and stores it. */
#define OP_MD_DRAW_ONE8_FOG_TRI_UNTEX(prim, count, spr, vtx_buf, fog_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
            ".set noat\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%3)\n\t" \
        "daddu $17, %4, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_FROM_ASM(%3, "") \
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
        "lw $3, " OP_MD_SPR(packet) "(%3)\n\t" \
        "sw $3, " OP_MD_SPR(primitiveStart) "(%3)\n\t" \
        "addiu $3, $3, 0x10\n\t" \
        "sw $3, " OP_MD_SPR(packet) "(%3)\n\t" \
        "1:\n\t" \
        "beqz %1, 11f\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "sll $3, $13, 12\n\t" \
        "add $15, %3, $3\n\t" \
        "addi $15, $15, 0x800\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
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
        "bgez $2, 4f\n\t" \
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
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_TRI_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "qmtc2.ni $2, $vf4\n\t" \
        "qmtc2.ni $3, $vf5\n\t" \
        "qmtc2.ni $4, $vf6\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, %5\n\t" \
        "add $3, $3, %5\n\t" \
        "add $4, $4, %5\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        OP_MD_LOAD_SHADING_FROM_ASM(%3, OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf4, $vf4\n\t" \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vmul.xyzw $vf1, $vf4, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf6, $vf10\n\t" \
        "vmulz.xyzw $vf1, $vf1, $vf22z\n\t" \
        "vmulz.xyzw $vf2, $vf2, $vf23z\n\t" \
        "vmulz.xyzw $vf3, $vf3, $vf24z\n\t" \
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
        "sqc2 $vf1, 0x0($15)\n\t" \
        "sqc2 $vf2, 0x20($15)\n\t" \
        "sqc2 $vf3, 0x40($15)\n\t" \
        "vmove.w $vf15, $vf22\n\t" \
        "vmove.w $vf16, $vf23\n\t" \
        "vmove.w $vf17, $vf24\n\t" \
        "vftoi4.xyzw $vf15, $vf15\n\t" \
        "vftoi4.xyzw $vf16, $vf16\n\t" \
        "vftoi4.xyzw $vf17, $vf17\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "sqc2 $vf15, 0x10($15)\n\t" \
        "sqc2 $vf16, 0x30($15)\n\t" \
        "sqc2 $vf17, 0x50($15)\n\t" \
        "addi $15, $15, 0x60\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "4:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdG3) \
        "bgez $2, 5f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 12\n\t" \
        "add $4, %3, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "6:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 6b\n\t" \
        "lhu $6, " OP_MD_SPR(packetQwords) "(%3)\n\t" \
        "multu $6, $14\n\t" \
        "sw $4, 0x80($2)\n\t" \
        "lw $5, " OP_MD_SPR(packet) "(%3)\n\t" \
        "sw $5, 0x10($2)\n\t" \
        "mflo $6\n\t" \
        "sw $6, 0x20($2)\n\t" \
        "sll $6, $6, 4\n\t" \
        "add $6, $6, $5\n\t" \
        "sw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "addiu $4, $0, 0x100\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "lw $3, " OP_MD_SPR(dmaStart) "(%3)\n\t" \
        "sub $4, $6, $3\n\t" \
        "lui $7, 0xf\n\t" \
        "sltu $7, $4, $7\n\t" \
        "bnez $7, 1b\n\t" \
        "nop\n\t" \
        "lw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "lw $5, " OP_MD_SPR(primitiveStart) "(%3)\n\t" \
        "sub $2, $6, $5\n\t" \
        "lhu $7, " OP_MD_SPR(packetBytes) "(%3)\n\t" \
        "bnez $7, 7f\n\t" \
        "div $0, $2, $7\n\t" \
        "break 0, 7\n\t" \
        "7:\n\t" \
        "addiu $1, $0, -0x1\n\t" \
        "bne $7, $1, 8f\n\t" \
        "lui $1, 0x8000\n\t" \
        "bne $2, $1, 8f\n\t" \
        "nop\n\t" \
        "break 0, 6\n\t" \
        "8:\n\t" \
        "mflo $2\n\t" \
        "mflo $2\n\t" \
        "beq $0, $2, 10f\n\t" \
        "lui $7, 0x1000\n\t" \
        "ori $7, $7, 0xd000\n\t" \
        "9:\n\t" \
        "lw $3, 0x0($7)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 9b\n\t" \
        "lq $3, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "sq $3, 0x0($5)\n\t" \
        "ori $2, $2, 0x8000\n\t" \
        "sw $2, 0x0($5)\n\t" \
        "lw $4, " OP_MD_SPR(dmaStart) "(%3)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "sub $2, $6, $4\n\t" \
        "srl $2, $2, 4\n\t" \
        "addi $2, $2, -0x1\n\t" \
        "sw $2, 0x0($4)\n\t" \
        "addiu $2, $0, 0x2000\n\t" \
        "sh $2, 0x2($4)\n\t" \
        "lw $2, " OP_MD_SPR(bucket) "(%3)\n\t" \
        "lw $3, 0x8($2)\n\t" \
        "sw $4, 0x8($2)\n\t" \
        "addiu $2, $2, 0x10\n\t" \
        "sw $4, 0x4($3)\n\t" \
        "sw $2, 0x4($4)\n\t" \
        "sw $6, " OP_MD_SPR(dmaStart) "(%3)\n\t" \
        "addiu $6, $6, 0x10\n\t" \
        "sw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "10:\n\t" \
        "nop\n\t" \
        "b 2b\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "11:\n\t" \
        "lw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "lw $5, " OP_MD_SPR(primitiveStart) "(%3)\n\t" \
        "sub $2, $6, $5\n\t" \
        "lhu $7, " OP_MD_SPR(packetBytes) "(%3)\n\t" \
        "bnez $7, 12f\n\t" \
        "div $0, $2, $7\n\t" \
        "break 0, 7\n\t" \
        "12:\n\t" \
        "addiu $1, $0, -0x1\n\t" \
        "bne $7, $1, 13f\n\t" \
        "lui $1, 0x8000\n\t" \
        "bne $2, $1, 13f\n\t" \
        "nop\n\t" \
        "break 0, 6\n\t" \
        "13:\n\t" \
        "mflo $2\n\t" \
        "mflo $2\n\t" \
        "bne $0, $2, 14f\n\t" \
        "nop\n\t" \
        "sw $5, " OP_MD_SPR(packet) "(%3)\n\t" \
        "b 16f\n\t" \
        "14:\n\t" \
        "lui $7, 0x1000\n\t" \
        "ori $7, $7, 0xD000\n\t" \
        "15:\n\t" \
        "lw $3, 0x0($7)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 15b\n\t" \
        "lq $3, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "sq $3, 0x0($5)\n\t" \
        "ori $2, $2, 0x8000\n\t" \
        "sw $2, 0x0($5)\n\t" \
        "16:\n\t" \
        OP_MD_LOAD_S012_ASM(%6, OP_MD_OFFSET_savedS2) \
        ".set at\n\t" \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->triangles) : "r"(spr), "r"(vtx_buf), "r"(fog_buf), "r"(spr) \
        : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: Clip, project and emit fogged textured triangles into OT buffers. Evidence: vnop padding for VU0
 * pipeline hazards; .set noreorder with hand-filled delay slots; trapping add/addi; MMI/128-bit and COP2 macro-mode
 * instructions. Borrows $16-$18 across the loop and saves/restores them at 0x3D0-0x3F0(spr).
 * The counter of drawn faces is an operand: the text loads it, adds the faces of the packet and stores it. */
#define OP_MD_DRAW_ONE8_FOG_TRI_TEX(prim, count, spr, vtx_buf, fog_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
            ".set noat\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%3)\n\t" \
        "daddu $17, %4, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_FROM_ASM(%3, "") \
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
        "lui $2, 0x2000\n\t" \
        "lw $3, " OP_MD_SPR(packet) "(%3)\n\t" \
        "or $4, $3, $2\n\t" \
        "lq $5, " OP_MD_SPR(adTag) "(%3)\n\t" \
        "lq $6, " OP_MD_SPR(tex0) "(%3)\n\t" \
        "sq $5, 0x0($4)\n\t" \
        "sq $6, 0x10($4)\n\t" \
        "addiu $3, $3, 0x20\n\t" \
        "sw $3, " OP_MD_SPR(primitiveStart) "(%3)\n\t" \
        "addiu $3, $3, 0x10\n\t" \
        "sw $3, " OP_MD_SPR(packet) "(%3)\n\t" \
        "1:\n\t" \
        "beqz %1, 11f\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "sll $3, $13, 12\n\t" \
        "add $15, %3, $3\n\t" \
        "addi $15, $15, 0x800\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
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
        "bgez $2, 4f\n\t" \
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
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_TRI_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "qmtc2.ni $2, $vf4\n\t" \
        "qmtc2.ni $3, $vf5\n\t" \
        "qmtc2.ni $4, $vf6\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, %5\n\t" \
        "add $3, $3, %5\n\t" \
        "add $4, $4, %5\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        OP_MD_LOAD_SHADING_FROM_ASM(%3, OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf4, $vf4\n\t" \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vmul.xyzw $vf1, $vf4, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf6, $vf10\n\t" \
        "vmulz.xyzw $vf1, $vf1, $vf22z\n\t" \
        "vmulz.xyzw $vf2, $vf2, $vf23z\n\t" \
        "vmulz.xyzw $vf3, $vf3, $vf24z\n\t" \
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
        "lq $6, " OP_MD_SPR(shadingColor) "+16(%3)\n\t" \
        OP_MD_LOAD_TRI_UV \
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
        "vmove.w $vf15, $vf22\n\t" \
        "vmove.w $vf16, $vf23\n\t" \
        "vmove.w $vf17, $vf24\n\t" \
        "vftoi4.xyzw $vf15, $vf15\n\t" \
        "vftoi4.xyzw $vf16, $vf16\n\t" \
        "vftoi4.xyzw $vf17, $vf17\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "sqc2 $vf15, 0x20($15)\n\t" \
        "sqc2 $vf16, 0x50($15)\n\t" \
        "sqc2 $vf17, 0x80($15)\n\t" \
        "addi $15, $15, 0x90\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "4:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdGT3) \
        "bgez $2, 5f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 12\n\t" \
        "add $4, %3, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "6:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 6b\n\t" \
        "lhu $6, " OP_MD_SPR(packetQwords) "(%3)\n\t" \
        "multu $6, $14\n\t" \
        "sw $4, 0x80($2)\n\t" \
        "lw $5, " OP_MD_SPR(packet) "(%3)\n\t" \
        "sw $5, 0x10($2)\n\t" \
        "mflo $6\n\t" \
        "sw $6, 0x20($2)\n\t" \
        "sll $6, $6, 4\n\t" \
        "add $6, $6, $5\n\t" \
        "sw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "addiu $4, $0, 0x100\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "lw $3, " OP_MD_SPR(dmaStart) "(%3)\n\t" \
        "sub $4, $6, $3\n\t" \
        "lui $7, 0xf\n\t" \
        "sltu $7, $4, $7\n\t" \
        "bnez $7, 1b\n\t" \
        "nop\n\t" \
        "lw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "lw $5, " OP_MD_SPR(primitiveStart) "(%3)\n\t" \
        "sub $2, $6, $5\n\t" \
        "lhu $7, " OP_MD_SPR(packetBytes) "(%3)\n\t" \
        "bnez $7, 7f\n\t" \
        "div $0, $2, $7\n\t" \
        "break 0, 7\n\t" \
        "7:\n\t" \
        "addiu $1, $0, -0x1\n\t" \
        "bne $7, $1, 8f\n\t" \
        "lui $1, 0x8000\n\t" \
        "bne $2, $1, 8f\n\t" \
        "nop\n\t" \
        "break 0, 6\n\t" \
        "8:\n\t" \
        "mflo $2\n\t" \
        "mflo $2\n\t" \
        "beq $0, $2, 10f\n\t" \
        "lui $7, 0x1000\n\t" \
        "ori $7, $7, 0xd000\n\t" \
        "9:\n\t" \
        "lw $3, 0x0($7)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 9b\n\t" \
        "lq $3, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "sq $3, 0x0($5)\n\t" \
        "ori $2, $2, 0x8000\n\t" \
        "sw $2, 0x0($5)\n\t" \
        "lw $4, " OP_MD_SPR(dmaStart) "(%3)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "sub $2, $6, $4\n\t" \
        "srl $2, $2, 4\n\t" \
        "addi $2, $2, -0x1\n\t" \
        "sw $2, 0x0($4)\n\t" \
        "addiu $2, $0, 0x2000\n\t" \
        "sh $2, 0x2($4)\n\t" \
        "lw $2, " OP_MD_SPR(bucket) "(%3)\n\t" \
        "lw $3, 0x8($2)\n\t" \
        "sw $4, 0x8($2)\n\t" \
        "addiu $2, $2, 0x10\n\t" \
        "sw $4, 0x4($3)\n\t" \
        "sw $2, 0x4($4)\n\t" \
        "sw $6, " OP_MD_SPR(dmaStart) "(%3)\n\t" \
        "addiu $6, $6, 0x10\n\t" \
        "sw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "10:\n\t" \
        "nop\n\t" \
        "b 2b\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "11:\n\t" \
        "lw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "lw $5, " OP_MD_SPR(primitiveStart) "(%3)\n\t" \
        "sub $2, $6, $5\n\t" \
        "lhu $7, " OP_MD_SPR(packetBytes) "(%3)\n\t" \
        "bnez $7, 12f\n\t" \
        "div $0, $2, $7\n\t" \
        "break 0, 7\n\t" \
        "12:\n\t" \
        "addiu $1, $0, -0x1\n\t" \
        "bne $7, $1, 13f\n\t" \
        "lui $1, 0x8000\n\t" \
        "bne $2, $1, 13f\n\t" \
        "nop\n\t" \
        "break 0, 6\n\t" \
        "13:\n\t" \
        "mflo $2\n\t" \
        "mflo $2\n\t" \
        "bne $0, $2, 14f\n\t" \
        "nop\n\t" \
        "sw $5, " OP_MD_SPR(packet) "(%3)\n\t" \
        "b 16f\n\t" \
        "14:\n\t" \
        "lui $7, 0x1000\n\t" \
        "ori $7, $7, 0xD000\n\t" \
        "15:\n\t" \
        "lw $3, 0x0($7)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 15b\n\t" \
        "lq $3, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "sq $3, 0x0($5)\n\t" \
        "ori $2, $2, 0x8000\n\t" \
        "sw $2, 0x0($5)\n\t" \
        "16:\n\t" \
        OP_MD_LOAD_S012_ASM(%6, OP_MD_OFFSET_savedS2) \
        ".set at\n\t" \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->triangles) : "r"(spr), "r"(vtx_buf), "r"(fog_buf), "r"(spr) \
        : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: Clip, project and emit fogged untextured quads into OT buffers. Evidence: vnop padding for VU0
 * pipeline hazards; .set noreorder with hand-filled delay slots; trapping add/addi; MMI/128-bit and COP2 macro-mode
 * instructions. Borrows $16-$18 across the loop and saves/restores them at 0x3D0-0x3F0(spr).
 * The counter of drawn faces is an operand: the text loads it, adds the faces of the packet and stores it. */
#define OP_MD_DRAW_ONE8_FOG_QUAD_UNTEX(prim, count, spr, vtx_buf, fog_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
            ".set noat\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%3)\n\t" \
        "daddu $17, %4, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_FROM_ASM(%3, "") \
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
        "lw $3, " OP_MD_SPR(packet) "(%3)\n\t" \
        "sw $3, " OP_MD_SPR(primitiveStart) "(%3)\n\t" \
        "addiu $3, $3, 0x10\n\t" \
        "sw $3, " OP_MD_SPR(packet) "(%3)\n\t" \
        "1:\n\t" \
        "beqz %1, 11f\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "sll $3, $13, 12\n\t" \
        "add $15, %3, $3\n\t" \
        "addi $15, $15, 0x800\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "add $5, $5, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "lqc2 $vf18, 0x0($5)\n\t" \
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
        "bgez $2, 4f\n\t" \
        "nop\n\t" \
        "3:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vsub.xyz $vf4, $vf18, $vf27\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmax.xyz $vf5, $vf5, $vf4\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        "vmini.xyz $vf6, $vf6, $vf4\n\t" \
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_QUAD_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlb $5, $0, $5\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "qmtc2.ni $2, $vf5\n\t" \
        "qmtc2.ni $3, $vf6\n\t" \
        "qmtc2.ni $4, $vf7\n\t" \
        "qmtc2.ni $5, $vf8\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, %5\n\t" \
        "add $3, $3, %5\n\t" \
        "add $4, $4, %5\n\t" \
        "add $5, $5, %5\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        "lqc2 $vf25, 0x0($5)\n\t" \
        OP_MD_LOAD_SHADING_FROM_ASM(%3, OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vitof0.xyzw $vf7, $vf7\n\t" \
        "vitof0.xyzw $vf8, $vf8\n\t" \
        "vmul.xyzw $vf1, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf6, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf7, $vf10\n\t" \
        "vmul.xyzw $vf4, $vf8, $vf10\n\t" \
        "vmulz.xyzw $vf1, $vf1, $vf22z\n\t" \
        "vmulz.xyzw $vf2, $vf2, $vf23z\n\t" \
        "vmulz.xyzw $vf3, $vf3, $vf24z\n\t" \
        "vmulz.xyzw $vf4, $vf4, $vf25z\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vadd.xyzw $vf4, $vf4, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmini.xyzw $vf4, $vf4, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vmax.xyzw $vf4, $vf4, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "vftoi0.xyzw $vf4, $vf4\n\t" \
        "sqc2 $vf1, 0x0($15)\n\t" \
        "sqc2 $vf2, 0x20($15)\n\t" \
        "sqc2 $vf3, 0x40($15)\n\t" \
        "sqc2 $vf4, 0x60($15)\n\t" \
        "vmove.w $vf15, $vf22\n\t" \
        "vmove.w $vf16, $vf23\n\t" \
        "vmove.w $vf17, $vf24\n\t" \
        "vmove.w $vf18, $vf25\n\t" \
        "vftoi4.xyzw $vf15, $vf15\n\t" \
        "vftoi4.xyzw $vf16, $vf16\n\t" \
        "vftoi4.xyzw $vf17, $vf17\n\t" \
        "vftoi4.xyzw $vf18, $vf18\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "qmfc2.ni $5, $vf18\n\t" \
        "sqc2 $vf15, 0x10($15)\n\t" \
        "sqc2 $vf16, 0x30($15)\n\t" \
        "sqc2 $vf17, 0x50($15)\n\t" \
        "sqc2 $vf18, 0x70($15)\n\t" \
        "lw $6, 0x1C($15)\n\t" \
        "lw $7, 0x3C($15)\n\t" \
        "ori $6, $6, 0x8000\n\t" \
        "ori $7, $7, 0x8000\n\t" \
        "sw $6, 0x1C($15)\n\t" \
        "sw $7, 0x3C($15)\n\t" \
        "addi $15, $15, 0x80\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "4:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdG4) \
        "bgez $2, 5f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 12\n\t" \
        "add $4, %3, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "6:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 6b\n\t" \
        "lhu $6, " OP_MD_SPR(packetQwords) "(%3)\n\t" \
        "multu $6, $14\n\t" \
        "sw $4, 0x80($2)\n\t" \
        "lw $5, " OP_MD_SPR(packet) "(%3)\n\t" \
        "sw $5, 0x10($2)\n\t" \
        "mflo $6\n\t" \
        "sw $6, 0x20($2)\n\t" \
        "sll $6, $6, 4\n\t" \
        "add $6, $6, $5\n\t" \
        "sw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "addiu $4, $0, 0x100\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "lw $3, " OP_MD_SPR(dmaStart) "(%3)\n\t" \
        "sub $4, $6, $3\n\t" \
        "lui $7, 0xf\n\t" \
        "sltu $7, $4, $7\n\t" \
        "bnez $7, 1b\n\t" \
        "nop\n\t" \
        "lw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "lw $5, " OP_MD_SPR(primitiveStart) "(%3)\n\t" \
        "sub $2, $6, $5\n\t" \
        "lhu $7, " OP_MD_SPR(packetBytes) "(%3)\n\t" \
        "bnez $7, 7f\n\t" \
        "div $0, $2, $7\n\t" \
        "break 0, 7\n\t" \
        "7:\n\t" \
        "addiu $1, $0, -0x1\n\t" \
        "bne $7, $1, 8f\n\t" \
        "lui $1, 0x8000\n\t" \
        "bne $2, $1, 8f\n\t" \
        "nop\n\t" \
        "break 0, 6\n\t" \
        "8:\n\t" \
        "mflo $2\n\t" \
        "mflo $2\n\t" \
        "beq $0, $2, 10f\n\t" \
        "lui $7, 0x1000\n\t" \
        "ori $7, $7, 0xd000\n\t" \
        "9:\n\t" \
        "lw $3, 0x0($7)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 9b\n\t" \
        "lq $3, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "sq $3, 0x0($5)\n\t" \
        "ori $2, $2, 0x8000\n\t" \
        "sw $2, 0x0($5)\n\t" \
        "lw $4, " OP_MD_SPR(dmaStart) "(%3)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "sub $2, $6, $4\n\t" \
        "srl $2, $2, 4\n\t" \
        "addi $2, $2, -0x1\n\t" \
        "sw $2, 0x0($4)\n\t" \
        "addiu $2, $0, 0x2000\n\t" \
        "sh $2, 0x2($4)\n\t" \
        "lw $2, " OP_MD_SPR(bucket) "(%3)\n\t" \
        "lw $3, 0x8($2)\n\t" \
        "sw $4, 0x8($2)\n\t" \
        "addiu $2, $2, 0x10\n\t" \
        "sw $4, 0x4($3)\n\t" \
        "sw $2, 0x4($4)\n\t" \
        "sw $6, " OP_MD_SPR(dmaStart) "(%3)\n\t" \
        "addiu $6, $6, 0x10\n\t" \
        "sw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "10:\n\t" \
        "nop\n\t" \
        "b 2b\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "11:\n\t" \
        "lw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "lw $5, " OP_MD_SPR(primitiveStart) "(%3)\n\t" \
        "sub $2, $6, $5\n\t" \
        "lhu $7, " OP_MD_SPR(packetBytes) "(%3)\n\t" \
        "bnez $7, 12f\n\t" \
        "div $0, $2, $7\n\t" \
        "break 0, 7\n\t" \
        "12:\n\t" \
        "addiu $1, $0, -0x1\n\t" \
        "bne $7, $1, 13f\n\t" \
        "lui $1, 0x8000\n\t" \
        "bne $2, $1, 13f\n\t" \
        "nop\n\t" \
        "break 0, 6\n\t" \
        "13:\n\t" \
        "mflo $2\n\t" \
        "mflo $2\n\t" \
        "bne $0, $2, 14f\n\t" \
        "nop\n\t" \
        "sw $5, " OP_MD_SPR(packet) "(%3)\n\t" \
        "b 16f\n\t" \
        "14:\n\t" \
        "lui $7, 0x1000\n\t" \
        "ori $7, $7, 0xD000\n\t" \
        "15:\n\t" \
        "lw $3, 0x0($7)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 15b\n\t" \
        "lq $3, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "sq $3, 0x0($5)\n\t" \
        "ori $2, $2, 0x8000\n\t" \
        "sw $2, 0x0($5)\n\t" \
        "16:\n\t" \
        OP_MD_LOAD_S012_ASM(%6, OP_MD_OFFSET_savedS2) \
        ".set at\n\t" \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->quads) : "r"(spr), "r"(vtx_buf), "r"(fog_buf), "r"(spr) \
        : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: Clip, project and emit fogged textured quads into OT buffers. Evidence: vnop padding for VU0
 * pipeline hazards; .set noreorder with hand-filled delay slots; trapping add/addi; MMI/128-bit and COP2 macro-mode
 * instructions. Borrows $16-$18 across the loop and saves/restores them at 0x3D0-0x3F0(spr).
 * The counter of drawn faces is an operand: the text loads it, adds the faces of the packet and stores it. */
#define OP_MD_DRAW_ONE8_FOG_QUAD_TEX(prim, count, spr, vtx_buf, fog_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
            ".set noat\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%3)\n\t" \
        "daddu $17, %4, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_FROM_ASM(%3, "") \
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
        "lui $2, 0x2000\n\t" \
        "lw $3, " OP_MD_SPR(packet) "(%3)\n\t" \
        "or $4, $3, $2\n\t" \
        "lq $5, " OP_MD_SPR(adTag) "(%3)\n\t" \
        "lq $6, " OP_MD_SPR(tex0) "(%3)\n\t" \
        "sq $5, 0x0($4)\n\t" \
        "sq $6, 0x10($4)\n\t" \
        "addiu $3, $3, 0x20\n\t" \
        "sw $3, " OP_MD_SPR(primitiveStart) "(%3)\n\t" \
        "addiu $3, $3, 0x10\n\t" \
        "sw $3, " OP_MD_SPR(packet) "(%3)\n\t" \
        "1:\n\t" \
        "beqz %1, 11f\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "sll $3, $13, 12\n\t" \
        "add $15, %3, $3\n\t" \
        "addi $15, $15, 0x800\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "add $5, $5, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "lqc2 $vf18, 0x0($5)\n\t" \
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
        "bgez $2, 4f\n\t" \
        "nop\n\t" \
        "3:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vsub.xyz $vf4, $vf18, $vf27\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmax.xyz $vf5, $vf5, $vf4\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        "vmini.xyz $vf6, $vf6, $vf4\n\t" \
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_QUAD_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlb $5, $0, $5\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "qmtc2.ni $2, $vf5\n\t" \
        "qmtc2.ni $3, $vf6\n\t" \
        "qmtc2.ni $4, $vf7\n\t" \
        "qmtc2.ni $5, $vf8\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, %5\n\t" \
        "add $3, $3, %5\n\t" \
        "add $4, $4, %5\n\t" \
        "add $5, $5, %5\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        "lqc2 $vf25, 0x0($5)\n\t" \
        OP_MD_LOAD_SHADING_FROM_ASM(%3, OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vitof0.xyzw $vf7, $vf7\n\t" \
        "vitof0.xyzw $vf8, $vf8\n\t" \
        "vmul.xyzw $vf1, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf6, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf7, $vf10\n\t" \
        "vmul.xyzw $vf4, $vf8, $vf10\n\t" \
        "vmulz.xyzw $vf1, $vf1, $vf22z\n\t" \
        "vmulz.xyzw $vf2, $vf2, $vf23z\n\t" \
        "vmulz.xyzw $vf3, $vf3, $vf24z\n\t" \
        "vmulz.xyzw $vf4, $vf4, $vf25z\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vadd.xyzw $vf4, $vf4, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmini.xyzw $vf4, $vf4, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vmax.xyzw $vf4, $vf4, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "vftoi0.xyzw $vf4, $vf4\n\t" \
        "sqc2 $vf1, 0x10($15)\n\t" \
        "sqc2 $vf2, 0x40($15)\n\t" \
        "sqc2 $vf3, 0x70($15)\n\t" \
        "sqc2 $vf4, 0xA0($15)\n\t" \
        "lq $6, " OP_MD_SPR(shadingColor) "+16(%3)\n\t" \
        OP_MD_LOAD_QUAD_UV \
        "and $2, $2, $10\n\t" \
        "and $3, $3, $10\n\t" \
        "and $4, $4, $10\n\t" \
        "and $5, $5, $10\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "psllw $2, $2, 16\n\t" \
        "psllw $3, $3, 16\n\t" \
        "psllw $4, $4, 16\n\t" \
        "psllw $5, $5, 16\n\t" \
        "psraw $2, $2, 16\n\t" \
        "psraw $3, $3, 16\n\t" \
        "psraw $4, $4, 16\n\t" \
        "psraw $5, $5, 16\n\t" \
        "pcpyld $2, $12, $2\n\t" \
        "pcpyld $3, $12, $3\n\t" \
        "pcpyld $4, $12, $4\n\t" \
        "pcpyld $5, $12, $5\n\t" \
        "paddw $2, $2, $6\n\t" \
        "paddw $3, $3, $6\n\t" \
        "paddw $4, $4, $6\n\t" \
        "paddw $5, $5, $6\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "qmtc2.ni $5, $vf4\n\t" \
        "vitof12.xyz $vf1, $vf1\n\t" \
        "vitof12.xyz $vf2, $vf2\n\t" \
        "vitof12.xyz $vf3, $vf3\n\t" \
        "vitof12.xyz $vf4, $vf4\n\t" \
        "vmulw.xyz $vf5, $vf1, $vf15w\n\t" \
        "vmulw.xyz $vf6, $vf2, $vf16w\n\t" \
        "vmulw.xyz $vf7, $vf3, $vf17w\n\t" \
        "vmulw.xyz $vf8, $vf4, $vf18w\n\t" \
        "sqc2 $vf5, 0x0($15)\n\t" \
        "sqc2 $vf6, 0x30($15)\n\t" \
        "sqc2 $vf7, 0x60($15)\n\t" \
        "sqc2 $vf8, 0x90($15)\n\t" \
        "vmove.w $vf15, $vf22\n\t" \
        "vmove.w $vf16, $vf23\n\t" \
        "vmove.w $vf17, $vf24\n\t" \
        "vmove.w $vf18, $vf25\n\t" \
        "vftoi4.xyzw $vf15, $vf15\n\t" \
        "vftoi4.xyzw $vf16, $vf16\n\t" \
        "vftoi4.xyzw $vf17, $vf17\n\t" \
        "vftoi4.xyzw $vf18, $vf18\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "qmfc2.ni $5, $vf18\n\t" \
        "sqc2 $vf15, 0x20($15)\n\t" \
        "sqc2 $vf16, 0x50($15)\n\t" \
        "sqc2 $vf17, 0x80($15)\n\t" \
        "sqc2 $vf18, 0xB0($15)\n\t" \
        "lw $6, 0x2C($15)\n\t" \
        "lw $7, 0x5C($15)\n\t" \
        "ori $6, $6, 0x8000\n\t" \
        "ori $7, $7, 0x8000\n\t" \
        "sw $6, 0x2C($15)\n\t" \
        "sw $7, 0x5C($15)\n\t" \
        "addi $15, $15, 0xC0\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "4:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdGT4) \
        "bgez $2, 5f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 12\n\t" \
        "add $4, %3, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "6:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 6b\n\t" \
        "lhu $6, " OP_MD_SPR(packetQwords) "(%3)\n\t" \
        "multu $6, $14\n\t" \
        "sw $4, 0x80($2)\n\t" \
        "lw $5, " OP_MD_SPR(packet) "(%3)\n\t" \
        "sw $5, 0x10($2)\n\t" \
        "mflo $6\n\t" \
        "sw $6, 0x20($2)\n\t" \
        "sll $6, $6, 4\n\t" \
        "add $6, $6, $5\n\t" \
        "sw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "addiu $4, $0, 0x100\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "lw $3, " OP_MD_SPR(dmaStart) "(%3)\n\t" \
        "sub $4, $6, $3\n\t" \
        "lui $7, 0xf\n\t" \
        "sltu $7, $4, $7\n\t" \
        "bnez $7, 1b\n\t" \
        "nop\n\t" \
        "lw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "lw $5, " OP_MD_SPR(primitiveStart) "(%3)\n\t" \
        "sub $2, $6, $5\n\t" \
        "lhu $7, " OP_MD_SPR(packetBytes) "(%3)\n\t" \
        "bnez $7, 7f\n\t" \
        "div $0, $2, $7\n\t" \
        "break 0, 7\n\t" \
        "7:\n\t" \
        "addiu $1, $0, -0x1\n\t" \
        "bne $7, $1, 8f\n\t" \
        "lui $1, 0x8000\n\t" \
        "bne $2, $1, 8f\n\t" \
        "nop\n\t" \
        "break 0, 6\n\t" \
        "8:\n\t" \
        "mflo $2\n\t" \
        "mflo $2\n\t" \
        "beq $0, $2, 10f\n\t" \
        "lui $7, 0x1000\n\t" \
        "ori $7, $7, 0xd000\n\t" \
        "9:\n\t" \
        "lw $3, 0x0($7)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 9b\n\t" \
        "lq $3, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "sq $3, 0x0($5)\n\t" \
        "ori $2, $2, 0x8000\n\t" \
        "sw $2, 0x0($5)\n\t" \
        "lw $4, " OP_MD_SPR(dmaStart) "(%3)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "sub $2, $6, $4\n\t" \
        "srl $2, $2, 4\n\t" \
        "addi $2, $2, -0x1\n\t" \
        "sw $2, 0x0($4)\n\t" \
        "addiu $2, $0, 0x2000\n\t" \
        "sh $2, 0x2($4)\n\t" \
        "lw $2, " OP_MD_SPR(bucket) "(%3)\n\t" \
        "lw $3, 0x8($2)\n\t" \
        "sw $4, 0x8($2)\n\t" \
        "addiu $2, $2, 0x10\n\t" \
        "sw $4, 0x4($3)\n\t" \
        "sw $2, 0x4($4)\n\t" \
        "sw $6, " OP_MD_SPR(dmaStart) "(%3)\n\t" \
        "addiu $6, $6, 0x10\n\t" \
        "sw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "10:\n\t" \
        "nop\n\t" \
        "b 2b\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "11:\n\t" \
        "lw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "lw $5, " OP_MD_SPR(primitiveStart) "(%3)\n\t" \
        "sub $2, $6, $5\n\t" \
        "lhu $7, " OP_MD_SPR(packetBytes) "(%3)\n\t" \
        "bnez $7, 12f\n\t" \
        "div $0, $2, $7\n\t" \
        "break 0, 7\n\t" \
        "12:\n\t" \
        "addiu $1, $0, -0x1\n\t" \
        "bne $7, $1, 13f\n\t" \
        "lui $1, 0x8000\n\t" \
        "bne $2, $1, 13f\n\t" \
        "nop\n\t" \
        "break 0, 6\n\t" \
        "13:\n\t" \
        "mflo $2\n\t" \
        "mflo $2\n\t" \
        "bne $0, $2, 14f\n\t" \
        "nop\n\t" \
        "sw $5, " OP_MD_SPR(packet) "(%3)\n\t" \
        "b 16f\n\t" \
        "14:\n\t" \
        "lui $7, 0x1000\n\t" \
        "ori $7, $7, 0xD000\n\t" \
        "15:\n\t" \
        "lw $3, 0x0($7)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 15b\n\t" \
        "lq $3, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "sq $3, 0x0($5)\n\t" \
        "ori $2, $2, 0x8000\n\t" \
        "sw $2, 0x0($5)\n\t" \
        "16:\n\t" \
        OP_MD_LOAD_S012_ASM(%6, OP_MD_OFFSET_savedS2) \
        ".set at\n\t" \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->quads) : "r"(spr), "r"(vtx_buf), "r"(fog_buf), "r"(spr) \
        : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: Load MVP and near-plane clipping matrices plus Z-bias into VU0 registers. Evidence: COP2 macro-mode
 * instructions (lqc2, qmtc2.ni), which ee-gcc never emits.
 * No "memory" clobber: the block only reads memory, and in op_md_path3_clip gcc has replaced a load behind it by a
 * copy of the value stored in front of it. There op_mul_m writes clip_mtx, so the call keeps the order; a caller that
 * stores a matrix itself right in front of this block has to check that the store stays there.
 * DEBT(REG): clobbers beyond the text: $2, $4, $5 (op_md_path3_clip; its row pointers live across this block, its counters do not) */
#define OP_MD_LOAD_CLIP_MTX(mvp, clip_mtx, z_bias) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lqc2 $vf24, 0x0(%0)\n\t" \
        "lqc2 $vf25, 0x10(%0)\n\t" \
        "lqc2 $vf26, 0x20(%0)\n\t" \
        "lqc2 $vf27, 0x30(%0)\n\t" \
        "lqc2 $vf20, 0x0(%1)\n\t" \
        "lqc2 $vf21, 0x10(%1)\n\t" \
        "lqc2 $vf22, 0x20(%1)\n\t" \
        "lqc2 $vf23, 0x30(%1)\n\t" \
        "qmtc2.ni %2, $vf19\n\t" \
        ".set reorder\n\t" \
        : : "r"(mvp), "r"(clip_mtx), "r"(z_bias) \
        : "$2", "$4", "$5")

/* INLINE_ASM: Transform f32 model vertices into screen, raw and clip-space scratchpad buffers. Evidence: vnop padding
 * for VU0 pipeline hazards; .set noreorder with hand-filled delay slots; COP2 macro-mode instructions.
 * It writes the three rows, but has no "memory" clobber: in op_md_path3_clip gcc has moved loads of header, request
 * and scratchpad fields in front of the loop around this block, which the clobber forbids. A caller must not keep a
 * value of the written rows in a variable across it. */
#define OP_MD_TRANSFORM_CLIP_VERT_F32(src, dst_scr, dst_raw, dst_clip) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lqc2 $vf29, 0x0(%0)\n\t" \
        "sqc2 $vf29, 0x0(%2)\n\t" \
        "vmulax.xyzw ACC, $vf20, $vf29x\n\t" \
        "vmadday.xyzw ACC, $vf21, $vf29y\n\t" \
        "vmaddaz.xyzw ACC, $vf22, $vf29z\n\t" \
        "vmaddw.xyzw $vf30, $vf23, $vf29w\n\t" \
        "vmulax.xyzw ACC, $vf24, $vf29x\n\t" \
        "vmadday.xyzw ACC, $vf25, $vf29y\n\t" \
        "vmaddaz.xyzw ACC, $vf26, $vf29z\n\t" \
        "vmaddw.xyzw $vf31, $vf27, $vf29w\n\t" \
        "sqc2 $vf30, 0x0(%3)\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vdiv Q, $vf0w, $vf31w\n\t" \
        "cfc2.ni $6, $vi17\n\t" \
        "andi $6, $6, 0x11\n\t" \
        "beqz $6, 2f\n\t" \
        "nop\n\t" \
        "b 3f\n\t" \
        "sqc2 $vf0, 0x0(%1)\n\t" \
        "2:\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf29, $vf31, Q\n\t" \
        "vmulq.w $vf29, $vf0, Q\n\t" \
        "vaddx.z $vf29, $vf29, $vf19x\n\t" \
        "sqc2 $vf29, 0x0(%1)\n\t" \
        "3:\n\t" \
        ".set reorder\n\t" \
        : : "r"(src), "r"(dst_scr), "r"(dst_raw), "r"(dst_clip) \
        : "$6")

/* INLINE_ASM: Unpack and transform s16 model vertices into screen, raw and clip-space scratchpad buffers. Evidence:
 * vnop padding for VU0 pipeline hazards; .set noreorder with hand-filled delay slots; MMI/128-bit and COP2 macro-mode
 * instructions.
 * Writes the three rows without a "memory" clobber, see OP_MD_TRANSFORM_CLIP_VERT_F32. */
#define OP_MD_TRANSFORM_CLIP_VERT_S16(src, dst_scr, dst_raw, dst_clip) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lui $9, 0xffff\n\t" \
        "dsrl32 $9, $9, 0\n\t" \
        "addiu $6, $0, 0x1\n\t" \
        "lh $7, 0x4(%0)\n\t" \
        "and $7, $7, $9\n\t" \
        "dsll32 $6, $6, 0\n\t" \
        "or $6, $6, $7\n\t" \
        "lh $7, 0x2(%0)\n\t" \
        "lh $8, 0x0(%0)\n\t" \
        "and $8, $8, $9\n\t" \
        "dsll32 $7, $7, 0\n\t" \
        "or $7, $7, $8\n\t" \
        "pcpyld $6, $6, $7\n\t" \
        "qmtc2.ni $6, $vf29\n\t" \
        "vitof0.xyzw $vf29, $vf29\n\t" \
        "sqc2 $vf29, 0x0(%2)\n\t" \
        "vmulax.xyzw ACC, $vf20, $vf29x\n\t" \
        "vmadday.xyzw ACC, $vf21, $vf29y\n\t" \
        "vmaddaz.xyzw ACC, $vf22, $vf29z\n\t" \
        "vmaddw.xyzw $vf30, $vf23, $vf29w\n\t" \
        "vmulax.xyzw ACC, $vf24, $vf29x\n\t" \
        "vmadday.xyzw ACC, $vf25, $vf29y\n\t" \
        "vmaddaz.xyzw ACC, $vf26, $vf29z\n\t" \
        "vmaddw.xyzw $vf31, $vf27, $vf29w\n\t" \
        "sqc2 $vf30, 0x0(%3)\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vdiv Q, $vf0w, $vf31w\n\t" \
        "cfc2.ni $6, $vi17\n\t" \
        "andi $6, $6, 0x11\n\t" \
        "beqz $6, 2f\n\t" \
        "nop\n\t" \
        "b 3f\n\t" \
        "sqc2 $vf0, 0x0(%1)\n\t" \
        "2:\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf29, $vf31, Q\n\t" \
        "vmulq.w $vf29, $vf0, Q\n\t" \
        "vaddx.z $vf29, $vf29, $vf19x\n\t" \
        "sqc2 $vf29, 0x0(%1)\n\t" \
        "3:\n\t" \
        ".set reorder\n\t" \
        : : "r"(src), "r"(dst_scr), "r"(dst_raw), "r"(dst_clip) \
        : "$6", "$7", "$8", "$9")

/* INLINE_ASM: Clip against view frustum planes, project and emit untextured triangles as GIF packets. Evidence: vnop
 * padding for VU0 pipeline hazards; .set noreorder with hand-filled delay slots; trapping add/addi; MMI/128-bit and
 * COP2 macro-mode instructions. Borrows $16-$18 across the loop and saves/restores them at 0x3D0-0x3F0(spr). */
#define OP_MD_DRAW_CLIP_TRI_UNTEX(prim, count, spr, raw_vtx) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%2)\n\t" \
        "daddu $17, %3, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_ASM("addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 39f\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%2)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %2, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "addi $4, $15, -0x10\n\t" \
        "sq $2, 0x0($4)\n\t" \
        "sw $4, " OP_MD_SPR(activeTag) "(%2)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "andi $7, $18, 0x10\n\t" \
        "beqz $7, 3f\n\t" \
        "vsub.xyzw $vf7, $vf15, $vf16\n\t" \
        "vsub.xyzw $vf8, $vf17, $vf16\n\t" \
        "vopmula.xyz ACC, $vf7, $vf8\n\t" \
        "vopmsub.xyz $vf9, $vf8, $vf7\n\t" \
        "vftoi4.z $vf9, $vf9\n\t" \
        "qmfc2.ni $7, $vf9\n\t" \
        "pextuw $7, $0, $7\n\t" \
        "sll $7, $7, 0\n\t" \
        "bgez $7, 33f\n\t" \
        "3:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "lw $6, " OP_MD_SPR(clip) "(%2)\n\t" \
        "sub $7, $6, $17\n\t" \
        "add $2, $2, $7\n\t" \
        "add $3, $3, $7\n\t" \
        "add $4, $4, $7\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        ".word 0x4BD6B1FF # vclipw.xyz $vf22xyz, $vf22w\n\t" \
        ".word 0x4BD7B9FF # vclipw.xyz $vf23xyz, $vf23w\n\t" \
        ".word 0x4BD8C1FF # vclipw.xyz $vf24xyz, $vf24w\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $7, $vi18\n\t" \
        "addiu $2, $0, 0x1041\n\t" \
        "and $3, $7, $2\n\t" \
        "beq $3, $2, 33f\n\t" \
        "dsll $2, $2, 1\n\t" \
        "and $3, $7, $2\n\t" \
        "beq $3, $2, 33f\n\t" \
        "dsll $2, $2, 1\n\t" \
        "and $3, $7, $2\n\t" \
        "beq $3, $2, 33f\n\t" \
        "dsll $2, $2, 1\n\t" \
        "and $3, $7, $2\n\t" \
        "beq $3, $2, 33f\n\t" \
        "dsll $2, $2, 1\n\t" \
        "and $3, $7, $2\n\t" \
        "beq $3, $2, 33f\n\t" \
        "dsll $2, $2, 1\n\t" \
        "and $3, $7, $2\n\t" \
        "beq $3, $2, 33f\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        ".word 0x4B9C09FF # vclipw.xy $vf1xy, $vf28w\n\t" \
        ".word 0x4B9C11FF # vclipw.xy $vf2xy, $vf28w\n\t" \
        ".word 0x4B9C19FF # vclipw.xy $vf3xy, $vf28w\n\t" \
        "ori $2, $0, 0xF3CF\n\t" \
        "lui $3, 0x3\n\t" \
        "ori $3, $3, 0xc30\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B09FF # vclipw.z $vf1z, $vf27w\n\t" \
        ".word 0x4A5B11FF # vclipw.z $vf2z, $vf27w\n\t" \
        ".word 0x4A5B19FF # vclipw.z $vf3z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "b 32f\n\t" \
        "nop\n\t" \
        "4:\n\t" \
        "lw $6, " OP_MD_SPR(vertices) "(%2)\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, $6\n\t" \
        "add $3, $3, $6\n\t" \
        "add $4, $4, $6\n\t" \
        "lqc2 $vf4, 0x0($2)\n\t" \
        "lqc2 $vf5, 0x0($3)\n\t" \
        "lqc2 $vf6, 0x0($4)\n\t" \
        "sqc2 $vf4, 0x410(%2)\n\t" \
        "sqc2 $vf5, 0x440(%2)\n\t" \
        "sqc2 $vf6, 0x470(%2)\n\t" \
        "sqc2 $vf4, 0x4A0(%2)\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_TRI_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "qmtc2.ni $2, $vf4\n\t" \
        "qmtc2.ni $3, $vf5\n\t" \
        "qmtc2.ni $4, $vf6\n\t" \
        OP_MD_LOAD_SHADING_ASM(OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf4, $vf4\n\t" \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vmul.xyzw $vf1, $vf4, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf6, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "sqc2 $vf1, 0x420(%2)\n\t" \
        "sqc2 $vf2, 0x450(%2)\n\t" \
        "sqc2 $vf3, 0x480(%2)\n\t" \
        "sqc2 $vf1, 0x4B0(%2)\n\t" \
        "addiu $3, $0, 0x3\n\t" \
        "addi $2, $3, -0x3\n\t" \
        "vsub.xyzw $vf9, $vf9, $vf9\n\t" \
        "addiu $4, %2, 0x400\n\t" \
        "sqc2 $vf22, 0x0($4)\n\t" \
        "sqc2 $vf23, 0x30($4)\n\t" \
        "sqc2 $vf24, 0x60($4)\n\t" \
        "blez $2, 5f\n\t" \
        "sqc2 $vf22, 0x90($4)\n\t" \
        "sqc2 $vf25, 0x60($4)\n\t" \
        "sqc2 $vf24, 0x90($4)\n\t" \
        "sqc2 $vf22, 0xC0($4)\n\t" \
        "5:\n\t" \
        "addiu $4, %2, 0x400\n\t" \
        "addiu $5, %2, 0x600\n\t" \
        "daddu $6, $3, $0\n\t" \
        "daddu $3, $0, $0\n\t" \
        "6:\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf5, 0x30($4)\n\t" \
        ".word 0x4BC109FF # vclipw.xyz $vf1xyz, $vf1w\n\t" \
        ".word 0x4BC529FF # vclipw.xyz $vf5xyz, $vf5w\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $7, $vi18\n\t" \
        "andi $2, $7, 0x800\n\t" \
        "andi $7, $7, 0x20\n\t" \
        "beqz $2, 7f\n\t" \
        "nop\n\t" \
        "bnez $7, 9f\n\t" \
        "lqc2 $vf6, 0x40($4)\n\t" \
        "lqc2 $vf7, 0x50($4)\n\t" \
        "vsubw.w $vf22, $vf9, $vf1w\n\t" \
        "vsubw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22z, $vf24z\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vnop\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vnop\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vnop\n\t" \
        "sqc2 $vf10, 0x0($5)\n\t" \
        "sqc2 $vf11, 0x10($5)\n\t" \
        "sqc2 $vf12, 0x20($5)\n\t" \
        "addiu $5, $5, 0x30\n\t" \
        "b 9f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "7:\n\t" \
        "nop\n\t" \
        "bnez $7, 8f\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "addiu $5, $5, 0x30\n\t" \
        "b 9f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "8:\n\t" \
        "lqc2 $vf6, 0x40($4)\n\t" \
        "lqc2 $vf7, 0x50($4)\n\t" \
        "vsubw.w $vf22, $vf9, $vf1w\n\t" \
        "vsubw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22z, $vf24z\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vnop\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vnop\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vnop\n\t" \
        "sqc2 $vf10, 0x30($5)\n\t" \
        "sqc2 $vf11, 0x40($5)\n\t" \
        "sqc2 $vf12, 0x50($5)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "addiu $5, $5, 0x60\n\t" \
        "addiu $3, $3, 0x2\n\t" \
        "9:\n\t" \
        "addiu $4, $4, 0x30\n\t" \
        "addi $6, $6, -0x1\n\t" \
        "bgtz $6, 6b\n\t" \
        "nop\n\t" \
        "dsrl $4, $5, 9\n\t" \
        "dsll $4, $4, 9\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "daddu $6, $3, $0\n\t" \
        "addiu $4, %2, 0x600\n\t" \
        "addiu $5, %2, 0x400\n\t" \
        "10:\n\t" \
        "bltz $6, 11f\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "addi $6, $6, -0x1\n\t" \
        "addiu $4, $4, 0x30\n\t" \
        "b 10b\n\t" \
        "addiu $5, $5, 0x30\n\t" \
        "11:\n\t" \
        "addiu $4, %2, 0x400\n\t" \
        "addiu $5, %2, 0x600\n\t" \
        "daddu $6, $3, $0\n\t" \
        "daddu $3, $0, $0\n\t" \
        "12:\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf5, 0x30($4)\n\t" \
        ".word 0x4BC109FF # vclipw.xyz $vf1xyz, $vf1w\n\t" \
        ".word 0x4BC529FF # vclipw.xyz $vf5xyz, $vf5w\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $7, $vi18\n\t" \
        "andi $2, $7, 0x80\n\t" \
        "andi $7, $7, 0x2\n\t" \
        "beqz $2, 13f\n\t" \
        "nop\n\t" \
        "bnez $7, 15f\n\t" \
        "lqc2 $vf6, 0x40($4)\n\t" \
        "lqc2 $vf7, 0x50($4)\n\t" \
        "vsubw.w $vf22, $vf9, $vf1w\n\t" \
        "vsubw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22x, $vf24x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vnop\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vnop\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vnop\n\t" \
        "sqc2 $vf10, 0x0($5)\n\t" \
        "sqc2 $vf11, 0x10($5)\n\t" \
        "sqc2 $vf12, 0x20($5)\n\t" \
        "addiu $5, $5, 0x30\n\t" \
        "b 15f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "13:\n\t" \
        "nop\n\t" \
        "bnez $7, 14f\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "addiu $5, $5, 0x30\n\t" \
        "b 15f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "14:\n\t" \
        "lqc2 $vf6, 0x40($4)\n\t" \
        "lqc2 $vf7, 0x50($4)\n\t" \
        "vsubw.w $vf22, $vf9, $vf1w\n\t" \
        "vsubw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22x, $vf24x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vsub.xyzw $vf13, $vf8, $vf4\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vmulx.xyzw $vf13, $vf13, $vf25x\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vadd.xyzw $vf13, $vf13, $vf4\n\t" \
        "sqc2 $vf10, 0x30($5)\n\t" \
        "sqc2 $vf11, 0x40($5)\n\t" \
        "sqc2 $vf12, 0x50($5)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "addiu $5, $5, 0x60\n\t" \
        "addiu $3, $3, 0x2\n\t" \
        "15:\n\t" \
        "addiu $4, $4, 0x30\n\t" \
        "addi $6, $6, -0x1\n\t" \
        "bgtz $6, 12b\n\t" \
        "nop\n\t" \
        "dsrl $4, $5, 9\n\t" \
        "dsll $4, $4, 9\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "addiu $4, %2, 0x600\n\t" \
        "addiu $5, %2, 0x400\n\t" \
        "daddu $6, $3, $0\n\t" \
        "daddu $3, $0, $0\n\t" \
        "16:\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf5, 0x30($4)\n\t" \
        ".word 0x4BC109FF # vclipw.xyz $vf1xyz, $vf1w\n\t" \
        ".word 0x4BC529FF # vclipw.xyz $vf5xyz, $vf5w\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $7, $vi18\n\t" \
        "andi $2, $7, 0x40\n\t" \
        "andi $7, $7, 0x1\n\t" \
        "beqz $2, 17f\n\t" \
        "nop\n\t" \
        "bnez $7, 19f\n\t" \
        "lqc2 $vf6, 0x40($4)\n\t" \
        "lqc2 $vf7, 0x50($4)\n\t" \
        "vaddw.w $vf22, $vf9, $vf1w\n\t" \
        "vaddw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22x, $vf24x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vnop\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vnop\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vnop\n\t" \
        "sqc2 $vf10, 0x0($5)\n\t" \
        "sqc2 $vf11, 0x10($5)\n\t" \
        "sqc2 $vf12, 0x20($5)\n\t" \
        "addiu $5, $5, 0x30\n\t" \
        "b 19f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "17:\n\t" \
        "nop\n\t" \
        "bnez $7, 18f\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "addiu $5, $5, 0x30\n\t" \
        "b 19f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "18:\n\t" \
        "lqc2 $vf6, 0x40($4)\n\t" \
        "lqc2 $vf7, 0x50($4)\n\t" \
        "vaddw.w $vf22, $vf9, $vf1w\n\t" \
        "vaddw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22x, $vf24x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vnop\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vnop\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vnop\n\t" \
        "sqc2 $vf10, 0x30($5)\n\t" \
        "sqc2 $vf11, 0x40($5)\n\t" \
        "sqc2 $vf12, 0x50($5)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "addiu $5, $5, 0x60\n\t" \
        "addiu $3, $3, 0x2\n\t" \
        "19:\n\t" \
        "addiu $4, $4, 0x30\n\t" \
        "addi $6, $6, -0x1\n\t" \
        "bgtz $6, 16b\n\t" \
        "nop\n\t" \
        "dsrl $4, $5, 9\n\t" \
        "dsll $4, $4, 9\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "addiu $4, %2, 0x400\n\t" \
        "addiu $5, %2, 0x600\n\t" \
        "daddu $6, $3, $0\n\t" \
        "daddu $3, $0, $0\n\t" \
        "20:\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf5, 0x30($4)\n\t" \
        ".word 0x4BC109FF # vclipw.xyz $vf1xyz, $vf1w\n\t" \
        ".word 0x4BC529FF # vclipw.xyz $vf5xyz, $vf5w\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $7, $vi18\n\t" \
        "andi $2, $7, 0x200\n\t" \
        "andi $7, $7, 0x8\n\t" \
        "beqz $2, 21f\n\t" \
        "nop\n\t" \
        "bnez $7, 23f\n\t" \
        "lqc2 $vf6, 0x40($4)\n\t" \
        "lqc2 $vf7, 0x50($4)\n\t" \
        "vsubw.w $vf22, $vf9, $vf1w\n\t" \
        "vsubw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22y, $vf24y\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vnop\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vnop\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vnop\n\t" \
        "sqc2 $vf10, 0x0($5)\n\t" \
        "sqc2 $vf11, 0x10($5)\n\t" \
        "sqc2 $vf12, 0x20($5)\n\t" \
        "addiu $5, $5, 0x30\n\t" \
        "b 23f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "21:\n\t" \
        "nop\n\t" \
        "bnez $7, 22f\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "addiu $5, $5, 0x30\n\t" \
        "b 23f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "22:\n\t" \
        "lqc2 $vf6, 0x40($4)\n\t" \
        "lqc2 $vf7, 0x50($4)\n\t" \
        "vsubw.w $vf22, $vf9, $vf1w\n\t" \
        "vsubw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22y, $vf24y\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vnop\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vnop\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vnop\n\t" \
        "sqc2 $vf10, 0x30($5)\n\t" \
        "sqc2 $vf11, 0x40($5)\n\t" \
        "sqc2 $vf12, 0x50($5)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "addiu $5, $5, 0x60\n\t" \
        "addiu $3, $3, 0x2\n\t" \
        "23:\n\t" \
        "addiu $4, $4, 0x30\n\t" \
        "addi $6, $6, -0x1\n\t" \
        "bgtz $6, 20b\n\t" \
        "nop\n\t" \
        "dsrl $4, $5, 9\n\t" \
        "dsll $4, $4, 9\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "addiu $4, %2, 0x600\n\t" \
        "addiu $5, %2, 0x400\n\t" \
        "daddu $6, $3, $0\n\t" \
        "daddu $3, $0, $0\n\t" \
        "24:\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf5, 0x30($4)\n\t" \
        ".word 0x4BC109FF # vclipw.xyz $vf1xyz, $vf1w\n\t" \
        ".word 0x4BC529FF # vclipw.xyz $vf5xyz, $vf5w\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $7, $vi18\n\t" \
        "andi $2, $7, 0x100\n\t" \
        "andi $7, $7, 0x4\n\t" \
        "beqz $2, 25f\n\t" \
        "nop\n\t" \
        "bnez $7, 27f\n\t" \
        "lqc2 $vf6, 0x40($4)\n\t" \
        "lqc2 $vf7, 0x50($4)\n\t" \
        "vaddw.w $vf22, $vf9, $vf1w\n\t" \
        "vaddw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22y, $vf24y\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vnop\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vnop\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vnop\n\t" \
        "sqc2 $vf10, 0x0($5)\n\t" \
        "sqc2 $vf11, 0x10($5)\n\t" \
        "sqc2 $vf12, 0x20($5)\n\t" \
        "addiu $5, $5, 0x30\n\t" \
        "b 27f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "25:\n\t" \
        "nop\n\t" \
        "bnez $7, 26f\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "addiu $5, $5, 0x30\n\t" \
        "b 27f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "26:\n\t" \
        "lqc2 $vf6, 0x40($4)\n\t" \
        "lqc2 $vf7, 0x50($4)\n\t" \
        "vaddw.w $vf22, $vf9, $vf1w\n\t" \
        "vaddw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22y, $vf24y\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vnop\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vnop\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vnop\n\t" \
        "sqc2 $vf10, 0x30($5)\n\t" \
        "sqc2 $vf11, 0x40($5)\n\t" \
        "sqc2 $vf12, 0x50($5)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "addiu $5, $5, 0x60\n\t" \
        "addiu $3, $3, 0x2\n\t" \
        "27:\n\t" \
        "addiu $4, $4, 0x30\n\t" \
        "addi $6, $6, -0x1\n\t" \
        "bgtz $6, 24b\n\t" \
        "nop\n\t" \
        "dsrl $4, $5, 9\n\t" \
        "dsll $4, $4, 9\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "lw $2, " OP_MD_SPR(activeTag) "(%2)\n\t" \
        "sub $5, $15, $2\n\t" \
        "addi $7, $5, -0x10\n\t" \
        "blez $7, 29f\n\t" \
        "lbu $6, 0x7($2)\n\t" \
        "dsrl $6, $6, 4\n\t" \
        "dsll $6, $6, 4\n\t" \
        "bnez $6, 28f\n\t" \
        "divu $0, $7, $6\n\t" \
        "break 0, 7\n\t" \
        "28:\n\t" \
        "mflo $7\n\t" \
        "mflo $6\n\t" \
        "sb $6, 0x0($2)\n\t" \
        "29:\n\t" \
        "lq $2, " OP_MD_SPR(clipTag) "(%2)\n\t" \
        "sq $2, 0x0($15)\n\t" \
        "sb $3, 0x0($15)\n\t" \
        "addiu $15, $15, 0x10\n\t" \
        "lqc2 $vf15, " OP_MD_SPR(modelMatrix) "(%2)\n\t" \
        "lqc2 $vf16, " OP_MD_SPR(modelMatrix) "+0x10(%2)\n\t" \
        "lqc2 $vf17, " OP_MD_SPR(modelMatrix) "+0x20(%2)\n\t" \
        "lqc2 $vf18, " OP_MD_SPR(modelMatrix) "+0x30(%2)\n\t" \
        "daddu $2, $0, $0\n\t" \
        "addiu $5, %2, 0x400\n\t" \
        "30:\n\t" \
        "beq $2, $3, 31f\n\t" \
        "lqc2 $vf2, 0x10($5)\n\t" \
        "lqc2 $vf3, 0x20($5)\n\t" \
        "vmulax.xyzw ACC, $vf15, $vf2x\n\t" \
        "vmadday.xyzw ACC, $vf16, $vf2y\n\t" \
        "vmaddaz.xyzw ACC, $vf17, $vf2z\n\t" \
        "vmaddw.xyzw $vf2, $vf18, $vf2w\n\t" \
        "vdiv Q, $vf0w, $vf2w\n\t" \
        "sltiu $4, $2, 0x2\n\t" \
        "dsll $4, $4, 15\n\t" \
        "addiu $2, $2, 0x1\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf2, $vf2, Q\n\t" \
        "vftoi4.xyz $vf2, $vf2\n\t" \
        "sqc2 $vf3, 0x0($15)\n\t" \
        "sqc2 $vf2, 0x10($15)\n\t" \
        "sw $4, 0x1C($15)\n\t" \
        "addiu $5, $5, 0x30\n\t" \
        "b 30b\n\t" \
        "addiu $15, $15, 0x20\n\t" \
        "31:\n\t" \
        "add $14, $14, $3\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%2)\n\t" \
        "sq $2, 0x0($15)\n\t" \
        "sw $15, " OP_MD_SPR(activeTag) "(%2)\n\t" \
        "b 33f\n\t" \
        "addiu $15, $15, 0x10\n\t" \
        "32:\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_TRI_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "qmtc2.ni $2, $vf4\n\t" \
        "qmtc2.ni $3, $vf5\n\t" \
        "qmtc2.ni $4, $vf6\n\t" \
        OP_MD_LOAD_SHADING_ASM(OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf4, $vf4\n\t" \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vmul.xyzw $vf1, $vf4, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf6, $vf10\n\t" \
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
        "sqc2 $vf1, 0x0($15)\n\t" \
        "sqc2 $vf2, 0x20($15)\n\t" \
        "sqc2 $vf3, 0x40($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "sq $2, 0x10($15)\n\t" \
        "sq $3, 0x30($15)\n\t" \
        "sq $4, 0x50($15)\n\t" \
        "addi $15, $15, 0x60\n\t" \
        "addi $14, $14, 0x3\n\t" \
        "33:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x14\n\t" \
        OP_MD_NEXT_FACE(OmdG3) \
        "bgez $2, 34f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "34:\n\t" \
        "lw $2, " OP_MD_SPR(triangles) "(%2)\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, " OP_MD_SPR(triangles) "(%4)\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %5, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "35:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 35b\n\t" \
        "lw $3, " OP_MD_SPR(activeTag) "(%6)\n\t" \
        "sub $5, $15, $3\n\t" \
        "addi $7, $5, -0x10\n\t" \
        "blez $7, 37f\n\t" \
        "lbu $6, 0x7($3)\n\t" \
        "dsrl $6, $6, 4\n\t" \
        "dsll $6, $6, 4\n\t" \
        "bnez $6, 36f\n\t" \
        "divu $0, $7, $6\n\t" \
        "break 0, 7\n\t" \
        "36:\n\t" \
        "mflo $7\n\t" \
        "mflo $6\n\t" \
        "sb $6, 0x0($3)\n\t" \
        "37:\n\t" \
        "sub $7, $15, $4\n\t" \
        "dsrl $7, $7, 4\n\t" \
        "addi $7, $7, -0x1\n\t" \
        "sh $7, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 38f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "38:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "39:\n\t" \
        OP_MD_LOAD_S012_ASM(%7, OP_MD_OFFSET_savedS2) \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count) : "r"(spr), "r"(raw_vtx), "r"(spr), "r"(spr), "r"(spr), "r"(spr) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: Clip against view frustum planes, project and emit textured triangles as GIF packets. Evidence: vnop
 * padding for VU0 pipeline hazards; .set noreorder with hand-filled delay slots; trapping add/addi; MMI/128-bit and
 * COP2 macro-mode instructions. Borrows $16-$18 across the loop and saves/restores them at 0x3D0-0x3F0(spr). */
#define OP_MD_DRAW_CLIP_TRI_TEX(prim, count, spr, raw_vtx) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%2)\n\t" \
        "daddu $17, %3, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_ASM("addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 39f\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%2)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %2, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "addi $4, $15, -0x10\n\t" \
        "sq $2, 0x0($4)\n\t" \
        "sw $4, " OP_MD_SPR(activeTag) "(%2)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "andi $7, $18, 0x10\n\t" \
        "beqz $7, 3f\n\t" \
        "vsub.xyzw $vf7, $vf15, $vf16\n\t" \
        "vsub.xyzw $vf8, $vf17, $vf16\n\t" \
        "vopmula.xyz ACC, $vf7, $vf8\n\t" \
        "vopmsub.xyz $vf9, $vf8, $vf7\n\t" \
        "vftoi4.z $vf9, $vf9\n\t" \
        "qmfc2.ni $7, $vf9\n\t" \
        "pextuw $7, $0, $7\n\t" \
        "sll $7, $7, 0\n\t" \
        "bgez $7, 33f\n\t" \
        "3:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "lw $6, " OP_MD_SPR(clip) "(%2)\n\t" \
        "sub $7, $6, $17\n\t" \
        "add $2, $2, $7\n\t" \
        "add $3, $3, $7\n\t" \
        "add $4, $4, $7\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        ".word 0x4BD6B1FF # vclipw.xyz $vf22xyz, $vf22w\n\t" \
        ".word 0x4BD7B9FF # vclipw.xyz $vf23xyz, $vf23w\n\t" \
        ".word 0x4BD8C1FF # vclipw.xyz $vf24xyz, $vf24w\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $7, $vi18\n\t" \
        "addiu $2, $0, 0x1041\n\t" \
        "and $3, $7, $2\n\t" \
        "beq $3, $2, 33f\n\t" \
        "dsll $2, $2, 1\n\t" \
        "and $3, $7, $2\n\t" \
        "beq $3, $2, 33f\n\t" \
        "dsll $2, $2, 1\n\t" \
        "and $3, $7, $2\n\t" \
        "beq $3, $2, 33f\n\t" \
        "dsll $2, $2, 1\n\t" \
        "and $3, $7, $2\n\t" \
        "beq $3, $2, 33f\n\t" \
        "dsll $2, $2, 1\n\t" \
        "and $3, $7, $2\n\t" \
        "beq $3, $2, 33f\n\t" \
        "dsll $2, $2, 1\n\t" \
        "and $3, $7, $2\n\t" \
        "beq $3, $2, 33f\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        ".word 0x4B9C09FF # vclipw.xy $vf1xy, $vf28w\n\t" \
        ".word 0x4B9C11FF # vclipw.xy $vf2xy, $vf28w\n\t" \
        ".word 0x4B9C19FF # vclipw.xy $vf3xy, $vf28w\n\t" \
        "ori $2, $0, 0xF3CF\n\t" \
        "lui $3, 0x3\n\t" \
        "ori $3, $3, 0xc30\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B09FF # vclipw.z $vf1z, $vf27w\n\t" \
        ".word 0x4A5B11FF # vclipw.z $vf2z, $vf27w\n\t" \
        ".word 0x4A5B19FF # vclipw.z $vf3z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "b 32f\n\t" \
        "nop\n\t" \
        "4:\n\t" \
        "lw $6, " OP_MD_SPR(vertices) "(%2)\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, $6\n\t" \
        "add $3, $3, $6\n\t" \
        "add $4, $4, $6\n\t" \
        "lqc2 $vf4, 0x0($2)\n\t" \
        "lqc2 $vf5, 0x0($3)\n\t" \
        "lqc2 $vf6, 0x0($4)\n\t" \
        "sqc2 $vf4, 0x410(%2)\n\t" \
        "sqc2 $vf5, 0x450(%2)\n\t" \
        "sqc2 $vf6, 0x490(%2)\n\t" \
        "sqc2 $vf4, 0x4D0(%2)\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_TRI_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "qmtc2.ni $2, $vf4\n\t" \
        "qmtc2.ni $3, $vf5\n\t" \
        "qmtc2.ni $4, $vf6\n\t" \
        OP_MD_LOAD_SHADING_ASM(OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf4, $vf4\n\t" \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vmul.xyzw $vf1, $vf4, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf6, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "sqc2 $vf1, 0x420(%2)\n\t" \
        "sqc2 $vf2, 0x460(%2)\n\t" \
        "sqc2 $vf3, 0x4A0(%2)\n\t" \
        "sqc2 $vf1, 0x4E0(%2)\n\t" \
        "lq $6, " OP_MD_SPR(shadingColor) "+16(%2)\n\t" \
        OP_MD_LOAD_TRI_UV \
        "and $2, $2, $10\n\t" \
        "and $3, $3, $10\n\t" \
        "and $4, $4, $10\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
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
        "sqc2 $vf1, 0x430(%2)\n\t" \
        "sqc2 $vf2, 0x470(%2)\n\t" \
        "sqc2 $vf3, 0x4B0(%2)\n\t" \
        "sqc2 $vf1, 0x4F0(%2)\n\t" \
        "addiu $3, $0, 0x3\n\t" \
        "addi $2, $3, -0x3\n\t" \
        "vsub.xyzw $vf9, $vf9, $vf9\n\t" \
        "addiu $4, %2, 0x400\n\t" \
        "sqc2 $vf22, 0x0($4)\n\t" \
        "sqc2 $vf23, 0x40($4)\n\t" \
        "sqc2 $vf24, 0x80($4)\n\t" \
        "blez $2, 5f\n\t" \
        "sqc2 $vf22, 0xC0($4)\n\t" \
        "sqc2 $vf25, 0x80($4)\n\t" \
        "sqc2 $vf24, 0xC0($4)\n\t" \
        "sqc2 $vf22, 0x100($4)\n\t" \
        "5:\n\t" \
        "addiu $4, %2, 0x400\n\t" \
        "addiu $5, %2, 0x600\n\t" \
        "daddu $6, $3, $0\n\t" \
        "daddu $3, $0, $0\n\t" \
        "6:\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf5, 0x40($4)\n\t" \
        ".word 0x4BC109FF # vclipw.xyz $vf1xyz, $vf1w\n\t" \
        ".word 0x4BC529FF # vclipw.xyz $vf5xyz, $vf5w\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "lqc2 $vf4, 0x30($4)\n\t" \
        "vnop\n\t" \
        "cfc2.ni $7, $vi18\n\t" \
        "andi $2, $7, 0x800\n\t" \
        "andi $7, $7, 0x20\n\t" \
        "beqz $2, 7f\n\t" \
        "nop\n\t" \
        "bnez $7, 9f\n\t" \
        "lqc2 $vf6, 0x50($4)\n\t" \
        "lqc2 $vf7, 0x60($4)\n\t" \
        "lqc2 $vf8, 0x70($4)\n\t" \
        "vsubw.w $vf22, $vf9, $vf1w\n\t" \
        "vsubw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22z, $vf24z\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vsub.xyzw $vf13, $vf8, $vf4\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vmulx.xyzw $vf13, $vf13, $vf25x\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vadd.xyzw $vf13, $vf13, $vf4\n\t" \
        "sqc2 $vf10, 0x0($5)\n\t" \
        "sqc2 $vf11, 0x10($5)\n\t" \
        "sqc2 $vf12, 0x20($5)\n\t" \
        "sqc2 $vf13, 0x30($5)\n\t" \
        "addiu $5, $5, 0x40\n\t" \
        "b 9f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "7:\n\t" \
        "nop\n\t" \
        "bnez $7, 8f\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "addiu $5, $5, 0x40\n\t" \
        "b 9f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "8:\n\t" \
        "lqc2 $vf6, 0x50($4)\n\t" \
        "lqc2 $vf7, 0x60($4)\n\t" \
        "lqc2 $vf8, 0x70($4)\n\t" \
        "vsubw.w $vf22, $vf9, $vf1w\n\t" \
        "vsubw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22z, $vf24z\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vsub.xyzw $vf13, $vf8, $vf4\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vmulx.xyzw $vf13, $vf13, $vf25x\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vadd.xyzw $vf13, $vf13, $vf4\n\t" \
        "sqc2 $vf10, 0x40($5)\n\t" \
        "sqc2 $vf11, 0x50($5)\n\t" \
        "sqc2 $vf12, 0x60($5)\n\t" \
        "sqc2 $vf13, 0x70($5)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "addiu $5, $5, 0x80\n\t" \
        "addiu $3, $3, 0x2\n\t" \
        "9:\n\t" \
        "addiu $4, $4, 0x40\n\t" \
        "addi $6, $6, -0x1\n\t" \
        "bgtz $6, 6b\n\t" \
        "nop\n\t" \
        "dsrl $4, $5, 9\n\t" \
        "dsll $4, $4, 9\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "lqc2 $vf4, 0x30($4)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "daddu $6, $3, $0\n\t" \
        "addiu $4, %2, 0x600\n\t" \
        "addiu $5, %2, 0x400\n\t" \
        "10:\n\t" \
        "bltz $6, 11f\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "lqc2 $vf4, 0x30($4)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "addi $6, $6, -0x1\n\t" \
        "addiu $4, $4, 0x40\n\t" \
        "b 10b\n\t" \
        "addiu $5, $5, 0x40\n\t" \
        "11:\n\t" \
        "addiu $4, %2, 0x400\n\t" \
        "addiu $5, %2, 0x600\n\t" \
        "daddu $6, $3, $0\n\t" \
        "daddu $3, $0, $0\n\t" \
        "12:\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf5, 0x40($4)\n\t" \
        ".word 0x4BC109FF # vclipw.xyz $vf1xyz, $vf1w\n\t" \
        ".word 0x4BC529FF # vclipw.xyz $vf5xyz, $vf5w\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "lqc2 $vf4, 0x30($4)\n\t" \
        "vnop\n\t" \
        "cfc2.ni $7, $vi18\n\t" \
        "andi $2, $7, 0x80\n\t" \
        "andi $7, $7, 0x2\n\t" \
        "beqz $2, 13f\n\t" \
        "nop\n\t" \
        "bnez $7, 15f\n\t" \
        "lqc2 $vf6, 0x50($4)\n\t" \
        "lqc2 $vf7, 0x60($4)\n\t" \
        "lqc2 $vf8, 0x70($4)\n\t" \
        "vsubw.w $vf22, $vf9, $vf1w\n\t" \
        "vsubw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22x, $vf24x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vsub.xyzw $vf13, $vf8, $vf4\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vmulx.xyzw $vf13, $vf13, $vf25x\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vadd.xyzw $vf13, $vf13, $vf4\n\t" \
        "sqc2 $vf10, 0x0($5)\n\t" \
        "sqc2 $vf11, 0x10($5)\n\t" \
        "sqc2 $vf12, 0x20($5)\n\t" \
        "sqc2 $vf13, 0x30($5)\n\t" \
        "addiu $5, $5, 0x40\n\t" \
        "b 15f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "13:\n\t" \
        "nop\n\t" \
        "bnez $7, 14f\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "addiu $5, $5, 0x40\n\t" \
        "b 15f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "14:\n\t" \
        "lqc2 $vf6, 0x50($4)\n\t" \
        "lqc2 $vf7, 0x60($4)\n\t" \
        "lqc2 $vf8, 0x70($4)\n\t" \
        "vsubw.w $vf22, $vf9, $vf1w\n\t" \
        "vsubw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22x, $vf24x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vsub.xyzw $vf13, $vf8, $vf4\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vmulx.xyzw $vf13, $vf13, $vf25x\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vadd.xyzw $vf13, $vf13, $vf4\n\t" \
        "sqc2 $vf10, 0x40($5)\n\t" \
        "sqc2 $vf11, 0x50($5)\n\t" \
        "sqc2 $vf12, 0x60($5)\n\t" \
        "sqc2 $vf13, 0x70($5)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "addiu $5, $5, 0x80\n\t" \
        "addiu $3, $3, 0x2\n\t" \
        "15:\n\t" \
        "addiu $4, $4, 0x40\n\t" \
        "addi $6, $6, -0x1\n\t" \
        "bgtz $6, 12b\n\t" \
        "nop\n\t" \
        "dsrl $4, $5, 9\n\t" \
        "dsll $4, $4, 9\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "lqc2 $vf4, 0x30($4)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "addiu $4, %2, 0x600\n\t" \
        "addiu $5, %2, 0x400\n\t" \
        "daddu $6, $3, $0\n\t" \
        "daddu $3, $0, $0\n\t" \
        "16:\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf5, 0x40($4)\n\t" \
        ".word 0x4BC109FF # vclipw.xyz $vf1xyz, $vf1w\n\t" \
        ".word 0x4BC529FF # vclipw.xyz $vf5xyz, $vf5w\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "lqc2 $vf4, 0x30($4)\n\t" \
        "vnop\n\t" \
        "cfc2.ni $7, $vi18\n\t" \
        "andi $2, $7, 0x40\n\t" \
        "andi $7, $7, 0x1\n\t" \
        "beqz $2, 17f\n\t" \
        "nop\n\t" \
        "bnez $7, 19f\n\t" \
        "lqc2 $vf6, 0x50($4)\n\t" \
        "lqc2 $vf7, 0x60($4)\n\t" \
        "lqc2 $vf8, 0x70($4)\n\t" \
        "vaddw.w $vf22, $vf9, $vf1w\n\t" \
        "vaddw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22x, $vf24x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vsub.xyzw $vf13, $vf8, $vf4\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vmulx.xyzw $vf13, $vf13, $vf25x\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vadd.xyzw $vf13, $vf13, $vf4\n\t" \
        "sqc2 $vf10, 0x0($5)\n\t" \
        "sqc2 $vf11, 0x10($5)\n\t" \
        "sqc2 $vf12, 0x20($5)\n\t" \
        "sqc2 $vf13, 0x30($5)\n\t" \
        "addiu $5, $5, 0x40\n\t" \
        "b 19f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "17:\n\t" \
        "nop\n\t" \
        "bnez $7, 18f\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "addiu $5, $5, 0x40\n\t" \
        "b 19f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "18:\n\t" \
        "lqc2 $vf6, 0x50($4)\n\t" \
        "lqc2 $vf7, 0x60($4)\n\t" \
        "lqc2 $vf8, 0x70($4)\n\t" \
        "vaddw.w $vf22, $vf9, $vf1w\n\t" \
        "vaddw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22x, $vf24x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vsub.xyzw $vf13, $vf8, $vf4\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vmulx.xyzw $vf13, $vf13, $vf25x\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vadd.xyzw $vf13, $vf13, $vf4\n\t" \
        "sqc2 $vf10, 0x40($5)\n\t" \
        "sqc2 $vf11, 0x50($5)\n\t" \
        "sqc2 $vf12, 0x60($5)\n\t" \
        "sqc2 $vf13, 0x70($5)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "addiu $5, $5, 0x80\n\t" \
        "addiu $3, $3, 0x2\n\t" \
        "19:\n\t" \
        "addiu $4, $4, 0x40\n\t" \
        "addi $6, $6, -0x1\n\t" \
        "bgtz $6, 16b\n\t" \
        "nop\n\t" \
        "dsrl $4, $5, 9\n\t" \
        "dsll $4, $4, 9\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "lqc2 $vf4, 0x30($4)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "addiu $4, %2, 0x400\n\t" \
        "addiu $5, %2, 0x600\n\t" \
        "daddu $6, $3, $0\n\t" \
        "daddu $3, $0, $0\n\t" \
        "20:\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf5, 0x40($4)\n\t" \
        ".word 0x4BC109FF # vclipw.xyz $vf1xyz, $vf1w\n\t" \
        ".word 0x4BC529FF # vclipw.xyz $vf5xyz, $vf5w\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "lqc2 $vf4, 0x30($4)\n\t" \
        "vnop\n\t" \
        "cfc2.ni $7, $vi18\n\t" \
        "andi $2, $7, 0x200\n\t" \
        "andi $7, $7, 0x8\n\t" \
        "beqz $2, 21f\n\t" \
        "nop\n\t" \
        "bnez $7, 23f\n\t" \
        "lqc2 $vf6, 0x50($4)\n\t" \
        "lqc2 $vf7, 0x60($4)\n\t" \
        "lqc2 $vf8, 0x70($4)\n\t" \
        "vsubw.w $vf22, $vf9, $vf1w\n\t" \
        "vsubw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22y, $vf24y\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vsub.xyzw $vf13, $vf8, $vf4\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vmulx.xyzw $vf13, $vf13, $vf25x\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vadd.xyzw $vf13, $vf13, $vf4\n\t" \
        "sqc2 $vf10, 0x0($5)\n\t" \
        "sqc2 $vf11, 0x10($5)\n\t" \
        "sqc2 $vf12, 0x20($5)\n\t" \
        "sqc2 $vf13, 0x30($5)\n\t" \
        "addiu $5, $5, 0x40\n\t" \
        "b 23f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "21:\n\t" \
        "nop\n\t" \
        "bnez $7, 22f\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "addiu $5, $5, 0x40\n\t" \
        "b 23f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "22:\n\t" \
        "lqc2 $vf6, 0x50($4)\n\t" \
        "lqc2 $vf7, 0x60($4)\n\t" \
        "lqc2 $vf8, 0x70($4)\n\t" \
        "vsubw.w $vf22, $vf9, $vf1w\n\t" \
        "vsubw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22y, $vf24y\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vsub.xyzw $vf13, $vf8, $vf4\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vmulx.xyzw $vf13, $vf13, $vf25x\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vadd.xyzw $vf13, $vf13, $vf4\n\t" \
        "sqc2 $vf10, 0x40($5)\n\t" \
        "sqc2 $vf11, 0x50($5)\n\t" \
        "sqc2 $vf12, 0x60($5)\n\t" \
        "sqc2 $vf13, 0x70($5)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "addiu $5, $5, 0x80\n\t" \
        "addiu $3, $3, 0x2\n\t" \
        "23:\n\t" \
        "addiu $4, $4, 0x40\n\t" \
        "addi $6, $6, -0x1\n\t" \
        "bgtz $6, 20b\n\t" \
        "nop\n\t" \
        "dsrl $4, $5, 9\n\t" \
        "dsll $4, $4, 9\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "lqc2 $vf4, 0x30($4)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "addiu $4, %2, 0x600\n\t" \
        "addiu $5, %2, 0x400\n\t" \
        "daddu $6, $3, $0\n\t" \
        "daddu $3, $0, $0\n\t" \
        "24:\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf5, 0x40($4)\n\t" \
        ".word 0x4BC109FF # vclipw.xyz $vf1xyz, $vf1w\n\t" \
        ".word 0x4BC529FF # vclipw.xyz $vf5xyz, $vf5w\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "lqc2 $vf4, 0x30($4)\n\t" \
        "vnop\n\t" \
        "cfc2.ni $7, $vi18\n\t" \
        "andi $2, $7, 0x100\n\t" \
        "andi $7, $7, 0x4\n\t" \
        "beqz $2, 25f\n\t" \
        "nop\n\t" \
        "bnez $7, 27f\n\t" \
        "lqc2 $vf6, 0x50($4)\n\t" \
        "lqc2 $vf7, 0x60($4)\n\t" \
        "lqc2 $vf8, 0x70($4)\n\t" \
        "vaddw.w $vf22, $vf9, $vf1w\n\t" \
        "vaddw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22y, $vf24y\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vsub.xyzw $vf13, $vf8, $vf4\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vmulx.xyzw $vf13, $vf13, $vf25x\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vadd.xyzw $vf13, $vf13, $vf4\n\t" \
        "sqc2 $vf10, 0x0($5)\n\t" \
        "sqc2 $vf11, 0x10($5)\n\t" \
        "sqc2 $vf12, 0x20($5)\n\t" \
        "sqc2 $vf13, 0x30($5)\n\t" \
        "addiu $5, $5, 0x40\n\t" \
        "b 27f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "25:\n\t" \
        "nop\n\t" \
        "bnez $7, 26f\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "addiu $5, $5, 0x40\n\t" \
        "b 27f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "26:\n\t" \
        "lqc2 $vf6, 0x50($4)\n\t" \
        "lqc2 $vf7, 0x60($4)\n\t" \
        "lqc2 $vf8, 0x70($4)\n\t" \
        "vaddw.w $vf22, $vf9, $vf1w\n\t" \
        "vaddw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22y, $vf24y\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vsub.xyzw $vf13, $vf8, $vf4\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vmulx.xyzw $vf13, $vf13, $vf25x\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vadd.xyzw $vf13, $vf13, $vf4\n\t" \
        "sqc2 $vf10, 0x40($5)\n\t" \
        "sqc2 $vf11, 0x50($5)\n\t" \
        "sqc2 $vf12, 0x60($5)\n\t" \
        "sqc2 $vf13, 0x70($5)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "addiu $5, $5, 0x80\n\t" \
        "addiu $3, $3, 0x2\n\t" \
        "27:\n\t" \
        "addiu $4, $4, 0x40\n\t" \
        "addi $6, $6, -0x1\n\t" \
        "bgtz $6, 24b\n\t" \
        "nop\n\t" \
        "dsrl $4, $5, 9\n\t" \
        "dsll $4, $4, 9\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "lqc2 $vf4, 0x30($4)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "lw $2, " OP_MD_SPR(activeTag) "(%2)\n\t" \
        "sub $5, $15, $2\n\t" \
        "addi $7, $5, -0x10\n\t" \
        "blez $7, 29f\n\t" \
        "lbu $6, 0x7($2)\n\t" \
        "dsrl $6, $6, 4\n\t" \
        "dsll $6, $6, 4\n\t" \
        "bnez $6, 28f\n\t" \
        "divu $0, $7, $6\n\t" \
        "break 0, 7\n\t" \
        "28:\n\t" \
        "mflo $7\n\t" \
        "mflo $6\n\t" \
        "sb $6, 0x0($2)\n\t" \
        "29:\n\t" \
        "lq $2, " OP_MD_SPR(clipTag) "(%2)\n\t" \
        "sq $2, 0x0($15)\n\t" \
        "sb $3, 0x0($15)\n\t" \
        "addiu $15, $15, 0x10\n\t" \
        "lqc2 $vf15, " OP_MD_SPR(modelMatrix) "(%2)\n\t" \
        "lqc2 $vf16, " OP_MD_SPR(modelMatrix) "+0x10(%2)\n\t" \
        "lqc2 $vf17, " OP_MD_SPR(modelMatrix) "+0x20(%2)\n\t" \
        "lqc2 $vf18, " OP_MD_SPR(modelMatrix) "+0x30(%2)\n\t" \
        "daddu $2, $0, $0\n\t" \
        "addiu $5, %2, 0x400\n\t" \
        "30:\n\t" \
        "beq $2, $3, 31f\n\t" \
        "lqc2 $vf2, 0x10($5)\n\t" \
        "lqc2 $vf3, 0x20($5)\n\t" \
        "lqc2 $vf4, 0x30($5)\n\t" \
        "vmulax.xyzw ACC, $vf15, $vf2x\n\t" \
        "vmadday.xyzw ACC, $vf16, $vf2y\n\t" \
        "vmaddaz.xyzw ACC, $vf17, $vf2z\n\t" \
        "vmaddw.xyzw $vf2, $vf18, $vf2w\n\t" \
        "vdiv Q, $vf0w, $vf2w\n\t" \
        "sltiu $4, $2, 0x2\n\t" \
        "dsll $4, $4, 15\n\t" \
        "addiu $2, $2, 0x1\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf2, $vf2, Q\n\t" \
        "vmulq.xyz $vf4, $vf4, Q\n\t" \
        "vftoi4.xyz $vf2, $vf2\n\t" \
        "sqc2 $vf3, 0x10($15)\n\t" \
        "sqc2 $vf4, 0x0($15)\n\t" \
        "sqc2 $vf2, 0x20($15)\n\t" \
        "sw $4, 0x2C($15)\n\t" \
        "addiu $5, $5, 0x40\n\t" \
        "b 30b\n\t" \
        "addiu $15, $15, 0x30\n\t" \
        "31:\n\t" \
        "add $14, $14, $3\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%2)\n\t" \
        "sq $2, 0x0($15)\n\t" \
        "sw $15, " OP_MD_SPR(activeTag) "(%2)\n\t" \
        "b 33f\n\t" \
        "addiu $15, $15, 0x10\n\t" \
        "32:\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_TRI_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "qmtc2.ni $2, $vf4\n\t" \
        "qmtc2.ni $3, $vf5\n\t" \
        "qmtc2.ni $4, $vf6\n\t" \
        OP_MD_LOAD_SHADING_ASM(OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf4, $vf4\n\t" \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vmul.xyzw $vf1, $vf4, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf6, $vf10\n\t" \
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
        "lq $6, " OP_MD_SPR(shadingColor) "+16(%2)\n\t" \
        OP_MD_LOAD_TRI_UV \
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
        "addi $14, $14, 0x3\n\t" \
        "33:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x14\n\t" \
        OP_MD_NEXT_FACE(OmdGT3) \
        "bgez $2, 34f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "34:\n\t" \
        "lw $2, " OP_MD_SPR(triangles) "(%2)\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, " OP_MD_SPR(triangles) "(%4)\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %5, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "35:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 35b\n\t" \
        "lw $3, " OP_MD_SPR(activeTag) "(%6)\n\t" \
        "sub $5, $15, $3\n\t" \
        "addi $7, $5, -0x10\n\t" \
        "blez $7, 37f\n\t" \
        "lbu $6, 0x7($3)\n\t" \
        "dsrl $6, $6, 4\n\t" \
        "dsll $6, $6, 4\n\t" \
        "bnez $6, 36f\n\t" \
        "divu $0, $7, $6\n\t" \
        "break 0, 7\n\t" \
        "36:\n\t" \
        "mflo $7\n\t" \
        "mflo $6\n\t" \
        "sb $6, 0x0($3)\n\t" \
        "37:\n\t" \
        "sub $7, $15, $4\n\t" \
        "dsrl $7, $7, 4\n\t" \
        "addi $7, $7, -0x1\n\t" \
        "sh $7, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 38f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "38:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "39:\n\t" \
        OP_MD_LOAD_S012_ASM(%7, OP_MD_OFFSET_savedS2) \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count) : "r"(spr), "r"(raw_vtx), "r"(spr), "r"(spr), "r"(spr), "r"(spr) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: Clip against view frustum planes, project and emit untextured quads as GIF packets. Evidence: vnop
 * padding for VU0 pipeline hazards; .set noreorder with hand-filled delay slots; trapping add/addi; MMI/128-bit and
 * COP2 macro-mode instructions. Borrows $16-$18 across the loop and saves/restores them at 0x3D0-0x3F0(spr). */
#define OP_MD_DRAW_CLIP_QUAD_UNTEX(prim, count, spr, raw_vtx) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%2)\n\t" \
        "daddu $17, %3, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_ASM("addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 39f\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%2)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %2, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "addi $4, $15, -0x10\n\t" \
        "sq $2, 0x0($4)\n\t" \
        "sw $4, " OP_MD_SPR(activeTag) "(%2)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "add $5, $5, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "lqc2 $vf18, 0x0($5)\n\t" \
        "andi $7, $18, 0x10\n\t" \
        "beqz $7, 3f\n\t" \
        "vsub.xyzw $vf7, $vf15, $vf16\n\t" \
        "vsub.xyzw $vf8, $vf17, $vf16\n\t" \
        "vopmula.xyz ACC, $vf7, $vf8\n\t" \
        "vopmsub.xyz $vf9, $vf8, $vf7\n\t" \
        "vftoi4.z $vf9, $vf9\n\t" \
        "qmfc2.ni $7, $vf9\n\t" \
        "pextuw $7, $0, $7\n\t" \
        "sll $7, $7, 0\n\t" \
        "bgez $7, 33f\n\t" \
        "3:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "lw $6, " OP_MD_SPR(clip) "(%2)\n\t" \
        "sub $7, $6, $17\n\t" \
        "add $2, $2, $7\n\t" \
        "add $3, $3, $7\n\t" \
        "add $4, $4, $7\n\t" \
        "add $5, $5, $7\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        "lqc2 $vf25, 0x0($5)\n\t" \
        ".word 0x4BD6B1FF # vclipw.xyz $vf22xyz, $vf22w\n\t" \
        ".word 0x4BD7B9FF # vclipw.xyz $vf23xyz, $vf23w\n\t" \
        ".word 0x4BD8C1FF # vclipw.xyz $vf24xyz, $vf24w\n\t" \
        ".word 0x4BD9C9FF # vclipw.xyz $vf25xyz, $vf25w\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $7, $vi18\n\t" \
        "lui $2, 0x4\n\t" \
        "ori $2, $2, 0x1041\n\t" \
        "and $3, $7, $2\n\t" \
        "beq $3, $2, 33f\n\t" \
        "dsll $2, $2, 1\n\t" \
        "and $3, $7, $2\n\t" \
        "beq $3, $2, 33f\n\t" \
        "dsll $2, $2, 1\n\t" \
        "and $3, $7, $2\n\t" \
        "beq $3, $2, 33f\n\t" \
        "dsll $2, $2, 1\n\t" \
        "and $3, $7, $2\n\t" \
        "beq $3, $2, 33f\n\t" \
        "dsll $2, $2, 1\n\t" \
        "and $3, $7, $2\n\t" \
        "beq $3, $2, 33f\n\t" \
        "dsll $2, $2, 1\n\t" \
        "and $3, $7, $2\n\t" \
        "beq $3, $2, 33f\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vsub.xyz $vf4, $vf18, $vf27\n\t" \
        ".word 0x4B9C09FF # vclipw.xy $vf1xy, $vf28w\n\t" \
        ".word 0x4B9C11FF # vclipw.xy $vf2xy, $vf28w\n\t" \
        ".word 0x4B9C19FF # vclipw.xy $vf3xy, $vf28w\n\t" \
        ".word 0x4B9C21FF # vclipw.xy $vf4xy, $vf28w\n\t" \
        "lui $2, 0x3c\n\t" \
        "ori $2, $2, 0xf3cf\n\t" \
        "lui $3, 0x3\n\t" \
        "ori $3, $3, 0xc30\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B09FF # vclipw.z $vf1z, $vf27w\n\t" \
        ".word 0x4A5B11FF # vclipw.z $vf2z, $vf27w\n\t" \
        ".word 0x4A5B19FF # vclipw.z $vf3z, $vf27w\n\t" \
        ".word 0x4A5B21FF # vclipw.z $vf4z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "b 32f\n\t" \
        "nop\n\t" \
        "4:\n\t" \
        "lw $6, " OP_MD_SPR(vertices) "(%2)\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, $6\n\t" \
        "add $3, $3, $6\n\t" \
        "add $4, $4, $6\n\t" \
        "add $5, $5, $6\n\t" \
        "lqc2 $vf4, 0x0($2)\n\t" \
        "lqc2 $vf5, 0x0($3)\n\t" \
        "lqc2 $vf6, 0x0($4)\n\t" \
        "lqc2 $vf7, 0x0($5)\n\t" \
        "sqc2 $vf4, 0x410(%2)\n\t" \
        "sqc2 $vf5, 0x440(%2)\n\t" \
        "sqc2 $vf7, 0x470(%2)\n\t" \
        "sqc2 $vf6, 0x4A0(%2)\n\t" \
        "sqc2 $vf4, 0x4D0(%2)\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_QUAD_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlb $5, $0, $5\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "qmtc2.ni $2, $vf4\n\t" \
        "qmtc2.ni $3, $vf5\n\t" \
        "qmtc2.ni $4, $vf6\n\t" \
        "qmtc2.ni $5, $vf7\n\t" \
        OP_MD_LOAD_SHADING_ASM(OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf4, $vf4\n\t" \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vitof0.xyzw $vf7, $vf7\n\t" \
        "vmul.xyzw $vf1, $vf4, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf6, $vf10\n\t" \
        "vmul.xyzw $vf4, $vf7, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vadd.xyzw $vf4, $vf4, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmini.xyzw $vf4, $vf4, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vmax.xyzw $vf4, $vf4, $vf19\n\t" \
        "sqc2 $vf1, 0x420(%2)\n\t" \
        "sqc2 $vf2, 0x450(%2)\n\t" \
        "sqc2 $vf4, 0x480(%2)\n\t" \
        "sqc2 $vf3, 0x4B0(%2)\n\t" \
        "sqc2 $vf1, 0x4E0(%2)\n\t" \
        "addiu $3, $0, 0x4\n\t" \
        "addi $2, $3, -0x3\n\t" \
        "vsub.xyzw $vf9, $vf9, $vf9\n\t" \
        "addiu $4, %2, 0x400\n\t" \
        "sqc2 $vf22, 0x0($4)\n\t" \
        "sqc2 $vf23, 0x30($4)\n\t" \
        "sqc2 $vf24, 0x60($4)\n\t" \
        "blez $2, 5f\n\t" \
        "sqc2 $vf22, 0x90($4)\n\t" \
        "sqc2 $vf25, 0x60($4)\n\t" \
        "sqc2 $vf24, 0x90($4)\n\t" \
        "sqc2 $vf22, 0xC0($4)\n\t" \
        "5:\n\t" \
        "addiu $4, %2, 0x400\n\t" \
        "addiu $5, %2, 0x600\n\t" \
        "daddu $6, $3, $0\n\t" \
        "daddu $3, $0, $0\n\t" \
        "6:\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf5, 0x30($4)\n\t" \
        ".word 0x4BC109FF # vclipw.xyz $vf1xyz, $vf1w\n\t" \
        ".word 0x4BC529FF # vclipw.xyz $vf5xyz, $vf5w\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $7, $vi18\n\t" \
        "andi $2, $7, 0x800\n\t" \
        "andi $7, $7, 0x20\n\t" \
        "beqz $2, 7f\n\t" \
        "nop\n\t" \
        "bnez $7, 9f\n\t" \
        "lqc2 $vf6, 0x40($4)\n\t" \
        "lqc2 $vf7, 0x50($4)\n\t" \
        "vsubw.w $vf22, $vf9, $vf1w\n\t" \
        "vsubw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22z, $vf24z\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vnop\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vnop\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vnop\n\t" \
        "sqc2 $vf10, 0x0($5)\n\t" \
        "sqc2 $vf11, 0x10($5)\n\t" \
        "sqc2 $vf12, 0x20($5)\n\t" \
        "addiu $5, $5, 0x30\n\t" \
        "b 9f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "7:\n\t" \
        "nop\n\t" \
        "bnez $7, 8f\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "addiu $5, $5, 0x30\n\t" \
        "b 9f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "8:\n\t" \
        "lqc2 $vf6, 0x40($4)\n\t" \
        "lqc2 $vf7, 0x50($4)\n\t" \
        "vsubw.w $vf22, $vf9, $vf1w\n\t" \
        "vsubw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22z, $vf24z\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vnop\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vnop\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vnop\n\t" \
        "sqc2 $vf10, 0x30($5)\n\t" \
        "sqc2 $vf11, 0x40($5)\n\t" \
        "sqc2 $vf12, 0x50($5)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "addiu $5, $5, 0x60\n\t" \
        "addiu $3, $3, 0x2\n\t" \
        "9:\n\t" \
        "addiu $4, $4, 0x30\n\t" \
        "addi $6, $6, -0x1\n\t" \
        "bgtz $6, 6b\n\t" \
        "nop\n\t" \
        "dsrl $4, $5, 9\n\t" \
        "dsll $4, $4, 9\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "daddu $6, $3, $0\n\t" \
        "addiu $4, %2, 0x600\n\t" \
        "addiu $5, %2, 0x400\n\t" \
        "10:\n\t" \
        "bltz $6, 11f\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "addi $6, $6, -0x1\n\t" \
        "addiu $4, $4, 0x30\n\t" \
        "b 10b\n\t" \
        "addiu $5, $5, 0x30\n\t" \
        "11:\n\t" \
        "addiu $4, %2, 0x400\n\t" \
        "addiu $5, %2, 0x600\n\t" \
        "daddu $6, $3, $0\n\t" \
        "daddu $3, $0, $0\n\t" \
        "12:\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf5, 0x30($4)\n\t" \
        ".word 0x4BC109FF # vclipw.xyz $vf1xyz, $vf1w\n\t" \
        ".word 0x4BC529FF # vclipw.xyz $vf5xyz, $vf5w\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $7, $vi18\n\t" \
        "andi $2, $7, 0x80\n\t" \
        "andi $7, $7, 0x2\n\t" \
        "beqz $2, 13f\n\t" \
        "nop\n\t" \
        "bnez $7, 15f\n\t" \
        "lqc2 $vf6, 0x40($4)\n\t" \
        "lqc2 $vf7, 0x50($4)\n\t" \
        "vsubw.w $vf22, $vf9, $vf1w\n\t" \
        "vsubw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22x, $vf24x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vnop\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vnop\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vnop\n\t" \
        "sqc2 $vf10, 0x0($5)\n\t" \
        "sqc2 $vf11, 0x10($5)\n\t" \
        "sqc2 $vf12, 0x20($5)\n\t" \
        "addiu $5, $5, 0x30\n\t" \
        "b 15f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "13:\n\t" \
        "nop\n\t" \
        "bnez $7, 14f\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "addiu $5, $5, 0x30\n\t" \
        "b 15f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "14:\n\t" \
        "lqc2 $vf6, 0x40($4)\n\t" \
        "lqc2 $vf7, 0x50($4)\n\t" \
        "vsubw.w $vf22, $vf9, $vf1w\n\t" \
        "vsubw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22x, $vf24x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vsub.xyzw $vf13, $vf8, $vf4\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vmulx.xyzw $vf13, $vf13, $vf25x\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vadd.xyzw $vf13, $vf13, $vf4\n\t" \
        "sqc2 $vf10, 0x30($5)\n\t" \
        "sqc2 $vf11, 0x40($5)\n\t" \
        "sqc2 $vf12, 0x50($5)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "addiu $5, $5, 0x60\n\t" \
        "addiu $3, $3, 0x2\n\t" \
        "15:\n\t" \
        "addiu $4, $4, 0x30\n\t" \
        "addi $6, $6, -0x1\n\t" \
        "bgtz $6, 12b\n\t" \
        "nop\n\t" \
        "dsrl $4, $5, 9\n\t" \
        "dsll $4, $4, 9\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "addiu $4, %2, 0x600\n\t" \
        "addiu $5, %2, 0x400\n\t" \
        "daddu $6, $3, $0\n\t" \
        "daddu $3, $0, $0\n\t" \
        "16:\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf5, 0x30($4)\n\t" \
        ".word 0x4BC109FF # vclipw.xyz $vf1xyz, $vf1w\n\t" \
        ".word 0x4BC529FF # vclipw.xyz $vf5xyz, $vf5w\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $7, $vi18\n\t" \
        "andi $2, $7, 0x40\n\t" \
        "andi $7, $7, 0x1\n\t" \
        "beqz $2, 17f\n\t" \
        "nop\n\t" \
        "bnez $7, 19f\n\t" \
        "lqc2 $vf6, 0x40($4)\n\t" \
        "lqc2 $vf7, 0x50($4)\n\t" \
        "vaddw.w $vf22, $vf9, $vf1w\n\t" \
        "vaddw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22x, $vf24x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vnop\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vnop\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vnop\n\t" \
        "sqc2 $vf10, 0x0($5)\n\t" \
        "sqc2 $vf11, 0x10($5)\n\t" \
        "sqc2 $vf12, 0x20($5)\n\t" \
        "addiu $5, $5, 0x30\n\t" \
        "b 19f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "17:\n\t" \
        "nop\n\t" \
        "bnez $7, 18f\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "addiu $5, $5, 0x30\n\t" \
        "b 19f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "18:\n\t" \
        "lqc2 $vf6, 0x40($4)\n\t" \
        "lqc2 $vf7, 0x50($4)\n\t" \
        "vaddw.w $vf22, $vf9, $vf1w\n\t" \
        "vaddw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22x, $vf24x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vnop\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vnop\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vnop\n\t" \
        "sqc2 $vf10, 0x30($5)\n\t" \
        "sqc2 $vf11, 0x40($5)\n\t" \
        "sqc2 $vf12, 0x50($5)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "addiu $5, $5, 0x60\n\t" \
        "addiu $3, $3, 0x2\n\t" \
        "19:\n\t" \
        "addiu $4, $4, 0x30\n\t" \
        "addi $6, $6, -0x1\n\t" \
        "bgtz $6, 16b\n\t" \
        "nop\n\t" \
        "dsrl $4, $5, 9\n\t" \
        "dsll $4, $4, 9\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "addiu $4, %2, 0x400\n\t" \
        "addiu $5, %2, 0x600\n\t" \
        "daddu $6, $3, $0\n\t" \
        "daddu $3, $0, $0\n\t" \
        "20:\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf5, 0x30($4)\n\t" \
        ".word 0x4BC109FF # vclipw.xyz $vf1xyz, $vf1w\n\t" \
        ".word 0x4BC529FF # vclipw.xyz $vf5xyz, $vf5w\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $7, $vi18\n\t" \
        "andi $2, $7, 0x200\n\t" \
        "andi $7, $7, 0x8\n\t" \
        "beqz $2, 21f\n\t" \
        "nop\n\t" \
        "bnez $7, 23f\n\t" \
        "lqc2 $vf6, 0x40($4)\n\t" \
        "lqc2 $vf7, 0x50($4)\n\t" \
        "vsubw.w $vf22, $vf9, $vf1w\n\t" \
        "vsubw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22y, $vf24y\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vnop\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vnop\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vnop\n\t" \
        "sqc2 $vf10, 0x0($5)\n\t" \
        "sqc2 $vf11, 0x10($5)\n\t" \
        "sqc2 $vf12, 0x20($5)\n\t" \
        "addiu $5, $5, 0x30\n\t" \
        "b 23f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "21:\n\t" \
        "nop\n\t" \
        "bnez $7, 22f\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "addiu $5, $5, 0x30\n\t" \
        "b 23f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "22:\n\t" \
        "lqc2 $vf6, 0x40($4)\n\t" \
        "lqc2 $vf7, 0x50($4)\n\t" \
        "vsubw.w $vf22, $vf9, $vf1w\n\t" \
        "vsubw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22y, $vf24y\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vnop\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vnop\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vnop\n\t" \
        "sqc2 $vf10, 0x30($5)\n\t" \
        "sqc2 $vf11, 0x40($5)\n\t" \
        "sqc2 $vf12, 0x50($5)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "addiu $5, $5, 0x60\n\t" \
        "addiu $3, $3, 0x2\n\t" \
        "23:\n\t" \
        "addiu $4, $4, 0x30\n\t" \
        "addi $6, $6, -0x1\n\t" \
        "bgtz $6, 20b\n\t" \
        "nop\n\t" \
        "dsrl $4, $5, 9\n\t" \
        "dsll $4, $4, 9\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "addiu $4, %2, 0x600\n\t" \
        "addiu $5, %2, 0x400\n\t" \
        "daddu $6, $3, $0\n\t" \
        "daddu $3, $0, $0\n\t" \
        "24:\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf5, 0x30($4)\n\t" \
        ".word 0x4BC109FF # vclipw.xyz $vf1xyz, $vf1w\n\t" \
        ".word 0x4BC529FF # vclipw.xyz $vf5xyz, $vf5w\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $7, $vi18\n\t" \
        "andi $2, $7, 0x100\n\t" \
        "andi $7, $7, 0x4\n\t" \
        "beqz $2, 25f\n\t" \
        "nop\n\t" \
        "bnez $7, 27f\n\t" \
        "lqc2 $vf6, 0x40($4)\n\t" \
        "lqc2 $vf7, 0x50($4)\n\t" \
        "vaddw.w $vf22, $vf9, $vf1w\n\t" \
        "vaddw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22y, $vf24y\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vnop\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vnop\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vnop\n\t" \
        "sqc2 $vf10, 0x0($5)\n\t" \
        "sqc2 $vf11, 0x10($5)\n\t" \
        "sqc2 $vf12, 0x20($5)\n\t" \
        "addiu $5, $5, 0x30\n\t" \
        "b 27f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "25:\n\t" \
        "nop\n\t" \
        "bnez $7, 26f\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "addiu $5, $5, 0x30\n\t" \
        "b 27f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "26:\n\t" \
        "lqc2 $vf6, 0x40($4)\n\t" \
        "lqc2 $vf7, 0x50($4)\n\t" \
        "vaddw.w $vf22, $vf9, $vf1w\n\t" \
        "vaddw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22y, $vf24y\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vnop\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vnop\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vnop\n\t" \
        "sqc2 $vf10, 0x30($5)\n\t" \
        "sqc2 $vf11, 0x40($5)\n\t" \
        "sqc2 $vf12, 0x50($5)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "addiu $5, $5, 0x60\n\t" \
        "addiu $3, $3, 0x2\n\t" \
        "27:\n\t" \
        "addiu $4, $4, 0x30\n\t" \
        "addi $6, $6, -0x1\n\t" \
        "bgtz $6, 24b\n\t" \
        "nop\n\t" \
        "dsrl $4, $5, 9\n\t" \
        "dsll $4, $4, 9\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "lw $2, " OP_MD_SPR(activeTag) "(%2)\n\t" \
        "sub $5, $15, $2\n\t" \
        "addi $7, $5, -0x10\n\t" \
        "blez $7, 29f\n\t" \
        "lbu $6, 0x7($2)\n\t" \
        "dsrl $6, $6, 4\n\t" \
        "dsll $6, $6, 4\n\t" \
        "bnez $6, 28f\n\t" \
        "divu $0, $7, $6\n\t" \
        "break 0, 7\n\t" \
        "28:\n\t" \
        "mflo $7\n\t" \
        "mflo $6\n\t" \
        "sb $6, 0x0($2)\n\t" \
        "29:\n\t" \
        "lq $2, " OP_MD_SPR(clipTag) "(%2)\n\t" \
        "sq $2, 0x0($15)\n\t" \
        "sb $3, 0x0($15)\n\t" \
        "addiu $15, $15, 0x10\n\t" \
        "lqc2 $vf15, " OP_MD_SPR(modelMatrix) "(%2)\n\t" \
        "lqc2 $vf16, " OP_MD_SPR(modelMatrix) "+0x10(%2)\n\t" \
        "lqc2 $vf17, " OP_MD_SPR(modelMatrix) "+0x20(%2)\n\t" \
        "lqc2 $vf18, " OP_MD_SPR(modelMatrix) "+0x30(%2)\n\t" \
        "daddu $2, $0, $0\n\t" \
        "addiu $5, %2, 0x400\n\t" \
        "30:\n\t" \
        "beq $2, $3, 31f\n\t" \
        "lqc2 $vf2, 0x10($5)\n\t" \
        "lqc2 $vf3, 0x20($5)\n\t" \
        "vmulax.xyzw ACC, $vf15, $vf2x\n\t" \
        "vmadday.xyzw ACC, $vf16, $vf2y\n\t" \
        "vmaddaz.xyzw ACC, $vf17, $vf2z\n\t" \
        "vmaddw.xyzw $vf2, $vf18, $vf2w\n\t" \
        "vdiv Q, $vf0w, $vf2w\n\t" \
        "sltiu $4, $2, 0x2\n\t" \
        "dsll $4, $4, 15\n\t" \
        "addiu $2, $2, 0x1\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf2, $vf2, Q\n\t" \
        "vftoi4.xyz $vf2, $vf2\n\t" \
        "sqc2 $vf3, 0x0($15)\n\t" \
        "sqc2 $vf2, 0x10($15)\n\t" \
        "sw $4, 0x1C($15)\n\t" \
        "addiu $5, $5, 0x30\n\t" \
        "b 30b\n\t" \
        "addiu $15, $15, 0x20\n\t" \
        "31:\n\t" \
        "add $14, $14, $3\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%2)\n\t" \
        "sq $2, 0x0($15)\n\t" \
        "sw $15, " OP_MD_SPR(activeTag) "(%2)\n\t" \
        "b 33f\n\t" \
        "addiu $15, $15, 0x10\n\t" \
        "32:\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_QUAD_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlb $5, $0, $5\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "qmtc2.ni $2, $vf5\n\t" \
        "qmtc2.ni $3, $vf6\n\t" \
        "qmtc2.ni $4, $vf7\n\t" \
        "qmtc2.ni $5, $vf8\n\t" \
        OP_MD_LOAD_SHADING_ASM(OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vitof0.xyzw $vf7, $vf7\n\t" \
        "vitof0.xyzw $vf8, $vf8\n\t" \
        "vmul.xyzw $vf1, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf6, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf7, $vf10\n\t" \
        "vmul.xyzw $vf4, $vf8, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vadd.xyzw $vf4, $vf4, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmini.xyzw $vf4, $vf4, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vmax.xyzw $vf4, $vf4, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "vftoi0.xyzw $vf4, $vf4\n\t" \
        "sqc2 $vf1, 0x0($15)\n\t" \
        "sqc2 $vf2, 0x20($15)\n\t" \
        "sqc2 $vf3, 0x40($15)\n\t" \
        "sqc2 $vf4, 0x60($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "vftoi4.xyz $vf18, $vf18\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "qmfc2.ni $5, $vf18\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "pand $5, $5, $11\n\t" \
        "ori $6, $0, 0x8000\n\t" \
        "sq $2, 0x10($15)\n\t" \
        "sq $3, 0x30($15)\n\t" \
        "sq $4, 0x50($15)\n\t" \
        "sq $5, 0x70($15)\n\t" \
        "sw $6, 0x1C($15)\n\t" \
        "sw $6, 0x3C($15)\n\t" \
        "addi $15, $15, 0x80\n\t" \
        "addi $14, $14, 0x4\n\t" \
        "33:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x14\n\t" \
        OP_MD_NEXT_FACE(OmdG4) \
        "bgez $2, 34f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "34:\n\t" \
        "lw $2, " OP_MD_SPR(quads) "(%2)\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, " OP_MD_SPR(quads) "(%4)\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %5, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "35:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 35b\n\t" \
        "lw $3, " OP_MD_SPR(activeTag) "(%6)\n\t" \
        "sub $5, $15, $3\n\t" \
        "addi $7, $5, -0x10\n\t" \
        "blez $7, 37f\n\t" \
        "lbu $6, 0x7($3)\n\t" \
        "dsrl $6, $6, 4\n\t" \
        "dsll $6, $6, 4\n\t" \
        "bnez $6, 36f\n\t" \
        "divu $0, $7, $6\n\t" \
        "break 0, 7\n\t" \
        "36:\n\t" \
        "mflo $7\n\t" \
        "mflo $6\n\t" \
        "sb $6, 0x0($3)\n\t" \
        "37:\n\t" \
        "sub $7, $15, $4\n\t" \
        "dsrl $7, $7, 4\n\t" \
        "addi $7, $7, -0x1\n\t" \
        "sh $7, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 38f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "38:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "39:\n\t" \
        OP_MD_LOAD_S012_ASM(%7, OP_MD_OFFSET_savedS2) \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count) : "r"(spr), "r"(raw_vtx), "r"(spr), "r"(spr), "r"(spr), "r"(spr) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: Clip against view frustum planes, project and emit textured quads as GIF packets. Evidence: vnop
 * padding for VU0 pipeline hazards; .set noreorder with hand-filled delay slots; trapping add/addi; MMI/128-bit and
 * COP2 macro-mode instructions. Borrows $16-$18 across the loop and saves/restores them at 0x3D0-0x3F0(spr). */
#define OP_MD_DRAW_CLIP_QUAD_TEX(prim, count, spr, raw_vtx) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%2)\n\t" \
        "daddu $17, %3, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_ASM("addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 39f\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%2)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %2, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "addi $4, $15, -0x10\n\t" \
        "sq $2, 0x0($4)\n\t" \
        "sw $4, " OP_MD_SPR(activeTag) "(%2)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "add $5, $5, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "lqc2 $vf18, 0x0($5)\n\t" \
        "andi $7, $18, 0x10\n\t" \
        "beqz $7, 3f\n\t" \
        "vsub.xyzw $vf7, $vf15, $vf16\n\t" \
        "vsub.xyzw $vf8, $vf17, $vf16\n\t" \
        "vopmula.xyz ACC, $vf7, $vf8\n\t" \
        "vopmsub.xyz $vf9, $vf8, $vf7\n\t" \
        "vftoi4.z $vf9, $vf9\n\t" \
        "qmfc2.ni $7, $vf9\n\t" \
        "pextuw $7, $0, $7\n\t" \
        "sll $7, $7, 0\n\t" \
        "bgez $7, 33f\n\t" \
        "3:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "lw $6, " OP_MD_SPR(clip) "(%2)\n\t" \
        "sub $7, $6, $17\n\t" \
        "add $2, $2, $7\n\t" \
        "add $3, $3, $7\n\t" \
        "add $4, $4, $7\n\t" \
        "add $5, $5, $7\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        "lqc2 $vf25, 0x0($5)\n\t" \
        ".word 0x4BD6B1FF # vclipw.xyz $vf22xyz, $vf22w\n\t" \
        ".word 0x4BD7B9FF # vclipw.xyz $vf23xyz, $vf23w\n\t" \
        ".word 0x4BD8C1FF # vclipw.xyz $vf24xyz, $vf24w\n\t" \
        ".word 0x4BD9C9FF # vclipw.xyz $vf25xyz, $vf25w\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $7, $vi18\n\t" \
        "lui $2, 0x4\n\t" \
        "ori $2, $2, 0x1041\n\t" \
        "and $3, $7, $2\n\t" \
        "beq $3, $2, 33f\n\t" \
        "dsll $2, $2, 1\n\t" \
        "and $3, $7, $2\n\t" \
        "beq $3, $2, 33f\n\t" \
        "dsll $2, $2, 1\n\t" \
        "and $3, $7, $2\n\t" \
        "beq $3, $2, 33f\n\t" \
        "dsll $2, $2, 1\n\t" \
        "and $3, $7, $2\n\t" \
        "beq $3, $2, 33f\n\t" \
        "dsll $2, $2, 1\n\t" \
        "and $3, $7, $2\n\t" \
        "beq $3, $2, 33f\n\t" \
        "dsll $2, $2, 1\n\t" \
        "and $3, $7, $2\n\t" \
        "beq $3, $2, 33f\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vsub.xyz $vf4, $vf18, $vf27\n\t" \
        ".word 0x4B9C09FF # vclipw.xy $vf1xy, $vf28w\n\t" \
        ".word 0x4B9C11FF # vclipw.xy $vf2xy, $vf28w\n\t" \
        ".word 0x4B9C19FF # vclipw.xy $vf3xy, $vf28w\n\t" \
        ".word 0x4B9C21FF # vclipw.xy $vf4xy, $vf28w\n\t" \
        "lui $2, 0x3c\n\t" \
        "ori $2, $2, 0xf3cf\n\t" \
        "lui $3, 0x3\n\t" \
        "ori $3, $3, 0xc30\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B09FF # vclipw.z $vf1z, $vf27w\n\t" \
        ".word 0x4A5B11FF # vclipw.z $vf2z, $vf27w\n\t" \
        ".word 0x4A5B19FF # vclipw.z $vf3z, $vf27w\n\t" \
        ".word 0x4A5B21FF # vclipw.z $vf4z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "b 32f\n\t" \
        "nop\n\t" \
        "4:\n\t" \
        "lw $6, " OP_MD_SPR(vertices) "(%2)\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, $6\n\t" \
        "add $3, $3, $6\n\t" \
        "add $4, $4, $6\n\t" \
        "add $5, $5, $6\n\t" \
        "lqc2 $vf4, 0x0($2)\n\t" \
        "lqc2 $vf5, 0x0($3)\n\t" \
        "lqc2 $vf6, 0x0($4)\n\t" \
        "lqc2 $vf7, 0x0($5)\n\t" \
        "sqc2 $vf4, 0x410(%2)\n\t" \
        "sqc2 $vf5, 0x450(%2)\n\t" \
        "sqc2 $vf7, 0x490(%2)\n\t" \
        "sqc2 $vf6, 0x4D0(%2)\n\t" \
        "sqc2 $vf4, 0x510(%2)\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_QUAD_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlb $5, $0, $5\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "qmtc2.ni $2, $vf4\n\t" \
        "qmtc2.ni $3, $vf5\n\t" \
        "qmtc2.ni $4, $vf6\n\t" \
        "qmtc2.ni $5, $vf7\n\t" \
        OP_MD_LOAD_SHADING_ASM(OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf4, $vf4\n\t" \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vitof0.xyzw $vf7, $vf7\n\t" \
        "vmul.xyzw $vf1, $vf4, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf6, $vf10\n\t" \
        "vmul.xyzw $vf4, $vf7, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vadd.xyzw $vf4, $vf4, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmini.xyzw $vf4, $vf4, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vmax.xyzw $vf4, $vf4, $vf19\n\t" \
        "sqc2 $vf1, 0x420(%2)\n\t" \
        "sqc2 $vf2, 0x460(%2)\n\t" \
        "sqc2 $vf4, 0x4A0(%2)\n\t" \
        "sqc2 $vf3, 0x4E0(%2)\n\t" \
        "sqc2 $vf1, 0x520(%2)\n\t" \
        "lq $6, " OP_MD_SPR(shadingColor) "+16(%2)\n\t" \
        OP_MD_LOAD_QUAD_UV \
        "and $2, $2, $10\n\t" \
        "and $3, $3, $10\n\t" \
        "and $4, $4, $10\n\t" \
        "and $5, $5, $10\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "pcpyld $2, $12, $2\n\t" \
        "pcpyld $3, $12, $3\n\t" \
        "pcpyld $4, $12, $4\n\t" \
        "pcpyld $5, $12, $5\n\t" \
        "paddw $2, $2, $6\n\t" \
        "paddw $3, $3, $6\n\t" \
        "paddw $4, $4, $6\n\t" \
        "paddw $5, $5, $6\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "qmtc2.ni $5, $vf4\n\t" \
        "vitof12.xyz $vf1, $vf1\n\t" \
        "vitof12.xyz $vf2, $vf2\n\t" \
        "vitof12.xyz $vf3, $vf3\n\t" \
        "vitof12.xyz $vf4, $vf4\n\t" \
        "sqc2 $vf1, 0x430(%2)\n\t" \
        "sqc2 $vf2, 0x470(%2)\n\t" \
        "sqc2 $vf4, 0x4B0(%2)\n\t" \
        "sqc2 $vf3, 0x4F0(%2)\n\t" \
        "sqc2 $vf1, 0x530(%2)\n\t" \
        "addiu $3, $0, 0x4\n\t" \
        "addi $2, $3, -0x3\n\t" \
        "vsub.xyzw $vf9, $vf9, $vf9\n\t" \
        "addiu $4, %2, 0x400\n\t" \
        "sqc2 $vf22, 0x0($4)\n\t" \
        "sqc2 $vf23, 0x40($4)\n\t" \
        "sqc2 $vf24, 0x80($4)\n\t" \
        "blez $2, 5f\n\t" \
        "sqc2 $vf22, 0xC0($4)\n\t" \
        "sqc2 $vf25, 0x80($4)\n\t" \
        "sqc2 $vf24, 0xC0($4)\n\t" \
        "sqc2 $vf22, 0x100($4)\n\t" \
        "5:\n\t" \
        "addiu $4, %2, 0x400\n\t" \
        "addiu $5, %2, 0x600\n\t" \
        "daddu $6, $3, $0\n\t" \
        "daddu $3, $0, $0\n\t" \
        "6:\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf5, 0x40($4)\n\t" \
        ".word 0x4BC109FF # vclipw.xyz $vf1xyz, $vf1w\n\t" \
        ".word 0x4BC529FF # vclipw.xyz $vf5xyz, $vf5w\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "lqc2 $vf4, 0x30($4)\n\t" \
        "vnop\n\t" \
        "cfc2.ni $7, $vi18\n\t" \
        "andi $2, $7, 0x800\n\t" \
        "andi $7, $7, 0x20\n\t" \
        "beqz $2, 7f\n\t" \
        "nop\n\t" \
        "bnez $7, 9f\n\t" \
        "lqc2 $vf6, 0x50($4)\n\t" \
        "lqc2 $vf7, 0x60($4)\n\t" \
        "lqc2 $vf8, 0x70($4)\n\t" \
        "vsubw.w $vf22, $vf9, $vf1w\n\t" \
        "vsubw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22z, $vf24z\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vsub.xyzw $vf13, $vf8, $vf4\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vmulx.xyzw $vf13, $vf13, $vf25x\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vadd.xyzw $vf13, $vf13, $vf4\n\t" \
        "sqc2 $vf10, 0x0($5)\n\t" \
        "sqc2 $vf11, 0x10($5)\n\t" \
        "sqc2 $vf12, 0x20($5)\n\t" \
        "sqc2 $vf13, 0x30($5)\n\t" \
        "addiu $5, $5, 0x40\n\t" \
        "b 9f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "7:\n\t" \
        "nop\n\t" \
        "bnez $7, 8f\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "addiu $5, $5, 0x40\n\t" \
        "b 9f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "8:\n\t" \
        "lqc2 $vf6, 0x50($4)\n\t" \
        "lqc2 $vf7, 0x60($4)\n\t" \
        "lqc2 $vf8, 0x70($4)\n\t" \
        "vsubw.w $vf22, $vf9, $vf1w\n\t" \
        "vsubw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22z, $vf24z\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vsub.xyzw $vf13, $vf8, $vf4\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vmulx.xyzw $vf13, $vf13, $vf25x\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vadd.xyzw $vf13, $vf13, $vf4\n\t" \
        "sqc2 $vf10, 0x40($5)\n\t" \
        "sqc2 $vf11, 0x50($5)\n\t" \
        "sqc2 $vf12, 0x60($5)\n\t" \
        "sqc2 $vf13, 0x70($5)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "addiu $5, $5, 0x80\n\t" \
        "addiu $3, $3, 0x2\n\t" \
        "9:\n\t" \
        "addiu $4, $4, 0x40\n\t" \
        "addi $6, $6, -0x1\n\t" \
        "bgtz $6, 6b\n\t" \
        "nop\n\t" \
        "dsrl $4, $5, 9\n\t" \
        "dsll $4, $4, 9\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "lqc2 $vf4, 0x30($4)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "daddu $6, $3, $0\n\t" \
        "addiu $4, %2, 0x600\n\t" \
        "addiu $5, %2, 0x400\n\t" \
        "10:\n\t" \
        "bltz $6, 11f\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "lqc2 $vf4, 0x30($4)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "addi $6, $6, -0x1\n\t" \
        "addiu $4, $4, 0x40\n\t" \
        "b 10b\n\t" \
        "addiu $5, $5, 0x40\n\t" \
        "11:\n\t" \
        "addiu $4, %2, 0x400\n\t" \
        "addiu $5, %2, 0x600\n\t" \
        "daddu $6, $3, $0\n\t" \
        "daddu $3, $0, $0\n\t" \
        "12:\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf5, 0x40($4)\n\t" \
        ".word 0x4BC109FF # vclipw.xyz $vf1xyz, $vf1w\n\t" \
        ".word 0x4BC529FF # vclipw.xyz $vf5xyz, $vf5w\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "lqc2 $vf4, 0x30($4)\n\t" \
        "vnop\n\t" \
        "cfc2.ni $7, $vi18\n\t" \
        "andi $2, $7, 0x80\n\t" \
        "andi $7, $7, 0x2\n\t" \
        "beqz $2, 13f\n\t" \
        "nop\n\t" \
        "bnez $7, 15f\n\t" \
        "lqc2 $vf6, 0x50($4)\n\t" \
        "lqc2 $vf7, 0x60($4)\n\t" \
        "lqc2 $vf8, 0x70($4)\n\t" \
        "vsubw.w $vf22, $vf9, $vf1w\n\t" \
        "vsubw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22x, $vf24x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vsub.xyzw $vf13, $vf8, $vf4\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vmulx.xyzw $vf13, $vf13, $vf25x\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vadd.xyzw $vf13, $vf13, $vf4\n\t" \
        "sqc2 $vf10, 0x0($5)\n\t" \
        "sqc2 $vf11, 0x10($5)\n\t" \
        "sqc2 $vf12, 0x20($5)\n\t" \
        "sqc2 $vf13, 0x30($5)\n\t" \
        "addiu $5, $5, 0x40\n\t" \
        "b 15f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "13:\n\t" \
        "nop\n\t" \
        "bnez $7, 14f\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "addiu $5, $5, 0x40\n\t" \
        "b 15f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "14:\n\t" \
        "lqc2 $vf6, 0x50($4)\n\t" \
        "lqc2 $vf7, 0x60($4)\n\t" \
        "lqc2 $vf8, 0x70($4)\n\t" \
        "vsubw.w $vf22, $vf9, $vf1w\n\t" \
        "vsubw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22x, $vf24x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vsub.xyzw $vf13, $vf8, $vf4\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vmulx.xyzw $vf13, $vf13, $vf25x\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vadd.xyzw $vf13, $vf13, $vf4\n\t" \
        "sqc2 $vf10, 0x40($5)\n\t" \
        "sqc2 $vf11, 0x50($5)\n\t" \
        "sqc2 $vf12, 0x60($5)\n\t" \
        "sqc2 $vf13, 0x70($5)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "addiu $5, $5, 0x80\n\t" \
        "addiu $3, $3, 0x2\n\t" \
        "15:\n\t" \
        "addiu $4, $4, 0x40\n\t" \
        "addi $6, $6, -0x1\n\t" \
        "bgtz $6, 12b\n\t" \
        "nop\n\t" \
        "dsrl $4, $5, 9\n\t" \
        "dsll $4, $4, 9\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "lqc2 $vf4, 0x30($4)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "addiu $4, %2, 0x600\n\t" \
        "addiu $5, %2, 0x400\n\t" \
        "daddu $6, $3, $0\n\t" \
        "daddu $3, $0, $0\n\t" \
        "16:\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf5, 0x40($4)\n\t" \
        ".word 0x4BC109FF # vclipw.xyz $vf1xyz, $vf1w\n\t" \
        ".word 0x4BC529FF # vclipw.xyz $vf5xyz, $vf5w\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "lqc2 $vf4, 0x30($4)\n\t" \
        "vnop\n\t" \
        "cfc2.ni $7, $vi18\n\t" \
        "andi $2, $7, 0x40\n\t" \
        "andi $7, $7, 0x1\n\t" \
        "beqz $2, 17f\n\t" \
        "nop\n\t" \
        "bnez $7, 19f\n\t" \
        "lqc2 $vf6, 0x50($4)\n\t" \
        "lqc2 $vf7, 0x60($4)\n\t" \
        "lqc2 $vf8, 0x70($4)\n\t" \
        "vaddw.w $vf22, $vf9, $vf1w\n\t" \
        "vaddw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22x, $vf24x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vsub.xyzw $vf13, $vf8, $vf4\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vmulx.xyzw $vf13, $vf13, $vf25x\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vadd.xyzw $vf13, $vf13, $vf4\n\t" \
        "sqc2 $vf10, 0x0($5)\n\t" \
        "sqc2 $vf11, 0x10($5)\n\t" \
        "sqc2 $vf12, 0x20($5)\n\t" \
        "sqc2 $vf13, 0x30($5)\n\t" \
        "addiu $5, $5, 0x40\n\t" \
        "b 19f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "17:\n\t" \
        "nop\n\t" \
        "bnez $7, 18f\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "addiu $5, $5, 0x40\n\t" \
        "b 19f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "18:\n\t" \
        "lqc2 $vf6, 0x50($4)\n\t" \
        "lqc2 $vf7, 0x60($4)\n\t" \
        "lqc2 $vf8, 0x70($4)\n\t" \
        "vaddw.w $vf22, $vf9, $vf1w\n\t" \
        "vaddw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22x, $vf24x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vsub.xyzw $vf13, $vf8, $vf4\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vmulx.xyzw $vf13, $vf13, $vf25x\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vadd.xyzw $vf13, $vf13, $vf4\n\t" \
        "sqc2 $vf10, 0x40($5)\n\t" \
        "sqc2 $vf11, 0x50($5)\n\t" \
        "sqc2 $vf12, 0x60($5)\n\t" \
        "sqc2 $vf13, 0x70($5)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "addiu $5, $5, 0x80\n\t" \
        "addiu $3, $3, 0x2\n\t" \
        "19:\n\t" \
        "addiu $4, $4, 0x40\n\t" \
        "addi $6, $6, -0x1\n\t" \
        "bgtz $6, 16b\n\t" \
        "nop\n\t" \
        "dsrl $4, $5, 9\n\t" \
        "dsll $4, $4, 9\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "lqc2 $vf4, 0x30($4)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "addiu $4, %2, 0x400\n\t" \
        "addiu $5, %2, 0x600\n\t" \
        "daddu $6, $3, $0\n\t" \
        "daddu $3, $0, $0\n\t" \
        "20:\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf5, 0x40($4)\n\t" \
        ".word 0x4BC109FF # vclipw.xyz $vf1xyz, $vf1w\n\t" \
        ".word 0x4BC529FF # vclipw.xyz $vf5xyz, $vf5w\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "lqc2 $vf4, 0x30($4)\n\t" \
        "vnop\n\t" \
        "cfc2.ni $7, $vi18\n\t" \
        "andi $2, $7, 0x200\n\t" \
        "andi $7, $7, 0x8\n\t" \
        "beqz $2, 21f\n\t" \
        "nop\n\t" \
        "bnez $7, 23f\n\t" \
        "lqc2 $vf6, 0x50($4)\n\t" \
        "lqc2 $vf7, 0x60($4)\n\t" \
        "lqc2 $vf8, 0x70($4)\n\t" \
        "vsubw.w $vf22, $vf9, $vf1w\n\t" \
        "vsubw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22y, $vf24y\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vsub.xyzw $vf13, $vf8, $vf4\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vmulx.xyzw $vf13, $vf13, $vf25x\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vadd.xyzw $vf13, $vf13, $vf4\n\t" \
        "sqc2 $vf10, 0x0($5)\n\t" \
        "sqc2 $vf11, 0x10($5)\n\t" \
        "sqc2 $vf12, 0x20($5)\n\t" \
        "sqc2 $vf13, 0x30($5)\n\t" \
        "addiu $5, $5, 0x40\n\t" \
        "b 23f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "21:\n\t" \
        "nop\n\t" \
        "bnez $7, 22f\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "addiu $5, $5, 0x40\n\t" \
        "b 23f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "22:\n\t" \
        "lqc2 $vf6, 0x50($4)\n\t" \
        "lqc2 $vf7, 0x60($4)\n\t" \
        "lqc2 $vf8, 0x70($4)\n\t" \
        "vsubw.w $vf22, $vf9, $vf1w\n\t" \
        "vsubw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22y, $vf24y\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vsub.xyzw $vf13, $vf8, $vf4\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vmulx.xyzw $vf13, $vf13, $vf25x\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vadd.xyzw $vf13, $vf13, $vf4\n\t" \
        "sqc2 $vf10, 0x40($5)\n\t" \
        "sqc2 $vf11, 0x50($5)\n\t" \
        "sqc2 $vf12, 0x60($5)\n\t" \
        "sqc2 $vf13, 0x70($5)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "addiu $5, $5, 0x80\n\t" \
        "addiu $3, $3, 0x2\n\t" \
        "23:\n\t" \
        "addiu $4, $4, 0x40\n\t" \
        "addi $6, $6, -0x1\n\t" \
        "bgtz $6, 20b\n\t" \
        "nop\n\t" \
        "dsrl $4, $5, 9\n\t" \
        "dsll $4, $4, 9\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "lqc2 $vf4, 0x30($4)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "addiu $4, %2, 0x600\n\t" \
        "addiu $5, %2, 0x400\n\t" \
        "daddu $6, $3, $0\n\t" \
        "daddu $3, $0, $0\n\t" \
        "24:\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf5, 0x40($4)\n\t" \
        ".word 0x4BC109FF # vclipw.xyz $vf1xyz, $vf1w\n\t" \
        ".word 0x4BC529FF # vclipw.xyz $vf5xyz, $vf5w\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "lqc2 $vf4, 0x30($4)\n\t" \
        "vnop\n\t" \
        "cfc2.ni $7, $vi18\n\t" \
        "andi $2, $7, 0x100\n\t" \
        "andi $7, $7, 0x4\n\t" \
        "beqz $2, 25f\n\t" \
        "nop\n\t" \
        "bnez $7, 27f\n\t" \
        "lqc2 $vf6, 0x50($4)\n\t" \
        "lqc2 $vf7, 0x60($4)\n\t" \
        "lqc2 $vf8, 0x70($4)\n\t" \
        "vaddw.w $vf22, $vf9, $vf1w\n\t" \
        "vaddw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22y, $vf24y\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vsub.xyzw $vf13, $vf8, $vf4\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vmulx.xyzw $vf13, $vf13, $vf25x\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vadd.xyzw $vf13, $vf13, $vf4\n\t" \
        "sqc2 $vf10, 0x0($5)\n\t" \
        "sqc2 $vf11, 0x10($5)\n\t" \
        "sqc2 $vf12, 0x20($5)\n\t" \
        "sqc2 $vf13, 0x30($5)\n\t" \
        "addiu $5, $5, 0x40\n\t" \
        "b 27f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "25:\n\t" \
        "nop\n\t" \
        "bnez $7, 26f\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "addiu $5, $5, 0x40\n\t" \
        "b 27f\n\t" \
        "addiu $3, $3, 0x1\n\t" \
        "26:\n\t" \
        "lqc2 $vf6, 0x50($4)\n\t" \
        "lqc2 $vf7, 0x60($4)\n\t" \
        "lqc2 $vf8, 0x70($4)\n\t" \
        "vaddw.w $vf22, $vf9, $vf1w\n\t" \
        "vaddw.w $vf23, $vf9, $vf5w\n\t" \
        "vsubw.xyzw $vf22, $vf1, $vf22w\n\t" \
        "vsubw.xyzw $vf23, $vf5, $vf23w\n\t" \
        "vsub.xyz $vf24, $vf23, $vf22\n\t" \
        "vdiv Q, $vf22y, $vf24y\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf25, $vf0, Q\n\t" \
        "vabs.x $vf25, $vf25\n\t" \
        "vsub.xyzw $vf10, $vf5, $vf1\n\t" \
        "vsub.xyzw $vf11, $vf6, $vf2\n\t" \
        "vsub.xyzw $vf12, $vf7, $vf3\n\t" \
        "vsub.xyzw $vf13, $vf8, $vf4\n\t" \
        "vmulx.xyzw $vf10, $vf10, $vf25x\n\t" \
        "vmulx.xyzw $vf11, $vf11, $vf25x\n\t" \
        "vmulx.xyzw $vf12, $vf12, $vf25x\n\t" \
        "vmulx.xyzw $vf13, $vf13, $vf25x\n\t" \
        "vadd.xyzw $vf10, $vf10, $vf1\n\t" \
        "vadd.xyzw $vf11, $vf11, $vf2\n\t" \
        "vadd.xyzw $vf12, $vf12, $vf3\n\t" \
        "vadd.xyzw $vf13, $vf13, $vf4\n\t" \
        "sqc2 $vf10, 0x40($5)\n\t" \
        "sqc2 $vf11, 0x50($5)\n\t" \
        "sqc2 $vf12, 0x60($5)\n\t" \
        "sqc2 $vf13, 0x70($5)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "addiu $5, $5, 0x80\n\t" \
        "addiu $3, $3, 0x2\n\t" \
        "27:\n\t" \
        "addiu $4, $4, 0x40\n\t" \
        "addi $6, $6, -0x1\n\t" \
        "bgtz $6, 24b\n\t" \
        "nop\n\t" \
        "dsrl $4, $5, 9\n\t" \
        "dsll $4, $4, 9\n\t" \
        "lqc2 $vf1, 0x0($4)\n\t" \
        "lqc2 $vf2, 0x10($4)\n\t" \
        "lqc2 $vf3, 0x20($4)\n\t" \
        "lqc2 $vf4, 0x30($4)\n\t" \
        "sqc2 $vf1, 0x0($5)\n\t" \
        "sqc2 $vf2, 0x10($5)\n\t" \
        "sqc2 $vf3, 0x20($5)\n\t" \
        "sqc2 $vf4, 0x30($5)\n\t" \
        "lw $2, " OP_MD_SPR(activeTag) "(%2)\n\t" \
        "sub $5, $15, $2\n\t" \
        "addi $7, $5, -0x10\n\t" \
        "blez $7, 29f\n\t" \
        "lbu $6, 0x7($2)\n\t" \
        "dsrl $6, $6, 4\n\t" \
        "dsll $6, $6, 4\n\t" \
        "bnez $6, 28f\n\t" \
        "divu $0, $7, $6\n\t" \
        "break 0, 7\n\t" \
        "28:\n\t" \
        "mflo $7\n\t" \
        "mflo $6\n\t" \
        "sb $6, 0x0($2)\n\t" \
        "29:\n\t" \
        "lq $2, " OP_MD_SPR(clipTag) "(%2)\n\t" \
        "sq $2, 0x0($15)\n\t" \
        "sb $3, 0x0($15)\n\t" \
        "addiu $15, $15, 0x10\n\t" \
        "lqc2 $vf15, " OP_MD_SPR(modelMatrix) "(%2)\n\t" \
        "lqc2 $vf16, " OP_MD_SPR(modelMatrix) "+0x10(%2)\n\t" \
        "lqc2 $vf17, " OP_MD_SPR(modelMatrix) "+0x20(%2)\n\t" \
        "lqc2 $vf18, " OP_MD_SPR(modelMatrix) "+0x30(%2)\n\t" \
        "daddu $2, $0, $0\n\t" \
        "addiu $5, %2, 0x400\n\t" \
        "30:\n\t" \
        "beq $2, $3, 31f\n\t" \
        "lqc2 $vf2, 0x10($5)\n\t" \
        "lqc2 $vf3, 0x20($5)\n\t" \
        "lqc2 $vf4, 0x30($5)\n\t" \
        "vmulax.xyzw ACC, $vf15, $vf2x\n\t" \
        "vmadday.xyzw ACC, $vf16, $vf2y\n\t" \
        "vmaddaz.xyzw ACC, $vf17, $vf2z\n\t" \
        "vmaddw.xyzw $vf2, $vf18, $vf2w\n\t" \
        "vdiv Q, $vf0w, $vf2w\n\t" \
        "sltiu $4, $2, 0x2\n\t" \
        "dsll $4, $4, 15\n\t" \
        "addiu $2, $2, 0x1\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf2, $vf2, Q\n\t" \
        "vmulq.xyz $vf4, $vf4, Q\n\t" \
        "vftoi4.xyz $vf2, $vf2\n\t" \
        "sqc2 $vf3, 0x10($15)\n\t" \
        "sqc2 $vf4, 0x0($15)\n\t" \
        "sqc2 $vf2, 0x20($15)\n\t" \
        "sw $4, 0x2C($15)\n\t" \
        "addiu $5, $5, 0x40\n\t" \
        "b 30b\n\t" \
        "addiu $15, $15, 0x30\n\t" \
        "31:\n\t" \
        "add $14, $14, $3\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%2)\n\t" \
        "sq $2, 0x0($15)\n\t" \
        "sw $15, " OP_MD_SPR(activeTag) "(%2)\n\t" \
        "b 33f\n\t" \
        "addiu $15, $15, 0x10\n\t" \
        "32:\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_QUAD_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlb $5, $0, $5\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "qmtc2.ni $2, $vf5\n\t" \
        "qmtc2.ni $3, $vf6\n\t" \
        "qmtc2.ni $4, $vf7\n\t" \
        "qmtc2.ni $5, $vf8\n\t" \
        OP_MD_LOAD_SHADING_ASM(OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vitof0.xyzw $vf7, $vf7\n\t" \
        "vitof0.xyzw $vf8, $vf8\n\t" \
        "vmul.xyzw $vf1, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf6, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf7, $vf10\n\t" \
        "vmul.xyzw $vf4, $vf8, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vadd.xyzw $vf4, $vf4, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmini.xyzw $vf4, $vf4, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vmax.xyzw $vf4, $vf4, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "vftoi0.xyzw $vf4, $vf4\n\t" \
        "sqc2 $vf1, 0x10($15)\n\t" \
        "sqc2 $vf2, 0x40($15)\n\t" \
        "sqc2 $vf3, 0x70($15)\n\t" \
        "sqc2 $vf4, 0xA0($15)\n\t" \
        "lq $6, " OP_MD_SPR(shadingColor) "+16(%2)\n\t" \
        OP_MD_LOAD_QUAD_UV \
        "and $2, $2, $10\n\t" \
        "and $3, $3, $10\n\t" \
        "and $4, $4, $10\n\t" \
        "and $5, $5, $10\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "psllw $2, $2, 16\n\t" \
        "psllw $3, $3, 16\n\t" \
        "psllw $4, $4, 16\n\t" \
        "psllw $5, $5, 16\n\t" \
        "psraw $2, $2, 16\n\t" \
        "psraw $3, $3, 16\n\t" \
        "psraw $4, $4, 16\n\t" \
        "psraw $5, $5, 16\n\t" \
        "pcpyld $2, $12, $2\n\t" \
        "pcpyld $3, $12, $3\n\t" \
        "pcpyld $4, $12, $4\n\t" \
        "pcpyld $5, $12, $5\n\t" \
        "paddw $2, $2, $6\n\t" \
        "paddw $3, $3, $6\n\t" \
        "paddw $4, $4, $6\n\t" \
        "paddw $5, $5, $6\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "qmtc2.ni $5, $vf4\n\t" \
        "vitof12.xyz $vf1, $vf1\n\t" \
        "vitof12.xyz $vf2, $vf2\n\t" \
        "vitof12.xyz $vf3, $vf3\n\t" \
        "vitof12.xyz $vf4, $vf4\n\t" \
        "vmulw.xyz $vf5, $vf1, $vf15w\n\t" \
        "vmulw.xyz $vf6, $vf2, $vf16w\n\t" \
        "vmulw.xyz $vf7, $vf3, $vf17w\n\t" \
        "vmulw.xyz $vf8, $vf4, $vf18w\n\t" \
        "sqc2 $vf5, 0x0($15)\n\t" \
        "sqc2 $vf6, 0x30($15)\n\t" \
        "sqc2 $vf7, 0x60($15)\n\t" \
        "sqc2 $vf8, 0x90($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "vftoi4.xyz $vf18, $vf18\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "qmfc2.ni $5, $vf18\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "pand $5, $5, $11\n\t" \
        "ori $6, $0, 0x8000\n\t" \
        "sq $2, 0x20($15)\n\t" \
        "sq $3, 0x50($15)\n\t" \
        "sq $4, 0x80($15)\n\t" \
        "sq $5, 0xB0($15)\n\t" \
        "sw $6, 0x2C($15)\n\t" \
        "sw $6, 0x5C($15)\n\t" \
        "addi $15, $15, 0xC0\n\t" \
        "addi $14, $14, 0x4\n\t" \
        "33:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x14\n\t" \
        OP_MD_NEXT_FACE(OmdGT4) \
        "bgez $2, 34f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "34:\n\t" \
        "lw $2, " OP_MD_SPR(quads) "(%2)\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, " OP_MD_SPR(quads) "(%4)\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %5, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "35:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 35b\n\t" \
        "lw $3, " OP_MD_SPR(activeTag) "(%6)\n\t" \
        "sub $5, $15, $3\n\t" \
        "addi $7, $5, -0x10\n\t" \
        "blez $7, 37f\n\t" \
        "lbu $6, 0x7($3)\n\t" \
        "dsrl $6, $6, 4\n\t" \
        "dsll $6, $6, 4\n\t" \
        "bnez $6, 36f\n\t" \
        "divu $0, $7, $6\n\t" \
        "break 0, 7\n\t" \
        "36:\n\t" \
        "mflo $7\n\t" \
        "mflo $6\n\t" \
        "sb $6, 0x0($3)\n\t" \
        "37:\n\t" \
        "sub $7, $15, $4\n\t" \
        "dsrl $7, $7, 4\n\t" \
        "addi $7, $7, -0x1\n\t" \
        "sh $7, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 38f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "38:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "39:\n\t" \
        OP_MD_LOAD_S012_ASM(%7, OP_MD_OFFSET_savedS2) \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count) : "r"(spr), "r"(raw_vtx), "r"(spr), "r"(spr), "r"(spr), "r"(spr) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

#ifdef FFX_TARGET_INTL
#define OP_MD_SKIN_NORMALS "$23"
#else
#define OP_MD_SKIN_NORMALS "$20"
#endif

/* INLINE_ASM: VU0 skinning vertex transform and directional lighting loop (op_md_path3).
 * Evidence: VU0 COP2 (lqc2/vmulax/vsqrt/vwaitq/sqc2), MMI (pextlb/ppacb), .set noreorder.
 * DEBT(REG): The loop reads the points through $19 and the normals through $20 ($23 on intl). Neither this block nor
 * op_md_path3 sets them. The original relies on what its caller left there. No C variable holds these values, so there
 * is no operand to give. op_md_c.h takes both tables from the request.
 * It writes both rows, but has no "memory" clobber: in op_md_path3 gcc takes the two row pointers from registers behind the
 * block, where the clobber makes it load them again. A caller must not keep a value of the written rows in a variable across it. */
#define OP_MD_SKIN_TRANSFORM_AND_LIGHT(req, omd, vert_cnt, norm_buf, vtx_buf) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lw $2, 0x20(%0)\n\t" \
        "lqc2 $vf16, 0x0($2)\n\t" \
        "lqc2 $vf17, 0x10($2)\n\t" \
        "lqc2 $vf18, 0x20($2)\n\t" \
        "lqc2 $vf19, 0x30($2)\n\t" \
        "lw $3, 0x24(%0)\n\t" \
        "lqc2 $vf20, 0x0($3)\n\t" \
        "lqc2 $vf21, 0x10($3)\n\t" \
        "lqc2 $vf22, 0x20($3)\n\t" \
        "lqc2 $vf23, 0x30($3)\n\t" \
        "lw $2, 0x28(%0)\n\t" \
        "lqc2 $vf24, 0x0($2)\n\t" \
        "lqc2 $vf25, 0x10($2)\n\t" \
        "lqc2 $vf26, 0x20($2)\n\t" \
        "lqc2 $vf27, 0x30($2)\n\t" \
        "lw $3, 0x2C(%0)\n\t" \
        "lqc2 $vf28, 0x0($3)\n\t" \
        "lqc2 $vf29, 0x10($3)\n\t" \
        "lqc2 $vf30, 0x20($3)\n\t" \
        "lqc2 $vf31, 0x30($3)\n\t" \
        "lw $12, 0x1C(%1)\n\t" \
        "lh $13, 0x14(%1)\n\t" \
        "addu $12, $12, %1\n\t" \
        "addiu $12, $12, 0x10\n\t" \
        "sll $13, $13, 1\n\t" \
        "addu $13, $13, $12\n\t" \
        "vmul.xyz $vf1, $vf28, $vf28\n\t" \
        "vaddy.x $vf1, $vf1, $vf1y\n\t" \
        "vaddz.x $vf1, $vf1, $vf1z\n\t" \
        ".word 0x4A0103BD # vsqrt Q, $vf1x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf1, $vf0, Q\n\t" \
        "vdiv Q, $vf0w, $vf1x\n\t" \
        "vsub.xyzw $vf2, $vf0, $vf0\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf12, $vf28, Q\n\t" \
        "vmul.xyz $vf1, $vf29, $vf29\n\t" \
        "vaddy.x $vf1, $vf1, $vf1y\n\t" \
        "vaddz.x $vf1, $vf1, $vf1z\n\t" \
        ".word 0x4A0103BD # vsqrt Q, $vf1x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf1, $vf0, Q\n\t" \
        "vdiv Q, $vf0w, $vf1x\n\t" \
        "vsub.xyzw $vf2, $vf0, $vf0\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf13, $vf29, Q\n\t" \
        "vmul.xyz $vf1, $vf30, $vf30\n\t" \
        "vaddy.x $vf1, $vf1, $vf1y\n\t" \
        "vaddz.x $vf1, $vf1, $vf1z\n\t" \
        ".word 0x4A0103BD # vsqrt Q, $vf1x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf1, $vf0, Q\n\t" \
        "vdiv Q, $vf0w, $vf1x\n\t" \
        "vsub.xyzw $vf2, $vf0, $vf0\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf14, $vf30, Q\n\t" \
        "1:\n\t" \
        "blez %2, 99f\n\t" \
        "lhu $10, 0x0($13)\n\t" \
        "addi %2, %2, -0x1\n\t" \
        "beqz $10, 3f\n\t" \
        "addiu $13, $13, 0x2\n\t" \
        "lqc2 $vf1, 0x0($19)\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf1x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf1y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf1z\n\t" \
        "vmaddw.xyzw $vf2, $vf31, $vf1w\n\t" \
        "vsub.xyz $vf8, $vf24, $vf2\n\t" \
        "vsub.xyz $vf9, $vf25, $vf2\n\t" \
        "vsub.xyz $vf10, $vf26, $vf2\n\t" \
        "vsub.xyz $vf11, $vf27, $vf2\n\t" \
        "vmul.xyz $vf4, $vf8, $vf8\n\t" \
        "vmul.xyz $vf5, $vf9, $vf9\n\t" \
        "vmul.xyz $vf6, $vf10, $vf10\n\t" \
        "vmul.xyz $vf7, $vf11, $vf11\n\t" \
        "vaddy.x $vf4, $vf4, $vf4y\n\t" \
        "vaddy.x $vf5, $vf5, $vf5y\n\t" \
        "vaddy.x $vf6, $vf6, $vf6y\n\t" \
        "vaddy.x $vf7, $vf7, $vf7y\n\t" \
        "vaddz.x $vf4, $vf4, $vf4z\n\t" \
        "vaddz.x $vf5, $vf5, $vf5z\n\t" \
        "vaddz.x $vf6, $vf6, $vf6z\n\t" \
        "vaddz.x $vf7, $vf7, $vf7z\n\t" \
        "vsub.xyzw $vf3, $vf3, $vf3\n\t" \
        "vdiv Q, $vf0w, $vf4x\n\t" \
        "vmulw.xyz $vf8, $vf8, $vf24w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf8, $vf8, Q\n\t" \
        "vdiv Q, $vf0w, $vf5x\n\t" \
        "vmulw.xyz $vf9, $vf9, $vf25w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf9, $vf9, Q\n\t" \
        "vdiv Q, $vf0w, $vf6x\n\t" \
        "vmulw.xyz $vf10, $vf10, $vf26w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf10, $vf10, Q\n\t" \
        "vdiv Q, $vf0w, $vf7x\n\t" \
        "vmulw.xyz $vf11, $vf11, $vf27w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf11, $vf11, Q\n\t" \
        "vmove.w $vf8, $vf3\n\t" \
        "vmove.w $vf9, $vf3\n\t" \
        "vmove.w $vf10, $vf3\n\t" \
        "vmove.w $vf11, $vf3\n\t" \
        "qmfc2.ni $2, $vf8\n\t" \
        "qmfc2.ni $3, $vf9\n\t" \
        "qmfc2.ni $4, $vf10\n\t" \
        "qmfc2.ni $5, $vf11\n\t" \
        "pextlw $6, $3, $2\n\t" \
        "pextuw $7, $3, $2\n\t" \
        "pextlw $8, $5, $4\n\t" \
        "pextuw $9, $5, $4\n\t" \
        "pcpyld $2, $8, $6\n\t" \
        "pcpyud $3, $6, $8\n\t" \
        "pcpyld $4, $9, $7\n\t" \
        "pcpyud $5, $7, $9\n\t" \
        "qmtc2.ni $2, $vf8\n\t" \
        "qmtc2.ni $3, $vf9\n\t" \
        "qmtc2.ni $4, $vf10\n\t" \
        "qmtc2.ni $5, $vf11\n\t" \
        "vmulax.xyzw ACC, $vf8, $vf12x\n\t" \
        "vmadday.xyzw ACC, $vf9, $vf12y\n\t" \
        "vmaddz.xyzw $vf4, $vf10, $vf12z\n\t" \
        "vmulax.xyzw ACC, $vf8, $vf13x\n\t" \
        "vmadday.xyzw ACC, $vf9, $vf13y\n\t" \
        "vmaddz.xyzw $vf5, $vf10, $vf13z\n\t" \
        "vmulax.xyzw ACC, $vf8, $vf14x\n\t" \
        "vmadday.xyzw ACC, $vf9, $vf14y\n\t" \
        "vmaddz.xyzw $vf6, $vf10, $vf14z\n\t" \
        "vmulax.xyzw ACC, $vf16, $vf1x\n\t" \
        "vmadday.xyzw ACC, $vf17, $vf1y\n\t" \
        "vmaddaz.xyzw ACC, $vf18, $vf1z\n\t" \
        "vmaddw.xyzw $vf2, $vf19, $vf1w\n\t" \
        "vdiv Q, $vf0w, $vf2w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf2, $vf2, Q\n\t" \
        "vmulq.w $vf2, $vf0, Q\n\t" \
        "sqc2 $vf2, 0x0(%4)\n\t" \
        "2:\n\t" \
        "lhu $2, 0x0($13)\n\t" \
        "dsll $3, $2, 1\n\t" \
        "add $3, $3, $12\n\t" \
        "lhu $3, 0x0($3)\n\t" \
        "dsll $3, $3, 4\n\t" \
        "add $3, $3, " OP_MD_SKIN_NORMALS "\n\t" \
        "lqc2 $vf1, 0x0($3)\n\t" \
        "vmove.w $vf1, $vf0\n\t" \
        "vsub.xyzw $vf3, $vf3, $vf3\n\t" \
        "vmulax.xyzw ACC, $vf4, $vf1x\n\t" \
        "vmadday.xyzw ACC, $vf5, $vf1y\n\t" \
        "vmaddaz.xyzw ACC, $vf6, $vf1z\n\t" \
        "vmaddw.xyzw $vf1, $vf11, $vf1w\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf3\n\t" \
        "vmulax.xyzw ACC, $vf20, $vf1x\n\t" \
        "vmadday.xyzw ACC, $vf21, $vf1y\n\t" \
        "vmaddaz.xyzw ACC, $vf22, $vf1z\n\t" \
        "vmaddw.xyzw $vf1, $vf23, $vf1w\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf3\n\t" \
        "dsll $2, $2, 4\n\t" \
        "add $2, $2, %3\n\t" \
        "addi $10, $10, -0x1\n\t" \
        "sqc2 $vf1, 0x0($2)\n\t" \
        "bgtz $10, 2b\n\t" \
        "addiu $13, $13, 0x2\n\t" \
        "3:\n\t" \
        "addiu $19, $19, 0x10\n\t" \
        "addiu %4, %4, 0x10\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "99:\n\t" \
        ".set reorder\n\t" \
        : : "r"(req), "r"(omd), "r"(vert_cnt), "r"(norm_buf), "r"(vtx_buf) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$12", "$13", "$19")

/* Direct triangle and strip kernels share the scratchpad setup and DMA loop.
 * %0, %1 advance through the group, %2 counts drawn triangles, %3 is the byte stride,
 * %4 points at scratch and %5 at the projected vertices. */
#define OP_MD_DIRECT_BEGIN_ASM \
        "lw $18, " OP_MD_SPR(flags) "(%4)\n\t" \
        "daddu $17, %5, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_TO_ASM(%4, OP_MD_SPR(packetQwords) "(%4)", "%3", "addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 8f\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%4)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %4, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t"

#define OP_MD_DIRECT_WAIT_ASM(delay) \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "6:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        delay \
        "bne $0, $3, 6b\n\t"

#define OP_MD_DIRECT_SEND_ASM(addr) \
        "addiu $5, $0, -0x1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 7f\n\t" \
        "sw " #addr ", 0x30($2)\n\t" \
        "7:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t"

#define OP_MD_DIRECT_FLUSH_ASM(delay, fillTag) \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %4, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        OP_MD_DIRECT_WAIT_ASM(delay) \
        "lbu $6, 0x17($4)\n\t" \
        "srl $6, $6, 4\n\t" \
        "multu $6, $14\n\t" \
        fillTag \
        "sq $0, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "mflo $6\n\t" \
        "addi $6, $6, 0x1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        OP_MD_DIRECT_SEND_ASM($4) \
        "b 1b\n\t" \
        "nop\n\t" \
        "8:\n\t"

#ifdef FFX_TARGET_INTL
#define OP_MD_TRI_WAIT_PADDING ""
#else
#define OP_MD_TRI_WAIT_PADDING "nop\n\tnop\n\tnop\n\tnop\n\tnop\n\t"
#endif

/* INLINE_ASM: VU0 direct untextured triangle rasterization/DMA packet loop (op_md_path3).
 * Evidence: VU0 COP2 (lqc2/vclipw/sqc2), .set noreorder, trapping add/addi/sub.
 * The counter of drawn faces is an operand: the text loads it, adds the faces of the packet and stores it.
 * packetBytes is one too: the text stores it in front of its first branch and does not read it before. */
#define OP_MD_DRAW_DIRECT_TRI_UNTEX(prim, count, spr, vtx_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        OP_MD_DIRECT_BEGIN_ASM \
        OP_MD_LOAD_TRI_VERTICES \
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
        "bgez $2, 4f\n\t" \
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
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_TRI_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "qmtc2.ni $2, $vf4\n\t" \
        "qmtc2.ni $3, $vf5\n\t" \
        "qmtc2.ni $4, $vf6\n\t" \
        OP_MD_LOAD_SHADING_FROM_ASM(%4, OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf4, $vf4\n\t" \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vmul.xyzw $vf1, $vf4, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf6, $vf10\n\t" \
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
        "sqc2 $vf1, 0x0($15)\n\t" \
        "sqc2 $vf2, 0x20($15)\n\t" \
        "sqc2 $vf3, 0x40($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "sq $2, 0x10($15)\n\t" \
        "sq $3, 0x30($15)\n\t" \
        "sq $4, 0x50($15)\n\t" \
        "addi $15, $15, 0x60\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "4:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdG3) \
        "bgez $2, 5f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        OP_MD_DIRECT_FLUSH_ASM(OP_MD_TRI_WAIT_PADDING, "sb $14, 0x10($4)\n\t") \
        OP_MD_LOAD_S012_ASM(%4, OP_MD_OFFSET_savedS2) \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->triangles), "=m"(MODEL_RENDER(spr)->packetBytes) \
        : "r"(spr), "r"(vtx_buf) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: One vertex per record. Keep the two previous positions, clip flags and winding across DMA
 * packets. Bit 15 of an index restarts the strip without drawing the connecting triangle. The first
 * packet sets PRIM, the following packets keep it, and an empty packet sets EOP. */
#define OP_MD_DRAW_DIRECT_STRIP(prim, count, spr, vtx_buf, endPacket) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        OP_MD_DIRECT_BEGIN_ASM \
        "lhu $2, 4(%0)\n\t" \
        "andi $7, $2, 0x8000\n\t" \
        "andi $2, $2, 0x7fff\n\t" \
        "dsll $2, $2, 4\n\t" \
        "add $2, $2, $17\n\t" \
        "lqc2 $vf15, 0($2)\n\t" \
        "lqc2 $vf16, 0x1a0(%4)\n\t" \
        "lqc2 $vf17, 0x1b0(%4)\n\t" \
        "sqc2 $vf15, 0x1a0(%4)\n\t" \
        "sqc2 $vf16, 0x1b0(%4)\n\t" \
        "andi $2, $18, 0x10\n\t" \
        "beqz $2, 3f\n\t" \
        "vsub.xyzw $vf7, $vf15, $vf16\n\t" \
        "vsub.xyzw $vf8, $vf17, $vf16\n\t" \
        "vopmula.xyz ACC, $vf7, $vf8\n\t" \
        "vopmsub.xyz $vf9, $vf8, $vf7\n\t" \
        "vftoi4.z $vf9, $vf9\n\t" \
        "qmfc2.ni $6, $vf9\n\t" \
        "pextuw $2, $0, $6\n\t" \
        "sll $2, $2, 0\n\t" \
        "lbu $6, 0x1cd(%4)\n\t" \
        "andi $3, $7, 0x8000\n\t" \
        "beqz $3, 11f\n\t" \
        "andi $6, $6, 1\n\t" \
        "daddu $6, $0, $0\n\t" \
        "11:\n\t" \
        "addi $4, $6, 1\n\t" \
        "beqz $6, 12f\n\t" \
        "sb $4, 0x1cd(%4)\n\t" \
        "bgez $2, 3f\n\t" \
        "nop\n\t" \
        "b 3f\n\t" \
        "ori $7, $7, 0x8000\n\t" \
        "12:\n\t" \
        "blez $2, 3f\n\t" \
        "nop\n\t" \
        "ori $7, $7, 0x8000\n\t" \
        "3:\n\t" \
        "sh $7, 0x1c8(%4)\n\t" \
        "daddu $9, $0, $0\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        ".word 0x4B9C09FF # vclipw.xy $vf1xy, $vf28w\n\t" \
        ".word 0x4B9D09FF # vclipw.xy $vf1xy, $vf29w\n\t" \
        ".word 0x4A5B09FF # vclipw.z $vf1z, $vf27w\n\t" \
        "lw $3, 0x1c0(%4)\n\t" \
        "lw $4, 0x1c4(%4)\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $2, $vi18\n\t" \
        "sw $2, 0x1c0(%4)\n\t" \
        "sw $3, 0x1c4(%4)\n\t" \
        "andi $5, $2, 0x3f0\n\t" \
        "beqz $5, 13f\n\t" \
        "addiu $6, $0, 3\n\t" \
        "sb $6, 0x1cc(%4)\n\t" \
        "b 4f\n\t" \
        "13:\n\t" \
        "lbu $7, 0x1cc(%4)\n\t" \
        "and $6, $3, $2\n\t" \
        "and $6, $4, $6\n\t" \
        "andi $3, $6, 0xf000\n\t" \
        "or $3, $3, $7\n\t" \
        "beqz $3, 14f\n\t" \
        "ori $4, $0, 0x8000\n\t" \
        "sh $4, 0x1c8(%4)\n\t" \
        "dsrl $7, $7, 1\n\t" \
        "sb $7, 0x1cc(%4)\n\t" \
        "14:\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        "lw $2, 0(%0)\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "qmtc2.ni $2, $vf4\n\t" \
        OP_MD_LOAD_SHADING_FROM_ASM(%4, OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf4, $vf4\n\t" \
        "vmul.xyzw $vf1, $vf4, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "sqc2 $vf1, 0($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "pand $2, $2, $11\n\t" \
        "sq $2, 0x10($15)\n\t" \
        "lhu $3, 0x1c8(%4)\n\t" \
        "sw $3, 0x1c($15)\n\t" \
        "andi $3, $3, 0x8000\n\t" \
        "bnez $3, 15f\n\t" \
        "nop\n\t" \
        "lw $2, %2\n\t" \
        "addi $2, $2, 1\n\t" \
        "sw $2, %2\n\t" \
        "15:\n\t" \
        "addi $15, $15, 0x20\n\t" \
        "addi $14, $14, 1\n\t" \
        "4:\n\t" \
        "addi %1, %1, -1\n\t" \
        "addi $2, $14, -8\n\t" \
        "addi %0, %0, 8\n\t" \
        "bgez $2, 5f\n\t" \
        "addi $3, $3, 1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        OP_MD_DIRECT_FLUSH_ASM("", "sw $14, 0x10($4)\n\t" \
                                    "lw $7, 0x1d4(%4)\n\t" \
                                    "sw $7, " OP_MD_SPR(primitiveTag) "+4(%4)\n\t") \
        "la $8, %6\n\t" \
        OP_MD_DIRECT_WAIT_ASM("") \
        OP_MD_DIRECT_SEND_ASM($8) \
        "nop\n\t" \
        OP_MD_LOAD_S012_ASM(%4, OP_MD_OFFSET_savedS2) \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->triangles), "=m"(MODEL_RENDER(spr)->packetBytes) \
        : "r"(spr), "r"(vtx_buf), "i"(endPacket) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: VU0 direct textured triangle rasterization/DMA packet loop (op_md_path3).
 * Evidence: VU0 COP2 (lqc2/vclipw/sqc2), .set noreorder, trapping add/addi/sub.
 * The counter of drawn faces is an operand: the text loads it, adds the faces of the packet and stores it.
 * packetBytes is one too: the text stores it in front of its first branch and does not read it before. */
#define OP_MD_DRAW_DIRECT_TRI_TEX(prim, count, spr, vtx_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%4)\n\t" \
        "daddu $17, %5, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_TO_ASM(%4, OP_MD_SPR(packetQwords) "(%4)", "%3", "addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 8f\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%4)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %4, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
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
        "bgez $2, 4f\n\t" \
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
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_TRI_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "qmtc2.ni $2, $vf4\n\t" \
        "qmtc2.ni $3, $vf5\n\t" \
        "qmtc2.ni $4, $vf6\n\t" \
        OP_MD_LOAD_SHADING_FROM_ASM(%4, OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf4, $vf4\n\t" \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vmul.xyzw $vf1, $vf4, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf6, $vf10\n\t" \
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
        "lq $6, " OP_MD_SPR(shadingColor) "+16(%4)\n\t" \
        OP_MD_LOAD_TRI_UV \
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
        "addi $14, $14, 0x1\n\t" \
        "4:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdGT3) \
        "bgez $2, 5f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %4, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "6:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 6b\n\t" \
        "lbu $6, 0x17($4)\n\t" \
        "srl $6, $6, 4\n\t" \
        "multu $6, $14\n\t" \
        "sb $14, 0x10($4)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "mflo $6\n\t" \
        "addi $6, $6, 0x1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 7f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "7:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "8:\n\t" \
        OP_MD_LOAD_S012_ASM(%4, OP_MD_OFFSET_savedS2) \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->triangles), "=m"(MODEL_RENDER(spr)->packetBytes) \
        : "r"(spr), "r"(vtx_buf) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: VU0 direct untextured quad rasterization/DMA packet loop (op_md_path3).
 * Evidence: VU0 COP2 (lqc2/vclipw/sqc2), .set noreorder, trapping add/addi/sub.
 * The counter of drawn faces is an operand: the text loads it, adds the faces of the packet and stores it.
 * packetBytes is one too: the text stores it in front of its first branch and does not read it before. */
#define OP_MD_DRAW_DIRECT_QUAD_UNTEX(prim, count, spr, vtx_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%4)\n\t" \
        "daddu $17, %5, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_TO_ASM(%4, OP_MD_SPR(packetQwords) "(%4)", "%3", "addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 8f\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%4)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %4, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "add $5, $5, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "lqc2 $vf18, 0x0($5)\n\t" \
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
        "bgez $2, 4f\n\t" \
        "nop\n\t" \
        "3:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vsub.xyz $vf4, $vf18, $vf27\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmax.xyz $vf5, $vf5, $vf4\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        "vmini.xyz $vf6, $vf6, $vf4\n\t" \
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_QUAD_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlb $5, $0, $5\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "qmtc2.ni $2, $vf5\n\t" \
        "qmtc2.ni $3, $vf6\n\t" \
        "qmtc2.ni $4, $vf7\n\t" \
        "qmtc2.ni $5, $vf8\n\t" \
        OP_MD_LOAD_SHADING_FROM_ASM(%4, OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vitof0.xyzw $vf7, $vf7\n\t" \
        "vitof0.xyzw $vf8, $vf8\n\t" \
        "vmul.xyzw $vf1, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf6, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf7, $vf10\n\t" \
        "vmul.xyzw $vf4, $vf8, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vadd.xyzw $vf4, $vf4, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmini.xyzw $vf4, $vf4, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vmax.xyzw $vf4, $vf4, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "vftoi0.xyzw $vf4, $vf4\n\t" \
        "sqc2 $vf1, 0x0($15)\n\t" \
        "sqc2 $vf2, 0x20($15)\n\t" \
        "sqc2 $vf3, 0x40($15)\n\t" \
        "sqc2 $vf4, 0x60($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "vftoi4.xyz $vf18, $vf18\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "qmfc2.ni $5, $vf18\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "pand $5, $5, $11\n\t" \
        "ori $6, $0, 0x8000\n\t" \
        "sq $2, 0x10($15)\n\t" \
        "sq $3, 0x30($15)\n\t" \
        "sq $4, 0x50($15)\n\t" \
        "sq $5, 0x70($15)\n\t" \
        "sw $6, 0x1C($15)\n\t" \
        "sw $6, 0x3C($15)\n\t" \
        "addi $15, $15, 0x80\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "4:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdG4) \
        "bgez $2, 5f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %4, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "6:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 6b\n\t" \
        "lbu $6, 0x17($4)\n\t" \
        "srl $6, $6, 4\n\t" \
        "multu $6, $14\n\t" \
        "sb $14, 0x10($4)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "mflo $6\n\t" \
        "addi $6, $6, 0x1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 7f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "7:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "8:\n\t" \
        OP_MD_LOAD_S012_ASM(%4, OP_MD_OFFSET_savedS2) \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->quads), "=m"(MODEL_RENDER(spr)->packetBytes) \
        : "r"(spr), "r"(vtx_buf) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: VU0 direct textured quad rasterization/DMA packet loop (op_md_path3).
 * Evidence: VU0 COP2 (lqc2/vclipw/sqc2), .set noreorder, trapping add/addi/sub.
 * The counter of drawn faces is an operand: the text loads it, adds the faces of the packet and stores it.
 * packetBytes is one too: the text stores it in front of its first branch and does not read it before. */
#define OP_MD_DRAW_DIRECT_QUAD_TEX(prim, count, spr, vtx_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%4)\n\t" \
        "daddu $17, %5, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_TO_ASM(%4, OP_MD_SPR(packetQwords) "(%4)", "%3", "addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 8f\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%4)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %4, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "add $5, $5, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "lqc2 $vf18, 0x0($5)\n\t" \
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
        "bgez $2, 4f\n\t" \
        "nop\n\t" \
        "3:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vsub.xyz $vf4, $vf18, $vf27\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmax.xyz $vf5, $vf5, $vf4\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        "vmini.xyz $vf6, $vf6, $vf4\n\t" \
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_QUAD_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlb $5, $0, $5\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "qmtc2.ni $2, $vf5\n\t" \
        "qmtc2.ni $3, $vf6\n\t" \
        "qmtc2.ni $4, $vf7\n\t" \
        "qmtc2.ni $5, $vf8\n\t" \
        OP_MD_LOAD_SHADING_FROM_ASM(%4, OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vitof0.xyzw $vf7, $vf7\n\t" \
        "vitof0.xyzw $vf8, $vf8\n\t" \
        "vmul.xyzw $vf1, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf6, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf7, $vf10\n\t" \
        "vmul.xyzw $vf4, $vf8, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vadd.xyzw $vf4, $vf4, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmini.xyzw $vf4, $vf4, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vmax.xyzw $vf4, $vf4, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "vftoi0.xyzw $vf4, $vf4\n\t" \
        "sqc2 $vf1, 0x10($15)\n\t" \
        "sqc2 $vf2, 0x40($15)\n\t" \
        "sqc2 $vf3, 0x70($15)\n\t" \
        "sqc2 $vf4, 0xA0($15)\n\t" \
        "lq $6, " OP_MD_SPR(shadingColor) "+16(%4)\n\t" \
        OP_MD_LOAD_QUAD_UV \
        "and $2, $2, $10\n\t" \
        "and $3, $3, $10\n\t" \
        "and $4, $4, $10\n\t" \
        "and $5, $5, $10\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "psllw $2, $2, 16\n\t" \
        "psllw $3, $3, 16\n\t" \
        "psllw $4, $4, 16\n\t" \
        "psllw $5, $5, 16\n\t" \
        "psraw $2, $2, 16\n\t" \
        "psraw $3, $3, 16\n\t" \
        "psraw $4, $4, 16\n\t" \
        "psraw $5, $5, 16\n\t" \
        "pcpyld $2, $12, $2\n\t" \
        "pcpyld $3, $12, $3\n\t" \
        "pcpyld $4, $12, $4\n\t" \
        "pcpyld $5, $12, $5\n\t" \
        "paddw $2, $2, $6\n\t" \
        "paddw $3, $3, $6\n\t" \
        "paddw $4, $4, $6\n\t" \
        "paddw $5, $5, $6\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "qmtc2.ni $5, $vf4\n\t" \
        "vitof12.xyz $vf1, $vf1\n\t" \
        "vitof12.xyz $vf2, $vf2\n\t" \
        "vitof12.xyz $vf3, $vf3\n\t" \
        "vitof12.xyz $vf4, $vf4\n\t" \
        "vmulw.xyz $vf5, $vf1, $vf15w\n\t" \
        "vmulw.xyz $vf6, $vf2, $vf16w\n\t" \
        "vmulw.xyz $vf7, $vf3, $vf17w\n\t" \
        "vmulw.xyz $vf8, $vf4, $vf18w\n\t" \
        "sqc2 $vf5, 0x0($15)\n\t" \
        "sqc2 $vf6, 0x30($15)\n\t" \
        "sqc2 $vf7, 0x60($15)\n\t" \
        "sqc2 $vf8, 0x90($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "vftoi4.xyz $vf18, $vf18\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "qmfc2.ni $5, $vf18\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "pand $5, $5, $11\n\t" \
        "ori $6, $0, 0x8000\n\t" \
        "sq $2, 0x20($15)\n\t" \
        "sq $3, 0x50($15)\n\t" \
        "sq $4, 0x80($15)\n\t" \
        "sq $5, 0xB0($15)\n\t" \
        "sw $6, 0x2C($15)\n\t" \
        "sw $6, 0x5C($15)\n\t" \
        "addi $15, $15, 0xC0\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "4:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdGT4) \
        "bgez $2, 5f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %4, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "6:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 6b\n\t" \
        "lbu $6, 0x17($4)\n\t" \
        "srl $6, $6, 4\n\t" \
        "multu $6, $14\n\t" \
        "sb $14, 0x10($4)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "mflo $6\n\t" \
        "addi $6, $6, 0x1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 7f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "7:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "8:\n\t" \
        OP_MD_LOAD_S012_ASM(%4, OP_MD_OFFSET_savedS2) \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->quads), "=m"(MODEL_RENDER(spr)->packetBytes) \
        : "r"(spr), "r"(vtx_buf) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: VU0 direct untextured triangle type-0x20 packet loop (op_md_path3).
 * Evidence: VU0 COP2 (lqc2/vclipw/sqc2), .set noreorder, trapping add/addi/sub.
 * The counter of drawn faces is an operand: the text loads it, adds the faces of the packet and stores it.
 * packetBytes is one too: the text stores it in front of its first branch and does not read it before. */
#define OP_MD_DRAW_DIRECT_TRI_UNTEX_20(prim, count, spr, vtx_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%4)\n\t" \
        "daddu $17, %5, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_TO_ASM(%4, OP_MD_SPR(packetQwords) "(%4)", "%3", "addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 8f\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%4)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %4, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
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
        "bgez $2, 4f\n\t" \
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
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_TRI_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "qmtc2.ni $2, $vf4\n\t" \
        "qmtc2.ni $3, $vf5\n\t" \
        "qmtc2.ni $4, $vf6\n\t" \
        OP_MD_LOAD_SHADING_FROM_ASM(%4, OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf4, $vf4\n\t" \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vmul.xyzw $vf1, $vf4, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf6, $vf10\n\t" \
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
        "sqc2 $vf1, 0x0($15)\n\t" \
        "sqc2 $vf2, 0x20($15)\n\t" \
        "sqc2 $vf3, 0x40($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "sq $2, 0x10($15)\n\t" \
        "sq $3, 0x30($15)\n\t" \
        "sq $4, 0x50($15)\n\t" \
        "addi $15, $15, 0x90\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "4:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdTriangle20) \
        "bgez $2, 5f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %4, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "6:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 6b\n\t" \
        "lbu $6, 0x17($4)\n\t" \
        "srl $6, $6, 4\n\t" \
        "multu $6, $14\n\t" \
        "sb $14, 0x10($4)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "mflo $6\n\t" \
        "addi $6, $6, 0x1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 7f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "7:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "8:\n\t" \
        OP_MD_LOAD_S012_ASM(%4, OP_MD_OFFSET_savedS2) \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->triangles), "=m"(MODEL_RENDER(spr)->packetBytes) \
        : "r"(spr), "r"(vtx_buf) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: VU0 direct textured triangle type-0x22 packet loop (op_md_path3).
 * Evidence: VU0 COP2 (lqc2/vclipw/sqc2), .set noreorder, trapping add/addi/sub.
 * Two statements, because retail has an instruction of gcc between them: normBuf lives in $25 across func_002B37A0, so gcc
 * saves it in front of the call (sq) and loads it again (lq) in front of the next statement that has it as an operand.
 * The halves are one loop: $8 to $18, the VU0 registers and the labels go from one to the other, nothing may be put between them.
 * As in retail, a face that is dropped jumps over that lq.
 * The counter of drawn faces is an operand of the second half: the text loads it, adds the faces of the packet and stores it.
 * packetBytes is one of the first: the text stores it in front of its first branch and does not read it before. */
#define OP_MD_DRAW_DIRECT_TRI_TEX_22(prim, count, spr, vtx_buf, norm_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%3)\n\t" \
        "daddu $17, %4, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_TO_ASM(%3, OP_MD_SPR(packetQwords) "(%3)", "%2", "addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 8f\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %3, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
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
        "bgez $2, 4f\n\t" \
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
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "=m"(MODEL_RENDER(spr)->packetBytes) \
        : "r"(spr), "r"(vtx_buf) \
        : "$2", "$3", "$4", "$6", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$17", "$18", "memory"); \
    /* DEBT(REG): the text of the second half does not read norm_buf. gcc loads $25 again (lq, saved around func_002B37A0) in front of the next statement that has it as an operand; retail has the lq here. */ \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_TRI_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "qmtc2.ni $2, $vf4\n\t" \
        "qmtc2.ni $3, $vf5\n\t" \
        "qmtc2.ni $4, $vf6\n\t" \
        OP_MD_LOAD_SHADING_FROM_ASM(%3, OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf4, $vf4\n\t" \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vmul.xyzw $vf1, $vf4, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf6, $vf10\n\t" \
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
        "lq $6, " OP_MD_SPR(shadingColor) "+16(%3)\n\t" \
        OP_MD_LOAD_TRI_UV \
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
        "addi $14, $14, 0x1\n\t" \
        "4:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdGT3) \
        "bgez $2, 5f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %3, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "6:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 6b\n\t" \
        "lbu $6, 0x17($4)\n\t" \
        "srl $6, $6, 4\n\t" \
        "multu $6, $14\n\t" \
        "sb $14, 0x10($4)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "mflo $6\n\t" \
        "addi $6, $6, 0x1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 7f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "7:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "8:\n\t" \
        OP_MD_LOAD_S012_ASM(%3, OP_MD_OFFSET_savedS2) \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->triangles) \
        : "r"(spr), "r"(norm_buf) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: VU0 direct lit untextured triangle rasterization/DMA packet loop (op_md_path3).
 * Evidence: VU0 COP2 (lqc2/vclipw/sqc2), .set noreorder, trapping add/addi/sub.
 * The counter of drawn faces is an operand: the text loads it, adds the faces of the packet and stores it.
 * packetBytes, an operand of the unlit direct blocks, is none here: gcc counts norm_buf once per output, and with one more
 * output in each lit block normBuf takes $fp from the request in op_md_path3. */
#define OP_MD_DRAW_DIRECT_TRI_UNTEX_LIT(prim, count, spr, vtx_buf, norm_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%3)\n\t" \
        "daddu $17, %4, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_TO_ASM(%3, OP_MD_SPR(packetQwords) "(%3)", OP_MD_SPR(packetBytes) "(%3)", "addiu $2, $2, 0x2\n\t") \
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
        "2:\n\t" \
        "beqz %1, 9f\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %3, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "3:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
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
        "beqz $2, 4f\n\t" \
        "nop\n\t" \
        "vsub.xyzw $vf7, $vf15, $vf16\n\t" \
        "vsub.xyzw $vf8, $vf17, $vf16\n\t" \
        "vopmula.xyz ACC, $vf7, $vf8\n\t" \
        "vopmsub.xyz $vf9, $vf8, $vf7\n\t" \
        "vftoi4.z $vf9, $vf9\n\t" \
        "qmfc2.ni $6, $vf9\n\t" \
        "pextuw $2, $0, $6\n\t" \
        "sll $2, $2, 0\n\t" \
        "bgez $2, 5f\n\t" \
        "nop\n\t" \
        "4:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vnop\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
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
        OP_MD_LOAD_TRI_NORMALS \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, %5\n\t" \
        "add $3, $3, %5\n\t" \
        "add $4, $4, %5\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        OP_MD_LOAD_TRI_COLORS \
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
        OP_MD_LOAD_SHADING_FROM_ASM(%3, OP_MD_OFFSET_shadingColor) \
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
        "sqc2 $vf1, 0x0($15)\n\t" \
        "sqc2 $vf2, 0x20($15)\n\t" \
        "sqc2 $vf3, 0x40($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "sq $2, 0x10($15)\n\t" \
        "sq $3, 0x30($15)\n\t" \
        "sq $4, 0x50($15)\n\t" \
        "addi $15, $15, 0x60\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "5:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdG3L) \
        "bgez $2, 6f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 3b\n\t" \
        "nop\n\t" \
        "6:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 2b\n\t" \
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
        "addi $6, $6, 0x1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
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
        "b 2b\n\t" \
        "nop\n\t" \
        "9:\n\t" \
        OP_MD_LOAD_S012_ASM(%3, OP_MD_OFFSET_savedS2) \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->triangles) \
        : "r"(spr), "r"(vtx_buf), "r"(norm_buf) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: VU0 direct lit textured triangle rasterization/DMA packet loop (op_md_path3).
 * Evidence: VU0 COP2 (lqc2/vclipw/sqc2), .set noreorder, trapping add/addi/sub.
 * The counter of drawn faces is an operand: the text loads it, adds the faces of the packet and stores it.
 * packetBytes, an operand of the unlit direct blocks, is none here: gcc counts norm_buf once per output, and with one more
 * output in each lit block normBuf takes $fp from the request in op_md_path3. */
#define OP_MD_DRAW_DIRECT_TRI_TEX_LIT(prim, count, spr, vtx_buf, norm_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%3)\n\t" \
        "daddu $17, %4, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_TO_ASM(%3, OP_MD_SPR(packetQwords) "(%3)", OP_MD_SPR(packetBytes) "(%3)", "addiu $2, $2, 0x2\n\t") \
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
        "2:\n\t" \
        "beqz %1, 9f\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %3, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "3:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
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
        "beqz $2, 4f\n\t" \
        "nop\n\t" \
        "vsub.xyzw $vf7, $vf15, $vf16\n\t" \
        "vsub.xyzw $vf8, $vf17, $vf16\n\t" \
        "vopmula.xyz ACC, $vf7, $vf8\n\t" \
        "vopmsub.xyz $vf9, $vf8, $vf7\n\t" \
        "vftoi4.z $vf9, $vf9\n\t" \
        "qmfc2.ni $6, $vf9\n\t" \
        "pextuw $2, $0, $6\n\t" \
        "sll $2, $2, 0\n\t" \
        "bgez $2, 5f\n\t" \
        "nop\n\t" \
        "4:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vnop\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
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
        OP_MD_LOAD_TEX_TRI_NORMALS \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, %5\n\t" \
        "add $3, $3, %5\n\t" \
        "add $4, $4, %5\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        OP_MD_LOAD_TRI_COLORS \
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
        OP_MD_LOAD_SHADING_FROM_ASM(%3, OP_MD_OFFSET_shadingColor) \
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
        "lq $6, " OP_MD_SPR(shadingColor) "+16(%3)\n\t" \
        OP_MD_LOAD_TRI_UV \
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
        "addi $14, $14, 0x1\n\t" \
        "5:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdGT3L) \
        "bgez $2, 6f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 3b\n\t" \
        "nop\n\t" \
        "6:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 2b\n\t" \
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
        "addi $6, $6, 0x1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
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
        "b 2b\n\t" \
        "nop\n\t" \
        "9:\n\t" \
        OP_MD_LOAD_S012_ASM(%3, OP_MD_OFFSET_savedS2) \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->triangles) \
        : "r"(spr), "r"(vtx_buf), "r"(norm_buf) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: VU0 direct lit untextured quad rasterization/DMA packet loop (op_md_path3).
 * Evidence: VU0 COP2 (lqc2/vclipw/sqc2), .set noreorder, trapping add/addi/sub.
 * The counter of drawn faces is an operand: the text loads it, adds the faces of the packet and stores it.
 * packetBytes, an operand of the unlit direct blocks, is none here: gcc counts norm_buf once per output, and with one more
 * output in each lit block normBuf takes $fp from the request in op_md_path3. */
#define OP_MD_DRAW_DIRECT_QUAD_UNTEX_LIT(prim, count, spr, vtx_buf, norm_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%3)\n\t" \
        "daddu $17, %4, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_TO_ASM(%3, OP_MD_SPR(packetQwords) "(%3)", OP_MD_SPR(packetBytes) "(%3)", "addiu $2, $2, 0x2\n\t") \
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
        "2:\n\t" \
        "beqz %1, 9f\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %3, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "3:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "add $5, $5, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "lqc2 $vf18, 0x0($5)\n\t" \
        "andi $2, $18, 0x10\n\t" \
        "beqz $2, 4f\n\t" \
        "nop\n\t" \
        "vsub.xyzw $vf7, $vf15, $vf16\n\t" \
        "vsub.xyzw $vf8, $vf17, $vf16\n\t" \
        "vopmula.xyz ACC, $vf7, $vf8\n\t" \
        "vopmsub.xyz $vf9, $vf8, $vf7\n\t" \
        "vftoi4.z $vf9, $vf9\n\t" \
        "qmfc2.ni $6, $vf9\n\t" \
        "pextuw $2, $0, $6\n\t" \
        "sll $2, $2, 0\n\t" \
        "bgez $2, 5f\n\t" \
        "nop\n\t" \
        "4:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vsub.xyz $vf4, $vf18, $vf27\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmax.xyz $vf5, $vf5, $vf4\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        "vmini.xyz $vf6, $vf6, $vf4\n\t" \
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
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
        OP_MD_LOAD_QUAD_NORMALS \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, %5\n\t" \
        "add $3, $3, %5\n\t" \
        "add $4, $4, %5\n\t" \
        "add $5, $5, %5\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        "lqc2 $vf25, 0x0($5)\n\t" \
        OP_MD_LOAD_QUAD_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlb $5, $0, $5\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "qmtc2.ni $5, $vf4\n\t" \
        "vitof0.xyzw $vf1, $vf1\n\t" \
        "vitof0.xyzw $vf2, $vf2\n\t" \
        "vitof0.xyzw $vf3, $vf3\n\t" \
        "vitof0.xyzw $vf4, $vf4\n\t" \
        OP_MD_LOAD_SHADING_FROM_ASM(%3, OP_MD_OFFSET_shadingColor) \
        "vmul.xyz $vf1, $vf1, $vf22\n\t" \
        "vmul.xyz $vf2, $vf2, $vf23\n\t" \
        "vmul.xyz $vf3, $vf3, $vf24\n\t" \
        "vmul.xyz $vf4, $vf4, $vf25\n\t" \
        "vmul.xyzw $vf1, $vf1, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf2, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf3, $vf10\n\t" \
        "vmul.xyzw $vf4, $vf4, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vadd.xyzw $vf4, $vf4, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmini.xyzw $vf4, $vf4, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vmax.xyzw $vf4, $vf4, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "vftoi0.xyzw $vf4, $vf4\n\t" \
        "sqc2 $vf1, 0x0($15)\n\t" \
        "sqc2 $vf2, 0x20($15)\n\t" \
        "sqc2 $vf3, 0x40($15)\n\t" \
        "sqc2 $vf4, 0x60($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "vftoi4.xyz $vf18, $vf18\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "qmfc2.ni $5, $vf18\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "pand $5, $5, $11\n\t" \
        "ori $6, $0, 0x8000\n\t" \
        "sq $2, 0x10($15)\n\t" \
        "sq $3, 0x30($15)\n\t" \
        "sq $4, 0x50($15)\n\t" \
        "sq $5, 0x70($15)\n\t" \
        "sw $6, 0x1C($15)\n\t" \
        "sw $6, 0x3C($15)\n\t" \
        "addi $15, $15, 0x80\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "5:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdG4L) \
        "bgez $2, 6f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 3b\n\t" \
        "nop\n\t" \
        "6:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 2b\n\t" \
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
        "addi $6, $6, 0x1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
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
        "b 2b\n\t" \
        "nop\n\t" \
        "9:\n\t" \
        OP_MD_LOAD_S012_ASM(%3, OP_MD_OFFSET_savedS2) \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->quads) \
        : "r"(spr), "r"(vtx_buf), "r"(norm_buf) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: VU0 direct lit textured quad rasterization/DMA packet loop (op_md_path3).
 * Evidence: VU0 COP2 (lqc2/vclipw/sqc2), .set noreorder, trapping add/addi/sub.
 * The counter of drawn faces is an operand: the text loads it, adds the faces of the packet and stores it.
 * packetBytes, an operand of the unlit direct blocks, is none here: gcc counts norm_buf once per output, and with one more
 * output in each lit block normBuf takes $fp from the request in op_md_path3. */
#define OP_MD_DRAW_DIRECT_QUAD_TEX_LIT(prim, count, spr, vtx_buf, norm_buf) \
    OP_MD_DIRECT_LIT_QUAD(prim, count, spr, vtx_buf, norm_buf, "4", "")

/* The overlay adds a quadword of UV offsets after each projected vertex. */
#define OP_MD_DIRECT_LIT_QUAD(prim, count, spr, vtx_buf, norm_buf, vertexShift, offsetUV) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%3)\n\t" \
        "daddu $17, %4, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_TO_ASM(%3, OP_MD_SPR(packetQwords) "(%3)", OP_MD_SPR(packetBytes) "(%3)", "addiu $2, $2, 0x2\n\t") \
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
        "2:\n\t" \
        "beqz %1, 9f\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "lq $2, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %3, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "3:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, " vertexShift "\n\t" \
        "dsll $3, $3, " vertexShift "\n\t" \
        "dsll $4, $4, " vertexShift "\n\t" \
        "dsll $5, $5, " vertexShift "\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "add $5, $5, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "lqc2 $vf18, 0x0($5)\n\t" \
        "andi $2, $18, 0x10\n\t" \
        "beqz $2, 4f\n\t" \
        "nop\n\t" \
        "vsub.xyzw $vf7, $vf15, $vf16\n\t" \
        "vsub.xyzw $vf8, $vf17, $vf16\n\t" \
        "vopmula.xyz ACC, $vf7, $vf8\n\t" \
        "vopmsub.xyz $vf9, $vf8, $vf7\n\t" \
        "vftoi4.z $vf9, $vf9\n\t" \
        "qmfc2.ni $6, $vf9\n\t" \
        "pextuw $2, $0, $6\n\t" \
        "sll $2, $2, 0\n\t" \
        "bgez $2, 5f\n\t" \
        "nop\n\t" \
        "4:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vsub.xyz $vf4, $vf18, $vf27\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmax.xyz $vf5, $vf5, $vf4\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        "vmini.xyz $vf6, $vf6, $vf4\n\t" \
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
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
        OP_MD_LOAD_TEX_QUAD_NORMALS \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, %5\n\t" \
        "add $3, $3, %5\n\t" \
        "add $4, $4, %5\n\t" \
        "add $5, $5, %5\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        "lqc2 $vf25, 0x0($5)\n\t" \
        OP_MD_LOAD_QUAD_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlb $5, $0, $5\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "qmtc2.ni $5, $vf4\n\t" \
        "vitof0.xyzw $vf1, $vf1\n\t" \
        "vitof0.xyzw $vf2, $vf2\n\t" \
        "vitof0.xyzw $vf3, $vf3\n\t" \
        "vitof0.xyzw $vf4, $vf4\n\t" \
        OP_MD_LOAD_SHADING_FROM_ASM(%3, OP_MD_OFFSET_shadingColor) \
        "vmul.xyz $vf1, $vf1, $vf22\n\t" \
        "vmul.xyz $vf2, $vf2, $vf23\n\t" \
        "vmul.xyz $vf3, $vf3, $vf24\n\t" \
        "vmul.xyz $vf4, $vf4, $vf25\n\t" \
        "vmul.xyzw $vf1, $vf1, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf2, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf3, $vf10\n\t" \
        "vmul.xyzw $vf4, $vf4, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vadd.xyzw $vf4, $vf4, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmini.xyzw $vf4, $vf4, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vmax.xyzw $vf4, $vf4, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "vftoi0.xyzw $vf4, $vf4\n\t" \
        "sqc2 $vf1, 0x10($15)\n\t" \
        "sqc2 $vf2, 0x40($15)\n\t" \
        "sqc2 $vf3, 0x70($15)\n\t" \
        "sqc2 $vf4, 0xA0($15)\n\t" \
        "lq $6, " OP_MD_SPR(shadingColor) "+16(%3)\n\t" \
        OP_MD_LOAD_QUAD_UV \
        "and $2, $2, $10\n\t" \
        "and $3, $3, $10\n\t" \
        "and $4, $4, $10\n\t" \
        "and $5, $5, $10\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "psllw $2, $2, 16\n\t" \
        "psllw $3, $3, 16\n\t" \
        "psllw $4, $4, 16\n\t" \
        "psllw $5, $5, 16\n\t" \
        "psraw $2, $2, 16\n\t" \
        "psraw $3, $3, 16\n\t" \
        "psraw $4, $4, 16\n\t" \
        "psraw $5, $5, 16\n\t" \
        "pcpyld $2, $12, $2\n\t" \
        "pcpyld $3, $12, $3\n\t" \
        "pcpyld $4, $12, $4\n\t" \
        "pcpyld $5, $12, $5\n\t" \
        "paddw $2, $2, $6\n\t" \
        "paddw $3, $3, $6\n\t" \
        "paddw $4, $4, $6\n\t" \
        "paddw $5, $5, $6\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "qmtc2.ni $5, $vf4\n\t" \
        "vitof12.xyz $vf1, $vf1\n\t" \
        "vitof12.xyz $vf2, $vf2\n\t" \
        "vitof12.xyz $vf3, $vf3\n\t" \
        "vitof12.xyz $vf4, $vf4\n\t" \
        offsetUV \
        "vmulw.xyz $vf5, $vf1, $vf15w\n\t" \
        "vmulw.xyz $vf6, $vf2, $vf16w\n\t" \
        "vmulw.xyz $vf7, $vf3, $vf17w\n\t" \
        "vmulw.xyz $vf8, $vf4, $vf18w\n\t" \
        "sqc2 $vf5, 0x0($15)\n\t" \
        "sqc2 $vf6, 0x30($15)\n\t" \
        "sqc2 $vf7, 0x60($15)\n\t" \
        "sqc2 $vf8, 0x90($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "vftoi4.xyz $vf18, $vf18\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "qmfc2.ni $5, $vf18\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "pand $5, $5, $11\n\t" \
        "ori $6, $0, 0x8000\n\t" \
        "sq $2, 0x20($15)\n\t" \
        "sq $3, 0x50($15)\n\t" \
        "sq $4, 0x80($15)\n\t" \
        "sq $5, 0xB0($15)\n\t" \
        "sw $6, 0x2C($15)\n\t" \
        "sw $6, 0x5C($15)\n\t" \
        "addi $15, $15, 0xC0\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "5:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdGT4L) \
        "bgez $2, 6f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 3b\n\t" \
        "nop\n\t" \
        "6:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 2b\n\t" \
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
        "addi $6, $6, 0x1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -0x1\n\t" \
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
        "b 2b\n\t" \
        "nop\n\t" \
        "9:\n\t" \
        OP_MD_LOAD_S012_ASM(%3, OP_MD_OFFSET_savedS2) \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->quads) \
        : "r"(spr), "r"(vtx_buf), "r"(norm_buf) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }


/* INLINE_ASM: VU0 S16 vertex transform loop with single/dual matrix branch (op_md_path3 / op_md_one8).
 * Evidence: VU0 COP2 (lqc2/vitof0/vmulax/vdiv/vwaitq/vmulq/sqc2), MMI (pcpyld), .set noreorder, vnop. */
#define OP_MD_TRANSFORM_VERTS_ONE8(omd, req, spr) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "vmove.xyzw $vf28, $vf0\n\t" \
        "lui $9, 0xffff\n\t" \
        "dsrl32 $9, $9, 0\n\t" \
        "lw $2, %4(%1)\n\t" \
        "lqc2 $vf24, 0x0($2)\n\t" \
        "lqc2 $vf25, 0x10($2)\n\t" \
        "lqc2 $vf26, 0x20($2)\n\t" \
        "lqc2 $vf27, 0x30($2)\n\t" \
        "lhu $10, %3(%0)\n\t" \
        "lwu $8, %5(%1)\n\t" \
        "lw $2, %6(%1)\n\t" \
        "bnez $2, 4f\n\t" \
        "lwu $7, %7(%2)\n\t" \
        "lw $2, %4(%1)\n\t" \
        "sw $2, %6(%1)\n\t" \
        "blez $10, 99f\n\t" \
        "1:\n\t" \
        "lh $2, 0x4($8)\n\t" \
        "and $2, $2, $9\n\t" \
        "lh $3, 0x2($8)\n\t" \
        "lh $4, 0x0($8)\n\t" \
        "and $4, $4, $9\n\t" \
        "dsll32 $3, $3, 0\n\t" \
        "or $3, $3, $4\n\t" \
        "pcpyld $2, $2, $3\n\t" \
        "qmtc2.ni $2, $vf29\n\t" \
        "vitof0.xyz $vf28, $vf29\n\t" \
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
        "addi $10, $10, -0x1\n\t" \
        "addiu $8, $8, 0x6\n\t" \
        "bgtz $10, 1b\n\t" \
        "addiu $7, $7, 0x10\n\t" \
        "b 99f\n\t" \
        "nop\n\t" \
        "4:\n\t" \
        "lqc2 $vf20, 0x0($2)\n\t" \
        "lqc2 $vf21, 0x10($2)\n\t" \
        "lqc2 $vf22, 0x20($2)\n\t" \
        "lqc2 $vf23, 0x30($2)\n\t" \
        "blez $10, 99f\n\t" \
        "5:\n\t" \
        "lh $2, 0x4($8)\n\t" \
        "and $2, $2, $9\n\t" \
        "lh $3, 0x2($8)\n\t" \
        "lh $4, 0x0($8)\n\t" \
        "and $4, $4, $9\n\t" \
        "dsll32 $3, $3, 0\n\t" \
        "or $3, $3, $4\n\t" \
        "pcpyld $2, $2, $3\n\t" \
        "qmtc2.ni $2, $vf29\n\t" \
        "vitof0.xyz $vf28, $vf29\n\t" \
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
        "addi $10, $10, -0x1\n\t" \
        "addiu $8, $8, 0x6\n\t" \
        "bgtz $10, 5b\n\t" \
        "addiu $7, $7, 0x10\n\t" \
        "99:\n\t" \
        ".set reorder\n\t" \
        : : "r"(omd), "r"(req), "r"(spr), \
            "i"(offsetof(OmdH, vc)), \
            "i"(offsetof(OpMdDrawReq, matrix)), \
            "i"(offsetof(OpMdDrawReq, geometry.points)), \
            "i"(offsetof(OpMdDrawReq, secondMatrix)), \
            "i"(offsetof(ModelRenderScratch, vertices)) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10")

/* INLINE_ASM: VU0 directional light direction and color matrix load (op_md_path3 / op_md_prim_ot_fog).
 * Evidence: VU0 COP2 (lqc2 $vf20-$vf27), .set noreorder. */
#define OP_MD_LOAD_LIGHT_MATRICES(mtx_buf, req_buf) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lqc2 $vf20, 0x0(%0)\n\t" \
        "lqc2 $vf21, 0x10(%0)\n\t" \
        "lqc2 $vf22, 0x20(%0)\n\t" \
        "lqc2 $vf23, 0x30(%0)\n\t" \
        "lw $2, 0x24(%1)\n\t" \
        "lqc2 $vf24, 0x0($2)\n\t" \
        "lqc2 $vf25, 0x10($2)\n\t" \
        "lqc2 $vf26, 0x20($2)\n\t" \
        "lqc2 $vf27, 0x30($2)\n\t" \
        ".set reorder\n\t" \
        : : "r"(mtx_buf), "r"(req_buf) \
        : "$2")

/* INLINE_ASM: VU0 S16 single-normal directional lighting step (op_md_path3 / op_md_one8 / op_md_prim_ot).
 * Evidence: VU0 COP2 (qmtc2/vitof12/vmulax/vmax/sqc2), MMI (pcpyld), .set noreorder.
 * It writes norm_dst, but has no "memory" clobber: in op_md_one8 gcc has moved four loads (header, request and
 * scratchpad fields) in front of the loop around this block, which the clobber forbids. A caller must not keep a
 * value of the written rows in a variable across it. */
#define OP_MD_LIGHT_NORMAL_S16(norm_src, norm_dst) \
    __asm__( \
        ".set noreorder\n\t" \
        "lui $9, 0xffff\n\t" \
        "dsrl32 $9, $9, 0\n\t" \
        "addiu $6, $0, 0x1000\n\t" \
        "lh $7, 0x4(%0)\n\t" \
        "and $7, $7, $9\n\t" \
        "dsll32 $6, $6, 0\n\t" \
        "or $6, $6, $7\n\t" \
        "lh $7, 0x2(%0)\n\t" \
        "lh $8, 0x0(%0)\n\t" \
        "and $8, $8, $9\n\t" \
        "dsll32 $7, $7, 0\n\t" \
        "or $7, $7, $8\n\t" \
        "pcpyld $6, $6, $7\n\t" \
        "qmtc2.ni $6, $vf29\n\t" \
        "vitof12.xyzw $vf30, $vf29\n\t" \
        "vsub.xyzw $vf31, $vf31, $vf31\n\t" \
        "vmulax.xyzw ACC, $vf20, $vf30x\n\t" \
        "vmadday.xyzw ACC, $vf21, $vf30y\n\t" \
        "vmaddaz.xyzw ACC, $vf22, $vf30z\n\t" \
        "vmaddw.xyzw $vf30, $vf23, $vf30w\n\t" \
        "vmax.xyzw $vf30, $vf30, $vf31\n\t" \
        "vmulax.xyzw ACC, $vf24, $vf30x\n\t" \
        "vmadday.xyzw ACC, $vf25, $vf30y\n\t" \
        "vmaddaz.xyzw ACC, $vf26, $vf30z\n\t" \
        "vmaddw.xyzw $vf30, $vf27, $vf30w\n\t" \
        "vmax.xyzw $vf30, $vf30, $vf31\n\t" \
        "sqc2 $vf30, 0x0(%1)\n\t" \
        ".set reorder\n\t" \
        : : "r"(norm_src), "r"(norm_dst) \
        : "$6", "$7", "$8", "$9")

/* INLINE_ASM: Wait for SPR-to-RAM DMA channel (0x1000D000) to finish (op_md_prim_ot_fog).
 * Evidence: .set noreorder polling loop on DMA CHCR 0x1000D000 with explicit R5900 nop.
 * DEBT(ORDER): dep is an operand that the text does not read. An asm with an output is not volatile, so gcc still moves the address of
 * g_OpDrawStats in front of the wait; without it op_md_prim_ot_fog is 9 instructions off (op_md_prim_ot 0) */
#define OP_MD_WAIT_SPR_DMA(dep) \
    __asm__( \
        ".set noreorder\n\t" \
        "1:\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "lw $3, 0($2)\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "nop\n\t" \
        "bnez $3, 1b\n\t" \
        "nop\n\t" \
        ".set reorder\n\t" \
        : "+r"(dep) : : "$2", "$3")

/* INLINE_ASM: Restore 128-bit $s0-$s2 from scratchpad after VU0 OT rasterizer loop (op_md_prim_ot_fog / op_md_one8 / op_md_prim_ot).
 * Evidence: MMI 128-bit lq restores of $s0-$s2. */
#define OP_MD_RESTORE_S012(spr) \
    __asm__ volatile( \
        OP_MD_LOAD_S012_ASM(%0, %1) \
        : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "$16", "$17", "$18", "memory")

/* Link the packet to its ordering table entry. The Korean build places
 * the idle cycle before the decrement in all twelve rasterizers. */
#ifdef FFX_TARGET_INTL
#define OP_MD_LINK_OT_PACKET \
        "nop\n\t" \
        "addi $2, $2, -0x1\n\t" \
        "lw $6, 0x0($7)\n\t" \
        "sw $5, 0x8($6)\n\t" \
        "addiu $7, $7, 0x4\n\t"
#else
#define OP_MD_LINK_OT_PACKET \
        "addi $2, $2, -0x1\n\t" \
        "lw $6, 0x0($7)\n\t" \
        "sw $5, 0x8($6)\n\t" \
        "addiu $7, $7, 0x4\n\t" \
        "nop\n\t"
#endif

/* INLINE_ASM: VU0 OT fog untextured triangle rasterization/DMA packet loop (op_md_prim_ot_fog).
 * Evidence: VU0 COP2 (lqc2/vclipw/sqc2), MMI, .set noreorder, trapping add/addi/sub. */
#define OP_MD_DRAW_OT_FOG_TRI_UNTEX(prim, count, spr, vtx_buf, fog_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%2)\n\t" \
        "daddu $17, %3, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_ASM("addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 99f\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "sll $3, $13, 12\n\t" \
        "add $15, %2, $3\n\t" \
        "addi $15, $15, 0x800\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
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
        "bgez $2, 6f\n\t" \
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
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 6f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 6f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_TRI_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "qmtc2.ni $2, $vf4\n\t" \
        "qmtc2.ni $3, $vf5\n\t" \
        "qmtc2.ni $4, $vf6\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, %4\n\t" \
        "add $3, $3, %4\n\t" \
        "add $4, $4, %4\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        OP_MD_LOAD_SHADING_ASM(%6) \
        "vitof0.xyzw $vf4, $vf4\n\t" \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vmul.xyzw $vf1, $vf4, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf6, $vf10\n\t" \
        "vmulz.xyzw $vf1, $vf1, $vf22z\n\t" \
        "vmulz.xyzw $vf2, $vf2, $vf23z\n\t" \
        "vmulz.xyzw $vf3, $vf3, $vf24z\n\t" \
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
        "sqc2 $vf1, 0x40($15)\n\t" \
        "sqc2 $vf2, 0x60($15)\n\t" \
        "sqc2 $vf3, 0x80($15)\n\t" \
        "vmove.w $vf15, $vf22\n\t" \
        "vmove.w $vf16, $vf23\n\t" \
        "vmove.w $vf17, $vf24\n\t" \
        "vftoi4.xyzw $vf15, $vf15\n\t" \
        "vftoi4.xyzw $vf16, $vf16\n\t" \
        "vftoi4.xyzw $vf17, $vf17\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "sqc2 $vf15, 0x50($15)\n\t" \
        "sqc2 $vf16, 0x70($15)\n\t" \
        "sqc2 $vf17, 0x90($15)\n\t" \
        "paddw $2, $2, $3\n\t" \
        "paddw $2, $2, $4\n\t" \
        "pexew $2, $2\n\t" \
        "ori $3, $0, 0x9000\n\t" \
        "pdivw $2, $3\n\t" \
        "lq $3, " OP_MD_SPR(chainTag) "(%2)\n\t" \
        "lq $4, " OP_MD_SPR(primitiveTag) "(%2)\n\t" \
        "lq $6, " OP_MD_SPR(blend) "(%2)\n\t" \
        "lq $2, " OP_MD_SPR(clamp) "(%2)\n\t" \
        "sq $3, 0x0($15)\n\t" \
        "sq $4, 0x10($15)\n\t" \
        "sq $6, 0x20($15)\n\t" \
        "sq $2, 0x30($15)\n\t" \
        "pmflo $2\n\t" \
        "sltiu $3, $2, 0x1000\n\t" \
        "bnez $3, 5f\n\t" \
        "slt $4, $2, $0\n\t" \
        "bnez $4, 4f\n\t" \
        "addiu $2, $0, 0xFFF\n\t" \
        "b 5f\n\t" \
        "nop\n\t" \
        "4:\n\t" \
        "daddu $2, $0, $0\n\t" \
        "5:\n\t" \
        "lhu $6, " OP_MD_SPR(packetBytes) "(%2)\n\t" \
        "multu $6, $14\n\t" \
        "sll $2, $2, 4\n\t" \
        "lw $3, " OP_MD_SPR(orderingTable) "(%2)\n\t" \
        "add $2, $3, $2\n\t" \
        "sll $5, $14, 2\n\t" \
        "add $5, $5, %2\n\t" \
        "sw $2, 0x240($5)\n\t" \
        "lw $3, 0x8($2)\n\t" \
        "mflo $6\n\t" \
        "lw $7, %7(%2)\n\t" \
        "add $7, $7, $6\n\t" \
        "sw $15, 0x8($2)\n\t" \
        "addiu $2, $2, 0x10\n\t" \
        "sw $7, 0x4($3)\n\t" \
        "sw $2, 0x4($15)\n\t" \
        "addi $15, $15, 0xA0\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "6:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdG3) \
        "bgez $2, 7f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "7:\n\t" \
        "lw $2, " OP_MD_SPR(triangles) "(%2)\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, " OP_MD_SPR(triangles) "(%2)\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 12\n\t" \
        "add $4, %2, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "daddu $2, $14, $0\n\t" \
        "lhu $3, " OP_MD_SPR(packetBytes) "(%2)\n\t" \
        "addi $7, %2, 0x240\n\t" \
        "lw $5, %7(%2)\n\t" \
        "8:\n\t" \
        OP_MD_LINK_OT_PACKET \
        "bgtz $2, 8b\n\t" \
        "add $5, $5, $3\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "9:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 9b\n\t" \
        "lhu $6, " OP_MD_SPR(packetQwords) "(%2)\n\t" \
        "multu $6, $14\n\t" \
        "sw $4, 0x80($2)\n\t" \
        "lw $5, %7(%2)\n\t" \
        "sw $5, 0x10($2)\n\t" \
        "mflo $6\n\t" \
        "sw $6, 0x20($2)\n\t" \
        "sll $6, $6, 4\n\t" \
        "add $6, $6, $5\n\t" \
        "sw $6, %7(%2)\n\t" \
        "addiu $4, $0, 0x100\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "10:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 10b\n\t" \
        "nop\n\t" \
        "b 1b\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "99:\n\t" \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count) : "r"(spr), "r"(vtx_buf), "r"(fog_buf), OP_MD_DRAW_OFFSETS \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: VU0 OT fog textured triangle rasterization/DMA packet loop (op_md_prim_ot_fog).
 * Evidence: VU0 COP2 (lqc2/vclipw/sqc2), MMI, .set noreorder, trapping add/addi/sub. */
#define OP_MD_DRAW_OT_FOG_TRI_TEX(prim, count, spr, vtx_buf, fog_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%2)\n\t" \
        "daddu $17, %3, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_ASM("addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 99f\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "sll $3, $13, 12\n\t" \
        "add $15, %2, $3\n\t" \
        "addi $15, $15, 0x800\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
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
        "bgez $2, 6f\n\t" \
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
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 6f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 6f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_TRI_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "qmtc2.ni $2, $vf4\n\t" \
        "qmtc2.ni $3, $vf5\n\t" \
        "qmtc2.ni $4, $vf6\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, %4\n\t" \
        "add $3, $3, %4\n\t" \
        "add $4, $4, %4\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        OP_MD_LOAD_SHADING_ASM(%6) \
        "vitof0.xyzw $vf4, $vf4\n\t" \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vmul.xyzw $vf1, $vf4, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf6, $vf10\n\t" \
        "vmulz.xyzw $vf1, $vf1, $vf22z\n\t" \
        "vmulz.xyzw $vf2, $vf2, $vf23z\n\t" \
        "vmulz.xyzw $vf3, $vf3, $vf24z\n\t" \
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
        "sqc2 $vf1, 0x60($15)\n\t" \
        "sqc2 $vf2, 0x90($15)\n\t" \
        "sqc2 $vf3, 0xC0($15)\n\t" \
        "lq $6, %6+16(%2)\n\t" \
        OP_MD_LOAD_TRI_UV \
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
        "sqc2 $vf4, 0x50($15)\n\t" \
        "sqc2 $vf5, 0x80($15)\n\t" \
        "sqc2 $vf6, 0xB0($15)\n\t" \
        "vmove.w $vf15, $vf22\n\t" \
        "vmove.w $vf16, $vf23\n\t" \
        "vmove.w $vf17, $vf24\n\t" \
        "vftoi4.xyzw $vf15, $vf15\n\t" \
        "vftoi4.xyzw $vf16, $vf16\n\t" \
        "vftoi4.xyzw $vf17, $vf17\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "sqc2 $vf15, 0x70($15)\n\t" \
        "sqc2 $vf16, 0xA0($15)\n\t" \
        "sqc2 $vf17, 0xD0($15)\n\t" \
        "paddw $2, $2, $3\n\t" \
        "paddw $2, $2, $4\n\t" \
        "pexew $2, $2\n\t" \
        "ori $3, $0, 0x9000\n\t" \
        "pdivw $2, $3\n\t" \
        "lq $3, " OP_MD_SPR(chainTag) "(%2)\n\t" \
        "lq $4, " OP_MD_SPR(primitiveTag) "(%2)\n\t" \
        "lq $5, " OP_MD_SPR(tex0) "(%2)\n\t" \
        "lq $6, " OP_MD_SPR(blend) "(%2)\n\t" \
        "lq $2, " OP_MD_SPR(clamp) "(%2)\n\t" \
        "sq $3, 0x0($15)\n\t" \
        "sq $4, 0x10($15)\n\t" \
        "sq $5, 0x20($15)\n\t" \
        "sq $6, 0x30($15)\n\t" \
        "sq $2, 0x40($15)\n\t" \
        "pmflo $2\n\t" \
        "sltiu $3, $2, 0x1000\n\t" \
        "bnez $3, 5f\n\t" \
        "slt $4, $2, $0\n\t" \
        "bnez $4, 4f\n\t" \
        "addiu $2, $0, 0xFFF\n\t" \
        "b 5f\n\t" \
        "nop\n\t" \
        "4:\n\t" \
        "daddu $2, $0, $0\n\t" \
        "5:\n\t" \
        "lhu $6, " OP_MD_SPR(packetBytes) "(%2)\n\t" \
        "multu $6, $14\n\t" \
        "sll $2, $2, 4\n\t" \
        "lw $3, " OP_MD_SPR(orderingTable) "(%2)\n\t" \
        "add $2, $3, $2\n\t" \
        "sll $5, $14, 2\n\t" \
        "add $5, $5, %2\n\t" \
        "sw $2, 0x240($5)\n\t" \
        "lw $3, 0x8($2)\n\t" \
        "mflo $6\n\t" \
        "lw $7, %7(%2)\n\t" \
        "add $7, $7, $6\n\t" \
        "sw $15, 0x8($2)\n\t" \
        "addiu $2, $2, 0x10\n\t" \
        "sw $7, 0x4($3)\n\t" \
        "sw $2, 0x4($15)\n\t" \
        "addi $15, $15, 0xE0\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "6:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdGT3) \
        "bgez $2, 7f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "7:\n\t" \
        "lw $2, " OP_MD_SPR(triangles) "(%2)\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, " OP_MD_SPR(triangles) "(%2)\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 12\n\t" \
        "add $4, %2, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "daddu $2, $14, $0\n\t" \
        "lhu $3, " OP_MD_SPR(packetBytes) "(%2)\n\t" \
        "addi $7, %2, 0x240\n\t" \
        "lw $5, %7(%2)\n\t" \
        "8:\n\t" \
        OP_MD_LINK_OT_PACKET \
        "bgtz $2, 8b\n\t" \
        "add $5, $5, $3\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "9:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 9b\n\t" \
        "lhu $6, " OP_MD_SPR(packetQwords) "(%2)\n\t" \
        "multu $6, $14\n\t" \
        "sw $4, 0x80($2)\n\t" \
        "lw $5, %7(%2)\n\t" \
        "sw $5, 0x10($2)\n\t" \
        "mflo $6\n\t" \
        "sw $6, 0x20($2)\n\t" \
        "sll $6, $6, 4\n\t" \
        "add $6, $6, $5\n\t" \
        "sw $6, %7(%2)\n\t" \
        "addiu $4, $0, 0x100\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "10:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 10b\n\t" \
        "nop\n\t" \
        "b 1b\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "99:\n\t" \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count) : "r"(spr), "r"(vtx_buf), "r"(fog_buf), OP_MD_DRAW_OFFSETS \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: VU0 OT fog untextured quad rasterization/DMA packet loop (op_md_prim_ot_fog).
 * Evidence: VU0 COP2 (lqc2/vclipw/sqc2), MMI, .set noreorder, trapping add/addi/sub. */
#define OP_MD_DRAW_OT_FOG_QUAD_UNTEX(prim, count, spr, vtx_buf, fog_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%2)\n\t" \
        "daddu $17, %3, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_ASM("addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 99f\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "sll $3, $13, 12\n\t" \
        "add $15, %2, $3\n\t" \
        "addi $15, $15, 0x800\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "add $5, $5, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "lqc2 $vf18, 0x0($5)\n\t" \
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
        "bgez $2, 6f\n\t" \
        "nop\n\t" \
        "3:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vsub.xyz $vf4, $vf18, $vf27\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmax.xyz $vf5, $vf5, $vf4\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        "vmini.xyz $vf6, $vf6, $vf4\n\t" \
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 6f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 6f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_QUAD_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlb $5, $0, $5\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "qmtc2.ni $2, $vf5\n\t" \
        "qmtc2.ni $3, $vf6\n\t" \
        "qmtc2.ni $4, $vf7\n\t" \
        "qmtc2.ni $5, $vf8\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, %4\n\t" \
        "add $3, $3, %4\n\t" \
        "add $4, $4, %4\n\t" \
        "add $5, $5, %4\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        "lqc2 $vf25, 0x0($5)\n\t" \
        OP_MD_LOAD_SHADING_ASM(%6) \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vitof0.xyzw $vf7, $vf7\n\t" \
        "vitof0.xyzw $vf8, $vf8\n\t" \
        "vmul.xyzw $vf1, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf6, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf7, $vf10\n\t" \
        "vmul.xyzw $vf4, $vf8, $vf10\n\t" \
        "vmulz.xyzw $vf1, $vf1, $vf22z\n\t" \
        "vmulz.xyzw $vf2, $vf2, $vf23z\n\t" \
        "vmulz.xyzw $vf3, $vf3, $vf24z\n\t" \
        "vmulz.xyzw $vf4, $vf4, $vf25z\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vadd.xyzw $vf4, $vf4, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmini.xyzw $vf4, $vf4, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vmax.xyzw $vf4, $vf4, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "vftoi0.xyzw $vf4, $vf4\n\t" \
        "sqc2 $vf1, 0x40($15)\n\t" \
        "sqc2 $vf2, 0x60($15)\n\t" \
        "sqc2 $vf3, 0x80($15)\n\t" \
        "sqc2 $vf4, 0xA0($15)\n\t" \
        "vmove.w $vf15, $vf22\n\t" \
        "vmove.w $vf16, $vf23\n\t" \
        "vmove.w $vf17, $vf24\n\t" \
        "vmove.w $vf18, $vf25\n\t" \
        "vftoi4.xyzw $vf15, $vf15\n\t" \
        "vftoi4.xyzw $vf16, $vf16\n\t" \
        "vftoi4.xyzw $vf17, $vf17\n\t" \
        "vftoi4.xyzw $vf18, $vf18\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "qmfc2.ni $5, $vf18\n\t" \
        "sqc2 $vf15, 0x50($15)\n\t" \
        "sqc2 $vf16, 0x70($15)\n\t" \
        "sqc2 $vf17, 0x90($15)\n\t" \
        "sqc2 $vf18, 0xB0($15)\n\t" \
        "lw $6, 0x5C($15)\n\t" \
        "lw $7, 0x7C($15)\n\t" \
        "ori $6, $6, 0x8000\n\t" \
        "ori $7, $7, 0x8000\n\t" \
        "sw $6, 0x5C($15)\n\t" \
        "sw $7, 0x7C($15)\n\t" \
        "paddw $2, $2, $3\n\t" \
        "paddw $2, $2, $4\n\t" \
        "paddw $2, $2, $5\n\t" \
        "pexew $2, $2\n\t" \
        "ori $3, $0, 0xC000\n\t" \
        "pdivw $2, $3\n\t" \
        "lq $3, " OP_MD_SPR(chainTag) "(%2)\n\t" \
        "lq $4, " OP_MD_SPR(primitiveTag) "(%2)\n\t" \
        "lq $6, " OP_MD_SPR(blend) "(%2)\n\t" \
        "lq $2, " OP_MD_SPR(clamp) "(%2)\n\t" \
        "sq $3, 0x0($15)\n\t" \
        "sq $4, 0x10($15)\n\t" \
        "sq $6, 0x20($15)\n\t" \
        "sq $2, 0x30($15)\n\t" \
        "pmflo $2\n\t" \
        "sltiu $3, $2, 0x1000\n\t" \
        "bnez $3, 5f\n\t" \
        "slt $4, $2, $0\n\t" \
        "bnez $4, 4f\n\t" \
        "addiu $2, $0, 0xFFF\n\t" \
        "b 5f\n\t" \
        "nop\n\t" \
        "4:\n\t" \
        "daddu $2, $0, $0\n\t" \
        "5:\n\t" \
        "lhu $6, " OP_MD_SPR(packetBytes) "(%2)\n\t" \
        "multu $6, $14\n\t" \
        "sll $2, $2, 4\n\t" \
        "lw $3, " OP_MD_SPR(orderingTable) "(%2)\n\t" \
        "add $2, $3, $2\n\t" \
        "sll $5, $14, 2\n\t" \
        "add $5, $5, %2\n\t" \
        "sw $2, 0x240($5)\n\t" \
        "lw $3, 0x8($2)\n\t" \
        "mflo $6\n\t" \
        "lw $7, %7(%2)\n\t" \
        "add $7, $7, $6\n\t" \
        "sw $15, 0x8($2)\n\t" \
        "addiu $2, $2, 0x10\n\t" \
        "sw $7, 0x4($3)\n\t" \
        "sw $2, 0x4($15)\n\t" \
        "addi $15, $15, 0xC0\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "6:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdG4) \
        "bgez $2, 7f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "7:\n\t" \
        "lw $2, " OP_MD_SPR(quads) "(%2)\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, " OP_MD_SPR(quads) "(%2)\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 12\n\t" \
        "add $4, %2, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "daddu $2, $14, $0\n\t" \
        "lhu $3, " OP_MD_SPR(packetBytes) "(%2)\n\t" \
        "addi $7, %2, 0x240\n\t" \
        "lw $5, %7(%2)\n\t" \
        "8:\n\t" \
        OP_MD_LINK_OT_PACKET \
        "bgtz $2, 8b\n\t" \
        "add $5, $5, $3\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "9:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 9b\n\t" \
        "lhu $6, " OP_MD_SPR(packetQwords) "(%2)\n\t" \
        "multu $6, $14\n\t" \
        "sw $4, 0x80($2)\n\t" \
        "lw $5, %7(%2)\n\t" \
        "sw $5, 0x10($2)\n\t" \
        "mflo $6\n\t" \
        "sw $6, 0x20($2)\n\t" \
        "sll $6, $6, 4\n\t" \
        "add $6, $6, $5\n\t" \
        "sw $6, %7(%2)\n\t" \
        "addiu $4, $0, 0x100\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "10:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 10b\n\t" \
        "nop\n\t" \
        "b 1b\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "99:\n\t" \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count) : "r"(spr), "r"(vtx_buf), "r"(fog_buf), OP_MD_DRAW_OFFSETS \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: VU0 OT fog textured quad rasterization/DMA packet loop (op_md_prim_ot_fog).
 * Evidence: VU0 COP2 (lqc2/vclipw/sqc2), MMI, .set noreorder, trapping add/addi/sub. */
#define OP_MD_DRAW_OT_FOG_QUAD_TEX(prim, count, spr, vtx_buf, fog_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%2)\n\t" \
        "daddu $17, %3, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_ASM("addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 99f\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "sll $3, $13, 12\n\t" \
        "add $15, %2, $3\n\t" \
        "addi $15, $15, 0x800\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "add $5, $5, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "lqc2 $vf18, 0x0($5)\n\t" \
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
        "bgez $2, 6f\n\t" \
        "nop\n\t" \
        "3:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vsub.xyz $vf4, $vf18, $vf27\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmax.xyz $vf5, $vf5, $vf4\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        "vmini.xyz $vf6, $vf6, $vf4\n\t" \
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 6f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 6f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_QUAD_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlb $5, $0, $5\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "qmtc2.ni $2, $vf5\n\t" \
        "qmtc2.ni $3, $vf6\n\t" \
        "qmtc2.ni $4, $vf7\n\t" \
        "qmtc2.ni $5, $vf8\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, %4\n\t" \
        "add $3, $3, %4\n\t" \
        "add $4, $4, %4\n\t" \
        "add $5, $5, %4\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        "lqc2 $vf25, 0x0($5)\n\t" \
        OP_MD_LOAD_SHADING_ASM(%6) \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vitof0.xyzw $vf7, $vf7\n\t" \
        "vitof0.xyzw $vf8, $vf8\n\t" \
        "vmul.xyzw $vf1, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf6, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf7, $vf10\n\t" \
        "vmul.xyzw $vf4, $vf8, $vf10\n\t" \
        "vmulz.xyzw $vf1, $vf1, $vf22z\n\t" \
        "vmulz.xyzw $vf2, $vf2, $vf23z\n\t" \
        "vmulz.xyzw $vf3, $vf3, $vf24z\n\t" \
        "vmulz.xyzw $vf4, $vf4, $vf25z\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vadd.xyzw $vf4, $vf4, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmini.xyzw $vf4, $vf4, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vmax.xyzw $vf4, $vf4, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "vftoi0.xyzw $vf4, $vf4\n\t" \
        "sqc2 $vf1, 0x60($15)\n\t" \
        "sqc2 $vf2, 0x90($15)\n\t" \
        "sqc2 $vf3, 0xC0($15)\n\t" \
        "sqc2 $vf4, 0xF0($15)\n\t" \
        "lq $6, %6+16(%2)\n\t" \
        OP_MD_LOAD_QUAD_UV \
        "and $2, $2, $10\n\t" \
        "and $3, $3, $10\n\t" \
        "and $4, $4, $10\n\t" \
        "and $5, $5, $10\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "psllw $2, $2, 16\n\t" \
        "psllw $3, $3, 16\n\t" \
        "psllw $4, $4, 16\n\t" \
        "psllw $5, $5, 16\n\t" \
        "psraw $2, $2, 16\n\t" \
        "psraw $3, $3, 16\n\t" \
        "psraw $4, $4, 16\n\t" \
        "psraw $5, $5, 16\n\t" \
        "pcpyld $2, $12, $2\n\t" \
        "pcpyld $3, $12, $3\n\t" \
        "pcpyld $4, $12, $4\n\t" \
        "pcpyld $5, $12, $5\n\t" \
        "paddw $2, $2, $6\n\t" \
        "paddw $3, $3, $6\n\t" \
        "paddw $4, $4, $6\n\t" \
        "paddw $5, $5, $6\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "qmtc2.ni $5, $vf4\n\t" \
        "vitof12.xyz $vf1, $vf1\n\t" \
        "vitof12.xyz $vf2, $vf2\n\t" \
        "vitof12.xyz $vf3, $vf3\n\t" \
        "vitof12.xyz $vf4, $vf4\n\t" \
        "vmulw.xyz $vf5, $vf1, $vf15w\n\t" \
        "vmulw.xyz $vf6, $vf2, $vf16w\n\t" \
        "vmulw.xyz $vf7, $vf3, $vf17w\n\t" \
        "vmulw.xyz $vf8, $vf4, $vf18w\n\t" \
        "sqc2 $vf5, 0x50($15)\n\t" \
        "sqc2 $vf6, 0x80($15)\n\t" \
        "sqc2 $vf7, 0xB0($15)\n\t" \
        "sqc2 $vf8, 0xE0($15)\n\t" \
        "vmove.w $vf15, $vf22\n\t" \
        "vmove.w $vf16, $vf23\n\t" \
        "vmove.w $vf17, $vf24\n\t" \
        "vmove.w $vf18, $vf25\n\t" \
        "vftoi4.xyzw $vf15, $vf15\n\t" \
        "vftoi4.xyzw $vf16, $vf16\n\t" \
        "vftoi4.xyzw $vf17, $vf17\n\t" \
        "vftoi4.xyzw $vf18, $vf18\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "qmfc2.ni $5, $vf18\n\t" \
        "sqc2 $vf15, 0x70($15)\n\t" \
        "sqc2 $vf16, 0xA0($15)\n\t" \
        "sqc2 $vf17, 0xD0($15)\n\t" \
        "sqc2 $vf18, 0x100($15)\n\t" \
        "lw $6, 0x7C($15)\n\t" \
        "lw $7, 0xAC($15)\n\t" \
        "ori $6, $6, 0x8000\n\t" \
        "ori $7, $7, 0x8000\n\t" \
        "sw $6, 0x7C($15)\n\t" \
        "sw $7, 0xAC($15)\n\t" \
        "paddw $2, $2, $3\n\t" \
        "paddw $2, $2, $4\n\t" \
        "paddw $2, $2, $5\n\t" \
        "pexew $2, $2\n\t" \
        "ori $3, $0, 0xC000\n\t" \
        "pdivw $2, $3\n\t" \
        "lq $3, " OP_MD_SPR(chainTag) "(%2)\n\t" \
        "lq $4, " OP_MD_SPR(primitiveTag) "(%2)\n\t" \
        "lq $5, " OP_MD_SPR(tex0) "(%2)\n\t" \
        "lq $6, " OP_MD_SPR(blend) "(%2)\n\t" \
        "lq $2, " OP_MD_SPR(clamp) "(%2)\n\t" \
        "sq $3, 0x0($15)\n\t" \
        "sq $4, 0x10($15)\n\t" \
        "sq $5, 0x20($15)\n\t" \
        "sq $6, 0x30($15)\n\t" \
        "sq $2, 0x40($15)\n\t" \
        "pmflo $2\n\t" \
        "sltiu $3, $2, 0x1000\n\t" \
        "bnez $3, 5f\n\t" \
        "slt $4, $2, $0\n\t" \
        "bnez $4, 4f\n\t" \
        "addiu $2, $0, 0xFFF\n\t" \
        "b 5f\n\t" \
        "nop\n\t" \
        "4:\n\t" \
        "daddu $2, $0, $0\n\t" \
        "5:\n\t" \
        "lhu $6, " OP_MD_SPR(packetBytes) "(%2)\n\t" \
        "multu $6, $14\n\t" \
        "sll $2, $2, 4\n\t" \
        "lw $3, " OP_MD_SPR(orderingTable) "(%2)\n\t" \
        "add $2, $3, $2\n\t" \
        "sll $5, $14, 2\n\t" \
        "add $5, $5, %2\n\t" \
        "sw $2, 0x240($5)\n\t" \
        "lw $3, 0x8($2)\n\t" \
        "mflo $6\n\t" \
        "lw $7, %7(%2)\n\t" \
        "add $7, $7, $6\n\t" \
        "sw $15, 0x8($2)\n\t" \
        "addiu $2, $2, 0x10\n\t" \
        "sw $7, 0x4($3)\n\t" \
        "sw $2, 0x4($15)\n\t" \
        "addi $15, $15, 0x110\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "6:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdGT4) \
        "bgez $2, 7f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "7:\n\t" \
        "lw $2, " OP_MD_SPR(quads) "(%2)\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, " OP_MD_SPR(quads) "(%2)\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 12\n\t" \
        "add $4, %2, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "daddu $2, $14, $0\n\t" \
        "lhu $3, " OP_MD_SPR(packetBytes) "(%2)\n\t" \
        "addi $7, %2, 0x240\n\t" \
        "lw $5, %7(%2)\n\t" \
        "8:\n\t" \
        OP_MD_LINK_OT_PACKET \
        "bgtz $2, 8b\n\t" \
        "add $5, $5, $3\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "9:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 9b\n\t" \
        "lhu $6, " OP_MD_SPR(packetQwords) "(%2)\n\t" \
        "multu $6, $14\n\t" \
        "sw $4, 0x80($2)\n\t" \
        "lw $5, %7(%2)\n\t" \
        "sw $5, 0x10($2)\n\t" \
        "mflo $6\n\t" \
        "sw $6, 0x20($2)\n\t" \
        "sll $6, $6, 4\n\t" \
        "add $6, $6, $5\n\t" \
        "sw $6, %7(%2)\n\t" \
        "addiu $4, $0, 0x100\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "10:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 10b\n\t" \
        "nop\n\t" \
        "b 1b\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "99:\n\t" \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count) : "r"(spr), "r"(vtx_buf), "r"(fog_buf), OP_MD_DRAW_OFFSETS \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }


/* INLINE_ASM: VU0 OT-bucketed untextured triangle rasterization/DMA packet loop (op_md_one8).
 * Evidence: VU0 COP2 (vclipw/vdiv/vwaitq/vmul/vadd/vftoi/sqc2/lqc2), MMI (lq/sq/pcpyld/pextlw/pextlh/packuswb), trap-arith (add/addi), .set noreorder.
 * DEBT(REG): norm_buf is an operand that the text does not read; one of the four ONE8 blocks has to name it (which one, the bytes
 * do not say), without it op_md_one8 is 59 instructions off
 * The counter of drawn faces is an operand: the text loads it, adds the faces of the packet and stores it. */
#define OP_MD_DRAW_ONE8_TRI_UNTEX(prim, count, spr, vtx_buf, norm_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
            ".set noat\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%3)\n\t" \
        "daddu $17, %4, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_FROM_ASM(%3, "") \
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
        "lw $3, " OP_MD_SPR(packet) "(%3)\n\t" \
        "sw $3, " OP_MD_SPR(primitiveStart) "(%3)\n\t" \
        "addiu $3, $3, 0x10\n\t" \
        "sw $3, " OP_MD_SPR(packet) "(%3)\n\t" \
        "1:\n\t" \
        "beqz %1, 11f\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "sll $3, $13, 12\n\t" \
        "add $15, %3, $3\n\t" \
        "addi $15, $15, 0x800\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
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
        "bgez $2, 4f\n\t" \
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
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_TRI_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "qmtc2.ni $2, $vf4\n\t" \
        "qmtc2.ni $3, $vf5\n\t" \
        "qmtc2.ni $4, $vf6\n\t" \
        OP_MD_LOAD_SHADING_FROM_ASM(%3, OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf4, $vf4\n\t" \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vmul.xyzw $vf1, $vf4, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf6, $vf10\n\t" \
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
        "sqc2 $vf1, 0x0($15)\n\t" \
        "sqc2 $vf2, 0x20($15)\n\t" \
        "sqc2 $vf3, 0x40($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "sq $2, 0x10($15)\n\t" \
        "sq $3, 0x30($15)\n\t" \
        "sq $4, 0x50($15)\n\t" \
        "addi $15, $15, 0x60\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "4:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdG3) \
        "bgez $2, 5f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 12\n\t" \
        "add $4, %3, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "6:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 6b\n\t" \
        "lhu $6, " OP_MD_SPR(packetQwords) "(%3)\n\t" \
        "multu $6, $14\n\t" \
        "sw $4, 0x80($2)\n\t" \
        "lw $5, " OP_MD_SPR(packet) "(%3)\n\t" \
        "sw $5, 0x10($2)\n\t" \
        "mflo $6\n\t" \
        "sw $6, 0x20($2)\n\t" \
        "sll $6, $6, 4\n\t" \
        "add $6, $6, $5\n\t" \
        "sw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "addiu $4, $0, 0x100\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "lw $3, " OP_MD_SPR(dmaStart) "(%3)\n\t" \
        "sub $4, $6, $3\n\t" \
        "lui $7, 0xf\n\t" \
        "sltu $7, $4, $7\n\t" \
        "bnez $7, 1b\n\t" \
        "nop\n\t" \
        "lw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "lw $5, " OP_MD_SPR(primitiveStart) "(%3)\n\t" \
        "sub $2, $6, $5\n\t" \
        "lhu $7, " OP_MD_SPR(packetBytes) "(%3)\n\t" \
        "bnez $7, 7f\n\t" \
        "div $0, $2, $7\n\t" \
        "break 0, 7\n\t" \
        "7:\n\t" \
        "addiu $1, $0, -0x1\n\t" \
        "bne $7, $1, 8f\n\t" \
        "lui $1, 0x8000\n\t" \
        "bne $2, $1, 8f\n\t" \
        "nop\n\t" \
        "break 0, 6\n\t" \
        "8:\n\t" \
        "mflo $2\n\t" \
        "mflo $2\n\t" \
        "beq $0, $2, 10f\n\t" \
        "lui $7, 0x1000\n\t" \
        "ori $7, $7, 0xd000\n\t" \
        "9:\n\t" \
        "lw $3, 0x0($7)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 9b\n\t" \
        "lq $3, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "sq $3, 0x0($5)\n\t" \
        "ori $2, $2, 0x8000\n\t" \
        "sw $2, 0x0($5)\n\t" \
        "lw $4, " OP_MD_SPR(dmaStart) "(%3)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "sub $2, $6, $4\n\t" \
        "srl $2, $2, 4\n\t" \
        "addi $2, $2, -0x1\n\t" \
        "sw $2, 0x0($4)\n\t" \
        "addiu $2, $0, 0x2000\n\t" \
        "sh $2, 0x2($4)\n\t" \
        "lw $2, " OP_MD_SPR(bucket) "(%3)\n\t" \
        "lw $3, 0x8($2)\n\t" \
        "sw $4, 0x8($2)\n\t" \
        "addiu $2, $2, 0x10\n\t" \
        "sw $4, 0x4($3)\n\t" \
        "sw $2, 0x4($4)\n\t" \
        "sw $6, " OP_MD_SPR(dmaStart) "(%3)\n\t" \
        "addiu $6, $6, 0x10\n\t" \
        "sw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "10:\n\t" \
        "nop\n\t" \
        "b 2b\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "11:\n\t" \
        "lw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "lw $5, " OP_MD_SPR(primitiveStart) "(%3)\n\t" \
        "sub $2, $6, $5\n\t" \
        "lhu $7, " OP_MD_SPR(packetBytes) "(%3)\n\t" \
        "bnez $7, 12f\n\t" \
        "div $0, $2, $7\n\t" \
        "break 0, 7\n\t" \
        "12:\n\t" \
        "addiu $1, $0, -0x1\n\t" \
        "bne $7, $1, 13f\n\t" \
        "lui $1, 0x8000\n\t" \
        "bne $2, $1, 13f\n\t" \
        "nop\n\t" \
        "break 0, 6\n\t" \
        "13:\n\t" \
        "mflo $2\n\t" \
        "mflo $2\n\t" \
        "bne $0, $2, 14f\n\t" \
        "nop\n\t" \
        "sw $5, " OP_MD_SPR(packet) "(%3)\n\t" \
        "b 16f\n\t" \
        "14:\n\t" \
        "lui $7, 0x1000\n\t" \
        "ori $7, $7, 0xD000\n\t" \
        "15:\n\t" \
        "lw $3, 0x0($7)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 15b\n\t" \
        "lq $3, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "sq $3, 0x0($5)\n\t" \
        "ori $2, $2, 0x8000\n\t" \
        "sw $2, 0x0($5)\n\t" \
        "16:\n\t" \
        OP_MD_LOAD_S012_ASM(%6, OP_MD_OFFSET_savedS2) \
        ".set at\n\t" \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->triangles) : "r"(spr), "r"(vtx_buf), "r"(norm_buf), "r"(spr) \
        : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: VU0 OT-bucketed textured triangle rasterization/DMA packet loop (op_md_one8).
 * Evidence: VU0 COP2 (vclipw/vdiv/vwaitq/vmul/vadd/vftoi/sqc2/lqc2), MMI (lq/sq/pcpyld/pextlw/pextlh/packuswb), trap-arith (add/addi), .set noreorder.
 * The block does not read the normals (norm_buf).
 * The counter of drawn faces is an operand: the text loads it, adds the faces of the packet and stores it. */
#define OP_MD_DRAW_ONE8_TRI_TEX(prim, count, spr, vtx_buf, norm_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
            ".set noat\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%3)\n\t" \
        "daddu $17, %4, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_FROM_ASM(%3, "") \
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
        "lui $2, 0x2000\n\t" \
        "lw $3, " OP_MD_SPR(packet) "(%3)\n\t" \
        "or $4, $3, $2\n\t" \
        "lq $5, " OP_MD_SPR(adTag) "(%3)\n\t" \
        "lq $6, " OP_MD_SPR(tex0) "(%3)\n\t" \
        "sq $5, 0x0($4)\n\t" \
        "sq $6, 0x10($4)\n\t" \
        "addiu $3, $3, 0x20\n\t" \
        "sw $3, " OP_MD_SPR(primitiveStart) "(%3)\n\t" \
        "addiu $3, $3, 0x10\n\t" \
        "sw $3, " OP_MD_SPR(packet) "(%3)\n\t" \
        "1:\n\t" \
        "beqz %1, 11f\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "sll $3, $13, 12\n\t" \
        "add $15, %3, $3\n\t" \
        "addi $15, $15, 0x800\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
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
        "bgez $2, 4f\n\t" \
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
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_TRI_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "qmtc2.ni $2, $vf4\n\t" \
        "qmtc2.ni $3, $vf5\n\t" \
        "qmtc2.ni $4, $vf6\n\t" \
        OP_MD_LOAD_SHADING_FROM_ASM(%3, OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf4, $vf4\n\t" \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vmul.xyzw $vf1, $vf4, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf6, $vf10\n\t" \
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
        "lq $6, " OP_MD_SPR(shadingColor) "+16(%3)\n\t" \
        OP_MD_LOAD_TRI_UV \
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
        "addi $14, $14, 0x1\n\t" \
        "4:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdGT3) \
        "bgez $2, 5f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 12\n\t" \
        "add $4, %3, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "6:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 6b\n\t" \
        "lhu $6, " OP_MD_SPR(packetQwords) "(%3)\n\t" \
        "multu $6, $14\n\t" \
        "sw $4, 0x80($2)\n\t" \
        "lw $5, " OP_MD_SPR(packet) "(%3)\n\t" \
        "sw $5, 0x10($2)\n\t" \
        "mflo $6\n\t" \
        "sw $6, 0x20($2)\n\t" \
        "sll $6, $6, 4\n\t" \
        "add $6, $6, $5\n\t" \
        "sw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "addiu $4, $0, 0x100\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "lw $3, " OP_MD_SPR(dmaStart) "(%3)\n\t" \
        "sub $4, $6, $3\n\t" \
        "lui $7, 0xf\n\t" \
        "sltu $7, $4, $7\n\t" \
        "bnez $7, 1b\n\t" \
        "nop\n\t" \
        "lw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "lw $5, " OP_MD_SPR(primitiveStart) "(%3)\n\t" \
        "sub $2, $6, $5\n\t" \
        "lhu $7, " OP_MD_SPR(packetBytes) "(%3)\n\t" \
        "bnez $7, 7f\n\t" \
        "div $0, $2, $7\n\t" \
        "break 0, 7\n\t" \
        "7:\n\t" \
        "addiu $1, $0, -0x1\n\t" \
        "bne $7, $1, 8f\n\t" \
        "lui $1, 0x8000\n\t" \
        "bne $2, $1, 8f\n\t" \
        "nop\n\t" \
        "break 0, 6\n\t" \
        "8:\n\t" \
        "mflo $2\n\t" \
        "mflo $2\n\t" \
        "beq $0, $2, 10f\n\t" \
        "lui $7, 0x1000\n\t" \
        "ori $7, $7, 0xd000\n\t" \
        "9:\n\t" \
        "lw $3, 0x0($7)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 9b\n\t" \
        "lq $3, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "sq $3, 0x0($5)\n\t" \
        "ori $2, $2, 0x8000\n\t" \
        "sw $2, 0x0($5)\n\t" \
        "lw $4, " OP_MD_SPR(dmaStart) "(%3)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "sub $2, $6, $4\n\t" \
        "srl $2, $2, 4\n\t" \
        "addi $2, $2, -0x1\n\t" \
        "sw $2, 0x0($4)\n\t" \
        "addiu $2, $0, 0x2000\n\t" \
        "sh $2, 0x2($4)\n\t" \
        "lw $2, " OP_MD_SPR(bucket) "(%3)\n\t" \
        "lw $3, 0x8($2)\n\t" \
        "sw $4, 0x8($2)\n\t" \
        "addiu $2, $2, 0x10\n\t" \
        "sw $4, 0x4($3)\n\t" \
        "sw $2, 0x4($4)\n\t" \
        "sw $6, " OP_MD_SPR(dmaStart) "(%3)\n\t" \
        "addiu $6, $6, 0x10\n\t" \
        "sw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "10:\n\t" \
        "nop\n\t" \
        "b 2b\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "11:\n\t" \
        "lw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "lw $5, " OP_MD_SPR(primitiveStart) "(%3)\n\t" \
        "sub $2, $6, $5\n\t" \
        "lhu $7, " OP_MD_SPR(packetBytes) "(%3)\n\t" \
        "bnez $7, 12f\n\t" \
        "div $0, $2, $7\n\t" \
        "break 0, 7\n\t" \
        "12:\n\t" \
        "addiu $1, $0, -0x1\n\t" \
        "bne $7, $1, 13f\n\t" \
        "lui $1, 0x8000\n\t" \
        "bne $2, $1, 13f\n\t" \
        "nop\n\t" \
        "break 0, 6\n\t" \
        "13:\n\t" \
        "mflo $2\n\t" \
        "mflo $2\n\t" \
        "bne $0, $2, 14f\n\t" \
        "nop\n\t" \
        "sw $5, " OP_MD_SPR(packet) "(%3)\n\t" \
        "b 16f\n\t" \
        "14:\n\t" \
        "lui $7, 0x1000\n\t" \
        "ori $7, $7, 0xD000\n\t" \
        "15:\n\t" \
        "lw $3, 0x0($7)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 15b\n\t" \
        "lq $3, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "sq $3, 0x0($5)\n\t" \
        "ori $2, $2, 0x8000\n\t" \
        "sw $2, 0x0($5)\n\t" \
        "16:\n\t" \
        OP_MD_LOAD_S012_ASM(%5, OP_MD_OFFSET_savedS2) \
        ".set at\n\t" \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->triangles) : "r"(spr), "r"(vtx_buf), "r"(spr) \
        : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: VU0 OT-bucketed untextured quad rasterization/DMA packet loop (op_md_one8).
 * Evidence: VU0 COP2 (vclipw/vdiv/vwaitq/vmul/vadd/vftoi/sqc2/lqc2), MMI (lq/sq/pcpyld/pextlw/pextlh/packuswb), trap-arith (add/addi), .set noreorder.
 * The block does not read the normals (norm_buf).
 * The counter of drawn faces is an operand: the text loads it, adds the faces of the packet and stores it. */
#define OP_MD_DRAW_ONE8_QUAD_UNTEX(prim, count, spr, vtx_buf, norm_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
            ".set noat\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%3)\n\t" \
        "daddu $17, %4, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_FROM_ASM(%3, "") \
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
        "lw $3, " OP_MD_SPR(packet) "(%3)\n\t" \
        "sw $3, " OP_MD_SPR(primitiveStart) "(%3)\n\t" \
        "addiu $3, $3, 0x10\n\t" \
        "sw $3, " OP_MD_SPR(packet) "(%3)\n\t" \
        "1:\n\t" \
        "beqz %1, 11f\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "sll $3, $13, 12\n\t" \
        "add $15, %3, $3\n\t" \
        "addi $15, $15, 0x800\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "add $5, $5, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "lqc2 $vf18, 0x0($5)\n\t" \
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
        "bgez $2, 4f\n\t" \
        "nop\n\t" \
        "3:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vsub.xyz $vf4, $vf18, $vf27\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmax.xyz $vf5, $vf5, $vf4\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        "vmini.xyz $vf6, $vf6, $vf4\n\t" \
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_QUAD_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlb $5, $0, $5\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "qmtc2.ni $2, $vf5\n\t" \
        "qmtc2.ni $3, $vf6\n\t" \
        "qmtc2.ni $4, $vf7\n\t" \
        "qmtc2.ni $5, $vf8\n\t" \
        OP_MD_LOAD_SHADING_FROM_ASM(%3, OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vitof0.xyzw $vf7, $vf7\n\t" \
        "vitof0.xyzw $vf8, $vf8\n\t" \
        "vmul.xyzw $vf1, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf6, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf7, $vf10\n\t" \
        "vmul.xyzw $vf4, $vf8, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vadd.xyzw $vf4, $vf4, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmini.xyzw $vf4, $vf4, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vmax.xyzw $vf4, $vf4, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "vftoi0.xyzw $vf4, $vf4\n\t" \
        "sqc2 $vf1, 0x0($15)\n\t" \
        "sqc2 $vf2, 0x20($15)\n\t" \
        "sqc2 $vf3, 0x40($15)\n\t" \
        "sqc2 $vf4, 0x60($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "vftoi4.xyz $vf18, $vf18\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "qmfc2.ni $5, $vf18\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "pand $5, $5, $11\n\t" \
        "ori $6, $0, 0x8000\n\t" \
        "sq $2, 0x10($15)\n\t" \
        "sq $3, 0x30($15)\n\t" \
        "sq $4, 0x50($15)\n\t" \
        "sq $5, 0x70($15)\n\t" \
        "sw $6, 0x1C($15)\n\t" \
        "sw $6, 0x3C($15)\n\t" \
        "addi $15, $15, 0x80\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "4:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdG4) \
        "bgez $2, 5f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 12\n\t" \
        "add $4, %3, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "6:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 6b\n\t" \
        "lhu $6, " OP_MD_SPR(packetQwords) "(%3)\n\t" \
        "multu $6, $14\n\t" \
        "sw $4, 0x80($2)\n\t" \
        "lw $5, " OP_MD_SPR(packet) "(%3)\n\t" \
        "sw $5, 0x10($2)\n\t" \
        "mflo $6\n\t" \
        "sw $6, 0x20($2)\n\t" \
        "sll $6, $6, 4\n\t" \
        "add $6, $6, $5\n\t" \
        "sw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "addiu $4, $0, 0x100\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "lw $3, " OP_MD_SPR(dmaStart) "(%3)\n\t" \
        "sub $4, $6, $3\n\t" \
        "lui $7, 0xf\n\t" \
        "sltu $7, $4, $7\n\t" \
        "bnez $7, 1b\n\t" \
        "nop\n\t" \
        "lw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "lw $5, " OP_MD_SPR(primitiveStart) "(%3)\n\t" \
        "sub $2, $6, $5\n\t" \
        "lhu $7, " OP_MD_SPR(packetBytes) "(%3)\n\t" \
        "bnez $7, 7f\n\t" \
        "div $0, $2, $7\n\t" \
        "break 0, 7\n\t" \
        "7:\n\t" \
        "addiu $1, $0, -0x1\n\t" \
        "bne $7, $1, 8f\n\t" \
        "lui $1, 0x8000\n\t" \
        "bne $2, $1, 8f\n\t" \
        "nop\n\t" \
        "break 0, 6\n\t" \
        "8:\n\t" \
        "mflo $2\n\t" \
        "mflo $2\n\t" \
        "beq $0, $2, 10f\n\t" \
        "lui $7, 0x1000\n\t" \
        "ori $7, $7, 0xd000\n\t" \
        "9:\n\t" \
        "lw $3, 0x0($7)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 9b\n\t" \
        "lq $3, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "sq $3, 0x0($5)\n\t" \
        "ori $2, $2, 0x8000\n\t" \
        "sw $2, 0x0($5)\n\t" \
        "lw $4, " OP_MD_SPR(dmaStart) "(%3)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "sub $2, $6, $4\n\t" \
        "srl $2, $2, 4\n\t" \
        "addi $2, $2, -0x1\n\t" \
        "sw $2, 0x0($4)\n\t" \
        "addiu $2, $0, 0x2000\n\t" \
        "sh $2, 0x2($4)\n\t" \
        "lw $2, " OP_MD_SPR(bucket) "(%3)\n\t" \
        "lw $3, 0x8($2)\n\t" \
        "sw $4, 0x8($2)\n\t" \
        "addiu $2, $2, 0x10\n\t" \
        "sw $4, 0x4($3)\n\t" \
        "sw $2, 0x4($4)\n\t" \
        "sw $6, " OP_MD_SPR(dmaStart) "(%3)\n\t" \
        "addiu $6, $6, 0x10\n\t" \
        "sw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "10:\n\t" \
        "nop\n\t" \
        "b 2b\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "11:\n\t" \
        "lw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "lw $5, " OP_MD_SPR(primitiveStart) "(%3)\n\t" \
        "sub $2, $6, $5\n\t" \
        "lhu $7, " OP_MD_SPR(packetBytes) "(%3)\n\t" \
        "bnez $7, 12f\n\t" \
        "div $0, $2, $7\n\t" \
        "break 0, 7\n\t" \
        "12:\n\t" \
        "addiu $1, $0, -0x1\n\t" \
        "bne $7, $1, 13f\n\t" \
        "lui $1, 0x8000\n\t" \
        "bne $2, $1, 13f\n\t" \
        "nop\n\t" \
        "break 0, 6\n\t" \
        "13:\n\t" \
        "mflo $2\n\t" \
        "mflo $2\n\t" \
        "bne $0, $2, 14f\n\t" \
        "nop\n\t" \
        "sw $5, " OP_MD_SPR(packet) "(%3)\n\t" \
        "b 16f\n\t" \
        "14:\n\t" \
        "lui $7, 0x1000\n\t" \
        "ori $7, $7, 0xD000\n\t" \
        "15:\n\t" \
        "lw $3, 0x0($7)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 15b\n\t" \
        "lq $3, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "sq $3, 0x0($5)\n\t" \
        "ori $2, $2, 0x8000\n\t" \
        "sw $2, 0x0($5)\n\t" \
        "16:\n\t" \
        OP_MD_LOAD_S012_ASM(%5, OP_MD_OFFSET_savedS2) \
        ".set at\n\t" \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->quads) : "r"(spr), "r"(vtx_buf), "r"(spr) \
        : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: VU0 OT-bucketed textured quad rasterization/DMA packet loop (op_md_one8).
 * Evidence: VU0 COP2 (vclipw/vdiv/vwaitq/vmul/vadd/vftoi/sqc2/lqc2), MMI (lq/sq/pcpyld/pextlw/pextlh/packuswb), trap-arith (add/addi), .set noreorder.
 * The block does not read the normals (norm_buf).
 * The counter of drawn faces is an operand: the text loads it, adds the faces of the packet and stores it. */
#define OP_MD_DRAW_ONE8_QUAD_TEX(prim, count, spr, vtx_buf, norm_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
            ".set noat\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%3)\n\t" \
        "daddu $17, %4, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_FROM_ASM(%3, "") \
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
        "lui $2, 0x2000\n\t" \
        "lw $3, " OP_MD_SPR(packet) "(%3)\n\t" \
        "or $4, $3, $2\n\t" \
        "lq $5, " OP_MD_SPR(adTag) "(%3)\n\t" \
        "lq $6, " OP_MD_SPR(tex0) "(%3)\n\t" \
        "sq $5, 0x0($4)\n\t" \
        "sq $6, 0x10($4)\n\t" \
        "addiu $3, $3, 0x20\n\t" \
        "sw $3, " OP_MD_SPR(primitiveStart) "(%3)\n\t" \
        "addiu $3, $3, 0x10\n\t" \
        "sw $3, " OP_MD_SPR(packet) "(%3)\n\t" \
        "1:\n\t" \
        "beqz %1, 11f\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "sll $3, $13, 12\n\t" \
        "add $15, %3, $3\n\t" \
        "addi $15, $15, 0x800\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "add $5, $5, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "lqc2 $vf18, 0x0($5)\n\t" \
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
        "bgez $2, 4f\n\t" \
        "nop\n\t" \
        "3:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vsub.xyz $vf4, $vf18, $vf27\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmax.xyz $vf5, $vf5, $vf4\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        "vmini.xyz $vf6, $vf6, $vf4\n\t" \
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 4f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_QUAD_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlb $5, $0, $5\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "qmtc2.ni $2, $vf5\n\t" \
        "qmtc2.ni $3, $vf6\n\t" \
        "qmtc2.ni $4, $vf7\n\t" \
        "qmtc2.ni $5, $vf8\n\t" \
        OP_MD_LOAD_SHADING_FROM_ASM(%3, OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vitof0.xyzw $vf7, $vf7\n\t" \
        "vitof0.xyzw $vf8, $vf8\n\t" \
        "vmul.xyzw $vf1, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf6, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf7, $vf10\n\t" \
        "vmul.xyzw $vf4, $vf8, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vadd.xyzw $vf4, $vf4, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmini.xyzw $vf4, $vf4, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vmax.xyzw $vf4, $vf4, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "vftoi0.xyzw $vf4, $vf4\n\t" \
        "sqc2 $vf1, 0x10($15)\n\t" \
        "sqc2 $vf2, 0x40($15)\n\t" \
        "sqc2 $vf3, 0x70($15)\n\t" \
        "sqc2 $vf4, 0xA0($15)\n\t" \
        "lq $6, " OP_MD_SPR(shadingColor) "+16(%3)\n\t" \
        OP_MD_LOAD_QUAD_UV \
        "and $2, $2, $10\n\t" \
        "and $3, $3, $10\n\t" \
        "and $4, $4, $10\n\t" \
        "and $5, $5, $10\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "psllw $2, $2, 16\n\t" \
        "psllw $3, $3, 16\n\t" \
        "psllw $4, $4, 16\n\t" \
        "psllw $5, $5, 16\n\t" \
        "psraw $2, $2, 16\n\t" \
        "psraw $3, $3, 16\n\t" \
        "psraw $4, $4, 16\n\t" \
        "psraw $5, $5, 16\n\t" \
        "pcpyld $2, $12, $2\n\t" \
        "pcpyld $3, $12, $3\n\t" \
        "pcpyld $4, $12, $4\n\t" \
        "pcpyld $5, $12, $5\n\t" \
        "paddw $2, $2, $6\n\t" \
        "paddw $3, $3, $6\n\t" \
        "paddw $4, $4, $6\n\t" \
        "paddw $5, $5, $6\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "qmtc2.ni $5, $vf4\n\t" \
        "vitof12.xyz $vf1, $vf1\n\t" \
        "vitof12.xyz $vf2, $vf2\n\t" \
        "vitof12.xyz $vf3, $vf3\n\t" \
        "vitof12.xyz $vf4, $vf4\n\t" \
        "vmulw.xyz $vf5, $vf1, $vf15w\n\t" \
        "vmulw.xyz $vf6, $vf2, $vf16w\n\t" \
        "vmulw.xyz $vf7, $vf3, $vf17w\n\t" \
        "vmulw.xyz $vf8, $vf4, $vf18w\n\t" \
        "sqc2 $vf5, 0x0($15)\n\t" \
        "sqc2 $vf6, 0x30($15)\n\t" \
        "sqc2 $vf7, 0x60($15)\n\t" \
        "sqc2 $vf8, 0x90($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "vftoi4.xyz $vf18, $vf18\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "qmfc2.ni $5, $vf18\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "pand $5, $5, $11\n\t" \
        "ori $6, $0, 0x8000\n\t" \
        "sq $2, 0x20($15)\n\t" \
        "sq $3, 0x50($15)\n\t" \
        "sq $4, 0x80($15)\n\t" \
        "sq $5, 0xB0($15)\n\t" \
        "sw $6, 0x2C($15)\n\t" \
        "sw $6, 0x5C($15)\n\t" \
        "addi $15, $15, 0xC0\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "4:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdGT4) \
        "bgez $2, 5f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 12\n\t" \
        "add $4, %3, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "6:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 6b\n\t" \
        "lhu $6, " OP_MD_SPR(packetQwords) "(%3)\n\t" \
        "multu $6, $14\n\t" \
        "sw $4, 0x80($2)\n\t" \
        "lw $5, " OP_MD_SPR(packet) "(%3)\n\t" \
        "sw $5, 0x10($2)\n\t" \
        "mflo $6\n\t" \
        "sw $6, 0x20($2)\n\t" \
        "sll $6, $6, 4\n\t" \
        "add $6, $6, $5\n\t" \
        "sw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "addiu $4, $0, 0x100\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "lw $3, " OP_MD_SPR(dmaStart) "(%3)\n\t" \
        "sub $4, $6, $3\n\t" \
        "lui $7, 0xf\n\t" \
        "sltu $7, $4, $7\n\t" \
        "bnez $7, 1b\n\t" \
        "nop\n\t" \
        "lw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "lw $5, " OP_MD_SPR(primitiveStart) "(%3)\n\t" \
        "sub $2, $6, $5\n\t" \
        "lhu $7, " OP_MD_SPR(packetBytes) "(%3)\n\t" \
        "bnez $7, 7f\n\t" \
        "div $0, $2, $7\n\t" \
        "break 0, 7\n\t" \
        "7:\n\t" \
        "addiu $1, $0, -0x1\n\t" \
        "bne $7, $1, 8f\n\t" \
        "lui $1, 0x8000\n\t" \
        "bne $2, $1, 8f\n\t" \
        "nop\n\t" \
        "break 0, 6\n\t" \
        "8:\n\t" \
        "mflo $2\n\t" \
        "mflo $2\n\t" \
        "beq $0, $2, 10f\n\t" \
        "lui $7, 0x1000\n\t" \
        "ori $7, $7, 0xd000\n\t" \
        "9:\n\t" \
        "lw $3, 0x0($7)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 9b\n\t" \
        "lq $3, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "sq $3, 0x0($5)\n\t" \
        "ori $2, $2, 0x8000\n\t" \
        "sw $2, 0x0($5)\n\t" \
        "lw $4, " OP_MD_SPR(dmaStart) "(%3)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "sub $2, $6, $4\n\t" \
        "srl $2, $2, 4\n\t" \
        "addi $2, $2, -0x1\n\t" \
        "sw $2, 0x0($4)\n\t" \
        "addiu $2, $0, 0x2000\n\t" \
        "sh $2, 0x2($4)\n\t" \
        "lw $2, " OP_MD_SPR(bucket) "(%3)\n\t" \
        "lw $3, 0x8($2)\n\t" \
        "sw $4, 0x8($2)\n\t" \
        "addiu $2, $2, 0x10\n\t" \
        "sw $4, 0x4($3)\n\t" \
        "sw $2, 0x4($4)\n\t" \
        "sw $6, " OP_MD_SPR(dmaStart) "(%3)\n\t" \
        "addiu $6, $6, 0x10\n\t" \
        "sw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "10:\n\t" \
        "nop\n\t" \
        "b 2b\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "11:\n\t" \
        "lw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "lw $5, " OP_MD_SPR(primitiveStart) "(%3)\n\t" \
        "sub $2, $6, $5\n\t" \
        "lhu $7, " OP_MD_SPR(packetBytes) "(%3)\n\t" \
        "bnez $7, 12f\n\t" \
        "div $0, $2, $7\n\t" \
        "break 0, 7\n\t" \
        "12:\n\t" \
        "addiu $1, $0, -0x1\n\t" \
        "bne $7, $1, 13f\n\t" \
        "lui $1, 0x8000\n\t" \
        "bne $2, $1, 13f\n\t" \
        "nop\n\t" \
        "break 0, 6\n\t" \
        "13:\n\t" \
        "mflo $2\n\t" \
        "mflo $2\n\t" \
        "bne $0, $2, 14f\n\t" \
        "nop\n\t" \
        "sw $5, " OP_MD_SPR(packet) "(%3)\n\t" \
        "b 16f\n\t" \
        "14:\n\t" \
        "lui $7, 0x1000\n\t" \
        "ori $7, $7, 0xD000\n\t" \
        "15:\n\t" \
        "lw $3, 0x0($7)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 15b\n\t" \
        "lq $3, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "sq $3, 0x0($5)\n\t" \
        "ori $2, $2, 0x8000\n\t" \
        "sw $2, 0x0($5)\n\t" \
        "16:\n\t" \
        OP_MD_LOAD_S012_ASM(%5, OP_MD_OFFSET_savedS2) \
        ".set at\n\t" \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->quads) : "r"(spr), "r"(vtx_buf), "r"(spr) \
        : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }


/* --- op_md_prim_ot (OT-linked lit/unlit model renderer) --- */

/* INLINE_ASM: op_md_prim_ot untextured triangle OT-linked loop.
 * Evidence: VU0 COP2 (vclipw/vf*), MMI (pcpyld/pextlw), hand-scheduled .set noreorder, trap-arith (addi/sub).
 * The counter of drawn faces is an operand: the text loads it, adds the faces of the packet and stores it.
 * request.packet is a second one, read and moved on behind every packet; the lit blocks have no operand free for it. */
#define OP_MD_DRAW_OT_TRI_UNTEX(prim, count, spr, vtx_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%4)\n\t" \
        "daddu $17, %5, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_FROM_ASM(%4, "addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 99f\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "sll $3, $13, 12\n\t" \
        "add $15, %4, $3\n\t" \
        "addi $15, $15, 0x800\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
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
        "bgez $2, 6f\n\t" \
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
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 6f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 6f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_TRI_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "qmtc2.ni $2, $vf4\n\t" \
        "qmtc2.ni $3, $vf5\n\t" \
        "qmtc2.ni $4, $vf6\n\t" \
        OP_MD_LOAD_SHADING_FROM_ASM(%4, OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf4, $vf4\n\t" \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vmul.xyzw $vf1, $vf4, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf6, $vf10\n\t" \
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
        "sqc2 $vf1, 0x40($15)\n\t" \
        "sqc2 $vf2, 0x60($15)\n\t" \
        "sqc2 $vf3, 0x80($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "sq $2, 0x50($15)\n\t" \
        "sq $3, 0x70($15)\n\t" \
        "sq $4, 0x90($15)\n\t" \
        "paddw $2, $2, $3\n\t" \
        "paddw $2, $2, $4\n\t" \
        "pexew $2, $2\n\t" \
        "ori $3, $0, 0x9000\n\t" \
        "pdivw $2, $3\n\t" \
        "lq $3, " OP_MD_SPR(chainTag) "(%4)\n\t" \
        "lq $4, " OP_MD_SPR(primitiveTag) "(%4)\n\t" \
        "lq $6, " OP_MD_SPR(blend) "(%4)\n\t" \
        "lq $2, " OP_MD_SPR(clamp) "(%4)\n\t" \
        "sq $3, 0x0($15)\n\t" \
        "sq $4, 0x10($15)\n\t" \
        "sq $6, 0x20($15)\n\t" \
        "sq $2, 0x30($15)\n\t" \
        "pmflo $2\n\t" \
        "sltiu $3, $2, 0x1000\n\t" \
        "bnez $3, 5f\n\t" \
        "slt $4, $2, $0\n\t" \
        "bnez $4, 4f\n\t" \
        "addiu $2, $0, 0xFFF\n\t" \
        "b 5f\n\t" \
        "nop\n\t" \
        "4:\n\t" \
        "daddu $2, $0, $0\n\t" \
        "5:\n\t" \
        "lhu $6, " OP_MD_SPR(packetBytes) "(%4)\n\t" \
        "multu $6, $14\n\t" \
        "sll $2, $2, 4\n\t" \
        "lw $3, " OP_MD_SPR(orderingTable) "(%4)\n\t" \
        "add $2, $3, $2\n\t" \
        "sll $5, $14, 2\n\t" \
        "add $5, $5, %4\n\t" \
        "sw $2, 0x240($5)\n\t" \
        "lw $3, 0x8($2)\n\t" \
        "mflo $6\n\t" \
        "lw $7, %3\n\t" \
        "add $7, $7, $6\n\t" \
        "sw $15, 0x8($2)\n\t" \
        "addiu $2, $2, 0x10\n\t" \
        "sw $7, 0x4($3)\n\t" \
        "sw $2, 0x4($15)\n\t" \
        "addi $15, $15, 0xA0\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "6:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdG3) \
        "bgez $2, 7f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "7:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 12\n\t" \
        "add $4, %4, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "daddu $2, $14, $0\n\t" \
        "lhu $3, " OP_MD_SPR(packetBytes) "(%4)\n\t" \
        "addi $7, %4, 0x240\n\t" \
        "lw $5, %3\n\t" \
        "8:\n\t" \
        OP_MD_LINK_OT_PACKET \
        "bgtz $2, 8b\n\t" \
        "add $5, $5, $3\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "9:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 9b\n\t" \
        "lhu $6, " OP_MD_SPR(packetQwords) "(%4)\n\t" \
        "multu $6, $14\n\t" \
        "sw $4, 0x80($2)\n\t" \
        "lw $5, %3\n\t" \
        "sw $5, 0x10($2)\n\t" \
        "mflo $6\n\t" \
        "sw $6, 0x20($2)\n\t" \
        "sll $6, $6, 4\n\t" \
        "add $6, $6, $5\n\t" \
        "sw $6, %3\n\t" \
        "addiu $4, $0, 0x100\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "10:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 10b\n\t" \
        "nop\n\t" \
        "b 1b\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "99:\n\t" \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->triangles), "+m"(MODEL_RENDER(spr)->state.request.packet) : "r"(spr), "r"(vtx_buf) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: op_md_prim_ot textured triangle OT-linked loop.
 * Evidence: VU0 COP2 (vclipw/vf*), MMI (pcpyld/pextlw), hand-scheduled .set noreorder, trap-arith (addi/sub).
 * The counter of drawn faces is an operand: the text loads it, adds the faces of the packet and stores it.
 * request.packet is a second one, read and moved on behind every packet; the lit blocks have no operand free for it. */
#define OP_MD_DRAW_OT_TRI_TEX(prim, count, spr, vtx_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%4)\n\t" \
        "daddu $17, %5, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_FROM_ASM(%4, "addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 99f\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "sll $3, $13, 12\n\t" \
        "add $15, %4, $3\n\t" \
        "addi $15, $15, 0x800\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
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
        "bgez $2, 6f\n\t" \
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
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 6f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 6f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_TRI_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "qmtc2.ni $2, $vf4\n\t" \
        "qmtc2.ni $3, $vf5\n\t" \
        "qmtc2.ni $4, $vf6\n\t" \
        OP_MD_LOAD_SHADING_FROM_ASM(%4, OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf4, $vf4\n\t" \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vmul.xyzw $vf1, $vf4, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf6, $vf10\n\t" \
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
        "sqc2 $vf1, 0x60($15)\n\t" \
        "sqc2 $vf2, 0x90($15)\n\t" \
        "sqc2 $vf3, 0xC0($15)\n\t" \
        "lq $6, " OP_MD_SPR(shadingColor) "+16(%4)\n\t" \
        OP_MD_LOAD_TRI_UV \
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
        "sqc2 $vf4, 0x50($15)\n\t" \
        "sqc2 $vf5, 0x80($15)\n\t" \
        "sqc2 $vf6, 0xB0($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "sq $2, 0x70($15)\n\t" \
        "sq $3, 0xA0($15)\n\t" \
        "sq $4, 0xD0($15)\n\t" \
        "paddw $2, $2, $3\n\t" \
        "paddw $2, $2, $4\n\t" \
        "pexew $2, $2\n\t" \
        "ori $3, $0, 0x9000\n\t" \
        "pdivw $2, $3\n\t" \
        "lq $3, " OP_MD_SPR(chainTag) "(%4)\n\t" \
        "lq $4, " OP_MD_SPR(primitiveTag) "(%4)\n\t" \
        "lq $5, " OP_MD_SPR(tex0) "(%4)\n\t" \
        "lq $6, " OP_MD_SPR(blend) "(%4)\n\t" \
        "lq $2, " OP_MD_SPR(clamp) "(%4)\n\t" \
        "sq $3, 0x0($15)\n\t" \
        "sq $4, 0x10($15)\n\t" \
        "sq $5, 0x20($15)\n\t" \
        "sq $6, 0x30($15)\n\t" \
        "sq $2, 0x40($15)\n\t" \
        "pmflo $2\n\t" \
        "sltiu $3, $2, 0x1000\n\t" \
        "bnez $3, 5f\n\t" \
        "slt $4, $2, $0\n\t" \
        "bnez $4, 4f\n\t" \
        "addiu $2, $0, 0xFFF\n\t" \
        "b 5f\n\t" \
        "nop\n\t" \
        "4:\n\t" \
        "daddu $2, $0, $0\n\t" \
        "5:\n\t" \
        "lhu $6, " OP_MD_SPR(packetBytes) "(%4)\n\t" \
        "multu $6, $14\n\t" \
        "sll $2, $2, 4\n\t" \
        "lw $3, " OP_MD_SPR(orderingTable) "(%4)\n\t" \
        "add $2, $3, $2\n\t" \
        "sll $5, $14, 2\n\t" \
        "add $5, $5, %4\n\t" \
        "sw $2, 0x240($5)\n\t" \
        "lw $3, 0x8($2)\n\t" \
        "mflo $6\n\t" \
        "lw $7, %3\n\t" \
        "add $7, $7, $6\n\t" \
        "sw $15, 0x8($2)\n\t" \
        "addiu $2, $2, 0x10\n\t" \
        "sw $7, 0x4($3)\n\t" \
        "sw $2, 0x4($15)\n\t" \
        "addi $15, $15, 0xE0\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "6:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdGT3) \
        "bgez $2, 7f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "7:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 12\n\t" \
        "add $4, %4, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "daddu $2, $14, $0\n\t" \
        "lhu $3, " OP_MD_SPR(packetBytes) "(%4)\n\t" \
        "addi $7, %4, 0x240\n\t" \
        "lw $5, %3\n\t" \
        "8:\n\t" \
        OP_MD_LINK_OT_PACKET \
        "bgtz $2, 8b\n\t" \
        "add $5, $5, $3\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "9:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 9b\n\t" \
        "lhu $6, " OP_MD_SPR(packetQwords) "(%4)\n\t" \
        "multu $6, $14\n\t" \
        "sw $4, 0x80($2)\n\t" \
        "lw $5, %3\n\t" \
        "sw $5, 0x10($2)\n\t" \
        "mflo $6\n\t" \
        "sw $6, 0x20($2)\n\t" \
        "sll $6, $6, 4\n\t" \
        "add $6, $6, $5\n\t" \
        "sw $6, %3\n\t" \
        "addiu $4, $0, 0x100\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "10:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 10b\n\t" \
        "nop\n\t" \
        "b 1b\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "99:\n\t" \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->triangles), "+m"(MODEL_RENDER(spr)->state.request.packet) : "r"(spr), "r"(vtx_buf) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: op_md_prim_ot untextured quad OT-linked loop.
 * Evidence: VU0 COP2 (vclipw/vf*), MMI (pcpyld/pextlw), hand-scheduled .set noreorder, trap-arith (addi/sub).
 * The counter of drawn faces is an operand: the text loads it, adds the faces of the packet and stores it.
 * request.packet is a second one, read and moved on behind every packet; the lit blocks have no operand free for it. */
#define OP_MD_DRAW_OT_QUAD_UNTEX(prim, count, spr, vtx_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%4)\n\t" \
        "daddu $17, %5, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_FROM_ASM(%4, "addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 99f\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "sll $3, $13, 12\n\t" \
        "add $15, %4, $3\n\t" \
        "addi $15, $15, 0x800\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "add $5, $5, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "lqc2 $vf18, 0x0($5)\n\t" \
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
        "bgez $2, 6f\n\t" \
        "nop\n\t" \
        "3:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vsub.xyz $vf4, $vf18, $vf27\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmax.xyz $vf5, $vf5, $vf4\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        "vmini.xyz $vf6, $vf6, $vf4\n\t" \
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 6f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 6f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_QUAD_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlb $5, $0, $5\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "qmtc2.ni $2, $vf5\n\t" \
        "qmtc2.ni $3, $vf6\n\t" \
        "qmtc2.ni $4, $vf7\n\t" \
        "qmtc2.ni $5, $vf8\n\t" \
        OP_MD_LOAD_SHADING_FROM_ASM(%4, OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vitof0.xyzw $vf7, $vf7\n\t" \
        "vitof0.xyzw $vf8, $vf8\n\t" \
        "vmul.xyzw $vf1, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf6, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf7, $vf10\n\t" \
        "vmul.xyzw $vf4, $vf8, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vadd.xyzw $vf4, $vf4, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmini.xyzw $vf4, $vf4, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vmax.xyzw $vf4, $vf4, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "vftoi0.xyzw $vf4, $vf4\n\t" \
        "sqc2 $vf1, 0x40($15)\n\t" \
        "sqc2 $vf2, 0x60($15)\n\t" \
        "sqc2 $vf3, 0x80($15)\n\t" \
        "sqc2 $vf4, 0xA0($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "vftoi4.xyz $vf18, $vf18\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "qmfc2.ni $5, $vf18\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "pand $5, $5, $11\n\t" \
        "ori $6, $0, 0x8000\n\t" \
        "sq $2, 0x50($15)\n\t" \
        "sq $3, 0x70($15)\n\t" \
        "sq $4, 0x90($15)\n\t" \
        "sq $5, 0xB0($15)\n\t" \
        "sw $6, 0x5C($15)\n\t" \
        "sw $6, 0x7C($15)\n\t" \
        "paddw $2, $2, $3\n\t" \
        "paddw $2, $2, $4\n\t" \
        "paddw $2, $2, $5\n\t" \
        "pexew $2, $2\n\t" \
        "ori $3, $0, 0xC000\n\t" \
        "pdivw $2, $3\n\t" \
        "lq $3, " OP_MD_SPR(chainTag) "(%4)\n\t" \
        "lq $4, " OP_MD_SPR(primitiveTag) "(%4)\n\t" \
        "lq $6, " OP_MD_SPR(blend) "(%4)\n\t" \
        "lq $2, " OP_MD_SPR(clamp) "(%4)\n\t" \
        "sq $3, 0x0($15)\n\t" \
        "sq $4, 0x10($15)\n\t" \
        "sq $6, 0x20($15)\n\t" \
        "sq $2, 0x30($15)\n\t" \
        "pmflo $2\n\t" \
        "sltiu $3, $2, 0x1000\n\t" \
        "bnez $3, 5f\n\t" \
        "slt $4, $2, $0\n\t" \
        "bnez $4, 4f\n\t" \
        "addiu $2, $0, 0xFFF\n\t" \
        "b 5f\n\t" \
        "nop\n\t" \
        "4:\n\t" \
        "daddu $2, $0, $0\n\t" \
        "5:\n\t" \
        "lhu $6, " OP_MD_SPR(packetBytes) "(%4)\n\t" \
        "multu $6, $14\n\t" \
        "sll $2, $2, 4\n\t" \
        "lw $3, " OP_MD_SPR(orderingTable) "(%4)\n\t" \
        "add $2, $3, $2\n\t" \
        "sll $5, $14, 2\n\t" \
        "add $5, $5, %4\n\t" \
        "sw $2, 0x240($5)\n\t" \
        "lw $3, 0x8($2)\n\t" \
        "mflo $6\n\t" \
        "lw $7, %3\n\t" \
        "add $7, $7, $6\n\t" \
        "sw $15, 0x8($2)\n\t" \
        "addiu $2, $2, 0x10\n\t" \
        "sw $7, 0x4($3)\n\t" \
        "sw $2, 0x4($15)\n\t" \
        "addi $15, $15, 0xC0\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "6:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdG4) \
        "bgez $2, 7f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "7:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 12\n\t" \
        "add $4, %4, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "daddu $2, $14, $0\n\t" \
        "lhu $3, " OP_MD_SPR(packetBytes) "(%4)\n\t" \
        "addi $7, %4, 0x240\n\t" \
        "lw $5, %3\n\t" \
        "8:\n\t" \
        OP_MD_LINK_OT_PACKET \
        "bgtz $2, 8b\n\t" \
        "add $5, $5, $3\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "9:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 9b\n\t" \
        "lhu $6, " OP_MD_SPR(packetQwords) "(%4)\n\t" \
        "multu $6, $14\n\t" \
        "sw $4, 0x80($2)\n\t" \
        "lw $5, %3\n\t" \
        "sw $5, 0x10($2)\n\t" \
        "mflo $6\n\t" \
        "sw $6, 0x20($2)\n\t" \
        "sll $6, $6, 4\n\t" \
        "add $6, $6, $5\n\t" \
        "sw $6, %3\n\t" \
        "addiu $4, $0, 0x100\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "10:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 10b\n\t" \
        "nop\n\t" \
        "b 1b\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "99:\n\t" \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->quads), "+m"(MODEL_RENDER(spr)->state.request.packet) : "r"(spr), "r"(vtx_buf) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: op_md_prim_ot textured quad OT-linked loop.
 * Evidence: VU0 COP2 (vclipw/vf*), MMI (pcpyld/pextlw), hand-scheduled .set noreorder, trap-arith (addi/sub).
 * The counter of drawn faces is an operand: the text loads it, adds the faces of the packet and stores it.
 * request.packet is a second one, read and moved on behind every packet; the lit blocks have no operand free for it. */
#define OP_MD_DRAW_OT_QUAD_TEX(prim, count, spr, vtx_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%4)\n\t" \
        "daddu $17, %5, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_FROM_ASM(%4, "addiu $2, $2, 0x2\n\t") \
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
        "beqz %1, 99f\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "sll $3, $13, 12\n\t" \
        "add $15, %4, $3\n\t" \
        "addi $15, $15, 0x800\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "add $5, $5, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "lqc2 $vf18, 0x0($5)\n\t" \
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
        "bgez $2, 6f\n\t" \
        "nop\n\t" \
        "3:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vsub.xyz $vf4, $vf18, $vf27\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmax.xyz $vf5, $vf5, $vf4\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        "vmini.xyz $vf6, $vf6, $vf4\n\t" \
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 6f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 6f\n\t" \
        "nop\n\t" \
        "qmfc2.ni $6, $vf21\n\t" \
        OP_MD_LOAD_QUAD_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlb $5, $0, $5\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "qmtc2.ni $2, $vf5\n\t" \
        "qmtc2.ni $3, $vf6\n\t" \
        "qmtc2.ni $4, $vf7\n\t" \
        "qmtc2.ni $5, $vf8\n\t" \
        OP_MD_LOAD_SHADING_FROM_ASM(%4, OP_MD_OFFSET_shadingColor) \
        "vitof0.xyzw $vf5, $vf5\n\t" \
        "vitof0.xyzw $vf6, $vf6\n\t" \
        "vitof0.xyzw $vf7, $vf7\n\t" \
        "vitof0.xyzw $vf8, $vf8\n\t" \
        "vmul.xyzw $vf1, $vf5, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf6, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf7, $vf10\n\t" \
        "vmul.xyzw $vf4, $vf8, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vadd.xyzw $vf4, $vf4, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmini.xyzw $vf4, $vf4, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vmax.xyzw $vf4, $vf4, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "vftoi0.xyzw $vf4, $vf4\n\t" \
        "sqc2 $vf1, 0x60($15)\n\t" \
        "sqc2 $vf2, 0x90($15)\n\t" \
        "sqc2 $vf3, 0xC0($15)\n\t" \
        "sqc2 $vf4, 0xF0($15)\n\t" \
        "lq $6, " OP_MD_SPR(shadingColor) "+16(%4)\n\t" \
        OP_MD_LOAD_QUAD_UV \
        "and $2, $2, $10\n\t" \
        "and $3, $3, $10\n\t" \
        "and $4, $4, $10\n\t" \
        "and $5, $5, $10\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "psllw $2, $2, 16\n\t" \
        "psllw $3, $3, 16\n\t" \
        "psllw $4, $4, 16\n\t" \
        "psllw $5, $5, 16\n\t" \
        "psraw $2, $2, 16\n\t" \
        "psraw $3, $3, 16\n\t" \
        "psraw $4, $4, 16\n\t" \
        "psraw $5, $5, 16\n\t" \
        "pcpyld $2, $12, $2\n\t" \
        "pcpyld $3, $12, $3\n\t" \
        "pcpyld $4, $12, $4\n\t" \
        "pcpyld $5, $12, $5\n\t" \
        "paddw $2, $2, $6\n\t" \
        "paddw $3, $3, $6\n\t" \
        "paddw $4, $4, $6\n\t" \
        "paddw $5, $5, $6\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "qmtc2.ni $5, $vf4\n\t" \
        "vitof12.xyz $vf1, $vf1\n\t" \
        "vitof12.xyz $vf2, $vf2\n\t" \
        "vitof12.xyz $vf3, $vf3\n\t" \
        "vitof12.xyz $vf4, $vf4\n\t" \
        "vmulw.xyz $vf5, $vf1, $vf15w\n\t" \
        "vmulw.xyz $vf6, $vf2, $vf16w\n\t" \
        "vmulw.xyz $vf7, $vf3, $vf17w\n\t" \
        "vmulw.xyz $vf8, $vf4, $vf18w\n\t" \
        "sqc2 $vf5, 0x50($15)\n\t" \
        "sqc2 $vf6, 0x80($15)\n\t" \
        "sqc2 $vf7, 0xB0($15)\n\t" \
        "sqc2 $vf8, 0xE0($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "vftoi4.xyz $vf18, $vf18\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "qmfc2.ni $5, $vf18\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "pand $5, $5, $11\n\t" \
        "ori $6, $0, 0x8000\n\t" \
        "sq $2, 0x70($15)\n\t" \
        "sq $3, 0xA0($15)\n\t" \
        "sq $4, 0xD0($15)\n\t" \
        "sq $5, 0x100($15)\n\t" \
        "sw $6, 0x7C($15)\n\t" \
        "sw $6, 0xAC($15)\n\t" \
        "paddw $2, $2, $3\n\t" \
        "paddw $2, $2, $4\n\t" \
        "paddw $2, $2, $5\n\t" \
        "pexew $2, $2\n\t" \
        "ori $3, $0, 0xC000\n\t" \
        "pdivw $2, $3\n\t" \
        "lq $3, " OP_MD_SPR(chainTag) "(%4)\n\t" \
        "lq $4, " OP_MD_SPR(primitiveTag) "(%4)\n\t" \
        "lq $5, " OP_MD_SPR(tex0) "(%4)\n\t" \
        "lq $6, " OP_MD_SPR(blend) "(%4)\n\t" \
        "lq $2, " OP_MD_SPR(clamp) "(%4)\n\t" \
        "sq $3, 0x0($15)\n\t" \
        "sq $4, 0x10($15)\n\t" \
        "sq $5, 0x20($15)\n\t" \
        "sq $6, 0x30($15)\n\t" \
        "sq $2, 0x40($15)\n\t" \
        "pmflo $2\n\t" \
        "sltiu $3, $2, 0x1000\n\t" \
        "bnez $3, 5f\n\t" \
        "slt $4, $2, $0\n\t" \
        "bnez $4, 4f\n\t" \
        "addiu $2, $0, 0xFFF\n\t" \
        "b 5f\n\t" \
        "nop\n\t" \
        "4:\n\t" \
        "daddu $2, $0, $0\n\t" \
        "5:\n\t" \
        "lhu $6, " OP_MD_SPR(packetBytes) "(%4)\n\t" \
        "multu $6, $14\n\t" \
        "sll $2, $2, 4\n\t" \
        "lw $3, " OP_MD_SPR(orderingTable) "(%4)\n\t" \
        "add $2, $3, $2\n\t" \
        "sll $5, $14, 2\n\t" \
        "add $5, $5, %4\n\t" \
        "sw $2, 0x240($5)\n\t" \
        "lw $3, 0x8($2)\n\t" \
        "mflo $6\n\t" \
        "lw $7, %3\n\t" \
        "add $7, $7, $6\n\t" \
        "sw $15, 0x8($2)\n\t" \
        "addiu $2, $2, 0x10\n\t" \
        "sw $7, 0x4($3)\n\t" \
        "sw $2, 0x4($15)\n\t" \
        "addi $15, $15, 0x110\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "6:\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdGT4) \
        "bgez $2, 7f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "7:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 12\n\t" \
        "add $4, %4, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "daddu $2, $14, $0\n\t" \
        "lhu $3, " OP_MD_SPR(packetBytes) "(%4)\n\t" \
        "addi $7, %4, 0x240\n\t" \
        "lw $5, %3\n\t" \
        "8:\n\t" \
        OP_MD_LINK_OT_PACKET \
        "bgtz $2, 8b\n\t" \
        "add $5, $5, $3\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "9:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 9b\n\t" \
        "lhu $6, " OP_MD_SPR(packetQwords) "(%4)\n\t" \
        "multu $6, $14\n\t" \
        "sw $4, 0x80($2)\n\t" \
        "lw $5, %3\n\t" \
        "sw $5, 0x10($2)\n\t" \
        "mflo $6\n\t" \
        "sw $6, 0x20($2)\n\t" \
        "sll $6, $6, 4\n\t" \
        "add $6, $6, $5\n\t" \
        "sw $6, %3\n\t" \
        "addiu $4, $0, 0x100\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "10:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 10b\n\t" \
        "nop\n\t" \
        "b 1b\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "99:\n\t" \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->quads), "+m"(MODEL_RENDER(spr)->state.request.packet) : "r"(spr), "r"(vtx_buf) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: op_md_prim_ot lit untextured triangle OT-linked loop.
 * Evidence: VU0 COP2 (vclipw/vf*), MMI (pcpyld/pextlw), hand-scheduled .set noreorder, trap-arith (addi/sub).
 * The counter of drawn faces is an operand: the text loads it, adds the faces of the packet and stores it. */
#define OP_MD_DRAW_OT_TRI_UNTEX_LIT(prim, count, spr, vtx_buf, norm_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%3)\n\t" \
        "daddu $17, %4, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_FROM_ASM(%3, "addiu $2, $2, 0x2\n\t") \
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
        "2:\n\t" \
        "beqz %1, 99f\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "sll $3, $13, 12\n\t" \
        "add $15, %3, $3\n\t" \
        "addi $15, $15, 0x800\n\t" \
        "daddu $14, $0, $0\n\t" \
        "3:\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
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
        "beqz $2, 4f\n\t" \
        "nop\n\t" \
        "vsub.xyzw $vf7, $vf15, $vf16\n\t" \
        "vsub.xyzw $vf8, $vf17, $vf16\n\t" \
        "vopmula.xyz ACC, $vf7, $vf8\n\t" \
        "vopmsub.xyz $vf9, $vf8, $vf7\n\t" \
        "vftoi4.z $vf9, $vf9\n\t" \
        "qmfc2.ni $6, $vf9\n\t" \
        "pextuw $2, $0, $6\n\t" \
        "sll $2, $2, 0\n\t" \
        "bgez $2, 7f\n\t" \
        "nop\n\t" \
        "4:\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vnop\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 7f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 7f\n\t" \
        "nop\n\t" \
        OP_MD_LOAD_TRI_NORMALS \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, %5\n\t" \
        "add $3, $3, %5\n\t" \
        "add $4, $4, %5\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        OP_MD_LOAD_TRI_COLORS \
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
        OP_MD_LOAD_SHADING_FROM_ASM(%3, OP_MD_OFFSET_shadingColor) \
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
        "sqc2 $vf1, 0x40($15)\n\t" \
        "sqc2 $vf2, 0x60($15)\n\t" \
        "sqc2 $vf3, 0x80($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "sq $2, 0x50($15)\n\t" \
        "sq $3, 0x70($15)\n\t" \
        "sq $4, 0x90($15)\n\t" \
        "paddw $2, $2, $3\n\t" \
        "paddw $2, $2, $4\n\t" \
        "pexew $2, $2\n\t" \
        "ori $3, $0, 0x9000\n\t" \
        "pdivw $2, $3\n\t" \
        "lq $3, " OP_MD_SPR(chainTag) "(%3)\n\t" \
        "lq $4, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "lq $6, " OP_MD_SPR(blend) "(%3)\n\t" \
        "lq $2, " OP_MD_SPR(clamp) "(%3)\n\t" \
        "sq $3, 0x0($15)\n\t" \
        "sq $4, 0x10($15)\n\t" \
        "sq $6, 0x20($15)\n\t" \
        "sq $2, 0x30($15)\n\t" \
        "pmflo $2\n\t" \
        "sltiu $3, $2, 0x1000\n\t" \
        "bnez $3, 6f\n\t" \
        "slt $4, $2, $0\n\t" \
        "bnez $4, 5f\n\t" \
        "addiu $2, $0, 0xFFF\n\t" \
        "b 6f\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "daddu $2, $0, $0\n\t" \
        "6:\n\t" \
        "lhu $6, " OP_MD_SPR(packetBytes) "(%3)\n\t" \
        "multu $6, $14\n\t" \
        "sll $2, $2, 4\n\t" \
        "lw $3, " OP_MD_SPR(orderingTable) "(%3)\n\t" \
        "add $2, $3, $2\n\t" \
        "sll $5, $14, 2\n\t" \
        "add $5, $5, %3\n\t" \
        "sw $2, 0x240($5)\n\t" \
        "lw $3, 0x8($2)\n\t" \
        "mflo $6\n\t" \
        "lw $7, " OP_MD_SPR(packet) "(%3)\n\t" \
        "add $7, $7, $6\n\t" \
        "sw $15, 0x8($2)\n\t" \
        "addiu $2, $2, 0x10\n\t" \
        "sw $7, 0x4($3)\n\t" \
        "sw $2, 0x4($15)\n\t" \
        "addi $15, $15, 0xA0\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "7:\n\t" \
        "daddu $8, $0, $0\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdG3L) \
        "bgez $2, 8f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 3b\n\t" \
        "nop\n\t" \
        "8:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 2b\n\t" \
        "sll $4, $13, 12\n\t" \
        "add $4, %3, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "daddu $2, $14, $0\n\t" \
        "lhu $3, " OP_MD_SPR(packetBytes) "(%3)\n\t" \
        "addi $7, %3, 0x240\n\t" \
        "lw $5, " OP_MD_SPR(packet) "(%3)\n\t" \
        "9:\n\t" \
        OP_MD_LINK_OT_PACKET \
        "bgtz $2, 9b\n\t" \
        "add $5, $5, $3\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "10:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 10b\n\t" \
        "lhu $6, " OP_MD_SPR(packetQwords) "(%3)\n\t" \
        "multu $6, $14\n\t" \
        "sw $4, 0x80($2)\n\t" \
        "lw $5, " OP_MD_SPR(packet) "(%3)\n\t" \
        "sw $5, 0x10($2)\n\t" \
        "mflo $6\n\t" \
        "sw $6, 0x20($2)\n\t" \
        "sll $6, $6, 4\n\t" \
        "add $6, $6, $5\n\t" \
        "sw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "addiu $4, $0, 0x100\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "11:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 11b\n\t" \
        "nop\n\t" \
        "b 2b\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "99:\n\t" \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->triangles) : "r"(spr), "r"(vtx_buf), "r"(norm_buf) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: op_md_prim_ot lit textured triangle OT-linked loop.
 * Evidence: VU0 COP2 (vclipw/vf*), MMI (pcpyld/pextlw), hand-scheduled .set noreorder, trap-arith (addi/sub).
 * The counter of drawn faces is an operand: the text loads it, adds the faces of the packet and stores it. */
#define OP_MD_DRAW_OT_TRI_TEX_LIT(prim, count, spr, vtx_buf, norm_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%3)\n\t" \
        "daddu $17, %4, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_FROM_ASM(%3, "addiu $2, $2, 0x2\n\t") \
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
        "2:\n\t" \
        "beqz %1, 99f\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "sll $3, $13, 12\n\t" \
        "add $15, %3, $3\n\t" \
        "addi $15, $15, 0x800\n\t" \
        "daddu $14, $0, $0\n\t" \
        "3:\n\t" \
        OP_MD_LOAD_TRI_VERTICES \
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
        "beqz $2, 4f\n\t" \
        "nop\n\t" \
        "vsub.xyzw $vf7, $vf15, $vf16\n\t" \
        "vsub.xyzw $vf8, $vf17, $vf16\n\t" \
        "vopmula.xyz ACC, $vf7, $vf8\n\t" \
        "vopmsub.xyz $vf9, $vf8, $vf7\n\t" \
        "vftoi4.z $vf9, $vf9\n\t" \
        "qmfc2.ni $6, $vf9\n\t" \
        "pextuw $2, $0, $6\n\t" \
        "sll $2, $2, 0\n\t" \
        "bgez $2, 7f\n\t" \
        "nop\n\t" \
        "4:\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vnop\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 7f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 7f\n\t" \
        "nop\n\t" \
        OP_MD_LOAD_TEX_TRI_NORMALS \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, %5\n\t" \
        "add $3, $3, %5\n\t" \
        "add $4, $4, %5\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        OP_MD_LOAD_TRI_COLORS \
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
        OP_MD_LOAD_SHADING_FROM_ASM(%3, OP_MD_OFFSET_shadingColor) \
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
        "sqc2 $vf1, 0x60($15)\n\t" \
        "sqc2 $vf2, 0x90($15)\n\t" \
        "sqc2 $vf3, 0xC0($15)\n\t" \
        "lq $6, " OP_MD_SPR(shadingColor) "+16(%3)\n\t" \
        OP_MD_LOAD_TRI_UV \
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
        "sqc2 $vf4, 0x50($15)\n\t" \
        "sqc2 $vf5, 0x80($15)\n\t" \
        "sqc2 $vf6, 0xB0($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "sq $2, 0x70($15)\n\t" \
        "sq $3, 0xA0($15)\n\t" \
        "sq $4, 0xD0($15)\n\t" \
        "paddw $2, $2, $3\n\t" \
        "paddw $2, $2, $4\n\t" \
        "pexew $2, $2\n\t" \
        "ori $3, $0, 0x9000\n\t" \
        "pdivw $2, $3\n\t" \
        "lq $3, " OP_MD_SPR(chainTag) "(%3)\n\t" \
        "lq $4, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "lq $5, " OP_MD_SPR(tex0) "(%3)\n\t" \
        "lq $6, " OP_MD_SPR(blend) "(%3)\n\t" \
        "lq $2, " OP_MD_SPR(clamp) "(%3)\n\t" \
        "sq $3, 0x0($15)\n\t" \
        "sq $4, 0x10($15)\n\t" \
        "sq $5, 0x20($15)\n\t" \
        "sq $6, 0x30($15)\n\t" \
        "sq $2, 0x40($15)\n\t" \
        "pmflo $2\n\t" \
        "sltiu $3, $2, 0x1000\n\t" \
        "bnez $3, 6f\n\t" \
        "slt $4, $2, $0\n\t" \
        "bnez $4, 5f\n\t" \
        "addiu $2, $0, 0xFFF\n\t" \
        "b 6f\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "daddu $2, $0, $0\n\t" \
        "6:\n\t" \
        "lhu $6, " OP_MD_SPR(packetBytes) "(%3)\n\t" \
        "multu $6, $14\n\t" \
        "sll $2, $2, 4\n\t" \
        "lw $3, " OP_MD_SPR(orderingTable) "(%3)\n\t" \
        "add $2, $3, $2\n\t" \
        "sll $5, $14, 2\n\t" \
        "add $5, $5, %3\n\t" \
        "sw $2, 0x240($5)\n\t" \
        "lw $3, 0x8($2)\n\t" \
        "mflo $6\n\t" \
        "lw $7, " OP_MD_SPR(packet) "(%3)\n\t" \
        "add $7, $7, $6\n\t" \
        "sw $15, 0x8($2)\n\t" \
        "addiu $2, $2, 0x10\n\t" \
        "sw $7, 0x4($3)\n\t" \
        "sw $2, 0x4($15)\n\t" \
        "addi $15, $15, 0xE0\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "7:\n\t" \
        "daddu $8, $0, $0\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdGT3L) \
        "bgez $2, 8f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 3b\n\t" \
        "nop\n\t" \
        "8:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 2b\n\t" \
        "sll $4, $13, 12\n\t" \
        "add $4, %3, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "daddu $2, $14, $0\n\t" \
        "lhu $3, " OP_MD_SPR(packetBytes) "(%3)\n\t" \
        "addi $7, %3, 0x240\n\t" \
        "lw $5, " OP_MD_SPR(packet) "(%3)\n\t" \
        "9:\n\t" \
        OP_MD_LINK_OT_PACKET \
        "bgtz $2, 9b\n\t" \
        "add $5, $5, $3\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "10:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 10b\n\t" \
        "lhu $6, " OP_MD_SPR(packetQwords) "(%3)\n\t" \
        "multu $6, $14\n\t" \
        "sw $4, 0x80($2)\n\t" \
        "lw $5, " OP_MD_SPR(packet) "(%3)\n\t" \
        "sw $5, 0x10($2)\n\t" \
        "mflo $6\n\t" \
        "sw $6, 0x20($2)\n\t" \
        "sll $6, $6, 4\n\t" \
        "add $6, $6, $5\n\t" \
        "sw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "addiu $4, $0, 0x100\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "11:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 11b\n\t" \
        "nop\n\t" \
        "b 2b\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "99:\n\t" \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->triangles) : "r"(spr), "r"(vtx_buf), "r"(norm_buf) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: op_md_prim_ot lit untextured quad OT-linked loop.
 * Evidence: VU0 COP2 (vclipw/vf*), MMI (pcpyld/pextlw), hand-scheduled .set noreorder, trap-arith (addi/sub).
 * The counter of drawn faces is an operand: the text loads it, adds the faces of the packet and stores it. */
#define OP_MD_DRAW_OT_QUAD_UNTEX_LIT(prim, count, spr, vtx_buf, norm_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%3)\n\t" \
        "daddu $17, %4, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_FROM_ASM(%3, "addiu $2, $2, 0x2\n\t") \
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
        "2:\n\t" \
        "beqz %1, 99f\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "sll $3, $13, 12\n\t" \
        "add $15, %3, $3\n\t" \
        "addi $15, $15, 0x800\n\t" \
        "daddu $14, $0, $0\n\t" \
        "3:\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "add $5, $5, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "lqc2 $vf18, 0x0($5)\n\t" \
        "andi $2, $18, 0x10\n\t" \
        "beqz $2, 4f\n\t" \
        "nop\n\t" \
        "vsub.xyzw $vf7, $vf15, $vf16\n\t" \
        "vsub.xyzw $vf8, $vf17, $vf16\n\t" \
        "vopmula.xyz ACC, $vf7, $vf8\n\t" \
        "vopmsub.xyz $vf9, $vf8, $vf7\n\t" \
        "vftoi4.z $vf9, $vf9\n\t" \
        "qmfc2.ni $6, $vf9\n\t" \
        "pextuw $2, $0, $6\n\t" \
        "sll $2, $2, 0\n\t" \
        "bgez $2, 7f\n\t" \
        "nop\n\t" \
        "4:\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vsub.xyz $vf4, $vf18, $vf27\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmax.xyz $vf5, $vf5, $vf4\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        "vmini.xyz $vf6, $vf6, $vf4\n\t" \
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 7f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 7f\n\t" \
        "nop\n\t" \
        OP_MD_LOAD_QUAD_NORMALS \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, %5\n\t" \
        "add $3, $3, %5\n\t" \
        "add $4, $4, %5\n\t" \
        "add $5, $5, %5\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        "lqc2 $vf25, 0x0($5)\n\t" \
        OP_MD_LOAD_QUAD_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlb $5, $0, $5\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "qmtc2.ni $5, $vf4\n\t" \
        "vitof0.xyzw $vf1, $vf1\n\t" \
        "vitof0.xyzw $vf2, $vf2\n\t" \
        "vitof0.xyzw $vf3, $vf3\n\t" \
        "vitof0.xyzw $vf4, $vf4\n\t" \
        OP_MD_LOAD_SHADING_FROM_ASM(%3, OP_MD_OFFSET_shadingColor) \
        "vmul.xyz $vf1, $vf1, $vf22\n\t" \
        "vmul.xyz $vf2, $vf2, $vf23\n\t" \
        "vmul.xyz $vf3, $vf3, $vf24\n\t" \
        "vmul.xyz $vf4, $vf4, $vf25\n\t" \
        "vmul.xyzw $vf1, $vf1, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf2, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf3, $vf10\n\t" \
        "vmul.xyzw $vf4, $vf4, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vadd.xyzw $vf4, $vf4, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmini.xyzw $vf4, $vf4, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vmax.xyzw $vf4, $vf4, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "vftoi0.xyzw $vf4, $vf4\n\t" \
        "sqc2 $vf1, 0x40($15)\n\t" \
        "sqc2 $vf2, 0x60($15)\n\t" \
        "sqc2 $vf3, 0x80($15)\n\t" \
        "sqc2 $vf4, 0xA0($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "vftoi4.xyz $vf18, $vf18\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "qmfc2.ni $5, $vf18\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "pand $5, $5, $11\n\t" \
        "ori $6, $0, 0x8000\n\t" \
        "sq $2, 0x50($15)\n\t" \
        "sq $3, 0x70($15)\n\t" \
        "sq $4, 0x90($15)\n\t" \
        "sq $5, 0xB0($15)\n\t" \
        "sw $6, 0x5C($15)\n\t" \
        "sw $6, 0x7C($15)\n\t" \
        "paddw $2, $2, $3\n\t" \
        "paddw $2, $2, $4\n\t" \
        "paddw $2, $2, $5\n\t" \
        "pexew $2, $2\n\t" \
        "ori $3, $0, 0xC000\n\t" \
        "pdivw $2, $3\n\t" \
        "lq $3, " OP_MD_SPR(chainTag) "(%3)\n\t" \
        "lq $4, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "lq $6, " OP_MD_SPR(blend) "(%3)\n\t" \
        "lq $2, " OP_MD_SPR(clamp) "(%3)\n\t" \
        "sq $3, 0x0($15)\n\t" \
        "sq $4, 0x10($15)\n\t" \
        "sq $6, 0x20($15)\n\t" \
        "sq $2, 0x30($15)\n\t" \
        "pmflo $2\n\t" \
        "sltiu $3, $2, 0x1000\n\t" \
        "bnez $3, 6f\n\t" \
        "slt $4, $2, $0\n\t" \
        "bnez $4, 5f\n\t" \
        "addiu $2, $0, 0xFFF\n\t" \
        "b 6f\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "daddu $2, $0, $0\n\t" \
        "6:\n\t" \
        "lhu $6, " OP_MD_SPR(packetBytes) "(%3)\n\t" \
        "multu $6, $14\n\t" \
        "sll $2, $2, 4\n\t" \
        "lw $3, " OP_MD_SPR(orderingTable) "(%3)\n\t" \
        "add $2, $3, $2\n\t" \
        "sll $5, $14, 2\n\t" \
        "add $5, $5, %3\n\t" \
        "sw $2, 0x240($5)\n\t" \
        "lw $3, 0x8($2)\n\t" \
        "mflo $6\n\t" \
        "lw $7, " OP_MD_SPR(packet) "(%3)\n\t" \
        "add $7, $7, $6\n\t" \
        "sw $15, 0x8($2)\n\t" \
        "addiu $2, $2, 0x10\n\t" \
        "sw $7, 0x4($3)\n\t" \
        "sw $2, 0x4($15)\n\t" \
        "addi $15, $15, 0xC0\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "7:\n\t" \
        "daddu $8, $0, $0\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdG4L) \
        "bgez $2, 8f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 3b\n\t" \
        "nop\n\t" \
        "8:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 2b\n\t" \
        "sll $4, $13, 12\n\t" \
        "add $4, %3, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "daddu $2, $14, $0\n\t" \
        "lhu $3, " OP_MD_SPR(packetBytes) "(%3)\n\t" \
        "addi $7, %3, 0x240\n\t" \
        "lw $5, " OP_MD_SPR(packet) "(%3)\n\t" \
        "9:\n\t" \
        OP_MD_LINK_OT_PACKET \
        "bgtz $2, 9b\n\t" \
        "add $5, $5, $3\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "10:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 10b\n\t" \
        "lhu $6, " OP_MD_SPR(packetQwords) "(%3)\n\t" \
        "multu $6, $14\n\t" \
        "sw $4, 0x80($2)\n\t" \
        "lw $5, " OP_MD_SPR(packet) "(%3)\n\t" \
        "sw $5, 0x10($2)\n\t" \
        "mflo $6\n\t" \
        "sw $6, 0x20($2)\n\t" \
        "sll $6, $6, 4\n\t" \
        "add $6, $6, $5\n\t" \
        "sw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "addiu $4, $0, 0x100\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "11:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 11b\n\t" \
        "nop\n\t" \
        "b 2b\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "99:\n\t" \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->quads) : "r"(spr), "r"(vtx_buf), "r"(norm_buf) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* INLINE_ASM: op_md_prim_ot lit textured quad OT-linked loop.
 * Evidence: VU0 COP2 (vclipw/vf*), MMI (pcpyld/pextlw), hand-scheduled .set noreorder, trap-arith (addi/sub).
 * The counter of drawn faces is an operand: the text loads it, adds the faces of the packet and stores it. */
#define OP_MD_DRAW_OT_QUAD_TEX_LIT(prim, count, spr, vtx_buf, norm_buf) \
    { \
        __asm__ volatile(OP_MD_SAVE_S012_ASM(%0, %1) : : "r"(spr), "i"(offsetof(ModelRenderScratch, savedS2)) : "memory"); \
        __asm__ volatile( \
            ".set noreorder\n\t" \
        "lw $18, " OP_MD_SPR(flags) "(%3)\n\t" \
        "daddu $17, %4, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        OP_MD_PACKET_SIZE_FROM_ASM(%3, "addiu $2, $2, 0x2\n\t") \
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
        "2:\n\t" \
        "beqz %1, 99f\n\t" \
        "andi $13, $13, 0x1\n\t" \
        "sll $3, $13, 12\n\t" \
        "add $15, %3, $3\n\t" \
        "addi $15, $15, 0x800\n\t" \
        "daddu $14, $0, $0\n\t" \
        "3:\n\t" \
        OP_MD_LOAD_QUAD_VERTICES \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "add $5, $5, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "lqc2 $vf18, 0x0($5)\n\t" \
        "andi $2, $18, 0x10\n\t" \
        "beqz $2, 4f\n\t" \
        "nop\n\t" \
        "vsub.xyzw $vf7, $vf15, $vf16\n\t" \
        "vsub.xyzw $vf8, $vf17, $vf16\n\t" \
        "vopmula.xyz ACC, $vf7, $vf8\n\t" \
        "vopmsub.xyz $vf9, $vf8, $vf7\n\t" \
        "vftoi4.z $vf9, $vf9\n\t" \
        "qmfc2.ni $6, $vf9\n\t" \
        "pextuw $2, $0, $6\n\t" \
        "sll $2, $2, 0\n\t" \
        "bgez $2, 7f\n\t" \
        "nop\n\t" \
        "4:\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vsub.xyz $vf4, $vf18, $vf27\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmax.xyz $vf5, $vf5, $vf4\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        "vmini.xyz $vf6, $vf6, $vf4\n\t" \
        ".word 0x4B9C29FF # vclipw.xy $vf5xy, $vf28w\n\t" \
        ".word 0x4B9C31FF # vclipw.xy $vf6xy, $vf28w\n\t" \
        ".word 0x4B9D29FF # vclipw.xy $vf5xy, $vf29w\n\t" \
        ".word 0x4B9D31FF # vclipw.xy $vf6xy, $vf29w\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4A5B29FF # vclipw.z $vf5z, $vf27w\n\t" \
        ".word 0x4A5B31FF # vclipw.z $vf6z, $vf27w\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 7f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 7f\n\t" \
        "nop\n\t" \
        OP_MD_LOAD_TEX_QUAD_NORMALS \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "dsll $5, $5, 4\n\t" \
        "add $2, $2, %5\n\t" \
        "add $3, $3, %5\n\t" \
        "add $4, $4, %5\n\t" \
        "add $5, $5, %5\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        "lqc2 $vf25, 0x0($5)\n\t" \
        OP_MD_LOAD_QUAD_COLORS \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlb $5, $0, $5\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "qmtc2.ni $5, $vf4\n\t" \
        "vitof0.xyzw $vf1, $vf1\n\t" \
        "vitof0.xyzw $vf2, $vf2\n\t" \
        "vitof0.xyzw $vf3, $vf3\n\t" \
        "vitof0.xyzw $vf4, $vf4\n\t" \
        OP_MD_LOAD_SHADING_FROM_ASM(%3, OP_MD_OFFSET_shadingColor) \
        "vmul.xyz $vf1, $vf1, $vf22\n\t" \
        "vmul.xyz $vf2, $vf2, $vf23\n\t" \
        "vmul.xyz $vf3, $vf3, $vf24\n\t" \
        "vmul.xyz $vf4, $vf4, $vf25\n\t" \
        "vmul.xyzw $vf1, $vf1, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf2, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf3, $vf10\n\t" \
        "vmul.xyzw $vf4, $vf4, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vadd.xyzw $vf4, $vf4, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmini.xyzw $vf4, $vf4, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vmax.xyzw $vf4, $vf4, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "vftoi0.xyzw $vf4, $vf4\n\t" \
        "sqc2 $vf1, 0x60($15)\n\t" \
        "sqc2 $vf2, 0x90($15)\n\t" \
        "sqc2 $vf3, 0xC0($15)\n\t" \
        "sqc2 $vf4, 0xF0($15)\n\t" \
        "lq $6, " OP_MD_SPR(shadingColor) "+16(%3)\n\t" \
        OP_MD_LOAD_QUAD_UV \
        "and $2, $2, $10\n\t" \
        "and $3, $3, $10\n\t" \
        "and $4, $4, $10\n\t" \
        "and $5, $5, $10\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "pextlh $5, $0, $5\n\t" \
        "psllw $2, $2, 16\n\t" \
        "psllw $3, $3, 16\n\t" \
        "psllw $4, $4, 16\n\t" \
        "psllw $5, $5, 16\n\t" \
        "psraw $2, $2, 16\n\t" \
        "psraw $3, $3, 16\n\t" \
        "psraw $4, $4, 16\n\t" \
        "psraw $5, $5, 16\n\t" \
        "pcpyld $2, $12, $2\n\t" \
        "pcpyld $3, $12, $3\n\t" \
        "pcpyld $4, $12, $4\n\t" \
        "pcpyld $5, $12, $5\n\t" \
        "paddw $2, $2, $6\n\t" \
        "paddw $3, $3, $6\n\t" \
        "paddw $4, $4, $6\n\t" \
        "paddw $5, $5, $6\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "qmtc2.ni $5, $vf4\n\t" \
        "vitof12.xyz $vf1, $vf1\n\t" \
        "vitof12.xyz $vf2, $vf2\n\t" \
        "vitof12.xyz $vf3, $vf3\n\t" \
        "vitof12.xyz $vf4, $vf4\n\t" \
        "vmulw.xyz $vf5, $vf1, $vf15w\n\t" \
        "vmulw.xyz $vf6, $vf2, $vf16w\n\t" \
        "vmulw.xyz $vf7, $vf3, $vf17w\n\t" \
        "vmulw.xyz $vf8, $vf4, $vf18w\n\t" \
        "sqc2 $vf5, 0x50($15)\n\t" \
        "sqc2 $vf6, 0x80($15)\n\t" \
        "sqc2 $vf7, 0xB0($15)\n\t" \
        "sqc2 $vf8, 0xE0($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "vftoi4.xyz $vf18, $vf18\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "qmfc2.ni $5, $vf18\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "pand $5, $5, $11\n\t" \
        "ori $6, $0, 0x8000\n\t" \
        "sq $2, 0x70($15)\n\t" \
        "sq $3, 0xA0($15)\n\t" \
        "sq $4, 0xD0($15)\n\t" \
        "sq $5, 0x100($15)\n\t" \
        "sw $6, 0x7C($15)\n\t" \
        "sw $6, 0xAC($15)\n\t" \
        "paddw $2, $2, $3\n\t" \
        "paddw $2, $2, $4\n\t" \
        "paddw $2, $2, $5\n\t" \
        "pexew $2, $2\n\t" \
        "ori $3, $0, 0xC000\n\t" \
        "pdivw $2, $3\n\t" \
        "lq $3, " OP_MD_SPR(chainTag) "(%3)\n\t" \
        "lq $4, " OP_MD_SPR(primitiveTag) "(%3)\n\t" \
        "lq $5, " OP_MD_SPR(tex0) "(%3)\n\t" \
        "lq $6, " OP_MD_SPR(blend) "(%3)\n\t" \
        "lq $2, " OP_MD_SPR(clamp) "(%3)\n\t" \
        "sq $3, 0x0($15)\n\t" \
        "sq $4, 0x10($15)\n\t" \
        "sq $5, 0x20($15)\n\t" \
        "sq $6, 0x30($15)\n\t" \
        "sq $2, 0x40($15)\n\t" \
        "pmflo $2\n\t" \
        "sltiu $3, $2, 0x1000\n\t" \
        "bnez $3, 6f\n\t" \
        "slt $4, $2, $0\n\t" \
        "bnez $4, 5f\n\t" \
        "addiu $2, $0, 0xFFF\n\t" \
        "b 6f\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "daddu $2, $0, $0\n\t" \
        "6:\n\t" \
        "lhu $6, " OP_MD_SPR(packetBytes) "(%3)\n\t" \
        "multu $6, $14\n\t" \
        "sll $2, $2, 4\n\t" \
        "lw $3, " OP_MD_SPR(orderingTable) "(%3)\n\t" \
        "add $2, $3, $2\n\t" \
        "sll $5, $14, 2\n\t" \
        "add $5, $5, %3\n\t" \
        "sw $2, 0x240($5)\n\t" \
        "lw $3, 0x8($2)\n\t" \
        "mflo $6\n\t" \
        "lw $7, " OP_MD_SPR(packet) "(%3)\n\t" \
        "add $7, $7, $6\n\t" \
        "sw $15, 0x8($2)\n\t" \
        "addiu $2, $2, 0x10\n\t" \
        "sw $7, 0x4($3)\n\t" \
        "sw $2, 0x4($15)\n\t" \
        "addi $15, $15, 0x110\n\t" \
        "addi $14, $14, 0x1\n\t" \
        "7:\n\t" \
        "daddu $8, $0, $0\n\t" \
        "addi %1, %1, -0x1\n\t" \
        "addi $2, $14, -0x8\n\t" \
        OP_MD_NEXT_FACE(OmdGT4L) \
        "bgez $2, 8f\n\t" \
        "addi $3, $3, 0x1\n\t" \
        "bgtz %1, 3b\n\t" \
        "nop\n\t" \
        "8:\n\t" \
        "lw $2, %2\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, %2\n\t" \
        "beqz $14, 2b\n\t" \
        "sll $4, $13, 12\n\t" \
        "add $4, %3, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "daddu $2, $14, $0\n\t" \
        "lhu $3, " OP_MD_SPR(packetBytes) "(%3)\n\t" \
        "addi $7, %3, 0x240\n\t" \
        "lw $5, " OP_MD_SPR(packet) "(%3)\n\t" \
        "9:\n\t" \
        OP_MD_LINK_OT_PACKET \
        "bgtz $2, 9b\n\t" \
        "add $5, $5, $3\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "10:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 10b\n\t" \
        "lhu $6, " OP_MD_SPR(packetQwords) "(%3)\n\t" \
        "multu $6, $14\n\t" \
        "sw $4, 0x80($2)\n\t" \
        "lw $5, " OP_MD_SPR(packet) "(%3)\n\t" \
        "sw $5, 0x10($2)\n\t" \
        "mflo $6\n\t" \
        "sw $6, 0x20($2)\n\t" \
        "sll $6, $6, 4\n\t" \
        "add $6, $6, $5\n\t" \
        "sw $6, " OP_MD_SPR(packet) "(%3)\n\t" \
        "addiu $4, $0, 0x100\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xd000\n\t" \
        "11:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 11b\n\t" \
        "nop\n\t" \
        "b 2b\n\t" \
        "addi $13, $13, 0x1\n\t" \
        "99:\n\t" \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count), "+m"(MODEL_RENDER(spr)->quads) : "r"(spr), "r"(vtx_buf), "r"(norm_buf) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18", "memory"); \
    }

/* --- op_md_path3 (direct-GIF lit/unlit/env model renderer) --- */

#endif /* VU0_ASM */

#endif
