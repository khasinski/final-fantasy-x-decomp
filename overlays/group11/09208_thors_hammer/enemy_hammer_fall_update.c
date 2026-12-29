#define TARGET_GROUP_SPECIAL_CENTER
#include "shared/ego/character/target_group.h"
#include "shared/ego/node/short_visit.h"
#include "enemy_hammer_scene_globals.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/ego/node/children.h"

extern int g_caster_id;
extern float MsGetChrHeight(s32);
extern float MsGetChrBtlPosHeight(s32);

void EgoTgts_visit_fall(EgoShortVisit *a0) {
    EgoFloat4 pos;

    EgoVisitShortChildren(a0);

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
                ego_chr_get_ground_pos(&it->character, &pos);
                pos.x = it->position.v.y;
                if (it->h284 <= 0) {
                    pos.y -= MsGetChrHeight(it->character.id) * 0.5f;
                } else {
                    if (MsGetChrFly(it->character.id) != 0) {
                        pos.y += MsGetChrBtlPosHeight(it->character.id);
                    }
                }
                vel = it->f280;
                if (vel >= 0.0f && (ground = pos.y, pos.x + vel >= ground)) {
                    if (it->h284 > 0) {
                        it->position.v.y = ground;
                        it->age |= 1;
                    } else {
                        float t = (ground - it->position.v.y) / vel;
                        it->h284++;
                        it->f280 = vel * -0.22f;
                        it->position.v.y = ground - vel * t;
                        if (it->h284 > 0) {
                            ego_chr_get_yaw16(&it->character, &it->rotation.v);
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

void EgoTgts_push_front(EgoAppendChildArg *a0) {
    EgoAppendChild(a0);
}
