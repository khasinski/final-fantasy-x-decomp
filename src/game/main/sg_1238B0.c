#include "common.h"
#include "vu0.h"
#include "ffx/q0.h"
#include "ffx/r0.h"
#include "ffx/u0.h"

void func_001238B0(const u_long128 *src)
{
    register u_long128 value __asm__("$8"); /* DEBT(REG): value in $8 holds the fetched quadword until its aligned store to the global destination. */
    register Quad *dst __asm__("$9"); /* DEBT(REG): dst in $9 holds the address of the global quadword destination. */

    MMI_LQV(value, 0, src);
    dst = &D_00580DF0;
    __asm__ volatile("" : "+r"(value), "+r"(dst)); /* DEBT(ORDER): Keep value, dst live here before the store to *(u_long128 *)dst. */
    *(u_long128 *)dst = value;
}

__asm__(".align 3");

u8 *func_001238C8(u8 *output, const u8 *source);
INCLUDE_ASM("build/ee_asm/game/main/sg_1238B0", func_001238C8);

u8 *func_001239CC(u8 *output, const volatile u64 *descs, int count);
INCLUDE_ASM("build/ee_asm/game/main/sg_1238B0", func_001239CC);


typedef struct SgVertexPair {
    u_long128 position;
    u_long128 normal;
    u_long128 reserved;
} SgVertexPair;

void func_00123BAC(SgVertexPair *dst, const u16 *indices, int count)
{
    register u32 vertices __asm__("$15"); /* DEBT(REG): vertices in $15 holds the base of the indexed vertex attribute array. */
    register u32 normals __asm__("$24"); /* DEBT(REG): normals in $24 holds the base of the indexed vertex attribute array. */
    register u32 index __asm__("$8"); /* DEBT(REG): index in $8 holds the record selector used to address the next vertex. */
    register const u_long128 *src __asm__("$9"); /* DEBT(REG): src in $9 holds the computed address of the indexed vertex data. */
    register u_long128 position __asm__("$11"); /* DEBT(REG): position in $11 holds the fetched attribute quadword retained for output. */
    register u_long128 normal __asm__("$10"); /* DEBT(REG): normal in $10 holds the fetched attribute quadword retained for output. */
    register int zero __asm__("$0"); /* DEBT(REG): zero in $0 holds the architectural zero operand of the loop branch. */

    MIPS_LUI_HI(vertices, D_00580E00);
    __asm__ volatile("lw %0, %%lo(D_00580E00)(%0)" : "+r"(vertices) : : "memory");
    MIPS_LUI_HI(normals, D_00580E04);
    __asm__ volatile("lw %0, %%lo(D_00580E04)(%0)" : "+r"(normals) : : "memory");
    __asm__ volatile("" : "=r"(zero)); /* DEBT(FAKE): Model the implicit value of zero without emitting a definition. */
    do {
        __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): Keep memory accesses on their original side of the update of index. */
        index = indices[0];
        src = (const u_long128 *)((index << 4) + vertices);
        MMI_LQV(position, 0, src);
        index = indices[1];
        src = (const u_long128 *)((index << 4) + normals);
        MMI_LQV(normal, 0, src);
        dst->position = position;
        dst->normal = normal;
        MIPS_ADDI(count, -1);
        MIPS_ADDI(indices, 4);
        MIPS_ADDI(dst, 0x30);
    } while (zero != count);
}

void func_00123C00(u_long128 *out, const s32 *coords);
INCLUDE_ASM("build/ee_asm/game/main/sg_1238B0", func_00123C00);

void func_00123C40(int value);
INCLUDE_ASM("build/ee_asm/game/main/sg_1238B0", func_00123C40);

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

void func_00123C78(Quad *dst, const u8 *indices, int count, int stride)
{
    register u32 vertices __asm__("$15"); /* DEBT(REG): vertices in $15 holds the base of the indexed vertex attribute array. */
    register int zero __asm__("$0"); /* DEBT(REG): zero in $0 holds the architectural zero operand of the loop branch. */
    register unsigned index __asm__("$8"); /* DEBT(REG): index in $8 holds the record selector used to address the next vertex. */
    register u8 *vertex __asm__("$9"); /* DEBT(REG): vertex in $9 holds the computed address of the indexed vertex data. */

    MIPS_LUI_HI(vertices, D_00580E00);
    __asm__ volatile("lw %0, %%lo(D_00580E00)(%0)" : "+r"(vertices) : : "memory");
    __asm__ volatile("" : "=r"(zero)); /* DEBT(FAKE): Model the implicit value of zero without emitting a definition. */
    do {
        __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): Keep memory accesses on their original side of the update of index. */
        index = *(const u16 *)indices;
        indices += stride;
        __asm__ volatile("" : "+r"(index) : "r"(indices)); /* DEBT(ORDER): Keep index, indices live here before the update of vertex. */
        vertex = (u8 *)((index << 4) + vertices);
        VU0_LQC2(8, 0, vertex);
        VU0_OP("vmulax.xyzw ACC, $vf4, $vf8x");
        VU0_OP("vmadday.xyzw ACC, $vf5, $vf8y");
        VU0_OP("vmaddaz.xyzw ACC, $vf6, $vf8z");
        VU0_OP("vmaddw.xyzw $vf12, $vf7, $vf8w");
        VU0_OP("vdiv Q, $vf0w, $vf12w");
        VU0_OP("vwaitq");
        VU0_OP("vmulq.xyzw $vf12, $vf12, Q");
        VU0_OP("vftoi4.xyzw $vf13, $vf12");
        VU0_SQC2(13, 0, dst);
        MIPS_ADDI(dst, 0x10);
        MIPS_ADDI(count, -1);
    } while (zero != count);
}

void func_00123CD0(void)
{
}

void func_00123CD8(const volatile u16 *records, Vec4 *dst, const Vec4 *matrix);
INCLUDE_ASM("build/ee_asm/game/main/sg_1238B0", func_00123CD8);

void func_00123EC4(const volatile u16 *records, Vec4 *dst, const Vec4 *matrix);
INCLUDE_ASM("build/ee_asm/game/main/sg_1238B0", func_00123EC4);
