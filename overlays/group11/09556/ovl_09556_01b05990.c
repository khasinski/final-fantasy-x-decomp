#include "p8_particle_setup.h"
/* WIP for PAL overlay 09556 at 0x01B05990. */
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x18];
    u32 state; /* 0x0018 */
    u32 pad1C;
    float v20[4]; /* 0x0020 */
    u8 pad30[0x10];
    float v40[4]; /* 0x0040 */
    s32 frame;    /* 0x0050 */
    s32 timer;    /* 0x0054 */
    u8 pad58[0x08];
    u8 sub60[0x20]; /* 0x0060 */
    u8 sub80[0x54]; /* 0x0080 */
    s32 wD4;        /* 0x00D4 */
    u8 padD8[0x4C8];
    u8 sub5A0[0x54]; /* 0x05A0 */
    s32 w5F4;        /* 0x05F4 */
    s32 w5F8;        /* 0x05F8 */
    u8 pad5FC[0x44];
    u8 sub640[0x20];  /* 0x0640 */
    float v660[4];    /* 0x0660 */
    u8 sub670[0x20];  /* 0x0670 */
    u8 sub690[0x10];  /* 0x0690 */
    u8 sub6A0[0x20];  /* 0x06A0 */
    float v6C0[4];    /* 0x06C0 */
    u8 sub6D0[0x20];  /* 0x06D0 */
    u8 sub6F0[0x10];  /* 0x06F0 */
    u8 sub700[0x20];  /* 0x0700 */
    u8 sub720[0x10];  /* 0x0720 */
    u8 sub730[0x150]; /* 0x0730 */
    u8 sub880[0x150]; /* 0x0880 */
    u8 sub9D0[0x150]; /* 0x09D0 */
    s32 wB20;         /* 0x0B20 */
    s32 wB24;         /* 0x0B24 */
    u8 padB28[0x08];
    u8 subB30[0x150]; /* 0x0B30 */
    s32 wC80;         /* 0x0C80 */
    s32 wC84;         /* 0x0C84 */
    u8 padC88[0x08];
    u8 subC90[0x40]; /* 0x0C90 */
    u8 subCD0[0x18]; /* 0x0CD0 */
    s32 wCE8;        /* 0x0CE8 */
    u8 padCEC[0x84];
    u8 subD70[0x310];  /* 0x0D70 */
    u8 sub1080[0x310]; /* 0x1080 */
    u8 sub1390[0x320]; /* 0x1390 */
    u8 sub16B0[0x320]; /* 0x16B0 */
    u8 sub19D0[0x300]; /* 0x19D0 */
    u8 sub1CD0[0x580]; /* 0x1CD0 */
    u8 sub2250[0x580]; /* 0x2250 */
    u8 sub27D0[0x10];  /* 0x27D0 */
} Obj5990;

typedef struct {
    void *p00;
    Obj5990 *obj;
} Arg5990;

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    u8 pad3C[0x24];
    float f60;
    float f64;
    float f68;
    float f6C;
} Obj0930;

typedef struct {
    void *p00;
    void *p04;
    void *p08;
    u8 b0C;
} Msg7D58;

typedef struct {
    void *p00;
    void *p04;
    void *p08;
    void *p0C;
    u8 b10;
} Msg67A8;

extern void *D_01B00500;
extern void *D_01B00508;
extern u8 D_01B006C0[];
extern u8 D_01B00908[];
extern Obj0930 D_01B00930;

struct AtelRumbleBank;
extern void func_01B07D58(void *m);
extern void EgoTgts_init(void *m);
extern void func_01B0B7B0(void *m);
extern void func_01B07460(void *m);
extern void func_01B0BC80(void *m);
extern void func_01B0C938(void *m);
extern void func_01B0E1F0(void *m);
extern s32 ego_chr_is_flying(s32 a0);
extern float MsGetChrWidth(s32 a0);
extern void func_01B0AAF8(void *m);
extern void EgoBgVal_start_fade(void *m);
extern void razzia_sandy_anim_start(void *a0, void *a1);
extern void razzia_lance_aura_start(void *a0, void *a1, s32 a2);
extern void razzia_lance_trail_start(void *a0, void *a1, s32 a2);
extern void razzia_slash_ring_start(void *a0, void *a1);
extern void razzia_slash_arc_start(void *a0, void *a1, void *a2, s32 a3, s32 t0);
extern void razzia_target_hit_start(void *a0, void *a1, void *a2, s32 a3);
extern void EgoBgVal_start_fade_with_threshold(void *m);

