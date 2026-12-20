#include "p8_types.h"

typedef struct {
    float f[4];
} Vec4Q_09209;

typedef struct {
    P8PObj items[8];
    u8 pad980[0x70];
    Vec4Q_09209 vec9F0;
    u8 padA00[0x5878];
    float f6278;
} Ovl09209State_01b036e8;

extern u8 D_01B0BC30[];
extern Ovl09209State_01b036e8 *D_01B0BD58;

extern void func_01B07648(void *, void *, int, int, int, int, float);

static inline void copy_vec(void *dst, void *src)
{
    __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(dst), "r"(src) : "$7", "memory");
}

void func_01B036E8(void)
{
    P8PObj *it = &D_01B0BD58->items[4];
    Ovl09209State_01b036e8 *s = D_01B0BD58;

    func_01B07648(D_01B0BC30, it, 4, 0, 0, 0, 0.12f);
    copy_vec(&s->items[4].trans.f, &s->vec9F0);
    it->rot.v.y = s->f6278;
    it->offset.v.z = 95.0f;
    it->trans.f[1] -= 1.0f;
}
