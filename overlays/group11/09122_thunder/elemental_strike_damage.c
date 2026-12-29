/* EE Battle-Effect Overlay: group 0x11, file 09122 (shared by 9122, 9123)
 * .text: 0x01B01388..0x01B01408 (1 function, 128B).
 */
#include "shared/ego/task_and_control_init.h"
#include "families/elemental_spells/elemental_spell.h"
#include "shared/battle/resident_api.h"

extern int g_caster_id;

void ego_multi_hit_strike_damage_task_012s(EgoTaskCall *msg)
{
    ElementalSpell *eff = msg->context;
    float t;

    t = eff->elapsed + (1.0f / 30.0f);
    eff->elapsed = t;
    if (eff->state == 0 && t >= 0.12f) {
        MsSetDamage(g_caster_id, -5, 0);
        ego_task_unlink(msg->task);
    }
}
