/* tu_129 0x17db20-0x17dc98: low; yiMemory (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_map.h"
#include "ffx/yi_snd_req.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/field_particle.h"

void *user_mallocD(s32 size, s32 align, u8 *name, s32 line);

extern char g_YiMemoryDebugDecFmt[];
void yiMemoryPrintConstants(void) {
    func_002EF240(g_YiMemoryDebugDecFmt, 0x40);
    func_002EF240(g_YiMemoryDebugDecFmt, 0x40);
    func_002EF240(g_YiMemoryDebugDecFmt, 0x40);
    func_002EF240(g_YiMemoryDebugDecFmt, 0x40);
    func_002EF240(g_YiMemoryDebugDecFmt, 0x40);
    func_002EF240(g_YiMemoryDebugDecFmt, 0x40);
    func_002EF240(g_YiMemoryDebugDecFmt, 0x80);
    func_002EF240(g_YiMemoryDebugDecFmt, 0x40);
}

void *yiMalloc(int size) {
    return user_malloc(size, 0xC, g_YiMemorySrcFileName, -1);
}

void *yiMalloc64(int size) {
    Sg_MemSetAlign(0x40);
    return user_malloc(size, 0xC, g_YiMemorySrcFileName, -1);
}

void *yiMallocD(int size) {
    return user_mallocD(size, 0xC, g_YiMemorySrcFileName, -1);
}

void *yiMallocQuiet(int size) {
    Sg_MemSetErrorIgnore(1);
    return user_malloc(size, 0xC, g_YiMemorySrcFileName, -1);
}

void yiFree(void *h) {
    user_free(h, 0xC);
}

int func_0017DC78(s32 a, s32 b) {
    return func_0011D718(a, b);
}
