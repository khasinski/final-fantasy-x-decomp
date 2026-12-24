#include "ego_objects.h"
#include "ovl_9141_types.h"

extern int fn_sys_1c5e90(int, int, int);
extern EgoSe g_scene_ses[];
extern int g_caster_id;
extern ModelLight g_bg_light;

void firaga_task(EgoTaskCall *arg) {
    ElementalSpell *ctx = arg->context;
    union {
        ResourceCountdown sound;
        LightFadeWithThreshold light;
    } message;
    EgoTask *task;
    ctx->elapsed += 1.0f / 30.0f;
    switch (ctx->state) {
    case 0:
        if (ctx->elapsed >= 0.1f) {
            message.sound.object = g_scene_ses;
            message.sound.frames = 0;
            EgoSe_start_thunk(&message.sound);
            ctx->state += 1;
        }
        break;
    case 1:
        if (ctx->elapsed >= 0.8f) {
            fn_sys_1c5e90(g_caster_id, -5, 0);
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
            message.light.fade.object = p;
            message.light.fade.mode = 0;
            message.light.fade.rate = 0.05f;
            message.light.endThreshold = 1.0f;
            EgoBgVal_start_fade_with_threshold(&message.light);
            task = arg->task;
            EgoListItm_unlink(&task);
        }
        break;
    }
}
