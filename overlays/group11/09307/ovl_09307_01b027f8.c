#include "common.h"
#include "ovl_resident.h"
#include "externs.h"
#define F32(p, i) (*(float *)((u8 *)(p) + (i)))
#define S32(p, i) (*(s32 *)((u8 *)(p) + (i)))
#define VF32(p, i) (*(volatile float *)((u8 *)(p) + (i))) /* DEBT(FAKE): volatile macro steers float load/store order */
#define PTR(p, i) (*(void **)((u8 *)(p) + (i)))
typedef struct {
    u8 pad[0x18];
    u32 state;
    u8 pad1c[0x10];
    s32 ticks;
} State_09307_01b027f8;
typedef struct {
    void *self;
    State_09307_01b027f8 *work;
} Task_09307_01b027f8;
extern void *D_01B00694;
extern s32 D_01B0069C;
extern u8 D_01B010E0[];
extern u8 D_01B01130[];
extern u8 D_01B01320[];
extern u8 D_01B013D0[];
extern u8 D_01B01460[];
extern u8 D_01B014C0[];
extern u8 D_01B016D0[];
extern u8 D_01B01AC0[];
extern u8 D_01B01F10[];
extern u8 D_01B10570[];
extern void *D_01B1059C;
extern void MsSetBindToElem(s32, s32, s32);
extern void EgoSpinAng_init(void *);
extern void EgoMoveVec_rebind(void *);
extern void EgoMoveVec_init(void *);
extern void func_01B04120(void *);
extern void func_01B04EC0(void *);
extern void func_01B05128(void *);
extern void func_01B05198(void *);
extern void func_01B05278(void *);
extern void func_01B05660(void *);
extern void func_01B05768(void *);

