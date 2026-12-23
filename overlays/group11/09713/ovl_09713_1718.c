#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u16 h00;
    u16 h02;
    u32 w04;
    u8 pad08[0x28];
} ObjA70;

extern ObjA70 D_01B00A70;
extern void *D_01B00AA0;
extern char D_01B049F8[];

extern void func_01B027D8(char *, ...);
extern void anim_particle_pool_init(void *, void *, int);
extern void anim_particle_pool_set_forces(void *, int, float, float);

int yu_yevon_s1_tail_genko_init(void)
{
    void **p60 = &D_01B00A60;
    void **p64 = &D_01B00A64;
    func_01B027D8(D_01B049F8);
    *p60 = op_oef2_a_get(D_01B0089C, 4, 0);
    *p64 = op_oef2_a_get(D_01B0089C, 4, 1);
    func_002EF0D0(&D_01B00A70, 0, 0x30);
    {
        u32 col = 0x80808080;
        D_01B00A70.w04 = col;
        D_01B00A70.h02 = 0x80;
    }
    anim_particle_pool_init(D_01B00AB0, D_01B00AA0, 500);
    anim_particle_pool_set_forces(D_01B00AB0, 0, 0.0f, 0.0f);
    return 1;
}
