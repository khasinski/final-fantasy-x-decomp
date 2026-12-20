#include "particle_part_scene.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_LQ_A3(dst, src);
    MMI_COPY_SQ_A3(dst);
}

extern PartScene9348 *D_01B0AB88;
extern u8 D_01B0AA08[];
extern u8 D_01B0AA48[];

extern P8PObj *func_01B062B0(void *, P8PObj *, int, int, int, P8PObjFn, float);

void func_01B02738(void) {
    PartScene9348 *s = D_01B0AB88;
    P8PObj *obj;
    float f1840 = s->f1840;
    float y;

    obj = &s->parts.objects[3];
    func_01B062B0(D_01B0AA08, obj, 0, 0, 0, 0, 0.04f);
    copy_vec(obj->trans.f, s->vec1580);
    obj->rot.v.y = f1840;
    obj->trans.f[1] += 65.0f;

    obj = &s->parts.objects[5];
    func_01B062B0(D_01B0AA48, obj, 0, 0, 0, 0, 0.04f);
    copy_vec(obj->trans.f, s->vec1580);
    obj->rot.v.y = f1840;
    obj->trans.f[1] += 65.0f;

    s->phase = 0.0f;
    y = s->vec1540[1] + 1.5f;
    s->vec1540[1] = y;
    s->vec14E0[1] = y;
}
