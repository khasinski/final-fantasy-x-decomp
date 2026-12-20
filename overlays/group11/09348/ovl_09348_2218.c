#include "p9_camera.h"
#include "particle_part_scene.h"

#include "ovl_resident.h"
#include "vu0.h"
static inline void copy_vec(void *src, void *dst)
{
    __asm__ volatile("lq $7, 0(%0)" : : "r"(src) : "$7", "memory");
    MMI_COPY_SQ_A3(dst);
}

extern PartScene9348 *D_01B0AB88;

extern void func_01B07CE8(int);
extern P9Camera *func_01B08018(int);

void func_01B02218(void)
{
    PartScene9348 *s = D_01B0AB88;
    P9Camera *p;

    func_01B07CE8(0);
    p = func_01B08018(0);
    p->useTransform = 1;
    func_002DD128(p);
    func_002DD318(p, p, s->f1840);
    copy_vec(s->vec1540, p->transform.m[3]);
}
