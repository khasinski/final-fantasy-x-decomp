#include "ovl_resident.h"
typedef unsigned char u8;

typedef struct {
    u8 pad00[0x54];
    int w54;
    u8 pad58[0x48];
} OvlItem_09455_4050;

typedef struct {
    u8 pad00[0x20];
    OvlItem_09455_4050 items[8];
    int count;
} OvlG9D0;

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
} OvlG910;

typedef struct {
    u8 pad00[0x58C];
    int w58C;
    u8 pad590[0x40];
} OvlSlot_09455_4050;

typedef struct {
    u8 pad00[0x18];
    unsigned int state;
    float farr1C[8];
    int w3C;
    int w40;
    int w44;
    int arr48[8];
    u8 pad68[0x08];
    OvlSlot_09455_4050 slots[6];
} OvlState_09455_4050;

typedef struct {
    int w00;
    OvlState_09455_4050 *p04;
} OvlTask_09455_4050;

typedef union {
    struct {
        void *p00;
        void *p04;
        int w08;
        int w0C;
        u8 b10;
    } a;
    struct {
        void *p00;
        void *p04;
        float f08;
        float f0C;
    } b;
} OvlArgs;

extern OvlG9D0 g_target_group;
extern OvlG910 g_bg_light;
extern int g_effect_id;
extern int g_caster_id;
extern u8 g_scene_root[];
extern u8 g_effect_root[];

extern void EgoTgts_init(void *);
extern void EgoBgVal_init(void *);
extern void EgoBgVal_start_fade(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void heat_blaster_burst_start(void *, void *, float);
extern void MsEffectEndMotion(int, int);
extern void EgoListItm_unlink(void *);

void fira_fury_scene_task(OvlTask_09455_4050 *task)
{
    OvlArgs args;
    int tmp;
    int x;
    OvlState_09455_4050 *st;
    OvlG9D0 *g9d0;
    OvlG910 *g910;
    int i;
    int r;
    float rnd;
    float inv;

    st = task->p04;
    g9d0 = &g_target_group;
    g910 = &g_bg_light;
    switch (st->state) {
    case 0:
        args.a.p00 = g9d0;
        args.a.p04 = g_scene_root;
        args.a.w08 = g_effect_id;
        args.a.w0C = 0;
        args.a.b10 = 1;
        EgoTgts_init(&args);

        args.b.p00 = g910;
        args.b.p04 = g_effect_root;
        EgoBgVal_init(&args);

        g910->f6C = 0.5f;
        g910->f68 = 0.5f;
        g910->f64 = 0.5f;
        g910->f60 = 0.5f;
        g910->f38 = 0.5f;
        g910->f34 = 0.5f;
        g910->f30 = 0.5f;
        args.b.p00 = g910;
        args.b.p04 = 0;
        args.b.f08 = 0.1f;
        EgoBgVal_start_fade(&args);
        st->state = 10;
        /* fallthrough */
    case 10:
        st->w44 = 0;
        for (i = 0; i < g9d0->count; i++) {
            r = MsGetDamageInfo(g_caster_id, *(int *)((u8 *)g9d0 + i * sizeof(OvlItem_09455_4050) + 0x74), &tmp, &tmp, &tmp);
            st->arr48[i] = r;
            st->w44 += r;
        }
        inv = (float)st->w44;
        for (i = 0; i < g9d0->count; i++) {
            st->farr1C[i] = (float)st->arr48[i] / inv;
        }
        for (i = 0; i < 6; i++) {
            *(int *)((u8 *)st + i * sizeof(OvlSlot_09455_4050) + 0x5FC) = 0xFF;
        }
        st->w3C = 0;
        st->state++;
        /* fallthrough */
    case 11:
        if (st->w3C-- <= 0) {
            i = st->w44 % 5;
            if (*(int *)((u8 *)st + i * sizeof(OvlSlot_09455_4050) + 0x5FC) == 0xFF) {
                rnd = frnd() - 0.99f;
                for (tmp = 0; tmp < g9d0->count - 1 && !(rnd < st->farr1C[tmp]); tmp++) {
                    rnd -= st->farr1C[tmp];
                }
                heat_blaster_burst_start(&st->slots[i], &g9d0->items[tmp], (frnd() - 0.99f) * 0.4f + 0.8f);
                if (--st->w44 == 0) {
                    MsEffectSetMotion(g_caster_id, 0x6A);
                    st->w40 = 0;
                    st->state++;
                } else {
                    st->arr48[tmp]--;
                    st->w3C = 22;
                    for (i = 0; i < g9d0->count; i++) {
                        st->farr1C[i] = (float)st->arr48[i] / (float)st->w44;
                    }
                }
            }
        }
        break;
    case 12:
        if (st->w40 >= 40) {
            g910->f30 = g910->f34 = g910->f38 = g910->f60 = g910->f64 = g910->f68 = g910->f6C = 1.0f;
            args.b.p00 = g910;
            args.b.p04 = 0;
            args.b.f08 = 0.05f;
            args.b.f0C = 1.0f;
            EgoBgVal_start_fade_with_threshold(&args);
            st->state = 10000;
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
    st->w40++;
}
