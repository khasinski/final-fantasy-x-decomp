#include "p6_pair.h"
#include "p6_messages.h"
#include "ovl_resident.h"
#include "externs.h"

extern EgoPairModes D_01B004E0[];

extern void EgoListItm_unlink(void *);

void power_wave_caster_motion_task(EgoPairTask9622 *s0) {
    EgoMessages6 args;
    void *m30[1];
    EgoPair9622 *s4 = s0->work;

loop:
    switch (s4->common.state) {
    case 0: {
        EgoPairActor *chr = s4->common.actor;
        MsEffectSetMotion(chr->animation, 178);
        s4->common.state += 1;
        break;
    }
    case 1: {
        EgoPairActor *chr = s4->common.actor;
        if (MsEffectCheckMotion(chr->animation) != 0) {
            EgoVec *s2 = &s4->common.origin;
            EgoVec *s1 = &s4->common.scale;
            EgoStdMat *s3 = &s4->first;
            chr = s4->common.actor;
            MsEffectSetMotion(chr->animation, 179);

            args[0] = s2;
            args[1] = D_01B00978;
            func_01B11D30(args);

            args[0] = s4->common.actor;
            args[1] = &s4->common.origin.v;
            func_01B0EBD8(args);

            s4->common.origin.v.x -= ((float)s4->common.side * 2.0f + -1.0f) * 12.0f;
            s4->common.origin.v.y += 25.0f;
            s4->common.origin.v.z -= 4.0f;
            s4->common.origin.v.w = 1.0f;

            args[0] = s1;
            args[1] = D_01B00978;
            func_01B11D30(args);

            {
                void **p = &args[P6_SECOND];
                *(volatile void **)&args[P6_SECOND] = s3;
                s4->common.scale.v.x = 1.0f;
                s4->common.scale.v.y = 1.0f;
                s4->common.scale.v.z = 1.0f;
                s4->common.scale.v.w = 0.13f;
                *(volatile void **)&p[1] = D_01B00978;
                *(volatile void **)&p[2] = D_01B00750;
                args[P6_SECOND + 3] = s2;
                *(volatile void **)&p[4] = D_01B00720;
                args[P6_SECOND + 5] = s1;
                func_01B13550(p);
            }

            {
                struct {
                    void *p[5];
                    s32 mode;
                } *part = (void *)args;
                part->p[0] = s4->firstEffect;
                part->p[1] = D_01B00998;
                part->p[2] = s3;
                part->p[3] = D_01B18A6C;
                part->p[4] = D_01B18A40;
                part->mode = D_01B004E0[s4->common.side].first;
                func_01B16528(part);
            }

            s4->common.timer = 40;
            s4->common.state += 1;
        }
        break;
    }
    case 2:
        if (s4->common.timer <= 0) {
            s4->common.state = 10;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 10: {
        EgoVec *s1 = &s4->common.secondScale;
        EgoStdMat *s2 = &s4->second;
        args[0] = s1;
        args[1] = D_01B00978;
        func_01B11D30(args);

        s4->common.secondScale.v.x = 1.0f;
        s4->common.secondScale.v.y = 1.0f;
        s4->common.secondScale.v.z = 1.0f;
        s4->common.secondScale.v.w = 0.6f;

        {
            void **p = args;
            p[1] = D_01B00978;
            p[2] = D_01B00750;
            p[3] = s4->common.secondOrigin;
            p[4] = D_01B00720;
            p[5] = s1;
            p[0] = s2;
            func_01B13550(p);
        }

        {
            struct {
                void *p[5];
                s32 mode;
            } *part = (void *)args;
            part->p[0] = s4->secondEffect;
            part->p[1] = D_01B00998;
            part->p[2] = s2;
            part->p[3] = D_01B18A6C;
            part->p[4] = D_01B18A40;
            part->mode = D_01B004E0[s4->common.side].second;
            func_01B16528(part);
        }

        s4->common.timer = 110;
        s4->common.state += 1;
        break;
    }
    case 11:
        if (s4->common.timer <= 0) {
            s4->common.state = 20;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 20: {
        EgoPairActor *chr = s4->common.actor;
        MsEffectSetMotion(chr->animation, 180);
        s4->common.side = 0;
        s4->common.state += 1;
        break;
    }
    case 21: {
        EgoPairActor *chr = s4->common.actor;
        if (MsEffectCheckMotion(chr->animation) != 0) {
            chr = s4->common.actor;
            MsEffectEndMotion(chr->animation, 0);
            m30[0] = s0->task;
            EgoListItm_unlink(m30);
            s4->common.state = 20000;
        }
        break;
    }
    }
    s4->common.timer -= 1;
}
