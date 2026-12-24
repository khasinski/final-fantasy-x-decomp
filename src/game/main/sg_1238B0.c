/* Vertex code of the character models, on the EE handwritten VU0 assembly. It expands indexed vertices into packets
 * for VU1, as strips or as single triangles, for the model drawing in chr_10EA50.c. For skinning it transforms the
 * vertices of one bone and adds them up by weight, called by Apply_Envelope in ch_1074A8.c; the same for normals is
 * in chr_124058.c. The rest are small helpers, most of them for VU0 and without a caller. */
#include "common.h"
#include "vu0.h"
#include "ffx/vu0_sg.h"
#include "ffx/vu0_dev.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"

void func_001238B0(const u_long128 *src)
{
    register u_long128 value __asm__("$8"); /* DEBT(REG): value in $8 holds the fetched quadword until its aligned store to the global destination. */
    register u_long128 *dst __asm__("$9"); /* DEBT(REG): dst in $9 holds the address of the global quadword destination. */

    MMI_LQV(value, 0, src);
    dst = &D_00580DF0;
    *dst = value;
}

__asm__(".align 3");

#if VU0_ASM
INCLUDE_HASM("game/main/sg_1238B0", Sg_ExpandVtexNormStrips);

INCLUDE_HASM("game/main/sg_1238B0", Sg_ExpandVtexNormTriples);
#else
#include "sg_c.h"

/* Expands triangle strips. source has the offset of the vertices at 1, the number of strips at 2, and from 4 the number
 * of vertices of each strip. Appends the VIF code MSCNT and returns the end of the packet. */
u8 *Sg_ExpandVtexNormStrips(u8 *output, const u8 *source)
{
    const SgPackedVertex *in = (const SgPackedVertex *)(source + source[1]);
    const u8 *length = source + 4;
    const u8 *end = length + source[2];
    SgExpandedVertex *out = (SgExpandedVertex *)output;
    u64 *tag;

    do {
        const SgPackedVertex *last = in + *length;

        out->count = *length;
        do {
            sgExpandVertex(out++, in++);
        } while (in != last);
    } while (++length != end);
    tag = (u64 *)out;
    tag[1] = 0;
    tag[0] = 0x17000000; /* MSCNT */
    return (u8 *)(tag + 2);
}

/* Expands count vertices, a multiple of three, and returns the end of the packet */
u8 *Sg_ExpandVtexNormTriples(u8 *output, const u64 *descs, int count)
{
    const SgPackedVertex *in = (const SgPackedVertex *)descs;
    SgExpandedVertex *out = (SgExpandedVertex *)output;

    do {
        sgExpandVertex(out++, in++);
    } while (--count != 0);
    return (u8 *)out;
}
#endif


typedef struct SgVertexPair {
    u_long128 position;
    u_long128 normal;
    u_long128 reserved;
} SgVertexPair;

void Sg_CopyIndexedVtexNorm(SgVertexPair *dst, const u16 *indices, int count)
{
    VU0_SG_COPY_INDEXED(dst, indices, count);
}

#if VU0_ASM
void Sg_Vu0TransformU16Vec(u_long128 *out, const s32 *coords);
INCLUDE_HASM("game/main/sg_1238B0", Sg_Vu0TransformU16Vec);

void Sg_Vu0SetFbrst(int value);
INCLUDE_HASM("game/main/sg_1238B0", Sg_Vu0SetFbrst);
#else
/* *out = M * (x, y, z, 0) with M in $vf4-$vf7 and the coordinates as four u16. The original does not convert w to a float:
 * the bits of an integer below 0x10000 count as 0. It joins the two words of coords after a signed load of the first, so
 * y >= 0x8000 turns z into 0xFFFF. Not called in the game. */
void Sg_Vu0TransformU16Vec(u_long128 *out, const s32 *coords)
{
    u16 v[4];

    __builtin_memcpy(v, coords, sizeof(v));
    if (v[1] & 0x8000) {
        v[2] = 0xFFFF;
    }
    vu0m_store(out, vu0m_xform(&vu0_regs.vf[4], (float)v[0], (float)v[1], (float)v[2], 0.0f));
}

/* Waits until VU1 is idle, then writes FBRST */
void Sg_Vu0SetFbrst(int value)
{
    u32 status;

    do {
        VU0_GET_VPU_STAT(status);
    } while (status & 0x100);
    VU0_SET_FBRST(value);
}
#endif

int Sg_Vu0GetFbrst(void)
{
    return vu0_get_fbrst();
}

void Sg_Break(void)
{
    BREAK();
}

void Sg_RotTransPersIndexedVtex(u_long128 *dst, const u8 *indices, int count, int stride)
{
    VU0_SG_PERSPECTIVE_INDEXED(dst, indices, count, stride);
}

void func_00123CD0(void)
{
}

#if VU0_ASM
void Sg_EnvelopeVtexWeight8(const u16 *records, Vec4 *dst, const Vec4 *matrix);
INCLUDE_HASM("game/main/sg_1238B0", Sg_EnvelopeVtexWeight8);

void Sg_EnvelopeVtexWeight16(const u16 *records, Vec4 *dst, const Vec4 *matrix);
INCLUDE_HASM("game/main/sg_1238B0", Sg_EnvelopeVtexWeight16);
#else
/* Positions: the vertices of one bone, transformed by its matrix and weighted (see sg_c.h) */
void Sg_EnvelopeVtexWeight8(const u16 *records, Vec4 *dst, const Vec4 *matrix)
{
    sgEnvelope8(records, dst, matrix, 1);
}

void Sg_EnvelopeVtexWeight16(const u16 *records, Vec4 *dst, const Vec4 *matrix)
{
    sgEnvelope16(records, dst, matrix, 1);
}
#endif
