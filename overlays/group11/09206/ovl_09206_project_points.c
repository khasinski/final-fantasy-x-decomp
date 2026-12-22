/* The transformation matrix is live in vf1 through vf4 on entry. */
void vu0_project_points(float *src, float *dst, int n)
{
    __asm__ volatile(
        ".set noreorder\n"
        "1:\n\t"
        "lqc2        $vf31, 0(%0)\n\t"
        "vmulax.xyzw ACC, $vf1, $vf31x\n\t"
        "vmadday.xyzw ACC, $vf2, $vf31y\n\t"
        "vmaddaz.xyzw ACC, $vf3, $vf31z\n\t"
        "vmaddw.xyzw $vf30, $vf4, $vf31w\n\t"
        "vdiv        Q, $vf0w, $vf30w\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf30, $vf30, Q\n\t"
        "vmulq.w     $vf30, $vf0, Q\n\t"
        "sqc2        $vf30, 0(%1)\n\t"
        "addi        %2, %2, -1\n\t"
        "addi        %0, %0, 16\n\t"
        "bne         $0, %2, 1b\n\t"
        "addi        %1, %1, 16\n\t"
        ".set reorder"
        : "+r"(src), "+r"(dst), "+r"(n)
        :
        : "memory");
}
