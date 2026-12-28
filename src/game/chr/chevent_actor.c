/* tu_092 0x152308-0x152420: low; unk_152308 (config/tu_map.tsv) */
/* Script functions 504a to 504d of the Atel scripts. The first three take an actor number from the script stack and
 * test, reset or change the speed of the motion of that actor's character. The last one sets the thickness of all
 * active characters. */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/cd_hdd_install.h"
#include "ffx/chr_event_assert.h"

int Native_504a_ChrMotionActiveOf(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *c = AtelGetCharHandle(AtelGetBasicWork(AtelPopStackInteger(a, ctx)));

    CHR_EVENT_ASSERT(c, 911);
    if (c == 0) {
        return 0;
    }
    return c->vm.waitMotion != 0;
}

int Native_504b_ChrResetMotionOf(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *c = AtelGetCharHandle(AtelGetBasicWork(AtelPopStackInteger(a, ctx)));

    CHR_EVENT_ASSERT(c, 922);
    if (c == 0) {
        return 0;
    }
    Ch_ResetMotion(c);
    return 0;
}

int Native_504c_ChrMotionSpeedOf(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int r1;
    int r2;
    Actor *r3;
    Chr *r4;

    r1 = AtelPopStackInteger(a, ctx);
    r2 = AtelPopStackInteger(a, ctx);
    r3 = AtelGetBasicWork(r2);
    r4 = AtelGetCharHandle(r3);
    CHR_EVENT_ASSERT(r4, 934);
    if (r4 == 0) {
        return 0;
    }
    Ch_SetMotionSpeed(r4, r1);
    return 0;
}

float Native_504d_ChrAllSetThickness(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Ch_AllSetThicknessEvent(AtelPopStackFloat(a, ctx));
    return 0;
}
