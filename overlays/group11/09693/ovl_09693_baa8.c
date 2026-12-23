#include "paired_effect.h"
#include "p6_messages.h"
#include "ovl_resident.h"
#include "externs.h"

extern s32 D_01B00590[];
extern void *D_01B181CC;

extern void EgoOptpos_init(void *);
extern float MsGetChrWidth(s32);
extern void func_01B127C8(void *);
extern void EgoThTgt_init(void *);
extern void EgoThCst_init(void *);

void power_wave_side_beam_start(SideEffect *effect, EgoPairActor *lead, EgoPairActor *actor, s32 side, EgoVec *anchor, EgoStdMat *parent) {
    EgoMessages6 args;
    u8 *origin = effect->origin;
    EgoStdMat *transform = &effect->transform;
    EgoIVec *rotation = &effect->rotation;
    EgoVec *scale = &effect->scale;
    u8 *ring;

    args[0] = effect;
    args[1] = (void *)power_wave_side_beam_task;
    args[2] = effect;
    EgoTask_init(args);

    args[0] = D_01B00960;
    args[1] = effect;
    EgoTaskTag_push_back(args);

    ring = D_01B00978;
    {
        struct {
            void *p0;
            void *p1;
            s32 w2;
            s32 w3;
        } *m = (void *)args;
        m->p0 = origin;
        m->p1 = ring;
        m->w2 = lead->word58;
        m->w3 = 0x11;
        EgoOptpos_init(m);
    }

    args[0] = rotation;
    args[1] = ring;
    func_01B12E90(args);

    args[0] = lead;
    args[1] = &effect->rotation.v;
    func_01B0EF58(args);

    effect->rotation.v.y += (side * 2 - 1) * 0x3000;

    args[0] = scale;
    args[1] = ring;
    func_01B11D68(args);

    effect->scale.v.x = 1.0f;
    effect->scale.v.y = 1.0f;
    effect->scale.v.z = 1.0f;
    effect->scale.v.w = MsGetChrWidth(lead->animation) * 0.1f * 0.4f;

    {
        void **p = &args[P6_SECOND];
        args[P6_SECOND] = transform;
        *(volatile void **)&p[1] = ring;
        p[2] = D_01B00750;
        args[P6_SECOND + 3] = origin;
        args[P6_SECOND + 4] = rotation;
        args[P6_SECOND + 5] = scale;
        func_01B13B48(p);
    }

    effect->transform.order = 1;
    if (side != 0) {
        struct {
            void *p[5];
            s32 mode;
        } *part = (void *)args;
        part->p[0] = effect->effect;
        part->p[1] = D_01B00998;
        part->p[2] = transform;
        part->p[3] = D_01B181CC;
        part->p[4] = D_01B181A0;
        part->mode = D_01B00590[side];
        func_01B15CA8(part);
    }

    {
        u8 *attachment = effect->attachment;
        PairOrigin *shared = &effect->shared;
        u8 *buffer = effect->buffer;
        args[0] = attachment;
        args[1] = ring;
        args[2] = anchor;
        args[3] = parent;
        func_01B127C8(args);

        args[0] = shared;
        args[1] = ring;
        args[2] = attachment;
        args[3] = 0;
        EgoThTgt_init(args);

        effect->shared.offset.y = 1.0f;
        effect->shared.offset.x = 100.0f;
        effect->shared.offset.z = 5.0f;
        KeThResHd_Init(buffer, 2, 0x40);

        {
            void **p = args;
            p[0] = &effect->emitter;
            p[1] = D_01B00998;
            p[2] = shared;
            p[3] = origin;
            p[4] = buffer;
            p[5] = &D_01B004F0[side];
            p[6] = transform;
            EgoThCst_init(p);
        }
    }

    effect->emitter.flags34 |= 0x18;
    effect->emitter.flags54 |= 1;
    effect->side = side;
    effect->lead = lead;
    effect->actor = actor;
    effect->state = 0;
}
