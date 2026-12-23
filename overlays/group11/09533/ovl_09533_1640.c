#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

struct Oef2Texture;
extern void *D_01B006C4;
extern struct Oef2Texture *D_01B00CB0;
extern void *D_01B00CB8;
extern u8 D_01B00CC0;
extern char D_01B037C8[];

extern int func_01B02BC0(char *, ...);

int ss_liki_bubble_init(void)
{
    func_01B02BC0(D_01B037C8);
    D_01B00CB0 = op_oef2_a_get(D_01B006C4, 4, 0);
    anim_particle_pool_init(&D_01B00CC0, D_01B00CB8, 100);
    anim_particle_pool_set_forces(&D_01B00CC0, 0, 0.0f, 0.0f);
    return 1;
}
