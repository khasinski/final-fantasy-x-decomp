/* tu_323 0x2ae320-0x2ae5f0: low; ~opp (config/tu_map.tsv) */
/* Three commands of the small scripts that opp_2AC750.c runs for each shape of a list. They set the position,
 * velocity or acceleration of the shape, add to it, or add a random amount to it. The other commands of these scripts
 * are in opp_2AC750.c and opp_2AE5F0.c. */
#include "common.h"
#include "vu0.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/particle_work_ext.h"
#include "ffx/op_packed_resource.h"
#include "ffx/particle_vector.h"
#include "ffx/op_sif_ext.h"
#include "opp_anim.h"

#if VU0_ASM
INCLUDE_HASM("game/op/opp_anim_vector", opp_anmm_v);
INCLUDE_HASM("game/op/opp_anim_vector", opp_anmm_vran);
INCLUDE_HASM("game/op/opp_anim_vector", opp_anmm_vr);
#else
#include "op_vector_c.h"

/* The vector that bits 8-10 of the flags select. The scripts use 0 to 2 (table D_00373710 in the original). */
static inline float *oppAnmVector(const ScriptThread *th, AnimWork *work)
{
    switch (th->flags >> 8 & 7) {
    case 0:
        return work->position.parts.xyz;
    case 1:
        return work->velocity.parts.xyz;
    default:
        return work->acceleration.parts.xyz;
    }
}

static inline s32 oppAnmScale(const ScriptThread *th)
{
    return g_OpVectorOperandScaleTable[(th->flags >> 8 & 7) * 2][0];
}

/* Sets the selected components */
u8 *opp_anmm_v(ScriptThread *th, OpusPool *pool, u8 *command, AnimWork *work)
{
    const s16 *operand = (const s16 *)command + 1;

    return (u8 *)(operand + opVectorSet(oppAnmVector(th, work), operand, oppAnmScale(th), th->flags, 3));
}

/* Adds to each selected component its operand times a random number, -1..1 */
u8 *opp_anmm_vran(ScriptThread *th, OpusPool *pool, u8 *command, AnimWork *work)
{
    const s16 *operand = (const s16 *)command + 1;
    float random[3];

    opVectorRandom3(random);
    return (u8 *)(operand + opVectorAdd(oppAnmVector(th, work), operand, oppAnmScale(th), th->flags, 3, random));
}

/* Adds to the selected components */
u8 *opp_anmm_vr(ScriptThread *th, OpusPool *pool, u8 *command, AnimWork *work)
{
    const s16 *operand = (const s16 *)command + 1;

    return (u8 *)(operand + opVectorAdd(oppAnmVector(th, work), operand, oppAnmScale(th), th->flags, 3, 0));
}
#endif
