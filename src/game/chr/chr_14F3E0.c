/* tu_086 0x14f3e0-0x14f708: medium; unk_14F3E0 (config/tu_map.tsv) */
/* Script functions 4000 and 4003 to 400d of the Atel scripts: full-screen effects. They start a color flash, fades
 * from and to black or white, motion blur, and a filter that adds or subtracts a color, and they reset fade and
 * filter or wait until a fade is over; 4000 does nothing. The arguments come from the script stack; the work is done
 * by the screen filters in sg_117D78.c. */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/atel_movie.h"
#include "ffx/cd_hdd_install.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/chr_atel_ext.h"

void func_0014F3E0(void) {
}

int Native_4000_Empty(void)
{
    return 0;
}

int Native_4003_Flash(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;
    int v2;
    int v3;

    v1 = AtelPopStackInteger(a, ctx);
    v2 = AtelPopStackInteger(a, ctx);
    v3 = AtelPopStackInteger(a, ctx);
    Sg_Flash(AtelPopStackInteger(a, ctx), v3, v2, v1);
    return 0;
}

int Native_4004_FadeIn(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Sg_Fade_Common(AtelPopStackInteger(a, ctx), 1, 0);
    return 0;
}

int Native_4005_FadeOut(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Sg_Fade_Common(AtelPopStackInteger(a, ctx), 0, 0);
    return 0;
}

int Native_4006_FadeInWhite(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Sg_Fade_Common(AtelPopStackInteger(a, ctx), 1, 1);
    return 0;
}

int Native_4007_FadeOutWhite(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Sg_Fade_Common(AtelPopStackInteger(a, ctx), 0, 1);
    return 0;
}

int Native_400a_MotionBlur(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Sg_Blur(AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_400b_FadeReset(void)
{
    Sg_FadeReset();
    return 0;
}

int Native_4008_FilterAdd(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;
    int v2;
    int v3;

    v1 = AtelPopStackInteger(a, ctx);
    v2 = AtelPopStackInteger(a, ctx);
    v3 = AtelPopStackInteger(a, ctx);
    Sg_FilterAdd(AtelPopStackInteger(a, ctx), v3, v2, v1);
    return 0;
}

/* Script/event opcode stubs: thin handlers that forward to a helper and return 0 or its result. */

int Native_4009_FilterSub(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;
    int v2;
    int v3;

    v1 = AtelPopStackInteger(a, ctx);
    v2 = AtelPopStackInteger(a, ctx);
    v3 = AtelPopStackInteger(a, ctx);
    Sg_FilterSub(AtelPopStackInteger(a, ctx), v3, v2, v1);
    return 0;
}

int Native_400c_FilterReset(void) {
    Sg_FilterReset();
    return 0;
}

void Native_400d_FadeWait(void) {
}

int Native_400d_FadeWait_Poll(void)
{
    return Sg_FadeGetCounter() == 0;
}
