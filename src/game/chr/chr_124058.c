/* tu_042 0x124058-0x124440: medium; unk_124058 (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"

void Sg_EnvelopeNormWeight8(const u16 *records, Vec4 *dst, const Vec4 *matrix);
INCLUDE_HASM("game/chr/chr_124058", Sg_EnvelopeNormWeight8);

void Sg_EnvelopeNormWeight16(const u16 *records, Vec4 *dst, const Vec4 *matrix);
INCLUDE_HASM("game/chr/chr_124058", Sg_EnvelopeNormWeight16);

__asm__(".align 3");

void sg_normalize(Vec4 *vectors, int count)
{
    Vec4 *end;
    if (count != 0) {
        count <<= 4;
        __asm__ volatile("add %0, %1, %2" : "=r"(end) : "r"(count), "r"(vectors));
        __asm__ volatile("lqc2 $vf4, 0(%0)" : : "r"(vectors) : "memory");
        do {
            __asm__ volatile("vmul.xyz $vf5, $vf4, $vf4\n"
                             "vaddy.x  $vf5, $vf5, $vf5y\n"
                             "vaddz.x  $vf5, $vf5, $vf5z\n"
                             "vsqrt    Q, $vf5x");
            vectors++;
            __asm__ volatile("vwaitq");
            __asm__ volatile("vaddq.x $vf5, $vf0, Q");
            __asm__ volatile("vdiv Q, $vf0w, $vf5x");
            __asm__ volatile("vsub.xyzw $vf6, $vf0, $vf0");
            __asm__ volatile("vmove.xyzw $vf5, $vf4");
            __asm__ volatile("lqc2 $vf4, 0(%0)" : : "r"(vectors) : "memory");
            __asm__ volatile("vwaitq");
            __asm__ volatile("vmulq.xyz $vf6, $vf5, Q");
            __asm__ volatile("sqc2 $vf6, -16(%0)" : : "r"(vectors) : "memory");
        } while (vectors != end);
    }
}
