extern void func_01B0C930(void *);
extern void func_002B37A8(void);
extern void yiSetColorOffset(int *);
extern void yiRenderDisable(int);

/* The original keeps the packed-color destination in v1 across the empty
 * func_002B37A8 instrumentation hook. A file-scope binding avoids an
 * additional spill slot in the unoptimized EE compiler. */
/* DEBT(REG): Keep the packed-color destination in $3 across the instrumentation hook to avoid a spill. */
#if defined(_R5900) || defined(__R5900__)
register int *packedColorDestination __asm__("$3");
#else
static int *packedColorDestination;
#endif

void func_01B0C3D8(void **command)
{
    int packed[4] __attribute__((aligned(16)));

    func_01B0C930(*command);
    packedColorDestination = packed;
    func_002B37A8();
    /* DEBT(FAKE): Handwritten template uses nop to control the emitted instructions. */
    __asm__ volatile("nop");
    /* Broadcast 128.0f to all four channels before converting to integers. */
    __asm__ volatile(
        "qmtc2 %1, $vf28\n\t"
        "vmr32.xyzw $vf28, $vf28\n\t"
        "vaddw.xyz $vf28, $vf0, $vf28w\n\t"
        "vftoi0.xyzw $vf28, $vf28\n\t"
        "sqc2 $vf28, 0(%0)"
        : : "r"(packedColorDestination), "r"(0x43000000) : "memory");
    yiSetColorOffset(packed);
    yiRenderDisable(4);
}
