#include "common.h"

typedef struct {
    u8 pad00[0xD0];
    float posd0[4];
    u8 pade0[0x24];
    void *f104;
} SubObj9111;

extern int effect_get_caster_chr_id(void);
extern void effect_get_caster_bone_pos_indexed(int, void *);

void bribe_attach_caster_bone_cb(SubObj9111 *obj)
{
    effect_get_caster_bone_pos_indexed(effect_get_caster_chr_id(), obj->posd0);
    obj->f104 = 0;
}
