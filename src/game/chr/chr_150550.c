/* tu_089 0x150550-0x1508a0: low; unk_150550 (config/tu_map.tsv) */
/* Script functions 4001, 403a to 4046, 5000, 5002 and 5003 of the Atel scripts. The first group changes settings of
 * the scene and the player: water surface height, shadow direction, player control angle, fixed direction and diving;
 * 4041, 4042 and 4044 do nothing. The 50xx functions start a motion sequence on the character of the calling actor
 * and wait until its motion is over. */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/cd_hdd_install.h"
#include "ffx/chr_event_assert.h"

int Native_403a_AccSetDrawChr(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Sg_AccEnableBG(AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_403b_FootSetMaterial(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = AtelPopStackInteger(a, ctx);
    Sg_IdSetEffectTable(AtelPopStackInteger(a, ctx), v1);
    return 0;
}

int Native_403c_SetWaterLimit(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Sg_SetWaterLimit(AtelPopStackFloat(a, ctx));
    return 0;
}

int Native_4001_SetSuimen(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    EE_PROTO(int (*)(), Sg_SetSuimen)(AtelPopStackFloat(a, ctx)); /* DEBT(CAST): called unprototyped in the original (float promoted to double) */
    return 0;
}

int Native_403d_SgMemSetFast(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Sg_MemSetFast(AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_403e_PlayerSetDirFix(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float v1;

    v1 = AtelPopStackFloat(a, ctx);
    Sg_PlayerSetDirFix(AtelPopStackInteger(a, ctx), v1);
    return 0;
}

int Native_403f_CameraGetYaw(void) {
    Sg_CameraYawStore();
    return 0;
}

int Native_4040_SetControlAngle(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Sg_PlayerSetControlAngle(AtelPopStackFloat(a, ctx));
    return 0;
}

int Native_4041_Empty(void) {
    return 0;
}

int Native_4042_Empty(void) {
    return 0;
}

int Native_4043_SetShadowDir(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = AtelPopStackInteger(a, ctx);
    Ch_DrawSetShadowDir(AtelPopStackInteger(a, ctx), v1);
    return 0;
}

int Native_4044_DropThree(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    AtelPopStackInteger(a, ctx);
    AtelPopStackInteger(a, ctx);
    AtelPopStackInteger(a, ctx);
    return 0;
}

int Native_4045_PlayerSetDiving(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Sg_PlayerSetDiving(AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_4046_SetShadowSemi(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Sg_SetMovieGomiAvoid(AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_5000_ChrSetSequence(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Atel_ChrSetSequence(a, ctx, 0);
    return 0;
}

int Native_5002_ChrSetSequence(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Atel_ChrSetSequence(a, ctx, 0);
    return 0;
}

void Native_5003_ChrWaitMotion(Actor *a)
{
    Chr *c = AtelGetCharHandle(a);

    CHR_EVENT_ASSERT(c, 66);
}

int Native_5003_ChrWaitMotion_Poll(Actor *a)
{
    Chr *c = AtelGetCharHandle(a);

    if (c == 0) {
        return 0;
    }
    return c->vm.waitMotion != 0 ? 0 : ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
}
