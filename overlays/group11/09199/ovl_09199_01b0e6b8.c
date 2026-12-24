#include "p6_short_visit.h"

#include "scene.h"
#include "ego_children.h"

extern int g_caster_id;
extern void sceVu0CopyVector(void *, void *);
extern void EgoChr_get_ground_pos_thunk(void *);
extern float MsGetChrHeight(s32);
extern s32 MsGetChrFly(s32);
extern s32 MsGetChrModelID(s32);
extern void EgoChr_get_yaw16_thunk(void *);
extern int MsSetDamage(int, int, int);

static inline void call_1998(void *a, void *b) {
    void *m[2];
    m[0] = a;
    m[1] = b;
    EgoChr_get_ground_pos_thunk(m);
}

static inline void call_1ab0(void *a, void *b) {
    void *m[2];
    m[0] = a;
    m[1] = b;
    EgoChr_get_yaw16_thunk(m);
}

void EgoTgts_visit_fall(EgoShortVisit *visit)
{
    float pos[4];

    EgoVisitShortChildren(visit);
    if (visit->done & 1) {
        void *object = visit->cur;
        TargetGroup *o = object;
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
                call_1998(&it->character, pos);
                pos[0] = it->position.v.y;
                if (it->h284 <= 0) {
                    pos[1] -= MsGetChrHeight(it->character.id) * 0.5f;
                } else {
                    if (MsGetChrFly(it->character.id) != 0 || MsGetChrModelID(it->character.id) == 4217) {
                        pos[1] += it->heightAboveGround;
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
                            call_1ab0(&it->character, &it->rotation.v);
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

void EgoTgts_push_front(EgoAppendChildArg *arg)
{
    EgoAppendChild(arg);
}
