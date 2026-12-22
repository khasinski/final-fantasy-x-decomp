/* tu_042 0x124058-0x124440: medium; unk_124058 (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"

#if VU0_ASM
void Sg_EnvelopeNormWeight8(const u16 *records, Vec4 *dst, const Vec4 *matrix);
INCLUDE_HASM("game/chr/chr_124058", Sg_EnvelopeNormWeight8);

void Sg_EnvelopeNormWeight16(const u16 *records, Vec4 *dst, const Vec4 *matrix);
INCLUDE_HASM("game/chr/chr_124058", Sg_EnvelopeNormWeight16);
#else
#include "../main/sg_c.h"

/* Normals: the counterparts of Sg_EnvelopeVtexWeight8 and 16, without the translation */
void Sg_EnvelopeNormWeight8(const u16 *records, Vec4 *dst, const Vec4 *matrix)
{
    sgEnvelope8(records, dst, matrix, 0);
}

void Sg_EnvelopeNormWeight16(const u16 *records, Vec4 *dst, const Vec4 *matrix)
{
    sgEnvelope16(records, dst, matrix, 0);
}
#endif

__asm__(".align 3");

void sg_normalize(Vec4 *vectors, int count)
{
    Vec4 *end;
    if (count != 0) {
        count <<= 4;
        end = mips_add_ptr(count, vectors);
        vu0_normalize_begin(vectors);
        do {
            vu0_normalize_length();
            vectors++;
            vu0_normalize_step(vectors);
        } while (vectors != end);
    }
}
