/* 09522 state machine 2 (972 B). */
#include "common.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;
    int frame;
    int timer;
    u8 pad24[0x0C];
    u8 sub30[0x20];
    u8 sub50[0x54];
    int chr_id;
    u8 padA8[0x4C8];
    u8 sub570[0xA0];
    u8 sub610[0x20];
    u8 sub630[4];
    float f634;
    u32 w638;
    float f63c;
    u8 sub640[0x20];
    float f660;
    float f664;
    float f668;
    float f66c;
    u8 sub670[0x20];
    u8 sub690[0x160];
    u8 sub7f0[0x150];
    u8 sub940[0x100];
    u8 suba40[0x40];
    u8 suba80[0x10];
} OvlObj2;

typedef struct {
    void *w00;
    OvlObj2 *obj;
} OvlCtx2;

extern void *g_effect_oef2;
extern u8 g_root_pos[];
extern u8 g_bg_light[];
extern void *g_particle_cfg;

extern void EgoChr_init(void *);
extern void EgoTgts_init(void *);
extern void EgoChr_get_optpos17_grounded_thunk(void *);
extern float MsGetChrWidth(int);
extern void EgoNdPart_init(void *);
extern void EgoBgVal_init(void *);
extern void EgoBgVal_start_fade(void *);
extern void EgoSe_init(void *);
extern void EgoSe_start_thunk(void *);
extern void jecht_bomber_hit_start(void *, void *);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void EgoNode_detach(void *);
extern void EgoTgts_free(void *);
extern void EgoChr_detach_thunk(void *);
extern void EgoChr_restore_thunk(void *);

typedef struct {
    void *w0;
    u32 w1;
    float f2;
    float f3;
} Msg23F0F;

typedef struct {
    void *w0;
    void *w1;
    u32 w2;
} Msg23F0C;

