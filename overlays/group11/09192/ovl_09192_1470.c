#include "ffx/op_runtime.h"

extern int g_OpuKind1EffectKey;
extern int g_OpusOverlayPool;

extern int MsGetEff2Chr(int);
extern float MsGetChrBtlDir(int);
extern int MsSetChrDirF(int, float);
extern void func_0206C3B8(int);

void opus_ovl_shutdown_restore_chr_dir(void)
{
    volatile int unused; /* DEBT(FAKE): volatile keeps unused stack slot */
    int chr;
    OpRuntimeState *p;

    chr = MsGetEff2Chr(g_OpuKind1EffectKey);
    MsSetChrDirF(chr, MsGetChrBtlDir(chr));
    g_OpusOverlayPool = 0;
    p = &g_OpRuntimeState;
    p->b11 = 0;
    if (p->mirror != 0) {
        func_0206C3B8(1);
        func_0206C3B8(2);
        func_0206C3B8(0x8003);
    }
}
