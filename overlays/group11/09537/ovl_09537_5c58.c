#include "ovl_resident.h"
#include "externs.h"
typedef unsigned char u8;

typedef struct {
    u8 pad00[0x54];
    int w54;
    u8 pad58[0x48];
} OvlItem_09537_5c58;

typedef struct {
    u8 pad00[0x20];
    OvlItem_09537_5c58 items[8];
    int count;
} OvlG7B0;

typedef struct {
    u8 pad00[0x5A0];
    u8 s5A0[0x20];
    float v5C0[3];
    float f5CC;
    u8 pad5D0[0x540];
    float fB10;
    float fB14;
    int idx;
    int state;
    OvlItem_09537_5c58 *pB20;
    u8 sB24[0x3C];
} OvlSlot_09537_5c58;

typedef struct {
    u8 pad00[0x18];
    unsigned int state;
    float farr1C[8];
    int w3C;
    int w40;
    int arr44[8];
    u8 pad64[0x0C];
    OvlSlot_09537_5c58 slots[6];
} OvlMainState;

typedef struct {
    int w00;
    void *p04;
} OvlTask_09537_5c58;

typedef struct {
    void *p00;
    void *p04;
    void *p08;
    void *p0C;
} OvlArgs16;

typedef struct {
    void *p00;
    void *p04;
    void *p08;
    void *p0C;
    void *p10;
    void *p14;
} OvlArgs10;

typedef struct {
    void *p00;
    void *p04;
    int w08;
    int w0C;
    u8 b10;
} OvlArgs5d78;

extern void *g_effect_oef2;
extern int g_effect_id;
extern u8 g_task_tag[];
extern OvlG7B0 g_target_group;

extern void fire_fury_burst_task(void);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern void EgoChr_get_optpos17_thunk(void *);
extern void EgoSe_init(void *);
extern void EgoSe_start_thunk(void *);
extern void EgoTgts_init(void *);
extern void MsEffectEndMotion(int, int);

void fire_fury_burst_start(OvlSlot_09537_5c58 *st, OvlItem_09537_5c58 *item, float scale)
{
    OvlArgs16 args;
    OvlArgs10 args10;

    args.p00 = st;
    args.p04 = fire_fury_burst_task;
    args.p08 = st;
    EgoTask_init(&args);

    args.p00 = g_task_tag;
    args.p04 = st;
    EgoTaskTag_push_back(&args);

    args.p00 = st->s5A0;
    args.p04 = g_scene_root;
    EgoVec_init(&args);

    args.p00 = item;
    args.p04 = st->v5C0;
    EgoChr_get_optpos17_thunk(&args);

    {
        void *p370 = g_effect_oef2;
        OvlArgs10 *a10 = &args10;
        st->f5CC = 1.0f;
        *(volatile void **)&a10->p04 = g_scene_root;
        *(volatile void **)&a10->p08 = g_root_mat;
        args10.p0C = st->s5A0;
        args10.p00 = st->sB24;
        args10.p10 = p370;
        args10.p14 = 0;
        EgoSe_init(a10);
    }

    args.p00 = st->sB24;
    args.p04 = 0;
    EgoSe_start_thunk(&args);

    st->fB14 = scale;
    st->pB20 = item;
    st->fB10 = 0.0f;
    st->idx = 0;
    st->state = 0;
}

void fire_fury_scene_task(OvlTask_09537_5c58 *task)
{
    OvlArgs5d78 args;
    int tmp;
    int x;
    OvlMainState *st;
    OvlG7B0 *g7b0;
    int i;
    int r;
    float rnd;
    float inv;

    st = (OvlMainState *)task->p04;
    g7b0 = &g_target_group;
    switch (st->state) {
    case 0:
        args.p00 = g7b0;
        args.p04 = g_scene_root;
        args.w08 = g_effect_id;
        args.w0C = 0;
        args.b10 = 1;
        EgoTgts_init(&args);
        st->state = 10;
        /* fallthrough */
    case 10:
        st->w40 = 0;
        for (i = 0; i < g7b0->count; i++) {
            r = MsGetDamageInfo(g_caster_id, *(int *)((u8 *)g7b0 + i * sizeof(OvlItem_09537_5c58) + 0x74), &tmp, &tmp, &tmp);
            st->arr44[i] = r;
            st->w40 += r;
        }
        inv = (float)st->w40;
        for (i = 0; i < g7b0->count; i++) {
            st->farr1C[i] = (float)st->arr44[i] / inv;
        }
        for (i = 0; i < 6; i++) {
            *(int *)((u8 *)st + i * sizeof(OvlSlot_09537_5c58) + 0xB8C) = 0xFF;
        }
        st->w3C = 0;
        st->state++;
        /* fallthrough */
    case 11:
        if (st->w3C-- <= 0) {
            i = st->w40 % 5;
            if (*(int *)((u8 *)st + i * sizeof(OvlSlot_09537_5c58) + 0xB8C) == 0xFF) {
                rnd = frnd() - 0.99f;
                for (tmp = 0; tmp < g7b0->count - 1 && !(rnd < st->farr1C[tmp]); tmp++) {
                    rnd -= st->farr1C[tmp];
                }
                fire_fury_burst_start(&st->slots[i], &g7b0->items[tmp], (frnd() - 0.99f) * 0.4f + 0.8f);
                if (--st->w40 == 0) {
                    MsEffectSetMotion(g_caster_id, 0x6A);
                    st->state = 10000;
                } else {
                    st->arr44[tmp]--;
                    st->w3C = 20;
                    for (i = 0; i < g7b0->count; i++) {
                        st->farr1C[i] = (float)st->arr44[i] / (float)st->w40;
                    }
                }
            }
        }
        break;
    case 10000:
        if (MsEffectCheckMotion(g_caster_id)) {
            MsEffectEndMotion(g_caster_id, 0);
            x = task->w00;
            EgoListItm_unlink(&x);
        }
        break;
    }
}
