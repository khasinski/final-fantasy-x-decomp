#include "common.h"

extern int D_01B1DBAC;
extern unsigned char D_01B0D080[];
extern int g_pppPacketPtr;
void func_01B04720(void *);
void scene_curve_pool_draw(void);
void scene_line_trail_pool_draw(void);

void func_01B069D0(void *arg0, void *arg1)
{
    g_pppPacketPtr = D_01B1DBAC;
    func_01B04720(D_01B0D080);
    scene_curve_pool_draw();
    scene_line_trail_pool_draw();
}
