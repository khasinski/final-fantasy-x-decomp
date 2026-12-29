#include "shared/ego/objects.h"
#include "families/elemental_spells/elemental_spell.h"
#include "shared/battle/resident_api.h"

extern EgoSe g_scene_ses[];
extern int g_caster_id;
extern ModelLight g_bg_light;

void firaga_task(EgoTaskCall *arg) {
    ElementalSpell *ctx = arg->context;
    ctx->elapsed += 1.0f / 30.0f;
    switch (ctx->state) {
    case 0:
        if (ctx->elapsed >= 0.1f) {
            ego_se_start(&g_scene_ses[0], 0);
            ctx->state += 1;
        }
        break;
    case 1:
        if (ctx->elapsed >= 0.8f) {
            MsSetDamage(g_caster_id, -5, 0);
            ctx->state += 1;
        }
        break;
    case 2:
        if (ctx->elapsed >= 2.0f) {
            ModelLight *p = &g_bg_light;
            p->factors[3] = 1.0f;
            p->factors[2] = 1.0f;
            p->factors[1] = 1.0f;
            p->factors[0] = 1.0f;
            p->color[2] = 1.0f;
            p->color[1] = 1.0f;
            p->color[0] = 1.0f;
            ego_bg_val_start_fade_with_threshold(p, 0, 0.05f, 1.0f);
            ego_task_unlink(arg->task);
        }
        break;
    }
}
