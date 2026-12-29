extern void ego_bg_amb_detach(void *);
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

/* A file-scope register has to come before the first function. */
#include "shared/draw/vu0_overlay.h"

void EgoBgAmb_cleanup(void **command)
{
    int packed[4] __attribute__((aligned(16)));

    ego_bg_amb_detach(*command);
    packedColorDestination = packed;
    func_002B37A8();
    /* DEBT(FAKE): Handwritten template uses nop to control the emitted instructions. */
    MIPS_NOP();
    /* Broadcast 128.0f to all four channels before converting to integers. */
    OVL_FILL_FTOI0(packedColorDestination, 0x43000000);
    yiSetColorOffset(packed);
    yiRenderDisable(4);
}
