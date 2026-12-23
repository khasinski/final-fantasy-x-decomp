#include "common.h"

typedef struct {
    u8 pad00[0xD0];
    u8 vD0[0x10];
    u8 padE0[0x24];
    void *p104;
} Sub24F0;

extern void effect_target_get_opt_pos(int, int, void *);

void blitz_ace_track_caster_opt8_once(Sub24F0 *o)
{
    effect_target_get_opt_pos(-1, 8, o->vD0);
    o->p104 = 0;
}
