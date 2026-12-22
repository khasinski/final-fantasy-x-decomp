#include "common.h"

extern int D_01B1DA8C;
extern unsigned char D_01B0CF60[];
extern int g_pppPacketPtr;
void func_01B04720(void *);
void func_01B05780(void);
void func_01B05C68(void);

void func_01B069D0(void)
{
    g_pppPacketPtr = D_01B1DA8C;
    func_01B04720(D_01B0CF60);
    func_01B05780();
    func_01B05C68();
}
