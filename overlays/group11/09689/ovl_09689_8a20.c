#include "common.h"

#include "ovl_msg_types.h"
#include "ovl_resident.h"
#include "externs.h"
extern void func_01B0A8C8(void *);
extern s32 Ch_EffectGetEffectLevel(void *);
extern void Ch_EffectSetEffectLevel(void *, s32);
extern void ego_death_boss_motion_start(void *, void *);
extern void ego_death_burst_spawner_start(void *, void *);
extern void ego_death_cluster_start(void *, void *);
extern void EgoFlash_init(void *);
extern void EgoFlash_start_fade_and_detach(void *);
extern void func_01B100E0(void *);
extern void func_01B100A8(void *);
extern void Sg_FadeOutW(s32);
extern void EgoNdPart_free(void *);
extern void func_01B109A0(void *);
extern void func_01B0AA70(void *);
extern void func_01B0A968(void *);


typedef struct {
    void *p00;
    u8 *p04;
} Ctx8A20;

typedef struct {
    void *a;
    void *b;
    s32 c;
    u8 d;
} Args4B_09689;

typedef struct {
    void *a;
    float b;
    s32 c;
} Args3F_09689;

void ego_death_scene_task(Ctx8A20 *a0) {
    float mat[16];
    float vec[4];
    union {
        Args6 p;
        Args4B_09689 pb;
        Args3F_09689 pf;
        struct {
            u8 pad[0x10];
            Args6 q;
        } u;
    } arg;
    void *tmp0, *tmp1, *tmp2, *tmp3, *tmp4;
    u8 *s = a0->p04;
    float f1;

retry:
    switch (*(u32 *)(s + 0x18)) {
        case 0: {
            Args6 *p = &arg.p;
            Args4B_09689 *pb = &arg.pb;
            Args3F_09689 *pf = &arg.pf;
            u8 *s2 = s + 0x5970;
            u8 *s3 = s + 0x5A10;
            u8 *s4 = s + 0x6670;
            u8 *s6 = s + 0x5D80;
            u8 *s7 = s + 0x66D0;
            float fz;

            pb->b = D_01B009F8;
            pb->c = 0x14;
            arg.pb.a = s2;
            arg.pb.d = 0;
            func_01B0A8C8(p);

            pb->b = D_01B009F8;
            pb->c = 0x15;
            arg.pb.a = s3;
            arg.pb.d = 0;
            func_01B0A8C8(p);

            pb->b = D_01B009F8;
            pb->c = 0x16;
            arg.pb.a = s + 0x5AB0;
            arg.pb.d = 0;
            func_01B0A8C8(pb);

            pb->b = D_01B009F8;
            pb->c = 0x17;
            arg.pb.a = s + 0x5B50;
            arg.pb.d = 0;
            func_01B0A8C8(p);

            pb->b = D_01B009F8;
            pb->c = 0x18;
            arg.pb.a = s + 0x5BF0;
            arg.pb.d = 0;
            func_01B0A8C8(p);

            *(s32 *)(s + 0x59E0) = 1;
            Ch_EffectSetEffectLevel(*(void **)(s + 0x59C8), Ch_EffectGetEffectLevel(*(void **)(s + 0x59C8)) & ~0x30);
            ego_death_boss_motion_start(s + 0x600, s2);
            ego_death_burst_spawner_start(s + 0x20, s2);
            ego_death_cluster_start(s + 0x630, s3);

            arg.p.a = s4;
            p->b = D_01B00A18;
            EgoFlash_init(p);

            {
                fz = 0.0f;
                *(float *)(s + 0x6698) = 255.0f;
                *(float *)(s + 0x6694) = 255.0f;
                *(float *)(s + 0x6690) = 255.0f;
                *(float *)(s + 0x669C) = 128.0f;
                *(float *)(s + 0x66A8) = fz;
                *(float *)(s + 0x66A4) = fz;
                *(float *)(s + 0x66A0) = fz;
                *(float *)(s + 0x66AC) = 128.0f;

                {
                    register float f2 __asm__("$f2") = 0.025f; /* DEBT(REG): pin to match ee-gcc register allocation */
                    arg.pf.a = s4;
                    pf->b = f2;
                    pf->c = 1;
                    EgoFlash_start_fade_and_detach(p);
                }
            }

            arg.p.a = s6;
            p->b = D_01B009F8;
            func_01B0D668(p);

            {
                Args6 *a0p = p;
                f1 = -1000.0f;
                vec[0] = fz;
                vec[1] = fz;
                vec[2] = f1;
                vec[3] = 1.0f;
                arg.p.a = s2;
                arg.p.b = mat;
                func_01B0A708(a0p);
                {
                    float *vp = vec;
                    __asm__("" :  : "r"(vp)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    sceVu0ApplyMatrix(s + 0x5DA0, mat, vp);
                }
            }

            {
                void *e = D_01B00618;
                void *c = D_01B007D0;
                Args6 *q;
                __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                q = &arg.u.q;
                arg.u.q.d = s6;
                q->b = D_01B009F8;
                q->c = c;
                arg.u.q.e = e;
                arg.u.q.a = s7;
                arg.u.q.f = 0;
                func_01B100E0(q);
            }

            arg.p.a = s7;
            arg.p.b = 0;
            func_01B100A8(p);

            *(s32 *)(s + 0x1C) = 30;
            *(u32 *)(s + 0x18) = 20;
            goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        case 20:
            if (*(s32 *)(s + 0x1C) <= 0) {
                *(s32 *)(s + 0x1C) = 130;
                *(u32 *)(s + 0x18) = 10;
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            break;
        case 10:
            if (*(s32 *)(s + 0x1C) <= 0) {
                Args6 *p = &arg.p;
                u8 *s2 = s + 0x5DB0;
                u8 *s3 = s + 0x61D0;
                arg.p.a = s2;
                p->b = D_01B009F8;
                func_01B0D668(p);

                {
                    float f0 = 1.0f;
                    __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    {
                        void *c = D_01B007D0;
                        f1 = 0.3f;
                        __asm__("");
                        arg.p.a = s3;
                        {
                            void *d = s + 0x5D80;
                            *(volatile float *)(s + 0x5DD8) = f0;
                            {
                                register void *e __asm__("$3") = D_01B007A0; /* DEBT(REG): pin to match ee-gcc register allocation */
                                *(volatile float *)(s + 0x5DDC) = f1;
                                p->b = D_01B009F8;
                                p->c = c;
                                arg.p.d = d;
                                p->e = e;
                                arg.p.f = s2;
                                *(float *)(s + 0x5DD4) = f0;
                                *(float *)(s + 0x5DD0) = f0;
                                func_01B0E7F0(p);
                            }
                        }
                    }
                }

                {
                    register void *d __asm__("$6") = D_01B12D24; /* DEBT(REG): pin to match ee-gcc register allocation */
                    p->b = D_01B00A18;
                    arg.p.a = s + 0x6420;
                    {
                        register void *e __asm__("$5") = D_01B12CF8; /* DEBT(REG): pin to match ee-gcc register allocation */
                        arg.p.c = s3;
                        arg.p.d = d;
                        p->e = e;
                        arg.p.f = 0;
                        func_01B10950(p);
                    }
                }

                *(s32 *)(s + 0x48) = 10000;
                *(s32 *)(s + 0x1C) = 220;
                (*(u32 *)(s + 0x18))++;
                *(s32 *)(s + 0x618) = 10000;
            }
            break;
        case 11:
            if (*(s32 *)(s + 0x1C) == 0) {
                Sg_FadeOutW(90);
                Ch_EffectSetEffectLevel(*(void **)(s + 0x59C8), 0);
                *(s32 *)(s + 0x1C) = 60;
                (*(u32 *)(s + 0x18))++;
            }
            break;
        case 12:
            if (*(s32 *)(s + 0x1C) == 0) {
                if ((*(s32 *)(s + 0x6508) & 4) == 0) {
                    u8 *s0 = s + 0x6420;
                    tmp0 = s0;
                    EgoNdPart_free(&tmp0);
                    tmp1 = s0;
                    func_01B109A0(&tmp1);
                }
                *(u32 *)(s + 0x18) = 10000;
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            break;
        case 10000: {
            Args3F_09689 *pf = &arg.pf;
            u8 *s0 = s + 0x5970;
            pf->b = 1.0f;
            arg.pf.a = s0;
            arg.pf.c = 0;
            func_01B0A350(pf);
            tmp2 = s0;
            func_01B0AA70(&tmp2);
            tmp3 = s0;
            func_01B0A968(&tmp3);
            tmp4 = a0->p00;
            EgoListItm_unlink(&tmp4);
            break;
        }
    }
    (*(s32 *)(s + 0x1C))--;
}
