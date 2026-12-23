#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern float D_01B00850;
extern float D_01B00854;
extern u8 *D_01B00890;
extern u8 D_01B00A70[];
extern int D_01B00B28;
extern u8 D_01B00B40[];
extern char D_01B04A10[];

extern void yu_yevon_tail_genko_spawn_red(void *, void *, void *);
extern void yu_yevon_tail_genko_spawn_white(void *, void *, void *);
extern void anim_particle_pool_update(void *);
extern int anim_particle_pool_count_active(void *);
extern u8 *anim_particle_pool_draw(void *, void *, u8 *, float);
extern void func_01B02808(char *, ...);

int yu_yevon_s1_tail_genko_update(void)
{
    float pos[4];
    int i;

    sceVu0CopyVector(pos, D_01B00B40);
    D_01B00850 = (D_01B00850 < 1.0f) ? 1.0f : ((D_01B00850 > 50.0f) ? 50.0f : D_01B00850);
    D_01B00854 = (D_01B00854 < 1.0f) ? 1.0f : ((D_01B00854 > 50.0f) ? 50.0f : D_01B00854);

    for (i = 0; i < (int)D_01B00850; i++) {
        yu_yevon_tail_genko_spawn_red(D_01B00AB0, D_01B00A60, pos);
    }
    for (i = 0; i < (int)D_01B00854; i++) {
        yu_yevon_tail_genko_spawn_white(D_01B00AB0, D_01B00A64, pos);
    }
    anim_particle_pool_update(D_01B00AB0);
    D_01B00B28 = anim_particle_pool_count_active(D_01B00AB0);
    {
        u8 *p = D_01B00890;
        p = anim_particle_pool_draw(D_01B00AB0, D_01B00A70, p, 0.0f);
        D_01B00890 = p;
        if (p >= D_01B0088C + 0x100000) {
            func_01B02808(D_01B04A10);
        }
    }
    func_002DA610(0, 0);
    return 1;
}
