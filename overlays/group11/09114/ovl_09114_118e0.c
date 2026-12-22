#include "common.h"
#include "vu0.h"
#include "ovl_resident.h"


void func_01B118E0(void *dst, void *m1, void *m2) {
    void *r_dst = dst;
    void *r_m1 = m1;
    void *r_m2 = m2;

    DIntr();
    __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                     "lqc2     $vf27, 0(%1)\n"
                     "lqc2     $vf28, 16(%1)\n"
                     "lqc2     $vf29, 32(%1)\n"
                     "lqc2     $vf30, 48(%1)\n"
                     "vmulax.xyzw ACC, $vf27, $vf31x\n"
                     "vmadday.xyzw ACC, $vf28, $vf31y\n"
                     "vmaddaz.xyzw ACC, $vf29, $vf31z\n"
                     "vmaddw.xyzw $vf26, $vf30, $vf31w\n"
                     "lqc2     $vf31, 16(%0)\n"
                     "sqc2     $vf26, 0(%2)\n"
                     "vmulax.xyzw ACC, $vf27, $vf31x\n"
                     "vmadday.xyzw ACC, $vf28, $vf31y\n"
                     "vmaddaz.xyzw ACC, $vf29, $vf31z\n"
                     "vmaddw.xyzw $vf26, $vf30, $vf31w\n"
                     "lqc2     $vf31, 32(%0)\n"
                     "sqc2     $vf26, 16(%2)\n"
                     "vmulax.xyzw ACC, $vf27, $vf31x\n"
                     "vmadday.xyzw ACC, $vf28, $vf31y\n"
                     "vmaddaz.xyzw ACC, $vf29, $vf31z\n"
                     "vmaddw.xyzw $vf26, $vf30, $vf31w\n"
                     "lqc2     $vf31, 48(%0)\n"
                     "sqc2     $vf26, 32(%2)\n"
                     "vmulax.xyzw ACC, $vf27, $vf31x\n"
                     "vmadday.xyzw ACC, $vf28, $vf31y\n"
                     "vmaddaz.xyzw ACC, $vf29, $vf31z\n"
                     "vmaddw.xyzw $vf26, $vf30, $vf31w\n"
                     "sqc2     $vf26, 48(%2)"
                     :
                     : "r"(r_m2), "r"(r_m1), "r"(r_dst)
                     : "memory");
    EIntr();
}
