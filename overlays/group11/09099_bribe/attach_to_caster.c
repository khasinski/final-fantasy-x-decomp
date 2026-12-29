#include "shared/battle/effect_types.h"

extern int effect_get_caster_chr_id(void);
extern void effect_get_caster_bone_pos_indexed(int, void *);

void bribe_attach_caster_bone_cb(P8PObj *obj)
{
    effect_get_caster_bone_pos_indexed(effect_get_caster_chr_id(), obj->trans.f);
    obj->on_tick = 0;
}
