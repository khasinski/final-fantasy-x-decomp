/* Shared init routine (136 B, 09109 @ 0x01B00328). */

#include "common.h"

#include "ovl_resident.h"
extern void *g_52d0;
extern int g_52d4;
extern u8 g_b410[];

extern void fn_0a58(void);
extern void fn_2bc0(void);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);
extern void fn_0528(void);
extern void fn_2490(void *, int, int);
extern void fn_2d58(void *, int, int);

int ovl_09109_0328(void *a0)
{
    g_52d0 = a0;
    fn_0a58();
    fn_2bc0();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    fn_0528();
    op_oef2_set2(g_b410);
    fn_2490(g_b410, 0, 1000);
    fn_2d58(g_b410, 0, 1000);
    g_52d4 = 0;
    return 0;
}
