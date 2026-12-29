/* tu_129 0x17db20-0x17dc98: low; yiMemory (config/tu_map.tsv) */
/* Memory allocation of the field map code in yi/: wrappers around the general allocator of main/mem.c that use memory
 * group 12 and the source name yiMemory.c for every block. The variants give 64-byte alignment, return 0 instead of
 * stopping when memory is full (yiMallocQuiet), or allocate in debug mode only (yiMallocD). */
#include "common.h"
#include "ffx/yi_map.h"
#include "ffx/yi_snd_req.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/field_particle.h"

void *user_mallocD(s32 size, s32 owner, u8 *name, s32 line);

extern char g_YiMemoryDebugDecFmt[];
void yiMemoryPrintConstants(void) {
    printf(g_YiMemoryDebugDecFmt, 0x40);
    printf(g_YiMemoryDebugDecFmt, 0x40);
    printf(g_YiMemoryDebugDecFmt, 0x40);
    printf(g_YiMemoryDebugDecFmt, 0x40);
    printf(g_YiMemoryDebugDecFmt, 0x40);
    printf(g_YiMemoryDebugDecFmt, 0x40);
    printf(g_YiMemoryDebugDecFmt, 0x80);
    printf(g_YiMemoryDebugDecFmt, 0x40);
}

void *yiMalloc(int size) {
    return user_malloc(size, MEM_OWNER_ISHI, g_YiMemorySrcFileName, -1);
}

void *yiMalloc64(int size) {
    Sg_MemSetAlign(0x40);
    return user_malloc(size, MEM_OWNER_ISHI, g_YiMemorySrcFileName, -1);
}

void *yiMallocD(int size) {
    return user_mallocD(size, MEM_OWNER_ISHI, g_YiMemorySrcFileName, -1);
}

void *yiMallocQuiet(int size) {
    Sg_MemSetErrorIgnore(1);
    return user_malloc(size, MEM_OWNER_ISHI, g_YiMemorySrcFileName, -1);
}

void yiFree(void *h) {
    user_free(h, MEM_OWNER_ISHI);
}

int yiRealloc(s32 a, s32 b) {
    return Sg_MemReallocTmp(a, b);
}
