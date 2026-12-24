#include "ovl_resident.h"
#include "externs.h"

void fira_multi_task(EgoTaskCall *task)
{
    union {
        struct { EgoVec *object; EgoNode *parent; } vector;
        struct { EgoChr *character; EgoFloat4 *out; int ground; } query;
        struct { u8 pad00[0x10]; EgoStdMatInit init; } transform;
        EgoPartArg particle;
        LightFadeWithThreshold light;
    } message;
    EgoTask *end;
    ModelLight *light = &g_bg_light;
    FiraScene *scene = task->context;
    float t;

    t = scene->elapsed + (1.0f / 30.0f);
    scene->elapsed = t;
    switch (scene->state) {
    case 0:
        if (t >= 0.25f) {
            message.vector.object = &scene->positions[1];
            message.vector.parent = &g_scene_root;
            EgoVec_init(&message.vector);

            message.query.character = &g_target_ego_chr;
            message.query.out = &scene->positions[1].v;
            message.query.ground = 1;
            EgoChr_get_optpos17_grounded_thunk(&message.query);

            {
                float y = scene->positions[1].v.y - 0.2f;
                message.vector.object = &scene->scales[1];
                message.vector.parent = &g_scene_root;
                scene->positions[1].v.y = y;
                EgoVec_init(&message.vector);
            }

            {
                float one = 1.0f;
                EgoStdMat *parent = &g_root_mat;
                register EgoIVec *rotation __asm__("$5") = &g_target_ang; /* DEBT(REG): pin to match ee-gcc register allocation */
                message.transform.init.obj = &scene->transforms[1];
                {
                    EgoStdMatInit *init = &message.transform.init;
                    scene->scales[1].v.w = one;
                    init->ringParent = &g_scene_root;
                    init->parent = parent;
                    message.transform.init.n0 = &scene->positions[1];
                    init->n1 = rotation;
                    message.transform.init.n2 = &scene->scales[1];
                    scene->scales[1].v.y = one;
                    scene->scales[1].v.z = one;
                    scene->scales[1].v.x = one;
                    EgoStdMat_init(init);
                }
            }

            {
                EgoPartArg *particle = &message.particle;
                particle->obj = &scene->particles[1];
                particle->parent = &g_effect_root;
                particle->transform = &scene->transforms[1];
                particle->res = g_particle_cfg;
                particle->heap = &g_particle_heap_mgr;
                particle->idx = 0;
                EgoNdPart_init(particle);
            }

            MsSetDamage(g_caster_id, -5, 0);
            scene->state++;
        }
        break;
    case 1:
        if (t >= 1.0f) {
            light->factors[3] = 1.0f;
            light->factors[2] = 1.0f;
            light->factors[1] = 1.0f;
            light->factors[0] = 1.0f;
            light->color[2] = 1.0f;
            light->color[1] = 1.0f;
            light->color[0] = 1.0f;

            message.light.fade.object = light;
            message.light.fade.mode = 0;
            message.light.fade.rate = 0.05f;
            message.light.endThreshold = 1.0f;
            EgoBgVal_start_fade_with_threshold(&message.light);

            end = task->task;
            EgoListItm_unlink(&end);
        }
        break;
    }
}
