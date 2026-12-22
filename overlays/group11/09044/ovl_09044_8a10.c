#include "common.h"
#include "vu0.h"

#include "ovl_resident.h"
typedef unsigned long u_long64;

typedef struct F4aEntry {
    u8 *mesh;
    void *mtx;
    u32 pad08;
    u32 pad0C;
} F4aEntry;

typedef struct F4aList {
    u32 pad00;
    u16 count;
    u8 pad06[10];
    F4aEntry ents[1];
} F4aList;

typedef struct F4aOut {
    u16 count;
    u8 pad02[0x1E];
    u8 v20[0x10];
    u8 v30[0x10];
    u8 data[1];
} F4aOut;

void op_md_list_bounds(void *a0, void *a1, void *a2, void *a3);

void opus_subdiv_mesh_build(F4aOut *out, F4aList *list, void *mtx_arg)
{
    u8 *dst;
    F4aEntry *ent;
    s32 i;
    s32 total;
    u8 *mesh;
    u8 *verts;
    u8 *cur;
    s32 ntri;
    s32 k;
    u8 *tri;
    u8 *p0;
    u8 *p1;
    u8 *p2;
    u8 *buf;

    buf = (u8 *)op_spr_alloc(0x100);
    __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    dst = out->data;
    ent = list->ents;
    total = 0;

    for (i = 0; i < list->count; ent++, i++) {
        mesh = ent->mesh;
        verts = mesh + *(u32 *)(mesh + 8);
        cur = mesh + 0x20;

        op_mul_m(buf + 0x40, mtx_arg, ent->mtx);
        __asm__ volatile("lqc2 $vf8, 0x40(%0)\n"
                         "lqc2 $vf9, 0x50(%0)"
                         :
                         : "r"(buf)
                         : "memory");
        __asm__ volatile("lqc2 $vf10, 0x60(%0)" : : "r"(buf) : "memory");
        __asm__ volatile("lqc2 $vf11, 0x70(%0)" : : "r"(buf) : "memory");

        while (*(s8 *)(cur + 1) != -1) {
            *(u32 *)(buf + 0) = *(u32 *)(cur + 8);
            *(u32 *)(buf + 4) = *(u32 *)(cur + 12);
            ntri = *(s16 *)(cur + 2);
            tri = cur + 0x20;
            for (k = 0; k < ntri; k++) {
                p0 = verts + (*(u16 *)(tri + 0) << 4);
                p1 = verts + (*(u16 *)(tri + 2) << 4);
                p2 = verts + (*(u16 *)(tri + 4) << 4);

                __asm__ volatile("lqc2     $vf16, 0(%1)\n"
                                 "lqc2     $vf17, 0(%2)\n"
                                 "lqc2     $vf18, 0(%0)\n"
                                 "vmulax.xyzw ACC, $vf8, $vf16x\n"
                                 "vmadday.xyzw ACC, $vf9, $vf16y\n"
                                 "vmaddaz.xyzw ACC, $vf10, $vf16z\n"
                                 "vmaddw.xyzw $vf16, $vf11, $vf0w\n"
                                 "vmulax.xyzw ACC, $vf8, $vf17x\n"
                                 "vmadday.xyzw ACC, $vf9, $vf17y\n"
                                 "vmaddaz.xyzw ACC, $vf10, $vf17z\n"
                                 "vmaddw.xyzw $vf17, $vf11, $vf0w\n"
                                 "vmulax.xyzw ACC, $vf8, $vf18x\n"
                                 "vmadday.xyzw ACC, $vf9, $vf18y\n"
                                 "vmaddaz.xyzw ACC, $vf10, $vf18z\n"
                                 "vmaddw.xyzw $vf18, $vf11, $vf0w\n"
                                 "lui      $2, 0x3f00\n"
                                 "qmtc2    $2, $vf14\n"
                                 "lui      $2, 0x3eaa\n"
                                 "ori      $2, $2, 0xaaab\n"
                                 "qmtc2    $2, $vf15\n"
                                 "vadd.xyz $vf19xyz, $vf16xyz, $vf17xyz\n"
                                 "vadd.xyz $vf19xyz, $vf19xyz, $vf18xyz\n"
                                 "vmulx.xyz $vf19xyz, $vf19xyz, $vf15x\n"
                                 "vadd.xyz $vf20xyz, $vf16xyz, $vf17xyz\n"
                                 "vmulx.xyz $vf20xyz, $vf20xyz, $vf14x\n"
                                 "vadd.xyz $vf21xyz, $vf17xyz, $vf18xyz\n"
                                 "vmulx.xyz $vf21xyz, $vf21xyz, $vf14x\n"
                                 "vadd.xyz $vf22xyz, $vf18xyz, $vf16xyz\n"
                                 "vmulx.xyz $vf22xyz, $vf22xyz, $vf14x\n"
                                 "lw       $2, 8(%3)\n"
                                 "lw       $3, 12(%3)\n"
                                 "lw       $4, 16(%3)\n"
                                 "pextlh   $2, $0, $2\n"
                                 "pextlh   $3, $0, $3\n"
                                 "pextlh   $4, $0, $4\n"
                                 "psllw    $2, $2, 0x10\n"
                                 "psllw    $3, $3, 0x10\n"
                                 "psllw    $4, $4, 0x10\n"
                                 "psraw    $2, $2, 0x10\n"
                                 "psraw    $3, $3, 0x10\n"
                                 "psraw    $4, $4, 0x10\n"
                                 "li       %0, 0x1000\n"
                                 "pcpyld   $2, %0, $2\n"
                                 "pcpyld   $3, %0, $3\n"
                                 "pcpyld   $4, %0, $4\n"
                                 "qmtc2    $2, $vf24\n"
                                 "qmtc2    $3, $vf25\n"
                                 "qmtc2    $4, $vf26\n"
                                 "vitof12.xyz $vf24xyz, $vf24xyz\n"
                                 "vitof12.xyz $vf25xyz, $vf25xyz\n"
                                 "vitof12.xyz $vf26xyz, $vf26xyz\n"
                                 "vmove.zw $vf27zw, $vf24zw\n"
                                 "vmove.zw $vf28zw, $vf24zw\n"
                                 "vmove.zw $vf29zw, $vf24zw\n"
                                 "vmove.zw $vf30zw, $vf24zw\n"
                                 "vadd.xy  $vf27xy, $vf24xy, $vf25xy\n"
                                 "vadd.xy  $vf27xy, $vf27xy, $vf26xy\n"
                                 "vmulx.xy $vf27xy, $vf27xy, $vf15x\n"
                                 "vadd.xy  $vf28xy, $vf24xy, $vf25xy\n"
                                 "vmulx.xy $vf28xy, $vf28xy, $vf14x\n"
                                 "vadd.xy  $vf29xy, $vf25xy, $vf26xy\n"
                                 "vmulx.xy $vf29xy, $vf29xy, $vf14x\n"
                                 "vadd.xy  $vf30xy, $vf26xy, $vf24xy\n"
                                 "vmulx.xy $vf30xy, $vf30xy, $vf14x\n"
                                 "ld       $3, 0(%5)\n"
                                 "move     $2, %4\n"
                                 "sqc2     $vf19, 0x40($2)\n"
                                 "sqc2     $vf16, 0x50($2)\n"
                                 "sqc2     $vf20, 0x60($2)\n"
                                 "sqc2     $vf27, 0x10($2)\n"
                                 "sqc2     $vf24, 0x20($2)\n"
                                 "sqc2     $vf28, 0x30($2)\n"
                                 "vadd.xyz $vf31xyz, $vf19xyz, $vf16xyz\n"
                                 "vadd.xyz $vf31xyz, $vf31xyz, $vf20xyz\n"
                                 "vmulx.xyz $vf31xyz, $vf31xyz, $vf15x\n"
                                 "sqc2     $vf31, 0x70($2)\n"
                                 "sd       $3, 0($2)\n"
                                 "sw       $0, 8($2)\n"
                                 "addiu    $2, $2, 0x80\n"
                                 "sqc2     $vf19, 0x40($2)\n"
                                 "sqc2     $vf20, 0x50($2)\n"
                                 "sqc2     $vf17, 0x60($2)\n"
                                 "sqc2     $vf27, 0x10($2)\n"
                                 "sqc2     $vf28, 0x20($2)\n"
                                 "sqc2     $vf25, 0x30($2)\n"
                                 "vadd.xyz $vf31xyz, $vf19xyz, $vf20xyz\n"
                                 "vadd.xyz $vf31xyz, $vf31xyz, $vf17xyz\n"
                                 "vmulx.xyz $vf31xyz, $vf31xyz, $vf15x\n"
                                 "sqc2     $vf31, 0x70($2)\n"
                                 "sd       $3, 0($2)\n"
                                 "sw       $0, 8($2)\n"
                                 "addiu    $2, $2, 0x80\n"
                                 "sqc2     $vf19, 0x40($2)\n"
                                 "sqc2     $vf17, 0x50($2)\n"
                                 "sqc2     $vf21, 0x60($2)\n"
                                 "sqc2     $vf27, 0x10($2)\n"
                                 "sqc2     $vf25, 0x20($2)\n"
                                 "sqc2     $vf29, 0x30($2)\n"
                                 "vadd.xyz $vf31xyz, $vf19xyz, $vf17xyz\n"
                                 "vadd.xyz $vf31xyz, $vf31xyz, $vf21xyz\n"
                                 "vmulx.xyz $vf31xyz, $vf31xyz, $vf15x\n"
                                 "sqc2     $vf31, 0x70($2)\n"
                                 "sd       $3, 0($2)\n"
                                 "sw       $0, 8($2)\n"
                                 "addiu    $2, $2, 0x80\n"
                                 "sqc2     $vf19, 0x40($2)\n"
                                 "sqc2     $vf21, 0x50($2)\n"
                                 "sqc2     $vf18, 0x60($2)\n"
                                 "sqc2     $vf27, 0x10($2)\n"
                                 "sqc2     $vf29, 0x20($2)\n"
                                 "sqc2     $vf26, 0x30($2)\n"
                                 "vadd.xyz $vf31xyz, $vf19xyz, $vf21xyz\n"
                                 "vadd.xyz $vf31xyz, $vf31xyz, $vf18xyz\n"
                                 "vmulx.xyz $vf31xyz, $vf31xyz, $vf15x\n"
                                 "sqc2     $vf31, 0x70($2)\n"
                                 "sd       $3, 0($2)\n"
                                 "sw       $0, 8($2)\n"
                                 "addiu    $2, $2, 0x80\n"
                                 "sqc2     $vf19, 0x40($2)\n"
                                 "sqc2     $vf18, 0x50($2)\n"
                                 "sqc2     $vf22, 0x60($2)\n"
                                 "sqc2     $vf27, 0x10($2)\n"
                                 "sqc2     $vf26, 0x20($2)\n"
                                 "sqc2     $vf30, 0x30($2)\n"
                                 "vadd.xyz $vf31xyz, $vf19xyz, $vf18xyz\n"
                                 "vadd.xyz $vf31xyz, $vf31xyz, $vf22xyz\n"
                                 "vmulx.xyz $vf31xyz, $vf31xyz, $vf15x\n"
                                 "sqc2     $vf31, 0x70($2)\n"
                                 "sd       $3, 0($2)\n"
                                 "sw       $0, 8($2)\n"
                                 "addiu    $2, $2, 0x80\n"
                                 "sqc2     $vf19, 0x40($2)\n"
                                 "sqc2     $vf22, 0x50($2)\n"
                                 "sqc2     $vf16, 0x60($2)\n"
                                 "sqc2     $vf27, 0x10($2)\n"
                                 "sqc2     $vf30, 0x20($2)\n"
                                 "sqc2     $vf24, 0x30($2)\n"
                                 "vadd.xyz $vf31xyz, $vf19xyz, $vf22xyz\n"
                                 "vadd.xyz $vf31xyz, $vf31xyz, $vf16xyz\n"
                                 "vmulx.xyz $vf31xyz, $vf31xyz, $vf15x\n"
                                 "sqc2     $vf31, 0x70($2)\n"
                                 "sd       $3, 0($2)\n"
                                 "sw       $0, 8($2)"
                                 : "+r"(p2)
                                 : "r"(p0), "r"(p1), "r"(tri), "r"(dst), "r"(buf)
                                 : "$2", "$3", "$4");

                dst += 0x300;
                total += 6;
                tri += 0x1C;
            }
            cur = tri;
        }
    }
    out->count = total;
    op_md_list_bounds(list, mtx_arg, out->v20, out->v30);
    op_spr_free(0x100);
}
