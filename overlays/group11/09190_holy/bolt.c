#include "shared/battle/resident_api.h"
#include "shared/ego/task_and_control_init.h"
#include "bolt_resources.h"
#include "scene.h"

typedef struct {
    void *obj;
    EgoNode *parent;
} EgoNodeInit;

/* Message of the init functions: the object, its parent in the scene, then what the object takes. */
typedef struct {
    void *object;
    void *parent;
    void *arg[5];
} InitMessage;

extern u8 g_bolt_path_params[];
extern ParticlePathTiming g_bolt_hit_path_params;
extern int g_bolt_hit_count;
extern int g_damage_motion_kinds[4];

extern void EgoThTgt_init_with_aux(void *);
extern void EgoThCst_get_flag_2000(HolyPathQuery *);
extern void KeVu0CopyVecXYZ(void *, void *);
extern void MsEffectEndMotion(int, int);

void holy_bolt_task(EgoTaskCall *call)
{
    union {
        void *args[4];
        HolyPathQuery query;
    } msg;
    InitMessage init;
    EgoTask *link;
    HolyBolt *bolt = call->context;
    unsigned int state = bolt->state;

    switch (state) {
    case 0:
        {
            u8 *pool = bolt->pool;
            u8 *pathParams = g_bolt_path_params;
            EgoOfsVec *origin = &g_bolt_origin_pos;

            KeThResHd_Init(pool, 1, 64);

            {
                EgoIVec *rotation = &bolt->rotation;
                EgoNode *sceneRoot = &g_scene_root;
                PairOrigin *target = &bolt->target;
                ParticleNode *emitter = &bolt->emitter;
                InitMessage *message;

                msg.args[0] = rotation;
                msg.args[1] = sceneRoot;
                EgoIVec_init(msg.args);

                rotation->v.x = (u16)MsRnd();
                rotation->v.y = (u16)MsRnd();
                rotation->v.z = (u16)MsRnd();

                msg.args[0] = target;
                msg.args[1] = sceneRoot;
                msg.args[2] = &g_target_pos;
                msg.args[3] = 0;
                EgoThTgt_init_with_aux(msg.args);

                target->offset.y = 0;
                target->offset.z = 0;
                target->offset.x = 50.0f;

                message = &init;
                ((EgoNodeInit *)message)->parent = sceneRoot;
                init.arg[0] = target;
                init.arg[1] = origin;
                init.arg[2] = pool;
                init.arg[3] = pathParams;
                init.arg[4] = rotation;
                init.object = emitter;
                EgoThCst_init(message);

                emitter->pathState.flag |= 0x2C;
                emitter->flags |= EGO_TH_START_PATH;
                bolt->frame = 0;
                bolt->state++;
            }
        }
        break;
    case 1:
        {
            ParticleNode *emitter;
            msg.query.emitter = &bolt->emitter;
            emitter = msg.query.emitter;
            EgoThCst_get_flag_2000(&msg.query);
            if (msg.query.result != 0) {
                ParticlePath *path = msg.query.emitter->pathState.path;
                EgoVec *hitPosition = &bolt->hitPosition;
                EgoNode *sceneRoot = &g_scene_root;
                InitMessage *message = &init;

                emitter->timing = &g_bolt_hit_path_params;

                init.object = hitPosition;
                ((EgoNodeInit *)message)->parent = sceneRoot;
                EgoVec_init(message);

                {
                    EgoVec *scale = &bolt->scale;
                    EgoStdMat *transform = &bolt->transform;
                    EgoNdPart *particle = &bolt->particle;

                    KeVu0CopyVecXYZ(&bolt->hitPosition.v, path->samples[path->lastIndex]);
                    hitPosition->v.x += 25.0f - (frnd() - 0.99f) * 50.0f;
                    {
                        float random = frnd();
                        hitPosition->v.w = 1.0f;
                        init.object = scale;
                        ((EgoNodeInit *)message)->parent = sceneRoot;
                        hitPosition->v.z += 25.0f - (random - 0.99f) * 50.0f;
                        EgoVec_init(message);
                    }

                    scale->v.x = 1.0f;
                    scale->v.y = 1.0f;
                    scale->v.z = 1.0f;
                    {
                        float random = frnd();
                        init.object = transform;
                        message->parent = sceneRoot;
                        message->arg[0] = &g_root_mat;
                        init.arg[1] = hitPosition;
                        message->arg[2] = &g_root_rot;
                        init.arg[3] = scale;
                        scale->v.w = (random - 0.99f) * 0.2f + 1.0f;
                        EgoStdMat_init(message);
                    }

                    transform->order = 1;

                    {
                        EgoPartArg *partInit = (EgoPartArg *)message;
                        init.object = particle;
                        partInit->parent = &g_effect_root;
                        init.arg[0] = transform;
                        init.arg[1] = g_particle_cfg;
                        partInit->heap = &g_particle_heap_mgr;
                        partInit->idx = 2;
                        EgoNdPart_init(partInit);
                    }

                    if (++g_bolt_hit_count >= 8) {
                        MsEffectEndMotion(g_target_ids, 0);
                        MsSetDamage(g_effect_id, g_target_ids, 0);
                    } else {
                        MsDamageSetMotion(g_target_ids, g_damage_motion_kinds[MsRnd() & 3], 1);
                    }
                    bolt->state = 10000;
                }
            }
        }
        break;
    case 10000:
        link = call->task;
        EgoListItm_unlink(&link);
        break;
    }

    bolt->frame++;
}
