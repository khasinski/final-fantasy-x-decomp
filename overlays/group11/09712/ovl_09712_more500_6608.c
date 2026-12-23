#include "common.h"

extern int D_01B1D37C;
extern unsigned char D_01B0C870[];
extern int g_pppPacketPtr;
void func_01B044C8(void *);
void scene_curve_pool_draw(void);
void scene_line_trail_pool_draw(void);

void func_01B06608(void)
{
    g_pppPacketPtr = D_01B1D37C;
    func_01B044C8(D_01B0C870);
    scene_curve_pool_draw();
    scene_line_trail_pool_draw();
}