void razzia_scene_task(Arg5990 *arg)
{
    Obj5990 *o = arg->obj;
    float vec[4]; /* sp+0x00 */
    union {
        void *m1[6];   /* sp+0x10 */
        s32 w1[6];     /* sp+0x10 */
        float f1[6];   /* sp+0x10 */
        Msg7D58 m7d58; /* sp+0x10 */
        struct {
            u8 pad[0x10];
            Msg67A8 m2; /* sp+0x20 */
        } s2;
    } u;
    void *c0[1]; /* sp+0x40 */
    s32 s2_val;

retry:
    switch (o->state) {
    case 0: {
        void **p1;
        void *sub5a0 = o->sub5A0;
        u8 *s08e8;
        void *sub700;
        float *v20;
        void *sub640;
        float *v660;
        void *sub670;
        void *sub6a0;
        void *sub80;
        float *v6c0_tmp;
        u8 (*sub6d0_p1)[0x20];
        u8 (*sub6d0_p2)[0x20];
        float *v6c0;
        void *sub6d0;
        void *subc90;
        u8 *s630;
        /* DEBT(REG): Keep s690 in $18 to preserve the address through packet setup. */
        register u8 *s690 __asm__("$18");
        /* DEBT(REG): Keep s660 in $19 to keep the adjacent packet address live across calls. */
        register u8 *s660 __asm__("$19");
        {
            struct AtelRumbleBank *r = op_oef2_a_get(D_01B00500, 5, 0);
            sub640 = o->sub640;
            v660 = o->v660;
            TkSetVibrateStream(7, 0, r);
        }

        sub670 = o->sub670;
        sub700 = o->sub700;
        s08e8 = D_01B008E8;
        p1 = u.m1;
        p1[1] = s08e8;
        sub6a0 = o->sub6A0;
        sub80 = o->sub80;
        v6c0_tmp = o->v6C0;
        sub6d0_p1 = &o->sub6D0;
        u.m7d58.p08 = D_01B00508;
        u.m7d58.p00 = sub5a0;
        v20 = o->v20;
        u.m7d58.b0C = 0;
        func_01B07D58(p1);

        {
            Msg67A8 *p2 = &u.s2.m2;
            p2->p04 = s08e8;
            u.s2.m2.p00 = o->sub60;
            u.s2.m2.p08 = D_01B00508;
            sub6d0_p2 = sub6d0_p1;
            v6c0 = v6c0_tmp;
            sub6d0 = *sub6d0_p2;
            u.s2.m2.p0C = 0;
            u.s2.m2.b10 = 0;
            EgoTgts_init(p2);
        }

        subc90 = o->subC90;
        u.m1[0] = sub640;
        p1[1] = s08e8;
        func_01B0B7B0(p1);

        u.m1[0] = sub5a0;
        u.m1[1] = v660;
        func_01B079A0(p1);
        o->v660[3] = 1.0f;
        sceVu0CopyVector(o->v40, v660);

        u.m1[0] = sub670;
        p1[1] = s08e8;
        func_01B0B7B0(p1);

        u.m1[0] = sub5a0;
        u.m1[1] = o->sub690;
        func_01B07460(p1);

        u.m1[0] = sub700;
        p1[1] = s08e8;
        func_01B0BC80(p1);

        u.m1[0] = sub5a0;
        u.m1[1] = o->sub720;
        func_01B07CE8(p1);

        {
            void *sub730 = o->sub730;
            u.m1[5] = sub670;
            *(void *volatile *)&u.m1[0] = sub730;
            *(void *volatile *)&p1[1] = s08e8;
            *(void *volatile *)&p1[2] = D_01B006C0;
            u.m1[4] = sub700;
            u.m1[3] = sub640;
            func_01B0C938(p1);
        }

        {
            void *sub9d0 = o->sub9D0;
            void **a0r;
            p1[1] = s08e8;
            /* DEBT(ORDER): Complete the p1[1] store before preparing the next argument. */
            __asm__("");
            s630 = (u8 *)0x01B00000;
            s690 = (u8 *)0x01B00000;
            s660 = (u8 *)0x01B00000;
            /* DEBT(ORDER): Keep s630 and s690 and s660 live across the next packet setup step. */
            __asm__("" : "+r"(s630), "+r"(s690), "+r"(s660));
            s630 += 0x630;
            /* DEBT(ORDER): Keep s630 live across the next packet setup step. */
            __asm__("");
            u.m1[0] = sub9d0;
            s690 += 0x690;
            s660 += 0x660;
            p1[2] = s630;
            a0r = p1;
            /* DEBT(ORDER): Keep a0r live across the next packet setup step. */
            __asm__ volatile("" : "+r"(a0r));
            p1[3] = s690;
            p1[4] = s660;
            func_01B0E1F0(a0r);
        }
        {
            s32 w5f8 = o->w5F8;
            void *subb30 = o->subB30;
            /* DEBT(ORDER): Keep w5f8 live across the next packet setup step. */
            __asm__("" : "+r"(w5f8));
            o->wB24 = 0x58;
            /* DEBT(ORDER): Keep subb30 live across the next packet setup step. */
            __asm__("" : "+r"(subb30));
            o->wB20 = w5f8;
            u.m1[0] = subb30;
            p1[2] = s630;
            p1[3] = s690;
            p1[4] = s660;
            p1[1] = s08e8;
            func_01B0E1F0(p1);
        }
        {
            s32 tmp5f8 = o->w5F8;
            s32 c8c = 0x8C;
            void **a0r;
            o->wC84 = c8c;
            a0r = p1;
            o->wC80 = tmp5f8;
            {
                void *t6a0 = sub6a0;
                u.m1[0] = t6a0;
                p1[1] = s08e8;
                func_01B0B7B0(a0r);
            }
        }

        u.w1[2] = (ego_chr_is_flying(o->wD4) == 0);
        u.m1[0] = sub80;
        u.m1[1] = v6c0;
        func_01B07AB8(p1);
        o->v6C0[3] = 1.0f;

        u.m1[0] = sub6d0;
        p1[1] = s08e8;
        func_01B0B7B0(p1);

        u.m1[0] = sub80;
        u.m1[1] = o->sub6F0;
        func_01B07460(p1);

        {
            u.m1[0] = o->sub880;
            u.m1[3] = sub6a0;
            u.m1[4] = sub700;
            u.m1[5] = sub6d0;
            p1[1] = s08e8;
            p1[2] = D_01B006C0;
            func_01B0C938(p1);
        }

        sceVu0SubVector(v20, v6c0, v660);
        sceVu0Normalize(vec, v20);
        sceVu0ScaleVector(vec, vec, MsGetChrWidth(o->w5F4) * 3.0f);
        sceVu0SubVector(v20, v20, vec);

        p1[1] = D_01B00908;
        u.m1[0] = &D_01B00930;
        func_01B0AAF8(p1);

        *(volatile float *)&D_01B00930.f30 = 0.5f;
        u.m1[0] = &D_01B00930;
        *(volatile float *)&((float *)p1)[2] = 0.03f;
        *(volatile float *)&D_01B00930.f6C = 0.5f;
        *(volatile float *)&D_01B00930.f68 = 0.5f;
        *(volatile float *)&D_01B00930.f64 = 0.5f;
        *(volatile float *)&D_01B00930.f60 = 0.5f;
        *(volatile float *)&D_01B00930.f38 = 0.5f;
        *(volatile float *)&D_01B00930.f34 = 0.5f;
        u.m1[1] = 0;
        EgoBgVal_start_fade(p1);

        {
            void *p500 = D_01B00500;
            void *t640;
            p1[1] = s08e8;
            p1[2] = D_01B006C0;
            t640 = sub640;
            u.m1[3] = t640;
            u.m1[4] = p500;
            u.m1[0] = subc90;
            u.m1[5] = 0;
            func_01B0F0A0(p1);
        }

        {
            void *tc90 = subc90;
            u.m1[1] = 0;
            u.m1[0] = tc90;
            func_01B0F068(p1);
        }

        razzia_sandy_anim_start(o->subCD0, sub5a0);
        o->state = 10;
        goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
    }

    case 10:
        razzia_lance_aura_start(o->subD70, o->sub9D0, 0);
        razzia_lance_aura_start(o->sub1080, o->subB30, 1);
        o->timer = 0x2D;
        o->wCE8 = 0;
        o->state++;
        /* fallthrough */
    case 11:
        if (o->timer <= 0) {
            o->state = 30;
            goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;

    case 30: {
        void *sub6a0 = o->sub6A0;
        s2_val = ego_chr_is_flying(o->wD4);
        razzia_lance_trail_start(o->sub1390, o->sub9D0, 0);
        razzia_lance_trail_start(o->sub16B0, o->subB30, 1);
        razzia_slash_ring_start(o->sub19D0, o->sub730);
        razzia_slash_arc_start(o->sub1CD0, o->sub730, sub6a0, 0, s2_val);
        razzia_slash_arc_start(o->sub2250, o->sub730, sub6a0, 1, s2_val);
        razzia_target_hit_start(o->sub27D0, o->sub80, o->sub5A0, s2_val);
        o->wCE8 = 10000;
        o->timer = 0x3C;
        o->state++;
    }
        /* fallthrough */
    case 31:
        if (o->timer <= 0) {
            o->state = 60;
            goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;

    case 60:
        o->timer = 0;
        o->state = 61;
        /* fallthrough */
    case 61:
        if (o->timer <= 0) {
            Obj0930 *obj = &D_01B00930;
            float f1 = 1.0f;
            float f02 = 0.02f;
            void **p1;
            u.m1[0] = obj;
            p1 = u.m1;
            ((float *)p1)[2] = f02;
            ((float *)p1)[3] = f1;
            obj->f68 = f1;
            obj->f64 = f1;
            obj->f60 = f1;
            obj->f38 = f1;
            obj->f34 = f1;
            obj->f30 = f1;
            obj->f6C = f1;
            u.m1[1] = 0;
            EgoBgVal_start_fade_with_threshold(p1);
            o->state = 10000;
            goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;

    case 10000:
        s2_val = o->wCE8 & 0x4E20;
        if (s2_val) {
            c0[0] = arg->p00;
            EgoListItm_unlink(c0);
        }
        break;
    }

    o->timer--;
    o->frame++;
}
