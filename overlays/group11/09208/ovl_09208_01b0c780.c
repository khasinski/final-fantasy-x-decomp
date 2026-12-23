#include "common.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x20];
    float x;
    float y;
    float z;
    float w;
} VecNodeC780;

typedef struct {
    u8 pad00[0x54];
    int chrId;
    u8 pad58[0x22C];
    s16 active;
    u8 pad286[0x0A];
} TargetEntryC780;

typedef struct {
    u8 pad00[0xC0];
    TargetEntryC780 entries[8];
    u8 pad1540[0x1E0];
    int count;
} TargetListC780;

typedef struct {
    u8 pad00[0x18];
    u32 state;
    TargetListC780 *f1C;
    u8 pad20[0x0C];
    int f2C;
    int f30;
    int f34;
    u8 f38[8][0x38];
} ObjC780;

typedef struct {
    void *f00;
    ObjC780 *obj;
} MsgC780;

extern void *D_01B00848;
extern VecNodeC780 D_01B09260[];
extern u8 D_01B09560[];
extern u8 D_01B0A040[][0x150];
extern u8 D_01B0B0C0[][0x100];
extern void *D_01B1E36C;

extern void func_01B17790(void *);
extern float MsGetChrWidth(int);
extern void func_01B1BF88(void *);
extern void func_01B1B718(void *);
extern void func_01B1B6E0(void *);
extern void EgoListItm_unlink(void *);

typedef struct {
    u8 *object;
    u8 *parent;
    u8 *componentData;
    VecNodeC780 *position;
    u8 *rotation;
    VecNodeC780 *scale;
} TransformMsgC780;

void thors_hammer_hits_task(MsgC780 *a0)
{
    union {
        void *m0[6];
        struct {
            void *pad[4];
            TransformMsgC780 m1;
        } s;
        void *pad_all[12];
    } u;
    void *m2[1];
    ObjC780 *s7 = a0->obj;
    TargetListC780 *base = s7->f1C;
    u32 state = s7->state;
    /* DEBT(REG): Retail compares the state with 20 held in v1. */
    register u32 k20 __asm__("$3") = 20;

    if (state == k20) {
        goto case_20; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    if (state < 21) {
        if (state == 10) {
            goto case_10; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (state < 11) {
            if (state == 0) {
                goto case_0; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            goto end_sw; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (state == 11) {
            goto case_11; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        goto end_sw; /* DEBT(GOTO): preserve ee-gcc CFG */
    } else {
        if (state == 30) {
            goto case_30; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (state < 31) {
            if (state == 21) {
                goto case_21; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            goto end_sw; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (state == 32) {
            goto end_sw; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (state < 32) {
            goto case_31; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (state == 10000) {
            goto case_10000; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        goto end_sw; /* DEBT(GOTO): preserve ee-gcc CFG */
    }

case_0:
    s7->state = 1;
    goto end_sw; /* DEBT(GOTO): preserve ee-gcc CFG */

case_30:
    s7->f30 = 0;
    s7->state = 31;
case_31:
    if (s7->f30 >= 0x14) {
        s7->state++;
    }
    goto end_sw; /* DEBT(GOTO): preserve ee-gcc CFG */

case_10:
    s7->f30 = 0;
    s7->state = 11;
case_11:
    if (s7->f30 >= 0x5A) {
        s7->state++;
    }
    goto end_sw; /* DEBT(GOTO): preserve ee-gcc CFG */

case_20:
    s7->f34 = 7;
    s7->state = 21;
case_21: {
        int i;
        for (i = 0; i < base->count; i++) {
            TargetEntryC780 *s6 = &base->entries[i];
            if (((s7->f34 >> i) & 1) && s6->active != 0) {
                VecNodeC780 *s0 = &D_01B09260[i];
                VecNodeC780 *s1 = &D_01B09260[i + 8];
                /* DEBT(REG): Retail scales the index by 0x150 in s2, then adds the D_01B0A040 base. */
                register int off2 __asm__("$18") = i * 0x150;
                u8 *s2 = (u8 *)D_01B0A040 + off2;
                u8 *pB0C0 = D_01B0B0C0[i];
                int stride;

                u.m0[0] = s0;
                u.m0[1] = D_01B00CF0;
                func_01B17790(u.m0);

                u.m0[0] = s6;
                u.m0[1] = &s0->x;
                func_01B13BB0(u.m0);
                stride = 0x38;

                s0->y -= 1.0f;
                s0->w = 1.0f;

                u.m0[0] = s1;
                u.m0[1] = D_01B00CF0;
                func_01B17790(u.m0);

                s1->x = 1.0f;
                s1->y = 1.0f;
                s1->z = 1.0f;
                {
                    float w = MsGetChrWidth(s6->chrId) * (1.0f / 60.0f);
                    TransformMsgC780 *p = &u.s.m1;
                    /* DEBT(REG): Keep the rotation node address in $6 to match retail register allocation. */
                    register u8 *d560 __asm__("$6");
                    u.s.m1.object = s2;
                    p->componentData = D_01B00AB0;
                    u.s.m1.position = s0;
                    d560 = D_01B09560;
                    s1->w = w;
                    /* DEBT(ORDER): Keep the scale W store before the remaining transform message fields. */
                    __asm__("" : "+m"(u.s.m1.object), "+m"(u.s.m1.position) : "m"(s1->w), "r"(p));
                    u.s.m1.scale = s1;
                    p->parent = D_01B00CF0;
                    u.s.m1.rotation = d560;
                    func_01B18FB0(p);
                }

                u.m0[0] = pB0C0;
                u.m0[1] = D_01B00D30;
                u.m0[2] = s2;
                u.m0[3] = D_01B1E36C;
                u.m0[4] = D_01B1E340;
                u.m0[5] = (void *)1;
                func_01B1BF88(u.m0);

                u.m0[0] = (u8 *)s7 + i * stride + 0x38;
                u.m0[1] = D_01B00CF0;
                u.m0[2] = s2;
                u.m0[3] = D_01B00A20;
                u.m0[4] = D_01B00848;
                u.m0[5] = (void *)4;
                func_01B1B718(u.m0);

                /* DEBT(ORDER): Retail recomputes the 0x38-stride record address for the second callback. */
                __asm__("" : "+r"(stride));
                u.m0[0] = (u8 *)s7 + i * stride + 0x38;
                u.m0[1] = 0;
                func_01B1B6E0(u.m0);

                s7->f34 &= ~(1 << i);
            }
        }
        if (s7->f34 == 0) {
            s7->state++;
        }
        goto end_sw; /* DEBT(GOTO): preserve ee-gcc CFG */
    }

case_10000:
    m2[0] = a0->f00;
    EgoListItm_unlink(m2);

end_sw:
    s7->f30++;
    s7->f2C++;
}
