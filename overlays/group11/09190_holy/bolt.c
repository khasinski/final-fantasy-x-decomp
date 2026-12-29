#include "shared/battle/resident_api.h"
#include "shared/ego/task_and_control_init.h"
#include "bolt_resources.h"
#include "scene.h"

typedef struct {
    void *obj;
    EgoNode *parent;
} EgoNodeInit;

typedef struct {
    void *p00;
    void *p04;
    void *p08;
    void *p0C;
    void *p10;
    void *p14;
    void *p18;
} OvlArgs28;

extern u8 g_bolt_path_params[];
extern ParticlePathTiming g_bolt_hit_path_params;
extern int g_bolt_hit_count;
extern int g_damage_motion_kinds[4];

extern void EgoThTgt_init_with_aux(void *);
extern void EgoThCst_get_flag_2000(HolyPathQuery *);
extern void KeVu0CopyVecXYZ(void *, void *);
extern void MsEffectEndMotion(int, int);

void holy_bolt_task(EgoTaskCall *task)
{
    union {
        void *args[4];
        HolyPathQuery query;
    } msg;
    OvlArgs28 args;
    EgoTask *link;
    HolyBolt *st = task->context;
    unsigned int state = st->state;

    switch (state) {
    case 0:
        {
            u8 *pool = st->pool;
            u8 *p600 = g_bolt_path_params;
            EgoOfsVec *origin = &g_bolt_origin_pos;

            KeThResHd_Init(pool, 1, 64);

            {
                EgoIVec *rotation = &st->rotation;
                EgoNode *pa98 = &g_scene_root;
                PairOrigin *target = &st->target;
                ParticleNode *emitter = &st->emitter;
                OvlArgs28 *a;

                msg.args[0] = rotation;
                msg.args[1] = pa98;
                EgoIVec_init(msg.args);

                rotation->v.x = (u16)MsRnd();
                rotation->v.y = (u16)MsRnd();
                rotation->v.z = (u16)MsRnd();

                msg.args[0] = target;
                msg.args[1] = pa98;
                msg.args[2] = &g_target_pos;
                msg.args[3] = 0;
                EgoThTgt_init_with_aux(msg.args);

                target->offset.y = 0;
                target->offset.z = 0;
                target->offset.x = 50.0f;

                a = &args;
                ((EgoNodeInit *)a)->parent = pa98;
                args.p08 = target;
                args.p0C = origin;
                args.p10 = pool;
                args.p14 = p600;
                args.p18 = rotation;
                args.p00 = emitter;
                EgoThCst_init(a);

                emitter->pathState.flag |= 0x2C;
                emitter->flags |= EGO_TH_START_PATH;
                st->frame = 0;
                st->state++;
            }
        }
        break;
    case 1:
        {
            ParticleNode *emitter;
            msg.query.emitter = &st->emitter;
            emitter = msg.query.emitter;
            EgoThCst_get_flag_2000(&msg.query);
            if (msg.query.result != 0) {
                ParticlePath *path = msg.query.emitter->pathState.path;
                EgoVec *hitPosition = &st->hitPosition;
                EgoNode *pa98 = &g_scene_root;
                OvlArgs28 *a = &args;

                emitter->timing = &g_bolt_hit_path_params;

                args.p00 = hitPosition;
                ((EgoNodeInit *)a)->parent = pa98;
                EgoVec_init(a);

                {
                    EgoVec *scale = &st->scale;
                    EgoStdMat *transform = &st->transform;
                    EgoNdPart *particle = &st->particle;

                    KeVu0CopyVecXYZ(&st->hitPosition.v, path->samples[path->lastIndex]);
                    hitPosition->v.x += 25.0f - (frnd() - 0.99f) * 50.0f;
                    {
                        float r = frnd();
                        hitPosition->v.w = 1.0f;
                        args.p00 = scale;
                        ((EgoNodeInit *)a)->parent = pa98;
                        hitPosition->v.z += 25.0f - (r - 0.99f) * 50.0f;
                        EgoVec_init(a);
                    }

                    scale->v.x = 1.0f;
                    scale->v.y = 1.0f;
                    scale->v.z = 1.0f;
                    {
                        float r = frnd();
                        args.p00 = transform;
                        a->p04 = pa98;
                        a->p08 = &g_root_mat;
                        args.p0C = hitPosition;
                        a->p10 = &g_root_rot;
                        args.p14 = scale;
                        scale->v.w = (r - 0.99f) * 0.2f + 1.0f;
                        EgoStdMat_init(a);
                    }

                    transform->order = 1;

                    {
                        EgoPartArg *pa = (EgoPartArg *)a;
                        args.p00 = particle;
                        pa->parent = &g_effect_root;
                        args.p08 = transform;
                        args.p0C = g_particle_cfg;
                        pa->heap = &g_particle_heap_mgr;
                        pa->idx = 2;
                        EgoNdPart_init(pa);
                    }

                    if (++g_bolt_hit_count >= 8) {
                        MsEffectEndMotion(g_target_ids, 0);
                        MsSetDamage(g_effect_id, g_target_ids, 0);
                    } else {
                        MsDamageSetMotion(g_target_ids, g_damage_motion_kinds[MsRnd() & 3], 1);
                    }
                    st->state = 10000;
                }
            }
        }
        break;
    case 10000:
        link = task->task;
        EgoListItm_unlink(&link);
        break;
    }

    st->frame++;
}
