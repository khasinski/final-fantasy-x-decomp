#include "shared/target/target_list_scene.h"

#include "shared/battle/resident_api.h"
void effect_targets_init_battle(int a0_in)
{
    int a0 = a0_in;
    int zero = 0;
    int i;
    int sum;
    u8 *p;
    SceneTargets *ctx = &g_targets;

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
        do {
            TargetDamage *damage = &ctx->damage[i];
            u8 id = p[i];
            int n;

            ctx->ids[i] = id;
            ctx->byId.objects[id] = effect_chr_get_handle(id);
            n = MsGetDamageInfo(a0, id, &damage->a, &damage->b, &damage->c);
            damage->hits = n;
            sum += n;
            i++;
        } while (i < ctx->count);
    }
    ctx->totalHits = sum;
    ctx->order = ctx->ids;
}
