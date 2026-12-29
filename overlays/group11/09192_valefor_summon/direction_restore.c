#include "ffx/op_runtime.h"

extern int g_OpuKind1EffectKey;
extern void *g_OpusOverlayPool;

extern int MsGetEff2Chr(int);
extern float MsGetChrBtlDir(int);
extern int MsSetChrDirF(int, float);
extern void opd_heap_display_set(int);

void opus_ovl_shutdown_restore_chr_dir(void)
{
    u8 unused[4]; /* DEBT(PADDING): preserves unused 4-byte stack slot */
    int chr;
    OpRuntimeState *p;

    chr = MsGetEff2Chr(g_OpuKind1EffectKey);
    MsSetChrDirF(chr, MsGetChrBtlDir(chr));
    g_OpusOverlayPool = 0;
    p = &g_OpRuntimeState;
    p->b11 = 0;
    if (p->mirror != 0) {
        opd_heap_display_set(1);
        opd_heap_display_set(2);
        opd_heap_display_set(0x8003);
    }
}