void jecht_bomber_scene_task(OvlCtx2 *a0)
{
    OvlObj2 *s4 = a0->obj;
    u32 pad00[4];
    union {
        void *w[6];
        Msg23F0F f;
        Msg23F0C c;
        struct {
            void *w0;
            void *w1;
            void *w2;
            void *w3;
            void *w4;
            u32 w5;
        } d;
        struct {
            void *w0;
            void *w1;
            int w2;
            u8 b0c;
        } b;
        struct {
            void *pad10[4];
            struct {
                void *w0;
                void *w1;
                int w2;
                u32 w3;
                u8 b10;
            } a20;
        } s;
    } u;
    void *arg40;
    void *arg44;
    void *arg48;
    void *arg4c;
    void *arg50;
#define a10 u
#define a20 u.s.a20

    again:
    switch (s4->state) {
    case 0:
    {
        float w;
        void **p = a10.w;

        p[1] = g_scene_root;
        a10.b.w0 = s4->sub570;
        a10.b.w2 = g_caster_id;
        a10.b.b0c = 0;
        EgoChr_init(p);

        {
            void **p2 = (void **)&a20;
            p2[1] = g_scene_root;
            a20.w0 = s4->sub30;
            a20.w2 = g_caster_id;
            a20.w3 = 0;
            a20.b10 = 0;
            EgoTgts_init(p2);
        }

        a10.w[0] = s4->sub610;
        p[1] = g_scene_root;
        EgoVec_init(p);

        a10.w[1] = s4->sub630;
        ((Msg23F0C *)p)->w2 = 1;
        a10.w[0] = s4->sub50;
        EgoChr_get_optpos17_grounded_thunk(p);

        {
            float y = s4->f634;
            s4->f63c = 1.0f;
            y -= 0.5f;
            a10.w[0] = s4->sub670;
            p[1] = g_scene_root;
            s4->f634 = y;
            EgoIVec_init(p);
        }

        a10.w[0] = s4->sub50;
        a10.w[1] = s4->sub690;
        EgoChr_get_yaw16_thunk(p);

        a10.w[0] = s4->sub640;
        p[1] = g_scene_root;
        EgoVec_init(p);

        s4->f660 = 1.0f;
        s4->f664 = 1.0f;
        s4->f668 = 1.0f;
        w = MsGetChrWidth(s4->chr_id) * 0.1f * 0.7f;
        s4->f66c = w;
        if (w > 1.0f) {
            s4->f66c = 1.0f;
        }

        a10.w[0] = s4->sub7f0;
        p[2] = g_root_mat;
        a10.w[3] = s4->sub610;
        a10.w[4] = s4->sub670;
        a10.w[5] = s4->sub640;
        p[1] = g_scene_root;
        EgoStdMat_init(p);

        {
            void *d1fc = g_particle_cfg;
            void *b58 = g_effect_root;
            void *d1d0 = g_particle_heap_mgr;
            a10.w[3] = d1fc;
            a10.w[0] = s4->sub940;
            p[4] = d1d0;
            p[1] = b58;
            a10.w[2] = s4->sub7f0;
            a10.d.w5 = 0;
            EgoNdPart_init(p);
        }

        p[1] = g_effect_root;
        a10.w[0] = g_bg_light;
        EgoBgVal_init(p);

        *(volatile float *)(g_bg_light + 0x30) = 0.5f;
        a10.w[0] = g_bg_light;
        *(volatile float *)&((Msg23F0F *)p)->f2 = 0.03f;
        *(volatile float *)(g_bg_light + 0x6C) = 0.5f;
        *(volatile float *)(g_bg_light + 0x68) = 0.5f;
        *(volatile float *)(g_bg_light + 0x64) = 0.5f;
        *(volatile float *)(g_bg_light + 0x60) = 0.5f;
        *(volatile float *)(g_bg_light + 0x38) = 0.5f;
        *(volatile float *)(g_bg_light + 0x34) = 0.5f;
        a10.f.w1 = 0;
        EgoBgVal_start_fade(p);

        {
            void *v = *(void *volatile *)&g_effect_oef2; /* DEBT(FAKE): volatile read steers load order */
            *(void *volatile *)&p[1] = g_scene_root;
            a10.w[2] = s4->sub7f0;
            p[3] = g_root_pos;
            a10.w[4] = v;
            a10.w[0] = s4->suba40;
            a10.d.w5 = 0;
            EgoSe_init(p);
        }

        a10.w[0] = s4->suba40;
        a10.f.w1 = 0;
        EgoSe_start_thunk(p);

        jecht_bomber_hit_start(s4->suba80, s4->sub50);
        s4->state = 20;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    case 20:
        s4->timer = 45;
        s4->state = 21;
        /* fallthrough */

    case 21:
        if (s4->timer > 0) {
            break;
        }
        {
            u8 *v0 = g_bg_light;
            Msg23F0F *v1 = &a10.f;
            a10.w[0] = v0;
            v1->f2 = 0.03f;
            v1->f3 = 1.0f;
            *(float *)(v0 + 0x68) = 1.0f;
            *(float *)(v0 + 0x64) = 1.0f;
            *(float *)(v0 + 0x60) = 1.0f;
            *(float *)(v0 + 0x38) = 1.0f;
            *(float *)(v0 + 0x34) = 1.0f;
            *(float *)(v0 + 0x30) = 1.0f;
            *(float *)(v0 + 0x6C) = 1.0f;
            a10.f.w1 = 0;
            EgoBgVal_start_fade_with_threshold(v1);
        }
        s4->state = 10000;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */

    case 10000:
        arg40 = s4->sub30;
        EgoNode_detach(&arg40);
        arg44 = s4->sub30;
        EgoTgts_free(&arg44);
        arg48 = s4->sub570;
        EgoChr_detach_thunk(&arg48);
        arg4c = s4->sub570;
        EgoChr_restore_thunk(&arg4c);
        arg50 = a0->w00;
        EgoListItm_unlink(&arg50);
        break;
    }

    s4->timer--;
    s4->frame++;
}
