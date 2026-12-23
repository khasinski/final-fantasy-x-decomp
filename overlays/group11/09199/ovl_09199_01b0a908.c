#include "common.h"
#include "ffx/oef2.h"
#include "transform_node_init.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;
    u8 *f1C;
    u8 pad20[0x0C];
    int f2C;
    int f30;
    int f34;
    u8 f38[8][0x38];
} ObjA908;

typedef struct {
    void *f00;
    ObjA908 *obj;
} MsgA908;

extern void *D_01B00848;
extern u8 D_01B07450[];
extern u8 D_01B08230[];
extern u8 D_01B092B0[];
extern u8 D_01B1C130[];

extern void EgoTgts_start_fall(void *);
extern void func_01B11998(void *);
extern float MsGetChrWidth(int);
extern void func_01B16D98(void *);
extern void func_01B19D70(void *);
extern void func_01B19500(void *);
extern void func_01B194C8(void *);

void ixion_thors_hammer_hits_task(MsgA908 *a0)
{
    union {
        void *m0[6];
        struct {
            void *a[5];
            int mode;
        } m5;
        struct {
            void *pad[4];
            ComponentTransformInit m1;
        } s;
        void *pad_all[12];
    } u;
    void *m2[1];
    ObjA908 *fp = a0->obj;
    u8 *base = fp->f1C;
    u8 *p1680 = base + 0x1680;
    u8 *p16E0 = base + 0x16E0;
    u32 state = fp->state;
    /* DEBT(REG): Retail compares state with 20 in $3. */
    register u32 k20 __asm__("$3") = 20;

    if (state == k20) {
        goto case_20; /* DEBT(GOTO): manual switch dispatch; switch likely original */
    }
    if (state < 21) {
        if (state == 10) {
            goto case_10; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (state < 11) {
            goto end_sw; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (state == 12) {
            goto case_12; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (state < 12) {
            goto case_11; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (state == 13) {
            goto case_13; /* DEBT(GOTO): preserve ee-gcc CFG */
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

case_30:
    *(u8 *)(base + 0x1724) |= 2;
    fp->f30 = 0;
    fp->state++;
case_31:
    if (fp->f30 >= 0x14) {
        fp->state++;
    }
    goto end_sw; /* DEBT(GOTO): preserve ee-gcc CFG */

case_10:
    *(u8 *)(base + 0x1724) |= 2;
    fp->f30 = 0;
    fp->state++;
case_11:
    *(float *)(p1680 + 0x24) -= 0.5f;
    if (fp->f30 >= 0x28) {
        fp->state++;
    }
    goto end_sw; /* DEBT(GOTO): preserve ee-gcc CFG */

case_12:
    *(int *)(p16E0 + 0x20) -= 0x200;
    *(int *)(p16E0 + 0x24) -= 0x200;
    *(float *)(p1680 + 0x24) -= 1.0f;
    if (fp->f30 >= 0x82) {
        fp->state++;
    }
    goto end_sw; /* DEBT(GOTO): preserve ee-gcc CFG */

case_13:
    *(int *)(p16E0 + 0x20) -= 0x200;
    *(int *)(p16E0 + 0x24) -= 0x200;
    goto end_sw; /* DEBT(GOTO): preserve ee-gcc CFG */

case_20:
    u.m0[0] = base;
    u.m0[1] = 0;
    *(float *)&u.m0[2] = 0.5f;
    EgoTgts_start_fall(u.m0);
    fp->f34 = 7;
    fp->state++;
case_21:
    {
        int i;
        for (i = 0; i < *(int *)(base + 0x1710); i++) {
            int off = i * 0x290 + 0xB0;
            u8 *s6 = base + off;
            if (((fp->f34 >> i) & 1) && *(s16 *)(s6 + 0x284) != 0) {
                u8 *s0 = D_01B07450 + i * 0x30;
                u8 *s1 = D_01B07450 + 0x180 + i * 0x30;
                register int off2 __asm__("$18") = i * 0x150; /* DEBT(REG): pin to match ee-gcc register allocation */
                u8 *s2 = off2 + D_01B08230;
                u8 *p92B0 = D_01B092B0 + (i << 8);
                int stride;
                int one;
                register u8 *s4 __asm__("$20") = D_01B00CF0; /* DEBT(REG): pin to match ee-gcc register allocation */

                u.m0[0] = s0;
                u.m0[1] = s4;
                func_01B15578(u.m0);

                u.m0[0] = s6;
                u.m0[1] = s0 + 0x20;
                func_01B11998(u.m0);
                one = 1;
                {
                    void **a0_1 = u.m0;
                    *(float *)(s0 + 0x24) -= 1.0f;
                    *(float *)(s0 + 0x2C) = 1.0f;
                    __asm__("" : "+r"(one) : "m"(*(float *)(s0 + 0x2C))); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    stride = 0x38;

                    u.m0[0] = s1;
                    u.m0[1] = s4;
                    func_01B15578(a0_1);
                }

                *(float *)(s1 + 0x20) = 1.0f;
                *(float *)(s1 + 0x24) = 1.0f;
                *(float *)(s1 + 0x28) = 1.0f;
                {
                    float w = MsGetChrWidth(*(int *)(s6 + 0x54)) * (1.0f / 60.0f);
                    ComponentTransformInit *tr = &u.s.m1;
                    /* DEBT(REG): Keep the rotation node address in $6 to match retail register allocation. */
                    register u8 *d750 __asm__("$6");
                    u.s.m1.object = (ComponentTransformNode *)s2;
                    tr->componentData = (ComponentTransformNode *)D_01B00AB0;
                    u.s.m1.position = s0;
                    d750 = D_01B07750;
                    *(float *)(s1 + 0x2C) = w;
                    /* DEBT(ORDER): Keep the scale W store before the remaining transform message fields. */
                    __asm__("" : "+m"(u.s.m1.parent), "+m"(u.s.m1.scale) : "m"(*(float *)(s1 + 0x2C)), "r"(tr));
                    u.s.m1.scale = s1;
                    tr->parent = s4;
                    u.s.m1.rotation = d750;
                    func_01B16D98(tr);
                }

                u.m0[0] = p92B0;
                u.m0[1] = D_01B00D30;
                u.m0[2] = s2;
                u.m0[3] = D_01B1C15C;
                u.m0[4] = D_01B1C130;
                u.m5.mode = one;
                func_01B19D70(u.m0);

                u.m0[0] = (u8 *)fp + i * stride + 0x38;
                u.m0[1] = s4;
                u.m0[2] = s2;
                u.m0[3] = D_01B00A20;
                u.m0[4] = D_01B00848;
                u.m0[5] = (void *)4;
                func_01B19500(u.m0);

                __asm__("" : "+r"(stride)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                u.m0[0] = (u8 *)fp + i * stride + 0x38;
                u.m0[1] = 0;
                func_01B194C8(u.m0);

                TkSetVibrateStream(7, 2, op_oef2_a_get(D_01B00848, 5, 0));

                fp->f34 &= ~(one << i);
            }
        }
        if (fp->f34 == 0) {
            fp->state++;
        }
    }
    goto end_sw; /* DEBT(GOTO): preserve ee-gcc CFG */

case_10000:
    m2[0] = a0->f00;
    EgoListItm_unlink(m2);

end_sw:
    fp->f30++;
    fp->f2C++;
}
