/* tu_089 0x150550-0x1508a0: low; unk_150550 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/cd_hdd_install.h"

int Native_403a_AccSetDrawChr(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00118A70(AtelPopStackInteger(a, ctx));
    return 0;
}

int func_00150578(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = AtelPopStackInteger(a, ctx);
    func_00121C28(AtelPopStackInteger(a, ctx), v1);
    return 0;
}

int Native_403c_SetWaterLimit(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_001078B0(AtelPopStackFloat(a, ctx));
    return 0;
}

int Native_4001_SetSuimen(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    ((void (*)(double))func_00107888)(func_002ED038(AtelPopStackFloat(a, ctx))); /* DEBT(CAST): called unprototyped in the original (float promoted to double) */
    return 0;
}

int Native_403d_SgMemSetFast(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_0011BD80(AtelPopStackInteger(a, ctx));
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
    func_00116388();
    return 0;
}

int func_001506D8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_001163C8(AtelPopStackFloat(a, ctx));
    return 0;
}

int func_00150700(void) {
    return 0;
}

int func_00150708(void) {
    return 0;
}

int Native_4043_SetShadowDir(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = AtelPopStackInteger(a, ctx);
    func_0010C198(AtelPopStackInteger(a, ctx), v1);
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
    func_001163B8(AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_4046_SetShadowSemi(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Sg_SetMovieGomiAvoid(AtelPopStackInteger(a, ctx));
    return 0;
}

int func_00150810(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_001521D8(a, ctx, 0);
    return 0;
}

int Native_5002_ChrSetSequence(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_001521D8(a, ctx, 0);
    return 0;
}

void func_00150860(Actor *a)
{
    AtelGetCharHandle(a);
}

int func_00150868(Actor *a)
{
    Chr *c = AtelGetCharHandle(a);

    if (c == 0) {
        return 0;
    }
    return c->vm.b2A != 0 ? 0 : 5;
}
