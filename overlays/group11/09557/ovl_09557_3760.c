#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    void *task;
    u8 *work;
} TaskArg3760;

extern u8 D_01B00770[];
extern u8 D_01B00AB0[];

extern void func_01B05C48(void *);
extern void EgoTgts_init(void *);
extern void func_01B05890(void *);
extern void func_01B05350(void *);
extern void func_01B05548(void *);
extern void func_01B059A8(void *);
extern void func_01B0A5E0(void *);
extern void func_01B0AE18(void *);
extern float MsGetChrWidth(void *);
extern void func_01B089E8(void *);
extern void EgoBgVal_start_fade(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void func_01B0D928(void *);
extern void func_01B0D8F0(void *);
extern void camisade_cindy_anim_start(void *, void *, void *, void *);
extern void camisade_charge_burst_start(void *, void *, void *);
extern void camisade_leap_burst_start(void *, void *, void *);
extern void func_01B09B70(void *);
extern void camisade_landing_burst_start(void *, void *, void *);
extern void camisade_impact_hit_start(void *, void *, void *);

static __inline__ void call_f1f0(void *p) {
    void *m = p;
    EgoListItm_unlink(&m);
}

void camisade_scene_task(TaskArg3760 *a0) {
    register void *r2_2_1 __asm__("$2"); /* DEBT(REG): pin $v0 for D_01B00800 in case 22 func_01B0D928 call setup */
    register void *r_3_1 __asm__("$3");  /* DEBT(REG): pin $v1 across case 0 pointer setups to match ee-gcc register selection */
    u8 *r_16_1;
    float sp0[4];
    union {
        void *p[12];
        int i[12];
        struct {
            void *p00;
            void *p04;
            int p08;
            u8 b0C;
        } m5c48;
        struct {
            void *p00;
            void *p04;
            void *p08;
            float f0C;
            float f10;
            float f14;
            void *p18;
            float f1C;
            void *p20;
        } m4328;
        struct {
            void *p00;
            void *p04;
            float f08;
            float f0C;
        } m8b;
    } a10;
    u8 *fp = a0->work;

loop:
    switch (*(u32 *)(fp + 0x18)) {
    case 0:
        {
            u8 *p5a0 = fp + 0x5A0;
            u8 *p640 = fp + 0x640;
            u8 *p660 = fp + 0x660;
            u8 *p40 = fp + 0x40;
            u8 *s7 = fp + 0x670;
            u8 *s3 = fp + 0x700;
            u8 *p7a0 = fp + 0x7A0;
            register u8 *s4 __asm__("$20") = fp + 0x6A0; /* DEBT(REG): keep fp+0x6A0 in $s4 across case 0 calls */
            u8 *s6 = fp + 0x80;
            register u8 *s5 __asm__("$21") = fp + 0x6D0; /* DEBT(REG): keep fp+0x6D0 in $s5 across case 0 calls */
            u8 *p6c0;
            u8 *p730;
            u8 *p20;
            u8 *pa40;
            u8 *s2 = D_01B00A28;

            {
                void **p = a10.p;
                p[1] = s2;
                a10.m5c48.p08 = D_01B00648;
                a10.m5c48.p00 = p5a0;
                a10.m5c48.b0C = 0;
                func_01B05C48(p);
            }

            {
                struct {
                    void *p00;
                    void *p04;
                    int p08;
                    void *p0C;
                    u8 b10;
                } *p20m = (void *)&a10.p[4];
                p20m->p04 = s2;
                a10.i[6] = D_01B00648;
                a10.p[4] = fp + 0x60;
                a10.p[7] = 0;
                *(u8 *)&a10.p[8] = 0;
                EgoTgts_init(p20m);
            }

            {
                void **p = a10.p;
                void *t = p640;
                a10.p[0] = t;
                p[1] = s2;
                func_01B096A0(p);
            }
            {
                r_3_1 = fp + 0x6C0;
                __asm__("" : "+r"(r_3_1)); /* DEBT(ORDER): keep fp+0x6C0 spill store ahead of func_01B05890 setup */
                p6c0 = r_3_1;
            }

            {
                void *v0 = p5a0;
                void **p_arg;
                __asm__("" : "+r"(v0)); /* DEBT(ORDER): keep p5a0 reload ahead of move a0,s1 in func_01B05890 */
                p_arg = a10.p;
                {
                    void *v1 = p660;
                    a10.p[0] = v0;
                    a10.p[1] = v1;
                }
                func_01B05890(p_arg);
            }

            p730 = fp + 0x730;
            *(float *)(fp + 0x66C) = 1.0f;
            p20 = fp + 0x20;
            sceVu0CopyVector(p40, p660);

            {
                u8 *ta40 = fp + 0xA40;
                void **p = a10.p;
                void **p_arg;
                a10.p[0] = s7;
                pa40 = ta40;
                p_arg = p;
                p[1] = s2;
                func_01B096A0(p_arg);
            }

                {
                    void *v1 = p5a0;
                    a10.p[1] = fp + 0x690;
                    a10.p[0] = v1;
                    func_01B05350(&a10);
                }

                {
                    void **p = a10.p;
                    a10.p[0] = s3;
                    p[1] = s2;
                    func_01B0B380(p);
                }

                a10.p[0] = p5a0;
                a10.p[1] = fp + 0x720;
                func_01B05BD8(&a10);

                {
                    void **p = a10.p;
                    void **p_arg;
                    void *v0 = p7a0;
                    __asm__("" : "+r"(v0)); /* DEBT(ORDER): keep p7a0 reload ahead of D_01B00800 materialization */
                    r_16_1 = D_01B00800;
                    __asm__("" : "+r"(r_16_1)); /* DEBT(ORDER): prevent CSE from hoisting D_01B00800 across earlier calls */
                    *(void *volatile *)&a10.p[5] = s7;
                    *(void *volatile *)&a10.p[0] = v0;
                    p_arg = p;
                    p[2] = r_16_1;
                    __asm__ volatile("" : "+r"(p_arg)); /* DEBT(ORDER): keep move a0,s1 and p[2] store ahead of p[1]/p[4]/p[3] */
                    p[1] = s2;
                    a10.p[4] = s3;
                    {
                        r_3_1 = p640;
                        __asm__("" :  : "r"(r_3_1)); /* DEBT(ORDER): keep p640 reload in $v1 for a10.p[3] */
                        a10.p[3] = r_3_1;
                    }
                    func_01B0C038(p_arg);
                }

                {
                    void *v0 = p5a0;
                    a10.p[0] = v0;
                    a10.p[1] = p7a0;
                    func_01B05548(&a10);
                }

                {
                    void **p = a10.p;
                    a10.p[0] = s4;
                    p[1] = s2;
                    func_01B096A0(p);
                }

                {
                    void **p = a10.p;
                    void *k1 = (void *)1;
                    a10.p[0] = s6;
                    p[2] = k1;
                    {
                        void **p_arg = p;
                        __asm__ volatile("" : "+r"(p_arg)); /* DEBT(ORDER): keep move a0,s1 and li v0,1 ahead of p6c0 reload */
                        a10.p[1] = p6c0;
                        func_01B059A8(p_arg);
                    }
                }

                *(float *)(fp + 0x6CC) = 1.0f;

            {
                void **p = a10.p;
                a10.p[0] = s5;
                p[1] = s2;
                func_01B096A0(p);
            }

            a10.p[0] = s6;
            a10.p[1] = fp + 0x6F0;
            func_01B05350(&a10);

            {
                void **p = a10.p;
                a10.p[3] = s4;
                a10.p[0] = fp + 0x8F0;
                p[2] = r_16_1;
                a10.p[4] = s3;
                a10.p[5] = s5;
                p[1] = s2;
                func_01B0C038(p);
            }

            {
                r_3_1 = p730;
                a10.p[0] = r_3_1;
                a10.p[1] = p640;
                func_01B0A5E0(&a10);
            }

            {
                float f6c4 = *(float *)(fp + 0x6C4);
                u8 *p770 = fp + 0x770;
                void **p_arg;
                *(s32 *)(fp + 0x760) = 0;
                p_arg = a10.p;
                __asm__ volatile("" : "+r"(p_arg)); /* DEBT(ORDER): keep move a0,s1 between fp+0x760 and fp+0x764..0x768 stores */
                *(volatile s32 *)(fp + 0x764) = 0;
                *(volatile s32 *)(fp + 0x750) = 0;
                *(volatile s32 *)(fp + 0x754) = 0;
                *(volatile s32 *)(fp + 0x758) = 0;
                *(volatile s32 *)(fp + 0x75C) = 0;
                *(volatile float *)(fp + 0x768) = f6c4;

                a10.p[0] = p770;
                a10.p[1] = p730;
                func_01B0AE18(p_arg);
            }

            *(s32 *)(fp + 0x790) = 0;
            *(s32 *)(fp + 0x794) = 0;
            *(s32 *)(fp + 0x798) = 0;
            *(s32 *)(fp + 0x79C) = 0;

            sceVu0SubVector(p20, p6c0, p660);
            sceVu0Normalize(sp0, p20);
            sceVu0ScaleVector(sp0, sp0, MsGetChrWidth(*(void **)(fp + 0x5F4)) * 3.0f);
            sceVu0SubVector(p20, p20, sp0);

            {
                u8 *s0 = D_01B00AB0;
                void **p = a10.p;
                p[1] = D_01B00A48;
                a10.p[0] = s0;
                func_01B089E8(p);

                {
                    float f5 = 0.5f;
                    float f03 = 0.03f;
                    __asm__("" : "+r"(s0)); /* DEBT(ORDER): keep 0.5f load in $f0 ahead of 0.03f load in $f1 */
                    *(float *)(s0 + 0x30) = f5;
                    a10.m8b.p00 = s0;
                    *(float *)&p[2] = f03;
                    *(float *)(s0 + 0x68) = f5;
                    *(float *)(s0 + 0x64) = f5;
                    *(float *)(s0 + 0x60) = f5;
                    *(float *)(s0 + 0x38) = f5;
                    *(float *)(s0 + 0x34) = f5;
                    *(float *)(s0 + 0x6C) = f5;
                    a10.m8b.p04 = 0;
                    EgoBgVal_start_fade(p);
                }
            }

            {
                void **p = a10.p;
                void **p_arg;
                void *d640 = D_01B00640;
                void *d770 = D_01B00770;
                p[1] = s2;
                p_arg = p;
                {
                    void *v1 = p7a0;
                    __asm__("" : "+r"(p_arg), "+r"(d770), "+r"(v1) : "r"(d640)); /* DEBT(ORDER): keep D_01B00640/D_01B00770/p7a0 loads and move a0,s1 ordered before func_01B0D928 args */
                    a10.p[2] = v1;
                }
                p[3] = d770;
                a10.p[4] = d640;
                a10.p[0] = pa40;
                a10.p[5] = 0;
                func_01B0D928(p_arg);
            }

            a10.p[1] = 0;
            a10.p[0] = pa40;
            func_01B0D8F0(&a10);

            camisade_cindy_anim_start(fp + 0xB40, p5a0, p640, p40);
            *(s32 *)(fp + 0x18) = 10;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
    case 10:
        camisade_charge_burst_start(fp + 0x14A0, fp + 0x40, fp + 0x700);
        *(s32 *)(fp + 0x54) = 60;
        *(s32 *)(fp + 0x18) += 1;
        /* fallthrough */
    case 11:
        if (*(s32 *)(fp + 0x54) > 0) {
            break;
        }
        *(s32 *)(fp + 0x18) = 30;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 30:
        *(float *)(fp + 0x754) = -10.0f;
        *(s32 *)(fp + 0x18) = 31;
        break;
    case 31:
        camisade_leap_burst_start(fp + 0xBA0, fp + 0x40, fp + 0x700);
        *(s32 *)(fp + 0xB58) = 10;
        *(s32 *)(fp + 0x54) = 15;
        *(s32 *)(fp + 0x18) += 1;
        /* fallthrough */
    case 32:
        if (*(s32 *)(fp + 0x54) > 0) {
            break;
        }
        *(s32 *)(fp + 0x18) = 20;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 20:
        *(s32 *)(fp + 0xB58) = 30;
        *(float *)(fp + 0x794) = 0.5f;
        sceVu0CopyVector(fp + 0x30, fp + 0x660);
        {
            u8 *s3 = fp + 0xAF0;
            u8 *s2 = fp + 0xA78;
            u8 *s1 = D_01B00A28;
            void **p = a10.p;

            a10.p[2] = fp + 0x5A0;
            a10.p[0] = s3;
            p[1] = s1;
            func_01B09B70(p);

            *(u8 *)(fp + 0xB34) = 3;

            {
                void *d640 = D_01B00640;
                void *d800 = D_01B00800;
                void *k1 = (void *)1;
                void **p_arg;
                __asm__(""); /* DEBT(ORDER): keep D_01B00640 load ahead of p[1]/p[2] stores in case 20 func_01B0D928 */
                p[1] = s1;
                p_arg = p;
                p[2] = d800;
                a10.p[3] = s3;
                a10.p[4] = d640;
                p[5] = k1;
                a10.p[0] = s2;
                func_01B0D928(p_arg);
            }

            a10.p[0] = s2;
            a10.p[1] = 0;
            func_01B0D8F0(p);
        }
        *(float *)(fp + 0x58) = 0.0f;
        *(float *)(fp + 0x5C) = 0.0f;
        *(s32 *)(fp + 0x18) += 1;
        /* fallthrough */
    case 21:
        *(float *)(fp + 0x5C) += 0.0012f;
        *(float *)(fp + 0x58) += *(float *)(fp + 0x5C);
        if (*(float *)(fp + 0x58) >= 1.0f) {
            *(float *)(fp + 0x58) = 1.0f;
            *(s32 *)(fp + 0x18) += 1;
        }
        *(float *)(fp + 0x660) = *(float *)(fp + 0x30) + *(float *)(fp + 0x20) * *(float *)(fp + 0x58);
        *(float *)(fp + 0x668) = *(float *)(fp + 0x38) + *(float *)(fp + 0x28) * *(float *)(fp + 0x58);
        break;
    case 22:
        if (*(float *)(fp + 0x664) < *(float *)(fp + 0x6C4)) {
            break;
        }
        *(volatile float *)(fp + 0x664) = *(float *)(fp + 0x6C4);
        {
            u8 *s2;
            u8 *s1;
            u8 *s3;
            void **p = a10.p;
            void **p_arg;

            {
                void *p00;
                float f12;
                float f5;
                float f1_loc;
                *(volatile float *)(fp + 0x754) = 0.0f;
                __asm__(""); /* DEBT(ORDER): keep fp+0x754 store ahead of D_01B00A68 materialization */
                p00 = D_01B00A68;
                *(float *)(fp + 0x794) = 0.0f;
                f12 = 12.0f;
                p_arg = p;
                __asm__ volatile("" : "+r"(p_arg) : "f"(f12)); /* DEBT(ORDER): keep 12.0f load in $f0 and move a0,s0 ahead of m4328 field stores */
                a10.m4328.p04 = 0;
                s2 = fp + 0x640;
                a10.m4328.p08 = 0;
                s1 = fp + 0x80;
                f5 = 5.0f;
                s3 = fp + 0xAB0;
                f1_loc = 1.0f;
                *(float *)&((float *)p)[4] = f12;
                *(float *)&((float *)p)[3] = f5;
                *(float *)&((float *)p)[5] = f1_loc;
                {
                    float f20 = 20.0f;
                    __asm__(""); /* DEBT(ORDER): keep 20.0f load in $f0 ahead of m4328.p18/p00/f1C stores */
                    *(void *volatile *)&a10.m4328.p18 = 0;
                    *(void *volatile *)&a10.m4328.p00 = p00;
                    *(volatile float *)&((float *)p)[7] = f20;
                    a10.m4328.p20 = 0;
                }
                EgoShake_start(p_arg);
            }

            camisade_landing_burst_start(fp + 0xEA0, s2, fp + 0x700);

            a10.p[0] = s1;
            a10.p[1] = sp0;
            func_01B05970(p);

            camisade_impact_hit_start(fp + 0x11A0, s1, fp + 0x5A0);

            {
                void *v1 = D_01B00A28;
                void *d640 = D_01B00640;
                void *k2;
                r2_2_1 = D_01B00800;
                p[1] = v1;
                k2 = (void *)2;
                p[2] = r2_2_1;
                a10.p[3] = s2;
                a10.p[4] = d640;
                p[5] = k2;
                a10.p[0] = s3;
                func_01B0D928(p);
            }

            a10.p[0] = s3;
            a10.p[1] = 0;
            func_01B0D8F0(p);
        }
        *(s32 *)(fp + 0x18) = 60;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 60:
        *(s32 *)(fp + 0xB58) = 10000;
        *(s32 *)(fp + 0x54) = 30;
        *(s32 *)(fp + 0x18) = 61;
        /* fallthrough */
    case 61:
        if (*(s32 *)(fp + 0x54) > 0) {
            break;
        }
        {
            u8 *v0 = D_01B00AB0;
            float f1 = 1.0f;
            float *p;
            float f02 = 0.02f;
            a10.m8b.p00 = v0;
            p = (float *)a10.p;
            p[2] = f02;
            p[3] = f1;
            *(float *)(v0 + 0x68) = f1;
            *(float *)(v0 + 0x64) = f1;
            *(float *)(v0 + 0x60) = f1;
            *(float *)(v0 + 0x38) = f1;
            *(float *)(v0 + 0x34) = f1;
            *(float *)(v0 + 0x30) = f1;
            *(float *)(v0 + 0x6C) = f1;
            a10.m8b.p04 = 0;
            EgoBgVal_start_fade_with_threshold(p);
        }
        *(s32 *)(fp + 0x18) = 10000;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 10000:
        if (*(u32 *)(fp + 0xB58) & 20000) {
            call_f1f0(a0->task);
        }
        break;
    }
    *(s32 *)(fp + 0x54) -= 1;
    *(s32 *)(fp + 0x50) += 1;
}
