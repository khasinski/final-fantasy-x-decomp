#include "common.h"

#include "ovl_resident.h"
#include "externs.h"

extern void *D_01B00ED0;
extern u8 D_01B00EE0[];

extern void anim_particle_pool_init(void *, void *, s32);
extern void anim_particle_pool_set_forces(void *, s32, float, float);

void mega_death_wisp_pool_init(void)
{
    void *s0;
    void *a1;

    D_01B00E90 = op_oef2_a_get(D_01B009C0, 4, 0);
    func_002EF0D0(D_01B00EA0, 0, 0x30);
    *(s16 *)(D_01B00EA0 + 2) = 0x80;
    s0 = D_01B00EE0;
    a1 = D_01B00ED0;
    __asm__("" : "+r"(a1) : "r"(s0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    anim_particle_pool_init(s0, a1, 1000);
    anim_particle_pool_set_forces(s0, 0, 0.0f, 0.0f);
}
