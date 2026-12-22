#include "common.h"
#include "vu0.h"
#include "ffx/vu0_sg.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"

void func_001238B0(const u_long128 *src)
{
    register u_long128 value __asm__("$8"); /* DEBT(REG): value in $8 holds the fetched quadword until its aligned store to the global destination. */
    register Quad *dst __asm__("$9"); /* DEBT(REG): dst in $9 holds the address of the global quadword destination. */

    MMI_LQV(value, 0, src);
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
    VU0_SG_COPY_INDEXED(dst, indices, count);
}

void func_00123C00(u_long128 *out, const s32 *coords);
INCLUDE_HASM("game/main/sg_1238B0", func_00123C00);

void func_00123C40(int value);
INCLUDE_HASM("game/main/sg_1238B0", func_00123C40);

int Sg_Vu0GetFbrst(void)
{
    return vu0_get_fbrst();
}

void Sg_Break(void)
{
    BREAK();
}

void Sg_RotTransPersIndexedVtex(Quad *dst, const u8 *indices, int count, int stride)
{
    VU0_SG_PERSPECTIVE_INDEXED(dst, indices, count, stride);
}

void func_00123CD0(void)
{
}

void Sg_EnvelopeVtexWeight8(const u16 *records, Vec4 *dst, const Vec4 *matrix);
INCLUDE_HASM("game/main/sg_1238B0", Sg_EnvelopeVtexWeight8);

void Sg_EnvelopeVtexWeight16(const u16 *records, Vec4 *dst, const Vec4 *matrix);
INCLUDE_HASM("game/main/sg_1238B0", Sg_EnvelopeVtexWeight16);
