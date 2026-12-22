#include "common.h"
#include "vu0.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"

void func_001238B0(const u_long128 *src)
{
    register u_long128 value __asm__("$8"); /* DEBT(REG): value in $8 holds the fetched quadword until its aligned store to the global destination. */
    register Quad *dst __asm__("$9"); /* DEBT(REG): dst in $9 holds the address of the global quadword destination. */

    __asm__ volatile("lq %0, 0(%1)" : "=r"(value) : "r"(src) : "memory");
    dst = &D_00580DF0;
    *(u_long128 *)dst = value;
}

__asm__(".align 3");

u8 *Sg_ExpandVtexNormStrips(u8 *output, const u8 *source);
INCLUDE_HASM("game/main/sg_1238B0", Sg_ExpandVtexNormStrips);

u8 *Sg_ExpandVtexNormTriples(u8 *output, const u64 *descs, int count);
INCLUDE_HASM("game/main/sg_1238B0", Sg_ExpandVtexNormTriples);


typedef struct SgVertexPair {
    u_long128 position;
    u_long128 normal;
    u_long128 reserved;
} SgVertexPair;

void Sg_CopyIndexedVtexNorm(SgVertexPair *dst, const u16 *indices, int count)
{
    __asm__ volatile("lui      $15, %%hi(D_00580E00)\n"
                     "lw       $15, %%lo(D_00580E00)($15)\n"
                     "lui      $24, %%hi(D_00580E04)\n"
                     "lw       $24, %%lo(D_00580E04)($24)\n"
                     "1:\n"
                     "lhu      $8, 0(%1)\n"
                     "sll      $8, $8, 4\n"
                     "addu     $9, $8, $15\n"
                     "lq       $11, 0($9)\n"
                     "lhu      $8, 2(%1)\n"
                     "sll      $8, $8, 4\n"
                     "addu     $9, $8, $24\n"
                     "lq       $10, 0($9)\n"
                     "sq       $11, 0(%0)\n"
                     "sq       $10, 0x10(%0)\n"
                     "addi     %2, %2, -1\n"
                     "addi     %1, %1, 4\n"
                     "addi     %0, %0, 0x30\n"
                     "bne      $0, %2, 1b\n"
                     "nop"
                     : "+r"(dst), "+r"(indices), "+r"(count)
                     :
                     : "$8", "$9", "$10", "$11", "$15", "$24", "memory");
}

void func_00123C00(u_long128 *out, const s32 *coords);
INCLUDE_HASM("game/main/sg_1238B0", func_00123C00);

void func_00123C40(int value);
INCLUDE_HASM("game/main/sg_1238B0", func_00123C40);

int func_00123C60(void)
{
    int status;

    VU0_CFC2_NI(status, 28);
    return status;
}

void func_00123C6C(void)
{
    BREAK();
}

void Sg_RotTransPersIndexedVtex(Quad *dst, const u8 *indices, int count, int stride)
{
    __asm__ volatile("lui      $15, %%hi(D_00580E00)\n"
                     "lw       $15, %%lo(D_00580E00)($15)\n"
                     "1:\n"
                     "lhu      $8, 0(%1)\n"
                     "addu     %1, %1, %3\n"
                     "sll      $8, $8, 4\n"
                     "addu     $9, $8, $15\n"
                     "lqc2     $vf8, 0($9)\n"
                     "vmulax.xyzw ACC, $vf4, $vf8x\n"
                     "vmadday.xyzw ACC, $vf5, $vf8y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
                     "vmaddw.xyzw $vf12, $vf7, $vf8w\n"
                     "vdiv     Q, $vf0w, $vf12w\n"
                     "vwaitq\n"
                     "vmulq.xyzw $vf12, $vf12, Q\n"
                     "vftoi4.xyzw $vf13, $vf12\n"
                     "sqc2     $vf13, 0(%0)\n"
                     "addi     %0, %0, 0x10\n"
                     "addi     %2, %2, -1\n"
                     "bne      $0, %2, 1b\n"
                     "nop"
                     : "+r"(dst), "+r"(indices), "+r"(count)
                     : "r"(stride)
                     : "$8", "$9", "$15", "memory");
}

void func_00123CD0(void)
{
}

void Sg_EnvelopeVtexWeight8(const u16 *records, Vec4 *dst, const Vec4 *matrix);
INCLUDE_HASM("game/main/sg_1238B0", Sg_EnvelopeVtexWeight8);

void Sg_EnvelopeVtexWeight16(const u16 *records, Vec4 *dst, const Vec4 *matrix);
INCLUDE_HASM("game/main/sg_1238B0", Sg_EnvelopeVtexWeight16);
