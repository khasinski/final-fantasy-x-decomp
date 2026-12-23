#include "scene.h"

#include "ovl_resident.h"
void effect_targets_init_battle(int a0_in)
{
    int a0 = a0_in;
    int zero = 0;
    int i;
    int sum;
    u8 *p;
    SceneTargets *ctx = &D_01B00620;

    ctx->mode = 0;
    i = zero;
    while (1) {
        ctx->ids[i] = 0xFF;
        ctx->byId.handles[i] = -1;
        if (++i >= 32) {
            break;
        }
    }

    i = 0;
    sum = zero;
    ctx->caster = MsGetEff2Chr(a0);
    ctx->casterObj = effect_chr_get_handle(ctx->caster);
    p = MsGetTargetList(a0, &ctx->count);
    if (ctx->count > zero) {
        /* DEBT(ORDER): EE GCC keeps one pointer per damage output. A single
         * record cursor changes the saved registers and loop schedule. */
        int *pc = &ctx->damage[zero].c;
        int *pb = &ctx->damage[0].b;
        int *pa = &ctx->damage[0].a;
        do {
            u8 id = p[i];
            int n;
            ctx->ids[i] = id;
            ctx->byId.objects[id] = effect_chr_get_handle(id);
            n = MsGetDamageInfo(a0, id, pa, pb, pc);
            pc[1] = n; /* hits follows the third damage output. */
            sum += n;
            pb += 4;
            pa += 4;
            pc += 4;
            i++;
        } while (i < ctx->count);
    }
    ctx->totalHits = sum;
    ctx->order = ctx->ids;
}
