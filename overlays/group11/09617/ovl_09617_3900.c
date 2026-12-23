#include "common.h"

#include "ovl_msg_types.h"
extern void func_01B05F08(void *);
extern void EgoChrDraw_init(void *);
extern void func_01B0C310(void *);
extern void EgoOptpos_init(void *);
extern void triumphant_grasp_caster_motion_start(void *, void *);
extern void triumphant_grasp_grab_start(void *, void *, void *, void *);
extern void func_01B05728(void *);
extern void func_01B09708(void *);
extern void triumphant_grasp_scale_start(void *, void *, void *);
extern void func_01B0D9C0(void *);
extern void EgoNdPart_free(void *);
extern void func_01B0DA80(void *);
extern void EgoChrDraw_mark_done(void *);
extern void func_01B060B0(void *);
extern void func_01B05FA8(void *);

extern u8 D_01B00860[];
extern u8 D_01B00890[];

typedef struct {
    void *p00;
    u8 *p04;
} Ctx3900;

#include "../../types/Args4B.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct {
    void *a;
    u8 b;
} Args2B_09617;

typedef struct {
    void *a;
    void *b;
    s16 c;
} Args3H;

typedef struct { u8 dummy; } ObjA;
typedef struct { u8 dummy; } ObjB;
typedef struct { u8 dummy; } ObjC;
typedef struct { u8 dummy; } ObjD;
typedef struct { u8 dummy; } ObjE;
typedef struct { u8 dummy; } ObjF;

typedef struct {
    ObjA *a;
    ObjB *b;
    ObjC *c;
    ObjD *d;
    ObjE *e;
    ObjF *f;
} MsgAA58;

typedef struct {
    ObjA *a;
    ObjB *b;
    ObjC *c;
    ObjD *d;
    ObjE *e;
    s32 f;
} MsgDA30;

static __inline__ void call_db88(void *p) { void *m = p; EgoNdPart_free(&m); }
static __inline__ void call_da80(void *p) { void *m = p; func_01B0DA80(&m); }
static __inline__ void call_4478(void *p) { void *m = p; EgoChrDraw_mark_done(&m); }
static __inline__ void call_60b0(void *p) { void *m = p; func_01B060B0(&m); }
static __inline__ void call_5fa8(void *p) { void *m = p; func_01B05FA8(&m); }
static __inline__ void call_ea88(void *p) { void *m = p; EgoListItm_unlink(&m); }

