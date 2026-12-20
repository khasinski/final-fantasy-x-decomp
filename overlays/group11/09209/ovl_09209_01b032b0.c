#include "p8_types.h"

#include "../../types/Vec4Q.h"

typedef struct {
    P8PObj items[8];
    u8 pad980[0x60];
    Vec4Q vec9E0;
    Vec4Q vec9F0;
    u8 padA00[0x5878];
    float f6278;
    u8 pad627C[0x30];
    int idx62AC;
} Ovl09209State_01b032b0;

extern u8 D_01B0BC30[];
extern Ovl09209State_01b032b0 *D_01B0BD58;

extern void func_01B02FF0(void *);
extern void func_01B07648(void *, void *, int, int, int, int, float);

static inline void copy_vec(void *dst, void *src)
{
    __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(dst), "r"(src) : "$7", "memory");
}

void func_01B032B0(void)
{
    Ovl09209State_01b032b0 *s = D_01B0BD58;
    P8PObj *it = &s->items[s->idx62AC];

    func_01B07648(D_01B0BC30, it, s->idx62AC, 0, 0, 0, 0.18f);
    copy_vec(&it->trans.f, &s->vec9F0);
    it->rot.v.y = s->f6278;
    it->offset.v.z = 90.0f;
    it->trans.f[1] -= 1.0f;
}

void func_01B03350(void)
{
    P8PObj *it = &D_01B0BD58->items[1];
    Ovl09209State_01b032b0 *s = D_01B0BD58;

    func_01B07648(D_01B0BC30, it, 1, 0, 0, 0, 0.13f);
    copy_vec(&s->items[1].trans.f, &s->vec9E0);
    it->rot.v.y = s->f6278;
    it->offset.v.z = -5.0f;
    it->trans.f[1] -= 0.5f;
}

void func_01B033E8(P8PObj *it)
{
    func_01B02FF0(&it->trans.f);
}
