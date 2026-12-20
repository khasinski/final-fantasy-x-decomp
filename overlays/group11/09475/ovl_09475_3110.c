#include "triangle_scene.h"

#include "ovl_resident.h"
extern u8 D_01B0FCB0[];
extern void func_01B03EF8(s32, float (*)[4]);
extern void func_01B05C58(void *, s32, s32);

void func_01B03110(TriangleActor *actor) {
    float base[4][4], transform[4][4], center[4];
    Selected *item = &D_01B0A068->selected[actor->selectionIndex];
    func_01B03EF8(0, base);
    func_002DCE38(transform, base, *item->matrix);
    __asm__ volatile("lqc2     $vf1, 0(%1)\n"
                     "lqc2     $vf2, 0(%2)\n"
                     "vadd.xyz $vf1, $vf1, $vf2\n"
                     "sqc2     $vf1, 0(%0)"
                     :
                     : "r"(center), "r"(*item->points[0]), "r"(*item->points[1])
                     : "memory");
    __asm__ volatile("lqc2     $vf1, 0(%0)\n"
                     "lqc2     $vf2, 0(%1)\n"
                     "vadd.xyz $vf1, $vf1, $vf2\n"
                     "sqc2     $vf1, 0(%0)"
                     :
                     : "r"(center), "r"(*item->points[2])
                     : "memory");
    {
        float count = 3.0f;
        s32 bits;
        __asm__ volatile("mfc1      %0, %2\n\t"
                         "lqc2      $vf1, 0(%1)\n\t"
                         "qmtc2     %0, $vf2\n\t"
                         "vdiv      Q, $vf0w, $vf2x\n\t"
                         "vwaitq\n\t"
                         "vmulq.xyz $vf1, $vf1, Q\n\t"
                         "sqc2      $vf1, 0(%1)"
                         : "=&r"(bits)
                         : "r"(center), "f"(count)
                         : "memory");
    }
    func_002DCE08(actor->position, transform, center);
    actor->position[3] = 1.0f;
    func_01B05C58(D_01B0FCB0, 0, 1);
    actor->update = 0;
}
