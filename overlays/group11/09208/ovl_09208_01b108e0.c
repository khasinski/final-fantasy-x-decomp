#include "p6_short_visit.h"

struct Ctx108E0;

typedef struct {
    u8 pad00[0x54];
    s32 f54;
    u8 pad58[0x1B8];
    u32 f210;
    s32 f214;
    u8 pad218[0x28];
    float f240[4];
    u8 pad250[0x30];
    float f280;
    s16 f284;
    u16 f286;
    s32 f288;
    float f28C;
} Item108E0;

typedef struct EgoTgtsView {
    EgoClass *klass;
    struct EgoTgtsView *prev;
    struct EgoTgtsView *next;
    struct EgoTgtsView *tail;
    struct EgoTgtsView *head;
    struct EgoTgtsView *parent;
    u16 child_count;
    u8 flag_1a;
    u8 flag_1b;
    u8 pad1C[0x14];
    float vecs[9][4];
    Item108E0 items[8];
    u8 pad1540[0x1E0];
    s32 count;
    float gravity;
    u8 pad1728[0xC];
    u8 flags;
} EgoTgtsView;

typedef struct Ctx108E0 {
    EgoTgtsView *node;
    u8 dirty;
    u8 tick;
} Ctx108E0;

typedef struct {
    EgoTgtsView *obj;
    EgoTgtsView *parent;
} Arg10B80;

extern void *g_caster_id;
extern void sceVu0CopyVector(void *, void *);
extern void EgoChr_get_ground_pos_thunk(void *);
extern float MsGetChrHeight(s32);
extern s32 MsGetChrFly(s32);
extern float MsGetChrBtlPosHeight(s32);
extern void EgoChr_get_yaw16_thunk(void *);
extern void MsSetDamage(void *, s32, s32);

static inline void call_3bb0(void *a, void *b) {
    void *m[2];
    m[0] = a;
    m[1] = b;
    EgoChr_get_ground_pos_thunk(m);
}

static inline void call_3cc8(void *a, void *b) {
    void *m[2];
    m[0] = a;
    m[1] = b;
    EgoChr_get_yaw16_thunk(m);
}

void EgoTgts_visit_fall(Ctx108E0 *a0) {
    float pos[4];
    EgoTgtsView *s2 = a0->node;

    if (s2->flag_1a == a0->tick) {
        a0->dirty = 0;
    } else {
        EgoTgtsView *s0 = s2->head;
        while (s0 != s2) {
            a0->node = s0;
            s0 = s0->next;
            a0->node->klass->methods[EGO_NODE_VISIT].visitShort((EgoShortVisit *)a0);
        }
        a0->node = s2;
        s2->flag_1a = a0->tick;
        a0->dirty = 1;
    }

    if (a0->dirty & 1) {
        EgoTgtsView *o = a0->node;
        Item108E0 *it;
        s32 i;
        if (o->flags & 2) {
            it = o->items;
            for (i = 0; i < o->count; i++, it++) {
                sceVu0CopyVector(it->f240, o->vecs[i]);
            }
        }
        if (o->flags & 4) {
            it = o->items;
            for (i = 0; i < o->count; i++, it++) {
                float vel;
                float ground;
                if (it->f286 & 1) {
                    continue;
                }
                it->f280 += o->gravity;
                call_3bb0(it, pos);
                pos[0] = it->f240[1];
                if (it->f284 <= 0) {
                    pos[1] -= MsGetChrHeight(it->f54) * 0.5f;
                } else {
                    if (MsGetChrFly(it->f54) != 0) {
                        pos[1] += MsGetChrBtlPosHeight(it->f54);
                    }
                }
                vel = it->f280;
                if (vel >= 0.0f && (ground = pos[1], pos[0] + vel >= ground)) {
                    if (it->f284 > 0) {
                        it->f240[1] = ground;
                        it->f286 |= 1;
                    } else {
                        float t = (ground - it->f240[1]) / vel;
                        it->f284++;
                        it->f280 = vel * -0.22f;
                        it->f240[1] = ground - vel * t;
                        if (it->f284 > 0) {
                            call_3cc8(it, &it->f210);
                            MsSetDamage(g_caster_id, it->f54, 0);
                        }
                    }
                } else {
                    if (it->f284 <= 0) {
                        it->f214 += it->f288;
                    }
                    it->f240[1] += vel;
                }
            }
        }
    }
}

void EgoTgts_push_front(Arg10B80 *a0) {
    EgoTgtsView *v0 = a0->obj;
    EgoTgtsView *a1 = a0->parent;
    a1->prev = v0;
    v0->child_count++;
    a1->next = v0->head;
    v0->head->prev = a1;
    v0->head = a1;
    a1->parent = v0;
}