void triumphant_grasp_scene_task(Ctx3900 *a0) {
    register u8 *r3 __asm__("$3"); /* DEBT(REG): pin $v1 across case 0/11 call setups to match ee-gcc register selection */
    register u8 *v0_ __asm__("$2"); /* DEBT(REG): pin $v0 across case 0/11 address computations to match ee-gcc register selection */
    float vec[4];
    union {
        Args6 p;
        Args4B pb;
        Args2B_09617 p2b;
        Args3H ph;
        struct {
            u8 pad[0x10];
            Args6 q;
        } u;
    } arg;
    u8 *s = a0->p04;

retry:
    switch (*(u32 *)(s + 0x18)) {
        case 0: {
            Args6 *p;
            u8 *s3;
            u8 *s2;
            register u8 *s4 __asm__("$20"); /* DEBT(REG): keep s+0x3E0 in $s4 instead of $s5/$s6 across case 0 calls */
            register u8 *s6 __asm__("$22"); /* DEBT(REG): keep s+0xF90 in $s6 instead of $s4/$s5 across case 0 calls */
            u8 *pf50;
            u8 *s1;
            {
                u8 *v0 = (u8 *)0x01B00000;
                int c73c;
                __asm__(""); /* DEBT(ORDER): prevent ee-gcc from merging 0x01B00000 base with D_01B00B18 in case 0 init */
                s1 = D_01B00B18;
                p = &arg.p;
                __asm__("" :  : "r"(s1)); /* DEBT(ORDER): keep D_01B00B18 materialized before loading D_01B0073C */
                c73c = *(int *)(v0 + 0x73C);
                s3 = s + 0x30;
                p->b = s1;
                {
                    Args6 *a0p = p;
                    v0_ = s + 0xF50;
                    __asm__("" : "+r"(v0_), "+r"(a0p)); /* DEBT(ORDER): hold s+0xF50 and move a0,s0 before arg.pb stores */
                    arg.pb.c = c73c;
                    arg.pb.a = s3;
                    __asm__(""); /* DEBT(ORDER): keep arg.pb.c/a stores ahead of s+0xD0 and arg.pb.d = 0 */
                    s2 = s + 0xD0;
                    arg.pb.d = 0;
                    s4 = s + 0x3E0;
                    __asm__("" :  : "r"(s4)); /* DEBT(ORDER): keep s4=s+0x3E0 ahead of pf50 spill store */
                    pf50 = v0_;
                    s6 = s + 0xF90;
                    func_01B05F08(a0p);
                }
            }

            {
                p->b = s1;
                arg.pb.a = s2;
                arg.pb.c = D_01B00748;
                arg.pb.d = 0;
                func_01B05F08(p);
            }

            {
                ((MsgAA58 *)&arg.p)->a = (ObjA *)(s + 0xF20);
                ((MsgAA58 *)p)->b = (ObjB *)D_01B00B38;
                ((MsgAA58 *)p)->d = (ObjD *)0xFF;
                ((MsgAA58 *)&arg.p)->c = (ObjC *)s2;
                EgoChrDraw_init(p);
            }

            {
                Args6 *q = &arg.u.q;
                arg.u.q.a = s4;
                q->c = D_01B00860;
                q->d = D_01B008C0;
                q->e = D_01B00890;
                q->b = s1;
                func_01B0C310(q);
            }

            {
                u32 v0 = *(u32 *)(s + 0x88);
                u32 v1 = 0x46;
                void *c = *(void **)(s + 0x128);
                void *d = (void *)0x11;
                *(u32 *)(s + 0x530) = v0;
                {
                    Args6 *a0p = p;
                    *(u32 *)(s + 0x534) = v1;
                    arg.p.c = c;
                    p->d = d;
                    {
                        __asm__ volatile("" : "+r"(a0p) :  : "$21", "$23"); /* DEBT(ORDER): keep move a0,s0 and clobber s5/s7 before EgoOptpos_init setup */
                        r3 = pf50;
                        *(void * volatile *)&arg.p.a = r3;
                        p->b = s1;
                        EgoOptpos_init(a0p);
                    }
                }
            }

            triumphant_grasp_caster_motion_start(s + 0xFD0, s3);
            {
                void *a3 = s4;
                triumphant_grasp_grab_start(s + 0x11E0, s2, s3, a3);
            }

            p->b = s1;
            p->c = D_01B008F0;
            arg.p.d = pf50;
            arg.p.e = D_01B00708;
            arg.p.a = s6;
            arg.p.f = 0;
            func_01B0D1C0(p);

            arg.p.a = s6;
            arg.p.b = 0;
            func_01B0D188(p);

            *(u32 *)(s + 0x18) = 10;
            break;
        }
        case 10:
            arg.p2b.a = s + 0xD0;
            arg.p2b.b = 0xFF;
            func_01B05728(&arg.p2b);
            *(s32 *)(s + 0x20) = 50;
            (*(u32 *)(s + 0x18))++;
            /* fallthrough */
        case 11:
            if (*(s32 *)(s + 0x20) <= 0) {
                Args6 *p;
                u8 *s1;
                u8 *s2;
                u8 *s6;
                u8 *s7;
                u8 *p590;
                register u8 *s5 __asm__("$21"); /* DEBT(REG): keep s+0xB30 in $s5 instead of $s4/$s7 across case 11 calls */
                u8 *s3;

                {
                    v0_ = (u8 *)0x01B00000;
                    r3 = (u8 *)0x01B00000;
                    p = &arg.p;
                    __asm__ volatile("" : "+r"(v0_), "+r"(r3), "+r"(p)); /* DEBT(ORDER): pair lui v0/v1 with addiu s0,sp,16 before D_01B00860/D_01B00890 offsets */
                    v0_ += 0x860;
                    r3 += 0x890;
                    p->c = v0_;
                    p->e = r3;
                    __asm__(""); /* DEBT(ORDER): keep p->c/e stores ahead of case 11 pointer materializations */
                    s1 = s + 0x280;
                    r3 = s + 0x590;
                    s3 = (u8 *)0x01B00000;
                    v0_ = (u8 *)0x01B00000;
                    __asm__ volatile("" : "+r"(r3), "+r"(s3), "+r"(v0_)); /* DEBT(ORDER): keep s+0x590 and 0x01B00000 bases ordered before addiu offsets */
                    s3 += 0xB18;
                    arg.p.a = s1;
                    v0_ += 0x8C0;
                    __asm__("" :  : "r"(v0_)); /* DEBT(ORDER): keep D_01B008C0 addiu ahead of p590 spill store */
                    p590 = r3;
                    {
                        Args6 *a0p = p;
                        __asm__ volatile("" : "+r"(a0p)); /* DEBT(ORDER): keep move a0,s0 before p->b/d stores and s2/s6 setup */
                        p->b = s3;
                        s2 = s + 0x540;
                        p->d = v0_;
                        s6 = s + 0x1D0;
                        func_01B0C310(a0p);
                    }
                }

                {
                    float f21 = 1.65f;
                    __asm__(""); /* DEBT(ORDER): keep 1.65f load in $f21 ahead of s+0x3D4/0x3D0 stores */
                    *(u32 *)(s + 0x3D4) = 12;
                    *(u32 *)(s + 0x3D0) = *(u32 *)(s + 0x88);
                    s7 = s + 0x9E0;
                    s5 = s + 0xB30;

                    arg.p.a = s2;
                    p->b = s3;
                    arg.p.c = s1;
                    func_01B09708(p);

                    {
                        float f20 = -0.14f;
                        float f0 = -0.4f;
                        Args6 *a0p = p;
                        __asm__ volatile("" : "+r"(a0p)); /* DEBT(ORDER): keep move a0,s0 ahead of s+0x570..0x578 float stores */
                        *(volatile float *)(s + 0x570) = f21;
                        *(volatile float *)(s + 0x574) = f20;
                        *(volatile float *)(s + 0x578) = f0;
                        arg.p.c = s1;
                        {
                            void *t;
                            t = p590;
                            arg.p.a = t;
                        }
                        p->b = s3;
                        func_01B09708(a0p);

                        *(float *)(s + 0x5C0) = f21;
                        *(float *)(s + 0x5C4) = f20;
                        *(float *)(s + 0x5C8) = 0.4f;
                    }
                }

                arg.p.a = s6;
                p->b = s3;
                func_01B08CA8(p);

                {
                    float f0 = 1.0f;
                    u8 *c8f0;
                    float f1;
                    __asm__(""); /* DEBT(ORDER): keep 1.0f load in $f0 ahead of D_01B008F0 base setup */
                    c8f0 = (u8 *)0x01B00000;
                    __asm__("" : "+r"(c8f0)); /* DEBT(ORDER): keep lui s4,0x1b0 ahead of 0.7f load in $f1 */
                    f1 = 0.7f;
                    {
                        u8 *e = (u8 *)0x01B00000;
                        __asm__ volatile("" : "+r"(e)); /* DEBT(ORDER): keep lui v0,0x1b0 ahead of arg.p.a store and addiu offsets */
                        arg.p.a = s7;
                        c8f0 += 0x8F0;
                        *(volatile float *)(s + 0x1F8) = f0;
                        e += 0x8C0;
                        *(float *)(s + 0x1FC) = f1;
                        {
                            Args6 *a0p = p;
                            arg.p.d = s2;
                            *(volatile float *)(s + 0x1F0) = f0;
                            *(volatile float *)(s + 0x1F4) = f0;
                            *(void * volatile *)&p->b = s3;
                            *(void * volatile *)&p->c = c8f0;
                            *(void * volatile *)&p->e = e;
                            arg.p.f = s6;
                            func_01B0AA58(a0p);
                        }
                    }

                    {
                        u8 *v0 = (u8 *)0x01B10000;
                        u8 *b38;
                        u8 *fdd0;
                        __asm__(""); /* DEBT(ORDER): keep 0x01B10000 base for D_01B0FDFC ahead of D_01B00B38 base */
                        b38 = (u8 *)0x01B00000;
                        __asm__ volatile("" : "+r"(b38)); /* DEBT(ORDER): prevent CSE from hoisting D_01B00B38 addiu before D_01B0FDFC load */
                        r3 = *(u8 **)(v0 - 516);
                        fdd0 = (u8 *)0x01B10000;
                        v0 = s + 0x5E0;
                        arg.p.c = s7;
                        arg.p.d = r3;
                        b38 += 0xB38;
                        __asm__ volatile("" : "+r"(fdd0), "+r"(b38)); /* DEBT(ORDER): keep D_01B00B38 addiu ahead of arg.p.a store and D_01B0FDD0 addiu */
                        arg.p.a = v0;
                        fdd0 -= 560;
                        {
                            Args6 *a0p = p;
                            r3 = (u8 *)1;
                            __asm__ volatile("" : "+r"(a0p)); /* DEBT(ORDER): keep li v1,1 and move a0,s0 ahead of p->b/e/f stores */
                            p->b = b38;
                            p->e = fdd0;
                            p->f = r3;
                            func_01B0DA30(a0p);
                        }

                        {
                            arg.p.a = s5;
                            r3 = D_01B008C0;
                            p->b = s3;
                            p->c = c8f0;
                            {
                                Args6 *a0p = p;
                                arg.p.d = p590;
                                p->e = r3;
                                arg.p.f = s6;
                                func_01B0AA58(a0p);
                            }
                        }

                        {
                            Args6 *a0p = p;
                            r3 = (u8 *)D_01B0FDFC;
                            __asm__ volatile("" : "+r"(r3), "+r"(a0p)); /* DEBT(ORDER): keep D_01B0FDFC load and move a0,s0 before second func_01B0DA30 args */
                            arg.p.a = s + 0x6E0;
                            p->b = b38;
                            arg.p.d = r3;
                            arg.p.c = s5;
                            p->e = fdd0;
                            r3 = (u8 *)1;
                            p->f = r3;
                            func_01B0DA30(a0p);
                        }
                    }
                }

                *(u32 *)(s + 0x18) = 20;
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            break;
        case 20:
            *(u32 *)(s + 0x18) = 21;
            *(s32 *)(s + 0x20) = 10;
            /* fallthrough */
        case 21:
            if (*(s32 *)(s + 0x20) <= 0) {
                Args6 *p = &arg.p;
                u8 *s3 = s + 0x170;
                u8 *s2 = s + 0x1A0;
                u8 *s4 = s + 0xC80;

                arg.p.a = s3;
                p->b = D_01B00B18;
                func_01B08CA8(p);

                {
                    float f1 = -3.0f;
                    float f0 = 12.0f;
                    __asm__("" : "+f"(f0) : "f"(f1)); /* DEBT(ORDER): keep -3.0f in $f1 and 12.0f in $f0 ahead of s+0x190..0x19C float stores */
                    *(float *)(s + 0x19C) = 1.0f;
                    *(volatile float *)(s + 0x190) = f0;
                    *(volatile float *)(s + 0x198) = f1;
                    *(volatile float *)(s + 0x194) = f1;
                }

                arg.p.a = s2;
                p->b = D_01B00B18;
                func_01B08CA8(p);

                {
                    float f0 = 0.08f;
                    void *c = s + 0x3E0;
                    void *e = D_01B008C0;
                    *(float *)(s + 0x1C0) = 1.0f;
                    *(float *)(s + 0x1C4) = 1.0f;
                    *(float *)(s + 0x1C8) = 1.0f;
                    *(float *)(s + 0x1CC) = f0;
                    ((MsgAA58 *)p)->b = (ObjB *)D_01B00B18;
                    ((MsgAA58 *)&arg.p)->c = (ObjC *)c;
                    ((MsgAA58 *)&arg.p)->d = (ObjD *)s3;
                    ((MsgAA58 *)p)->e = (ObjE *)e;
                    ((MsgAA58 *)&arg.p)->f = (ObjF *)s2;
                    ((MsgAA58 *)&arg.p)->a = (ObjA *)s4;
                    func_01B0AA58(p);
                }

                {
                    void *d = D_01B0FDFC;
                    void *b_ = D_01B00B38;
                    void *a = s + 0x7E0;
                    void *e = D_01B0FDD0;
                    ((MsgDA30 *)&arg.p)->a = (ObjA *)a;
                    ((MsgDA30 *)p)->b = (ObjB *)b_;
                    ((MsgDA30 *)&arg.p)->c = (ObjC *)s4;
                    ((MsgDA30 *)&arg.p)->d = (ObjD *)d;
                    ((MsgDA30 *)p)->e = (ObjE *)e;
                    ((MsgDA30 *)p)->f = 3;
                    func_01B0DA30(p);
                }

                *(u32 *)(s + 0x18) = 30;
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            break;
        case 30:
            *(u32 *)(s + 0x18) = 31;
            *(s32 *)(s + 0x20) = 14;
            /* fallthrough */
        case 31:
            if (*(s32 *)(s + 0x20) <= 0) {
                triumphant_grasp_scale_start(s + 0x1750, s + 0x3E0, s + 0x170);
                *(u32 *)(s + 0x18) = 50;
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            break;
        case 50:
            *(s32 *)(s + 0x20) = 0x93;
            *(u32 *)(s + 0x18) = 51;
            /* fallthrough */
        case 51:
            if (*(s32 *)(s + 0x20) <= 0) {
                Args6 *p = &arg.p;
                u8 *s2 = s + 0x200;
                u8 *s3 = s + 0xDD0;

                arg.p.a = s2;
                p->b = D_01B00B18;
                func_01B08CA8(p);

                {
                    *(float *)(s + 0x220) = 1.0f;
                    *(float *)(s + 0x224) = 1.0f;
                    *(float *)(s + 0x228) = 1.0f;
                    *(float *)(s + 0x22C) = 0.17f;
                    ((MsgAA58 *)p)->b = (ObjB *)D_01B00B18;
                    ((MsgAA58 *)&arg.p)->c = (ObjC *)(s + 0x3E0);
                    ((MsgAA58 *)&arg.p)->d = (ObjD *)(s + 0x170);
                    ((MsgAA58 *)p)->e = (ObjE *)D_01B008C0;
                    ((MsgAA58 *)&arg.p)->f = (ObjF *)s2;
                    ((MsgAA58 *)&arg.p)->a = (ObjA *)s3;
                    func_01B0AA58(p);
                }

                {
                    void *d = D_01B0FDFC;
                    void *b_ = D_01B00B38;
                    void *a = s + 0x8E0;
                    void *e = D_01B0FDD0;
                    ((MsgDA30 *)&arg.p)->a = (ObjA *)a;
                    ((MsgDA30 *)p)->b = (ObjB *)b_;
                    ((MsgDA30 *)&arg.p)->c = (ObjC *)s3;
                    ((MsgDA30 *)&arg.p)->d = (ObjD *)d;
                    ((MsgDA30 *)p)->e = (ObjE *)e;
                    ((MsgDA30 *)p)->f = 4;
                    func_01B0DA30(p);
                }

                vec[0] = 0.0f;
                vec[1] = 0.0f;
                vec[2] = 0.0f;
                vec[3] = 0.0f;
                arg.ph.a = s + 0x7E0;
                arg.ph.b = vec;
                arg.ph.c = 20;
                func_01B0D9C0(&arg.ph);

                *(s32 *)(s + 0x20) = 10;
                {
                    u32 st = *(u32 *)(s + 0x18);
                    *(u32 *)(s + 0x18) = st + 1;
                }
            }
            break;
        case 52:
            if (*(s32 *)(s + 0x20) <= 0) {
                MsSetDamage(D_01B0073C, D_01B00748, 4);
                {
                    u32 st = *(u32 *)(s + 0x18);
                    *(u32 *)(s + 0x18) = st + 1;
                }
            }
            break;
        case 53:
            if ((*(u32 *)(s + 0x8C8) & 1) == 0) {
                u8 *s0 = s + 0x7E0;
                call_db88(s0);
                call_da80(s0);
                *(u32 *)(s + 0x18) = 10000;
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            break;
        case 10000:
            if (*(u32 *)(s + 0x11F8) == 20000) {
                call_4478(s + 0xF20);
                (*(u32 *)(s + 0x18))++;
            }
            break;
        case 10001:
            if (*(u32 *)(s + 0xFE8) == 20000) {
                u8 *s0 = s + 0x30;
                call_60b0(s0);
                call_5fa8(s0);
                call_ea88(a0->p00);
            }
            break;
    }
    (*(s32 *)(s + 0x20))--;
    (*(s32 *)(s + 0x1C))++;
}
