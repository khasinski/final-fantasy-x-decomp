/* tu_129 0x17db20-0x17dc98: low; yiMemory (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_map.h"
#include "ffx/yi_snd_req.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/field_particle.h"

void *func_0011D420(s32 size, s32 align, u8 *name, s32 line);

extern char D_0056C6A8[];
void func_0017DB20(void) {
    func_002EF240(D_0056C6A8, 0x40);
    func_002EF240(D_0056C6A8, 0x40);
    func_002EF240(D_0056C6A8, 0x40);
    func_002EF240(D_0056C6A8, 0x40);
    func_002EF240(D_0056C6A8, 0x40);
    func_002EF240(D_0056C6A8, 0x40);
    func_002EF240(D_0056C6A8, 0x80);
    func_002EF240(D_0056C6A8, 0x40);
}

void *yiMalloc(int size) {
    return user_malloc(size, 0xC, D_0056C6B0, -1);
}

void *yiMalloc64(int size) {
    func_0011C348(0x40);
    return user_malloc(size, 0xC, D_0056C6B0, -1);
}

void *func_0017DC08(int size) {
    return func_0011D420(size, 0xC, D_0056C6B0, -1);
}

void *yiMallocQuiet(int size) {
    func_0011BF40(1);
    return user_malloc(size, 0xC, D_0056C6B0, -1);
}

void yiFree(void *h) {
    func_0011D590(h, 0xC);
}

int func_0017DC78(s32 a, s32 b) {
    return func_0011D718(a, b);
}
