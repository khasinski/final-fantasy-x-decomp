#include "attached_types.h"
#define AREA ((u8 *)0xa00000)
#define SNAP ((u8 *)0xc00000)
#define REPORT ((volatile u32 *)0xb00000)
#define AREA_SIZE 0x1800
extern void trial(P6Iter *), original(P6Iter *);
extern void run_seeded(void (*)(void), u32);
static u32 trace[8192], eventCount, rng, fixture;
static void note(u32 x) {
    trace[eventCount++] = x;
}
static void scalar(float x) {
    union {
        float f;
        u32 u;
    } t;
    t.f = x;
    note(t.u);
}
static void callback(void *arg) {
    note(15);
    note(((P6Iter *)arg)->mark);
}
static P6NodeVt vtable = {{0, 0, 0, 0, 0, 0, 0, callback}};
u32 hook_func_001ACEA0(void) {
    note(1);
    return rng = rng * 1664525u + 1013904223u;
}
float hook_func_001ACED8(void) {
    note(2);
    rng = rng * 1664525u + 1013904223u;
    return (rng >> 16) / 65536.0f;
}
void hook_func_01B041C8(SpriteSpawnBatch *b) {
    int i;
    note(3);
    note((u8 *)b->ring - AREA);
    note(b->n);
    for (i = 0; i < 2; i++) {
        b->out_p[i] = b->ring->p[i];
        b->out_n[i] = b->ring->n[i];
    }
}
void hook_func_01B04B40(P6Node **s) {
    note(4);
    note((u8 *)*s - AREA);
}
void hook_func_01B05AB8(JointPosition *q) {
    int i;
    note(5);
    note(q->joint);
    note((u8 *)q->character - AREA);
    for (i = 0; i < 4; i++)
        ((float *)q->out)[i] = fixture + i + 0.125f;
}
void hook_func_002DD128(float *m) {
    int i;
    note(6);
    for (i = 0; i < 16; i++)
        m[i] = i % 5 == 0;
}
static void mul(float *r, float *a, float *b) {
    int i, j, k;
    float tmp[16];
    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++) {
            float x = 0;
            for (k = 0; k < 4; k++)
                x += a[i * 4 + k] * b[k * 4 + j];
            tmp[i * 4 + j] = x;
        }
    for (i = 0; i < 16; i++) {
        r[i] = tmp[i];
        scalar(tmp[i]);
    }
}
void hook_func_01B04BA8(float *r, float *a, float *b) {
    note(7);
    mul(r, a, b);
}
void hook_func_002DCE38(float *r, float *a, float *b) {
    note(8);
    mul(r, a, b);
}
void hook_func_002DCE08(float *r, float *m, float *v) {
    int i;
    float tmp[4];
    note(9);
    for (i = 0; i < 4; i++)
        tmp[i] = v[0] * m[i] + v[1] * m[i + 4] + v[2] * m[i + 8] + v[3] * m[i + 12];
    for (i = 0; i < 4; i++) {
        r[i] = tmp[i];
        scalar(r[i]);
    }
}
void hook_func_002DD020(float *r, float *a, float *b) {
    int i;
    note(10);
    for (i = 0; i < 4; i++)
        r[i] = a[i] + b[i];
}
void *hook_func_002CD590(void *data, SpriteDraw *s) {
    note(11);
    note((u8 *)data - AREA);
    note(s->color);
    note((u32)s->packet);
    return (u8 *)s->packet + 32;
}
static void init(unsigned k) {
    int i, j, t;
    P6Iter *a = (P6Iter *)AREA;
    State *s = (State *)(AREA + 0x100);
    P5Chr *attached = (P5Chr *)(AREA + 0x300);
    P6Node *child = (P6Node *)(AREA + 0x400);
    fixture = k;
    rng = k * 21 + 7;
    eventCount = 0;
    for (i = 0; i < AREA_SIZE; i++)
        AREA[i] = 0;
    for (i = 0; i < 4096; i++)
        SIN_TABLE[i] = (int)(i % 31 - 15) / 16.0f;
    for (i = 0; i < 16; i++)
        D_01B00810[i] = D_01B00850[i] = (i % 5 == 0);
    D_01B00048 = (void *)0x81800;
    a->cur = (P6Node *)s;
    a->mark = 1;
    a->cur->mark = (k % 9 == 0);
    a->cur->last = (k & 2) ? child : a->cur;
    child->prev = a->cur;
    child->vt = &vtable;
    attached->p00 = &vtable;
    s->attached = attached;
    s->finished = (k % 5 == 0);
    s->live = k % 3;
    s->cooldown = (k % 3 == 0);
    for (t = 0; t < 2; t++) {
        SpriteAnimation *anim = (SpriteAnimation *)(AREA + 0x1000 + t * 0x100);
        s->anims[t] = anim;
        anim->count = 2;
        for (i = 0; i < 2; i++) {
            anim->frames[i].dur = 256 + i * 64;
            anim->frames[i].off = 0x30 + i * 12;
        }
        s->ring.p[t] = (SpriteParticle *)(AREA + 0x600 + t * 0x200);
        s->ring.n[t] = (k + t) % 4;
        for (i = 0; i < s->ring.n[t]; i++) {
            SpriteParticle *p = &s->ring.p[t][i];
            p->active = (k + i) & 1;
            p->animationIndex = i & 1;
            p->rot = i * 3456 + k * 84;
            p->anim.frame = (i + k) % 3;
            p->baseScale = .3f;
            p->growth = (i & 1) ? .8f : .65f;
            p->vy = i * .15f;
            for (j = 0; j < 4; j++)
                p->pos[j] = i + j + k / 8.0f;
        }
    }
}
static int valid(void) {
    return eventCount < sizeof(trace) / sizeof(trace[0]);
}

static void invoke_trial(void) {
    trial((P6Iter *)AREA);
}
static void invoke_original(void) {
    original((P6Iter *)AREA);
}

#define trial invoke_trial
#define original invoke_original
#include "compare_effect.inc.c"
