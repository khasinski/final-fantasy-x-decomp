#include "effect.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    void *task;
    Work09464 *work;
} EffectContext;

typedef struct {
    u8 pad00[0x20];
    u32 w20;
    u32 w24;
    u32 w28;
} Data880_09464_1f00;

extern void *D_01B00410;
extern u8 D_01B00540[];
extern Data880_09464_1f00 D_01B00880;
extern u_long128 D_01B00A80;
extern u8 D_01B00E50[];

extern void func_01B0C4E8(void *);

void ovl_09464_1f00(EffectContext *ctx)
{
    u32 pad00[12];
    union {
        void *m30[6];
        struct {
            void *p[5];
            s32 mode;
        } m30_mode;
        struct {
            u32 pad[4];
            void *m40[6];
        } s40;
    } u;
    void *m60;
    void *m64;
    Work09464 *w = ctx->work;

    EffectMotion *motion = &w->motion;

    w->elapsed += (1.0f / 30.0f);
    if (w->elapsed >= 3.0f) {
        w->phase = 2;
    }

    switch (w->phase) {
    case 0:
        if (w->motion.triggered == 0) {
            break;
        }
        /* fallthrough */
    case 1:
        {
            void **p = u.m30;
            u8 *finalPosition = w->finalPosition.node;
            /* DEBT(REG): Keep the node table live across the final model and effect calls. */
            register u8 *d7f8 __asm__("$18") = D_01B007F8;
            u8 *finalRotation;
            u8 *finalModel;

            p[0] = finalPosition;
            p[1] = d7f8;
            func_01B06E18(p);

            finalRotation = w->finalRotation;
            finalModel = w->finalModel;
            p[0] = finalRotation;
            {
                u_long128 *qa = &D_01B00A80;
                p[1] = d7f8;
                w->finalPosition.value.quad = *qa;
            }
            func_01B08E80(p);

            {
                /* DEBT(REG): Read the three angles before the model call reuses this register. */
                register Data880_09464_1f00 *d880 __asm__("$5") = &D_01B00880;
                u8 *d5d0 = D_01B005D0;
                /* DEBT(REG): Keep the scale node live while the rotation is updated. */
                register VectorNode *dc70 __asm__("$7") = &D_01B00C70;
                void **p2 = u.s40.m40;
                w->finalAngles[0] = d880->w20;
                u.s40.m40[3] = finalPosition;
                {
                    u32 t = d880->w24;
                    u.s40.m40[0] = finalModel;
                    t += 0x8000;
                    p2[2] = d5d0;
                    w->finalAngles[1] = t;
                }
                u.s40.m40[4] = finalRotation;
                p2[5] = dc70;
                p2[1] = d7f8;
                w->finalAngles[2] = d880->w28;
                func_01B0AB38(p2);
            }

            {
                /* DEBT(REG): Preserve the resource pointer while constructing the effect arguments. */
                register void *fc __asm__("$6") = D_01B0F7A4;
                u8 *finalEffect;
                /* DEBT(REG): Prepare the effect table alongside the resource pointer. */
                register u8 *f6d0 __asm__("$5");
                p[1] = D_01B00818;
                finalEffect = w->finalEffect;
                f6d0 = D_01B0F778;
                u.m30[0] = finalEffect;
                u.m30[2] = finalModel;
                u.m30[3] = fc;
                p[4] = f6d0;
                u.m30[5] = (void *)0;
                func_01B0D3C0(p);
            }

            TkSetVibrateStream(7, 1, func_002B49A0(D_01B00410, 5, 0));

            {
                /* DEBT(REG): Keep the resource handle across the velocity reversal. */
                register void *d410 __asm__("$6") = D_01B00410;
                u8 *b20 = D_01B00B20;
                u8 *d540 = D_01B00540;
                /* DEBT(REG): Load the mode before filling the descriptor arguments. */
                register s32 one __asm__("$5") = 1;
                /* DEBT(REG): Retain the descriptor for the following reset call. */
                register u8 *e50 __asm__("$17") = D_01B00E50;
                motion->velocity[0] *= -0.2f;
                motion->velocity[2] *= -0.2f;
                p[1] = d7f8;
                p[2] = b20;
                p[3] = d540;
                u.m30[4] = d410;
                u.m30_mode.mode = one;
                u.m30[0] = e50;
                func_01B0CB50(p);

                u.m30[0] = e50;
                u.m30[1] = (void *)0;
                func_01B0CB18(p);
            }

            MsSetDamage(D_01B00418, -5, 0);
            w->phase = 2;
        }
        break;
    case 2:
        if (w->motion.finished != 0) {
            w->alpha -= 0x10;
            if (w->alpha == 0) {
                m60 = w->sprite;
                func_01B0C4E8(&m60);
                m64 = ctx->task;
                func_01B0E418(&m64);
            }
        }
        break;
    }
}
