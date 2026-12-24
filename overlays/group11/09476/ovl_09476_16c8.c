#include "vu0.h"
#include "common.h"
#include "ovl_resident.h"

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x08];
    float fD0;
    float fD4;
    float fD8;
    float fDC;
} Ovl09476Obj;

extern u8 g_particle_mgr[];

extern void particle_mgr_start(void *, void *, int, int, float, int, int);
extern Ovl09476Obj *particle_obj_pool_alloc(void);

void wakizashi_wave_trail_cb(Ovl09476Obj *s1)
{
    Ovl09476Obj *s0 = particle_obj_pool_alloc();

    if (s0 != 0) {
        float r = (op_random_p(1.0f) + 0.5f) * 0.02f;
        particle_mgr_start(g_particle_mgr, s0, 4, 0, r, 0, 0);
        {
            u_long128 *dst = (u_long128 *)&s0->fD0;
            u_long128 *src;
            src = (u_long128 *)&s1->fD0;
            MMI_COPY_VEC_A3(dst, src);
        }
        s0->fD4 -= 1.0f;
        s0->fC4 = s1->fC4;
    }
}
