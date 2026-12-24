/* tu_088 0x150200-0x150550: medium; unk_150200 (config/tu_map.tsv) */
/* Script functions 402e to 4039 of the Atel scripts: settings of the scene. They set and read the light and
 * attenuation of the point lights, the camera follow flag, the fast map alpha flag and the global wind, and set the
 * clear color of the accumulation effect. 4038 runs the memory dump, which has no output left. The arguments come
 * from the script stack. */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/cd_hdd_install.h"

int Native_402e_PLightSetLight(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = AtelPopStackInteger(a, ctx);
    Sg_PLightSetLight(AtelPopStackInteger(a, ctx), v1);
    return 0;
}

int Native_402f_PLightGetLight(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return Sg_PLightGetLight(AtelPopStackInteger(a, ctx));
}

int Native_4030_SetCameraFollow(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Sg_SetPlayerCameraFollowBit1(AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_4031_GetCameraFollow(void) {
    return Sg_GetPlayerCameraFollowBit1();
}

int Native_4032_PLightSetAttenuation(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float r1;
    int r2;

    r1 = AtelPopStackFloat(a, ctx);
    r2 = AtelPopStackInteger(a, ctx);
    Sg_PLightSetAttenuation(r2, r1);
    return 0;
}

float Native_4033_PLightGetAttenuation(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return Sg_PLightGetAttenuation(AtelPopStackInteger(a, ctx));
}

float Native_4034_SetMapAlphaFast(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Sg_SetMapAlphaFast(AtelPopStackInteger(a, ctx));
    return 0;
}

float Native_4035_GetMapAlphaDropped(void)
{
    return Sg_GetMapAlphaFast();
}

int Native_4036_GlobalSetWind(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float r1;
    float r2;
    float r3;

    r1 = AtelPopStackFloat(a, ctx);
    r2 = AtelPopStackFloat(a, ctx);
    r3 = AtelPopStackFloat(a, ctx);
    Sg_GlobalSetWind(r3, r2, r1);
    return 0;
}

int Native_4037_GlobalGetWind(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;
    int v2;

    v1 = AtelPopStackInteger(a, ctx);
    v2 = AtelPopStackInteger(a, ctx);
    Sg_GlobalGetWind(DISC_PTR(float, AtelPopStackInteger(a, ctx)), DISC_PTR(float, v2), DISC_PTR(float, v1));
    return 0;
}

int Native_4038_MemDump(void) {
    EE_PROTO(void (*)(void), Sg_MemDump)(HOST_ONLY(0)); /* no argument in the original: $a0 still holds the actor, which selects heap 0 */
    return 0;
}

float Native_4039_AccSetClear(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;
    int v2;
    int v3;

    v1 = AtelPopStackInteger(a, ctx);
    v2 = AtelPopStackInteger(a, ctx);
    v3 = AtelPopStackInteger(a, ctx);
    Sg_AccSetClear(AtelPopStackInteger(a, ctx), v3, v2, v1);
    return 0.0f;
}
