#include "common.h"
#include "ovl_resident.h"

struct Oef2Texture;
extern void *D_01B007DC;
extern struct Oef2Texture *D_01B00FD0;
extern void *D_01B00FD4;
extern u8 D_01B00FE0;
extern char D_01B04060[];

extern int func_01B03408(char *, ...);
extern void anim_particle_pool_init(void *, void *, int);
extern void anim_particle_pool_set_forces(void *, int, float, float);

int geosgano_escape_tidus_bubble_init(void)
{
    func_01B03408(D_01B04060);
    D_01B00FD0 = op_oef2_a_get(D_01B007DC, 4, 2);
    anim_particle_pool_init(&D_01B00FE0, D_01B00FD4, 500);
    anim_particle_pool_set_forces(&D_01B00FE0, 0, 0.0f, 0.0f);
    return 1;
}
