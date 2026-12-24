typedef unsigned char u8;

extern u8 g_target_group[];
extern u8 g_bg_light[];
extern u8 g_scene_root[];
extern u8 g_effect_root[];
extern void *g_effect_id;
extern void *g_caster_id;

extern void EgoTgts_init(void *msg);
extern void EgoBgVal_init(void *msg);
extern void EgoBgVal_start_fade(void *msg);
extern void EgoBgVal_start_fade_with_threshold(void *msg);
extern void EgoListItm_unlink(void *msg);
extern int fn_sys_1bb3f0(void *a0, void *a1, int *a2, int *a3, int *a4);
extern float fn_sys_1aced8(void);
extern void rolling_thunder_burst_start(void *a0, void *a1, float farg);

typedef struct {
    void *a;
    void *b;
    void *c;
    void *d;
    u8 e;
    u8 pad[3];
} Msg3550_09726_p6_41f8;

typedef struct {
    void *a;
    void *b;
    float c;
} Msg79d0_09726_p6_41f8;

typedef struct {
    void *a;
    void *b;
    float c;
    float d;
} Msg7ab0_09726_p6_41f8;

static __inline__ void call_3550(void *a, void *b, void *c, void *d, u8 e) {
    Msg3550_09726_p6_41f8 m;
    m.a = a;
    m.b = b;
    m.c = c;
    m.d = d;
    m.e = e;
    EgoTgts_init(&m);
}

static __inline__ void call_78a0(void *a, void *b) {
    void *m[2];
    m[0] = a;
    m[1] = b;
    EgoBgVal_init(m);
}

static __inline__ void call_79d0(void *a, void *b, float c) {
    Msg79d0_09726_p6_41f8 m;
    m.a = a;
    m.b = b;
    m.c = c;
    EgoBgVal_start_fade(&m);
}

static __inline__ void call_7ab0(void *a, void *b, float c, float d) {
    Msg7ab0_09726_p6_41f8 m;
    m.a = a;
    m.b = b;
    m.c = c;
    m.d = d;
    EgoBgVal_start_fade_with_threshold(&m);
}

#include "../../types/Ovl9664B10.h"

typedef struct {
    u8 pad0[24];
    unsigned int state;
    float probs[8];
    int timer;
    int frame;
    int total;
    int counts[10];
    u8 slots[6][1488];
} Ovl9664Ctx_09726;

void ovl_09726_p6_41f8(void **arg) {
    Ovl9664Ctx_09726 *ctx = (Ovl9664Ctx_09726 *)arg[1];
    Ovl9664B10 *b10 = (Ovl9664B10 *)g_target_group;
    u8 *a50 = g_bg_light;
    int i;
    int dummy;
    void *m_end;

    switch (ctx->state) {
    case 0:
        call_3550(b10, g_scene_root, g_effect_id, 0, 1);
        call_78a0(a50, g_effect_root);
        *(float *)(a50 + 108) = 0.3f;
        *(float *)(a50 + 104) = 0.3f;
        *(float *)(a50 + 100) = 0.3f;
        *(float *)(a50 + 96) = 0.3f;
        *(float *)(a50 + 56) = 0.3f;
        *(float *)(a50 + 52) = 0.3f;
        *(float *)(a50 + 48) = 0.3f;
        call_79d0(a50, 0, 0.1f);
        ctx->state = 10;
    case 10:
        ctx->total = 0;
        for (i = 0; i < b10->count; i++) {
            int n = fn_sys_1bb3f0(g_caster_id, *(void **)(b10->items[i] + 84), &dummy, &dummy, &dummy);
            ctx->counts[i] = n;
            ctx->total += n;
        }
        {
            float total = (float)ctx->total;
            for (i = 0; i < b10->count; i++) {
                ctx->probs[i] = (float)ctx->counts[i] / total;
            }
        }
        for (i = 0; i < 6; i++) {
            *(int *)(ctx->slots[i] + 1420) = 255;
        }
        ctx->timer = 0;
        ctx->state += 1;
    case 11:
        if (ctx->timer-- > 0) {
            break;
        }
        i = ctx->total % 5;
        if (*(int *)(ctx->slots[i] + 1420) != 255) {
            break;
        }
        {
            float r = fn_sys_1aced8() - 0.99f;
            for (dummy = 0; dummy < b10->count - 1; dummy++) {
                if (r < ctx->probs[dummy]) break;
                r -= ctx->probs[dummy];
            }
            rolling_thunder_burst_start(ctx->slots[i], b10->items[dummy],
                        (fn_sys_1aced8() - 0.99f) * 0.4f + 0.8f);
            ctx->total -= 1;
            if (ctx->total == 0) {
                ctx->frame = 0;
                ctx->state += 1;
                break;
            }
            ctx->counts[dummy] -= 1;
            ctx->timer = 28;
            for (i = 0; i < b10->count; i++) {
                ctx->probs[i] = (float)ctx->counts[i] / (float)ctx->total;
            }
        }
        break;
    case 12:
        if (ctx->frame < 60) {
            break;
        }
        *(float *)(a50 + 108) = 1.0f;
        *(float *)(a50 + 104) = 1.0f;
        *(float *)(a50 + 100) = 1.0f;
        *(float *)(a50 + 96) = 1.0f;
        *(float *)(a50 + 56) = 1.0f;
        *(float *)(a50 + 52) = 1.0f;
        *(float *)(a50 + 48) = 1.0f;
        call_7ab0(a50, 0, 0.05f, 1.0f);
        ctx->state = 10000;
        break;
    case 10000:
        m_end = arg[0];
        EgoListItm_unlink(&m_end);
        break;
    }
    ctx->frame += 1;
}
