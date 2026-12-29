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

void EgoTgts_visit_fall(EgoShortVisit *visit) {
    EgoFloat4 pos;

    EgoVisitShortChildren(visit);

    if (visit->done & 1) {
        TargetGroup *group = (TargetGroup *)visit->cur;
        Target *it;
        s32 i;
        if (group->flags & TARGETS_FOLLOW_GROUP) {
            it = group->targets;
            for (i = 0; i < group->count; i++, it++) {
                sceVu0CopyVector(&it->position.v, &group->positions[i]);
            }
        }
        if (group->flags & TARGETS_FALL) {
            it = group->targets;
            for (i = 0; i < group->count; i++, it++) {
                float vel;
                float ground;
                if (it->flags & TARGET_LANDED) {
                    continue;
                }
                it->fallSpeed += group->gravity;
                ego_chr_get_ground_pos(&it->character, &pos);
                pos.x = it->position.v.y;
                if (it->bounces <= 0) {
                    pos.y -= MsGetChrHeight(it->character.id) * 0.5f;
                } else {
                    if (MsGetChrFly(it->character.id) != 0) {
                        pos.y += MsGetChrBtlPosHeight(it->character.id);
                    }
                }
                vel = it->fallSpeed;
                if (vel >= 0.0f && (ground = pos.y, pos.x + vel >= ground)) {
                    if (it->bounces > 0) {
                        it->position.v.y = ground;
                        it->flags |= TARGET_LANDED;
                    } else {
                        float t = (ground - it->position.v.y) / vel;
                        it->bounces++;
                        it->fallSpeed = vel * -0.22f;
                        it->position.v.y = ground - vel * t;
                        if (it->bounces > 0) {
                            ego_chr_get_yaw16(&it->character, &it->rotation.v);
                            MsSetDamage(g_caster_id, it->character.id, 0);
                        }
                    }
                } else {
                    if (it->bounces <= 0) {
                        it->rotation.v.y += it->spin;
                    }
                    it->position.v.y += vel;
                }
            }
        }
    }
}

void EgoTgts_push_front(EgoAppendChildArg *visit) {
    EgoAppendChild(visit);
}
