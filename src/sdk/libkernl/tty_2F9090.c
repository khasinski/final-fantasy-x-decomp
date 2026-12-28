#include "common.h"

typedef struct {
    int id;
    int value;
} KernelPatch;

extern KernelPatch g_KernelPatchTable[8];
extern char g_KernelPatchCodeBlob[], g_KernelPatchCodeSmall[];

/* Typed interfaces to the handwritten kernel syscall wrappers. */
extern void func_002F9028(int id, int value);
extern void func_002F9038(void *dst, void *src, int size);
extern void FlushCache(int mode);
extern int GetEntryAddress(int id);

void InitAlarm(void)
{
    unsigned int i;

    if (!(*(volatile unsigned int *)0x10001810 & 0x100)) { /* volatile: EE T3_MODE (HW MMIO) */
        func_002F9028(g_KernelPatchTable[0].id, g_KernelPatchTable[0].value);
        func_002F9038((void *)0x80076000, g_KernelPatchCodeBlob, 0x740);
        func_002F9038((void *)0x82000, g_KernelPatchCodeSmall, 0x28);
        FlushCache(0);
        FlushCache(2);
        func_002F9028(g_KernelPatchTable[1].id, g_KernelPatchTable[1].value);
        for (i = 2; i < 8; i++) {
            func_002F9028(g_KernelPatchTable[i].id, GetEntryAddress(g_KernelPatchTable[i].id));
        }
    }
}

#if defined(__R5900__) && !defined(FFX_PARTIAL_EE)
/* InitAlarm installs the copy function and the fixed destination first.
 * It resolves the remaining six entries by ID at runtime. */
extern int kCopy(u32 *, u32 *, u32);
KernelPatch g_KernelPatchTable[8] PAL_DATA("kernel_patch_entries") = {
    { 90, (int)kCopy }, { 91, 0x80076000 },
    { 252, 0 }, { 254, 0 }, { 253, 0 }, { 255, 0 }, { 300, 0 }, { 8, 0 }
};
#endif
