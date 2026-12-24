#define TARGET_GROUP_SPECIAL_CENTER
#include "target_group.h"
#include "p6_short_visit.h"

typedef struct {
    EgoNode *obj;
    EgoNode *parent;
} EgoNodeAttachArg;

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

void EgoTgts_visit_fall(EgoShortVisit *a0) {
    float pos[4];
    EgoNode *s2 = a0->cur;

    if (s2->mark == a0->mark) {
        a0->done = 0;
    } else {
        EgoNode *s0 = s2->last;
        while (s0 != s2) {
            a0->cur = s0;
            s0 = s0->prev;
            a0->cur->klass->methods[EGO_NODE_VISIT].visitShort(a0);
        }
        a0->cur = s2;
        s2->mark = a0->mark;
        a0->done = 1;
    }

    if (a0->done & 1) {
        TargetGroup *o = (TargetGroup *)a0->cur;
        Target *it;
        s32 i;
        if (o->flags & 2) {
            it = o->targets;
            for (i = 0; i < o->count; i++, it++) {
                sceVu0CopyVector(&it->position.v, &o->positions[i]);
            }
        }
        if (o->flags & 4) {
            it = o->targets;
            for (i = 0; i < o->count; i++, it++) {
                float vel;
                float ground;
                if (it->age & 1) {
                    continue;
                }
                it->f280 += o->f1714;
                call_3bb0(&it->character, pos);
                pos[0] = it->position.v.y;
                if (it->h284 <= 0) {
                    pos[1] -= MsGetChrHeight(it->character.id) * 0.5f;
                } else {
                    if (MsGetChrFly(it->character.id) != 0) {
                        pos[1] += MsGetChrBtlPosHeight(it->character.id);
                    }
                }
                vel = it->f280;
                if (vel >= 0.0f && (ground = pos[1], pos[0] + vel >= ground)) {
                    if (it->h284 > 0) {
                        it->position.v.y = ground;
                        it->age |= 1;
                    } else {
                        float t = (ground - it->position.v.y) / vel;
                        it->h284++;
                        it->f280 = vel * -0.22f;
                        it->position.v.y = ground - vel * t;
                        if (it->h284 > 0) {
                            call_3cc8(&it->character, &it->rotation.v);
                            MsSetDamage(g_caster_id, it->character.id, 0);
                        }
                    }
                } else {
                    if (it->h284 <= 0) {
                        it->rotation.v.y += it->w288;
                    }
                    it->position.v.y += vel;
                }
            }
        }
    }
}

void EgoTgts_push_front(EgoNodeAttachArg *a0) {
    EgoNode *v0 = a0->obj;
    EgoNode *a1 = a0->parent;
    a1->next = v0;
    v0->count++;
    a1->prev = v0->last;
    v0->last->next = a1;
    v0->last = a1;
    a1->parent = v0;
}
