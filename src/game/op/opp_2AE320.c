/* tu_323 0x2ae320-0x2ae5f0: low; ~opp (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/r7.h"
#include "ffx/q7.h"
#include "ffx/v6.h"
#include "ffx/w10.h"
#include "ffx/r6.h"
#include "ffx/g4.h"

s16 *opp_anmm_v(AnimCtx *ctx, int unused, s16 *input, u8 *dst);
INCLUDE_ASM("build/ee_asm/game/op/opp_2AC750", opp_anmm_v);
s16 *func_002AE3E0(AnimCtx *ctx, int unused, s16 *input, u8 *output);
INCLUDE_ASM("build/ee_asm/game/op/opp_2AC750", func_002AE3E0);
s16 *opp_anmm_vr(AnimCtx *ctx, int unused, s16 *input, u8 *dst);
INCLUDE_ASM("build/ee_asm/game/op/opp_2AC750", opp_anmm_vr);
