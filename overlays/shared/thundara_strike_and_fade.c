#include "shared/ego/objects.h"
#include "families/elemental_spells/elemental_spell.h"
#include "shared/battle/resident_api.h"

extern int g_caster_id;
extern ModelLight g_bg_light;

void ego_multi_hit_strike_damage_fade_task_015s(EgoTaskCall *msg)
{
    ElementalSpell *eff = msg->context;
    float t;

    t = eff->elapsed + (1.0f / 30.0f);
    eff->elapsed = t;
    switch (eff->state) {
    case 0:
        if (t >= 0.15f) {
            u16 h;
            MsSetDamage(g_caster_id, -5, 0);
            h = eff->state;
            eff->state = h + 1;
        }
        break;
    case 1:
        if (t >= 1.0f) {
            g_bg_light.factors[0] = g_bg_light.factors[1] = g_bg_light.factors[2] = g_bg_light.factors[3] = 1.0f;
            g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] = 1.0f;
            ego_bg_val_start_fade_with_threshold(&g_bg_light, 0, 0.05f, 1.0f);
            ego_task_unlink(msg->task);
        }
        break;
    }
}