void ego_regurgitate_spit_task(Task_09307_01b027f8 *task)
{
    union {
        void *word[10];
        struct {
            void *event;
            int num;
        } ev;
        struct {
            void *pad[4];
            void *word[6];
        } high;
    } p;
    void *m30, *m34, *m38, *m3c, *m40;
    State_09307_01b027f8 *work = task->work;
    switch (work->state) {
    case 0:
        work->ticks = 0;
        work->state = 1;
        break;
    case 1:
        if (work->ticks >= 30)
            work->state = 10;
        break;
    case 10:
        if (work->ticks >= 45) {
            {
                u8 *obj1520 = D_01B01520;
                u8 *first = D_01B01320;
                u8 *obj0A78 = D_01B00A78;
                u8 *obj16D0 = D_01B016D0;
                register u8 *obj1460 __asm__("$16") = D_01B01460; /* DEBT(REG): pin to match ee-gcc register allocation */
                u8 *obj1130 = D_01B01130;
                u8 *obj1000 = D_01B01000;
                p.word[2] = first;
                p.word[0] = obj1520;
                p.word[1] = obj0A78;
                EgoMoveVec_init(p.word);
                p.word[0] = obj1000;
                p.word[1] = (void *)0xF;
                p.word[2] = (obj1520 + 0x30);
                func_01B05278(p.word);
                p.word[0] = obj1460;
                F32(obj1520, 0x4C) = 0.02f;
                p.word[1] = obj0A78;
                func_01B08360(p.word);
                {
                    void **args = p.high.word;
                    p.word[4] = obj16D0;
                    VF32(obj1460, 0x28) = 0.001f;
                    F32(obj1460, 0x2C) = 1.0f;
                    args[1] = obj0A78;
                    args[2] = D_01B00850;
                    p.word[7] = obj1520;
                    p.word[8] = obj1130;
                    p.word[9] = obj1460;
                    F32(obj1460, 0x24) = 0.001f;
                    *(volatile float *)(obj1460 + 0x20) = 0.001f;
                    func_01B0B200(args);
                }
                {
                    void *chr = D_01B00694;
                    obj16D0[0x14c] = 1;
                    MsSetBindToElem(S32(chr, 0x54), -1, 0xF);
                }
                p.word[1] = obj16D0;
                p.word[0] = D_01B00694;
                func_01B04EC0(p.word);
            }
            work->state++;
            work->ticks = 0;
        }
        break;
    case 11: {
        u8 *obj = D_01B01460;
        F32(obj, 0x2c) -= 1.0f / 15.0f;
        if (work->ticks >= 15)
            work->state = 20;
    } break;
    case 20: {
        int randomStep;
        {
            register u8 *obj1520 __asm__("$16") = D_01B01520; /* DEBT(REG): pin to match ee-gcc register allocation */

            u8 *source = D_01B012D0;
            u8 *obj1360 = D_01B01360;
            u8 *obj16D0 = D_01B016D0;
            u8 *obj10E0 = D_01B010E0;
            u8 *obj1130 = D_01B01130;
            {
                u8 *arg;
                arg = obj1520 + 0x30;
                sceVu0CopyVector(arg, source + 0x20);
            }
            p.word[1] = obj1360;
            p.word[0] = obj1520;
            EgoMoveVec_rebind(p.word);
            {
                float zero = 0.0f;
                u8 *data = D_01B00A78;
                register float scale __asm__("$f1") = 0.95f; /* DEBT(REG): pin to match ee-gcc register allocation */
                float fade = 0.4f;
                F32(obj1520, 0x4C) = zero;
                F32(obj1520, 0x48) = fade;
                p.word[1] = data;
                F32(p.word, 8) = scale;
                F32(obj1520, 0x50) = zero;
                p.word[0] = obj10E0;
            }
            EgoSpinAng_init(p.word);
            {
                s32 z = *(volatile s32 *)(obj1130 + 0x28); /* DEBT(FAKE): volatile read steers load order */
                s32 x = *(volatile s32 *)(obj1130 + 0x20); /* DEBT(FAKE): volatile read steers load order */
                s32 y = *(volatile s32 *)(obj1130 + 0x24); /* DEBT(FAKE): volatile read steers load order */
                S32(obj10E0, 0x30) = x;
                S32(obj10E0, 0x34) = y;
                S32(obj10E0, 0x38) = z;
            }
            S32(obj10E0, 0x3C) = (s32)((1 - (MsRnd() & 2)) * 0x40000);
            S32(obj10E0, 0x40) = (s32) - ((1 - (MsRnd() & 2)) * 0x20000);
            randomStep = (1 - (MsRnd() & 2)) * 0x10000;
            {
                void *event = D_01B00694;
                int num = 16;
                PTR(obj16D0, 0x148) = obj10E0;
                S32(obj10E0, 0x44) = randomStep;
                p.ev.event = event;
                p.ev.num = num;
            }
            func_01B05198(&p.ev);
        }
        work->state++;
        work->ticks = 0;
        break;
    }
    case 21: {
        u8 *obj = D_01B01460;
        F32(obj, 0x2c) += 0.1f;
        if (F32(obj, 0x2c) >= 1.0f)
            F32(obj, 0x2c) = 1.0f;
        if (work->ticks >= 10) {
            work->ticks = 0;
            work->state = 22;
        }
    } break;
    case 22:
        if (work->ticks >= 25) {
            work->ticks = 0;
            work->state = 30;
        }
        break;
    case 30: {
        u8 *obj14C0 = D_01B014C0;
        u8 *obj0AC0 = D_01B00AC0;
        u8 *obj1520 = D_01B01520;
        p.word[1] = D_01B00A78;
        p.word[0] = obj14C0;
        func_01B08360(p.word);
        p.word[0] = obj0AC0;
        p.word[1] = (obj14C0 + 0x20);
        p.word[2] = D_01B007C0;
        effect_calc_target_group_center(p.word);
        sceVu0CopyVector((obj1520 + 0x30), (obj1520 + 0x20));
        p.word[1] = obj14C0;
        p.word[0] = obj1520;
        EgoMoveVec_rebind(p.word);

        *(volatile float *)(obj1520 + 0x48) = 0.4f;
        *(volatile float *)(obj1520 + 0x4c) = -0.001f;
        *(volatile int *)(obj1520 + 0x50) = 0;
        work->state = 50;
        work->ticks = 0;
    } break;
    case 50:
        if (work->ticks >= 6) {
            {
                u8 *obj14C0;
                u8 *obj0A78;
                u8 *obj14F0;
                u8 *obj1F10;
                u8 *obj1AC0;
                obj14C0 = D_01B014C0;
                obj0A78 = D_01B00A78;
                obj14F0 = obj14C0 + 0x30;
                obj1F10 = D_01B01F10;
                obj1AC0 = D_01B01AC0;

                p.word[0] = obj14F0;
                p.word[1] = obj0A78;
                func_01B08360(p.word);
                F32(obj14F0, 0x2C) = 0.28f;
                p.word[1] = obj0A78;
                p.word[2] = D_01B00850;
                p.word[3] = obj14C0;
                p.word[4] = D_01B00820;
                p.word[5] = obj14F0;
                F32(obj14F0, 0x20) = 1.0f;
                F32(obj14F0, 0x24) = 1.0f;
                F32(obj14F0, 0x28) = 1.0f;
                p.word[0] = obj1AC0;
                func_01B0B200(p.word);
                p.word[0] = obj1F10;
                p.word[1] = D_01B00A98;
                p.word[2] = obj1AC0;
                p.word[3] = D_01B1059C;
                p.word[4] = D_01B10570;
                p.word[5] = (void *)2;
                func_01B0E1D8(p.word);
                m30 = D_01B00694;
                func_01B05128(&m30);
            }
            work->state++;
            work->ticks = 0;
        }
        break;
    case 51:
        if (work->ticks >= 5) {
            u32 next;
            MsSetDamage(D_01B0069C, -5, 0);
            next = work->state + 1;
            work->ticks = 0;
            work->state = next;
        }
        break;
    case 52: {
        u8 *obj = D_01B013D0;
        F32(obj, 0x2c) *= 0.5f;
        if (work->ticks >= 30)
            work->state = 10000;
    } break;
    case 10000:
        m34 = D_01B00694;
        func_01B05768(&m34);
        m38 = D_01B00694;
        func_01B05660(&m38);
        m3c = D_01B00AC0;
        func_01B04120(&m3c);
        m40 = task->self;
        EgoListItm_unlink(&m40);

        break;
    }
    work->ticks++;
}
