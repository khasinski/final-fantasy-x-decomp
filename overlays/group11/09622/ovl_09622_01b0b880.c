#include "paired_effect.h"
#include "p6_messages.h"
#include "ovl_resident.h"
#include "externs.h"

extern s32 D_01B00590[];
extern u8 D_01B006F0[];

extern void EgoThTgt_init(void *);
extern void EgoThCst_init(void *);
extern void func_01B12200(void *);
extern void func_01B14E08(void *);

void power_wave_dual_beam_start(PairedEffect *s0, EgoPairActor *a1, EgoPairActor *a2, s32 fp, EgoVec *t0) {
    EgoMessages5 args;
    EgoVec *firstScale = &s0->scale[0];
    EgoIVec *firstRotation = &s0->rotation[0];
    EgoStdMat *root = &s0->root;
    PairOrigin *firstOrigin;
    EgoStdMat *firstTransform;
    PairOrigin *secondOrigin;
    EgoIVec *secondRotation;
    EgoVec *secondScale;
    EgoStdMat *secondTransform;
    PairOrigin *sharedOrigin;
    u8 *firstBuffer;
    u8 *secondBuffer;
    u8 *s1;
    s32 s2;
    float fs1;

    args[0] = s0;
    args[1] = (void *)power_wave_dual_beam_task;
    args[2] = s0;
    EgoTask_init(args);

    firstOrigin = &s0->origin[0];
    args[0] = D_01B00960;
    args[1] = s0;
    EgoTaskTag_push_back(args);

    s1 = D_01B00978;
    firstTransform = &s0->transform[0];
    {
        void **p = &args[P6_SECOND];
        *(void **)&args[P6_SECOND] = root;
        *(void **)&p[2] = D_01B006C0;
        *(void **)&p[1] = s1;
        *(void **)&p[3] = D_01B00720;
        *(void **)&p[4] = D_01B006F0;
        func_01B14E08(p);
    }

    s0->word2F0 = a1->word58;
    s0->mode = 6;

    secondOrigin = &s0->origin[1];
    secondRotation = &s0->rotation[1];
    args[0] = firstOrigin;
    args[1] = s1;
    args[2] = root;
    func_01B12200(args);

    secondScale = &s0->scale[1];
    secondTransform = &s0->transform[1];
    sharedOrigin = &s0->shared;
    firstBuffer = s0->buffer0;
    secondBuffer = s0->buffer1;
    fs1 = (float)fp * 2.0f + -1.0f;
    s0->origin[0].offset.x = 12.0f;
    s0->origin[0].offset.y = 0.5f;
    s0->origin[0].offset.z = fs1 * 5.0f;

    args[0] = firstRotation;
    args[1] = s1;
    func_01B12898(args);

    args[0] = a1;
    args[1] = &s0->rotation[0].v;
    func_01B0EF20(args);

    s2 = fp * 2 - 1;
    s0->rotation[0].v.y += s2 * 0x4000;

    args[0] = firstScale;
    args[1] = s1;
    func_01B11D30(args);

    s0->scale[0].v.x = 1.0f;
    s0->scale[0].v.y = 1.0f;
    s0->scale[0].v.z = 1.0f;
    s0->scale[0].v.w = 0.5f;

    {
        void **p = args;
        p[0] = firstTransform;
        p[1] = s1;
        p[2] = D_01B00750;
        p[3] = firstOrigin;
        p[4] = firstRotation;
        p[5] = firstScale;
        func_01B13550(p);
    }

    s0->transform[0].order = 1;

    {
        struct {
            void *p[5];
            s32 mode;
        } *part = (void *)args;
        part->p[0] = s0->effect[0];
        part->p[1] = D_01B00998;
        part->p[2] = firstTransform;
        part->p[3] = D_01B18A6C;
        part->p[4] = D_01B18A40;
        part->mode = D_01B00590[fp];
        func_01B16528(part);
    }

    args[0] = secondOrigin;
    args[1] = s1;
    args[2] = root;
    func_01B12200(args);

    {
        float f = 1.0f - (float)fp;
        s0->origin[1].offset.x = f * -0.4f + 7.0f;
        s0->origin[1].offset.y = 1.5f - f * -0.5f;
        s0->origin[1].offset.z = fs1 * 7.5f;
    }

    args[0] = secondRotation;
    args[1] = s1;
    func_01B12898(args);

    args[0] = a1;
    args[1] = &s0->rotation[1].v;
    func_01B0EF20(args);

    s0->rotation[1].v.y += s2 * 0x6000;

    args[0] = secondScale;
    args[1] = s1;
    func_01B11D30(args);

    s0->scale[1].v.x = 1.0f;
    s0->scale[1].v.y = 1.0f;
    s0->scale[1].v.z = 1.0f;
    s0->scale[1].v.w = 0.5f;

    {
        void **p = args;
        p[0] = secondTransform;
        p[1] = s1;
        p[2] = D_01B00750;
        p[3] = secondOrigin;
        p[4] = secondRotation;
        p[5] = secondScale;
        func_01B13550(p);
    }

    s0->transform[1].order = 1;

    {
        struct {
            void *p[5];
            s32 mode;
        } *part = (void *)args;
        part->p[0] = s0->effect[1];
        part->p[1] = D_01B00998;
        part->p[2] = secondTransform;
        part->p[3] = D_01B18A6C;
        part->p[4] = D_01B18A40;
        part->mode = D_01B00590[fp];
        func_01B16528(part);
    }

    args[0] = sharedOrigin;
    args[1] = s1;
    args[2] = t0;
    args[3] = 0;
    EgoThTgt_init(args);

    s0->shared.offset.y = 1.0f;
    s0->shared.offset.x = 100.0f;
    s0->shared.offset.z = 5.0f;
    KeThResHd_Init(firstBuffer, 2, 0x40);

    {
        void **p = args;
        p[0] = &s0->emitter[0];
        p[1] = D_01B00998;
        p[2] = sharedOrigin;
        p[3] = firstOrigin;
        p[4] = firstBuffer;
        p[5] = &D_01B004F0[fp];
        p[6] = firstTransform;
        EgoThCst_init(p);
    }

    s0->emitter[0].flags34 |= 0x18;
    s0->emitter[0].flags54 |= 1;
    KeThResHd_Init(secondBuffer, 2, 0x40);

    {
        void **p = args;
        /* DEBT(FAKE): Cancelling XORs keep the second palette lookup separate in EE GCC. */
        s32 idx = fp ^ (sptr)s0;
        idx ^= (sptr)s0;
        p[0] = &s0->emitter[1];
        p[1] = D_01B00998;
        p[2] = sharedOrigin;
        p[3] = secondOrigin;
        p[4] = secondBuffer;
        p[5] = &D_01B004F0[idx];
        p[6] = secondTransform;
        EgoThCst_init(p);
    }

    s0->emitter[1].flags34 |= 0x18;
    s0->emitter[1].flags54 |= 1;
    s0->side = fp;
    s0->lead = a1;
    s0->actor = a2;
    s0->state = 0;
}
