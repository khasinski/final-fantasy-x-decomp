#include "p6_pair.h"
#include "p6_messages.h"
#include "ovl_resident.h"
#include "externs.h"

extern P6PairModes D_01B004E0[];
extern void *D_01B181CC;

extern void func_001CE2F0(s32, s32);

void func_01B0B0C8(P6PairTask9693 *s0) {
    P6Messages6 args;
    void *m30[1];
    P6Pair9693 *s4 = s0->work;

    for (;;) {
        switch (s4->common.state) {
        case 0: {
            P6PairActor *chr = s4->common.actor;
            func_001CE050(chr->animation, 178);
            s4->common.state += 1;
            break;
        }
        case 1: {
            P6PairActor *chr = s4->common.actor;
            if (func_001CE1A8(chr->animation) != 0) {
                P6Node30 *s2 = &s4->common.origin;
                P6Node30 *s1 = &s4->common.scale;
                P6Obj150 *s3 = &s4->first;
                chr = s4->common.actor;
                func_001CE050(chr->animation, 179);

                args[0] = s2;
                args[1] = D_01B00978;
                func_01B11D68(args);

                s4->common.origin.v.w = 1.0f;
                s4->common.origin.v.y = 25.0f;
                s4->common.origin.v.z = -4.0f;
                s4->common.origin.v.x = ((float)s4->common.side * 2.0f + -1.0f) * -12.0f;

                args[0] = s1;
                args[1] = D_01B00978;
                func_01B11D68(args);

                s4->common.scale.v.x = 1.0f;
                s4->common.scale.v.y = 1.0f;
                s4->common.scale.v.z = 1.0f;
                *(float *)&s4->common.scale.v.w = 130.0f;

                {
                    void **p = &args[P6_SECOND];
                    *(volatile void **)&p[1] = D_01B00978;
                    args[P6_SECOND + 2] = s4->parent;
                    args[P6_SECOND + 3] = s2;
                    *(volatile void **)&p[4] = D_01B00720;
                    args[P6_SECOND + 5] = s1;
                    args[P6_SECOND] = s3;
                    func_01B13B48(p);
                }

                {
                    void **p = args;
                    p[0] = s4->firstEffect;
                    p[1] = D_01B00998;
                    p[2] = s3;
                    p[3] = D_01B181CC;
                    p[4] = D_01B181A0;
                    p[5] = (void *)D_01B004E0[s4->common.side].first;
                    func_01B15CA8(p);
                }

                s4->common.timer = 40;
                s4->common.state += 1;
            }
            break;
        }
        case 2:
            if (s4->common.timer <= 0) {
                s4->common.state = 10;
                continue;
            }
            break;
        case 10: {
            P6Node30 *s1 = &s4->common.secondScale;
            P6Obj150 *s2 = &s4->second;
            args[0] = s1;
            args[1] = D_01B00978;
            func_01B11D68(args);

            s4->common.secondScale.v.x = 1.0f;
            s4->common.secondScale.v.y = 1.0f;
            s4->common.secondScale.v.z = 1.0f;
            *(float *)&s4->common.secondScale.v.w = 600.0f;

            {
                void **p = args;
                p[1] = D_01B00978;
                p[2] = s4->parent;
                p[3] = s4->common.secondOrigin;
                p[4] = D_01B00720;
                p[5] = s1;
                p[0] = s2;
                func_01B13B48(p);
            }

            {
                void **p = args;
                p[0] = s4->secondEffect;
                p[1] = D_01B00998;
                p[2] = s2;
                p[3] = D_01B181CC;
                p[4] = D_01B181A0;
                p[5] = (void *)D_01B004E0[s4->common.side].second;
                func_01B15CA8(p);
            }

            s4->common.timer = 110;
            s4->common.state += 1;
            break;
        }
        case 11:
            if (s4->common.timer <= 0) {
                s4->common.state = 20;
                continue;
            }
            break;
        case 20: {
            P6PairActor *chr = s4->common.actor;
            func_001CE050(chr->animation, 180);
            s4->common.side = 0;
            s4->common.state += 1;
            break;
        }
        case 21: {
            P6PairActor *chr = s4->common.actor;
            if (func_001CE1A8(chr->animation) != 0) {
                chr = s4->common.actor;
                func_001CE2F0(chr->animation, 0);
                m30[0] = s0->task;
                func_01B16D00(m30);
                s4->common.state = 20000;
            }
            break;
        }
        }
        s4->common.timer -= 1;
        break;
    }
}
