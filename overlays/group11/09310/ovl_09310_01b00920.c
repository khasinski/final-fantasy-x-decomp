#include "common.h"
#include "ffx/dma_channel.h"

#include "ovl_qword.h"
#include "ovl_resident.h"
typedef unsigned int u128 __attribute__((mode(TI)));


void effect_gs_set_overlay_blend_state(void)
{
    DmaChannel *ch;
    Qword *spad;

    func_002DA610(0, 0);
    ch = sceDmaGetChan(2);

    spad = (Qword *)0x70000000;
    spad->q = 0;
    spad->w[0] = 0x70000005;

    spad = (Qword *)0x70000010;
    spad->q = 0;
    spad->d[0] = 0x1000000000008004UL;
    spad->d[1] = 14;

    spad = (Qword *)0x70000020;
    spad->d[0] = 0x0005000DUL;
    spad->d[1] = 71;

    spad = (Qword *)0x70000030;
    spad->d[0] = 33;
    spad->d[1] = 20;

    spad = (Qword *)0x70000040;
    spad->d[0] = 0x31000108UL;
    spad->d[1] = 78;

    spad = (Qword *)0x70000050;
    spad->d[0] = 0;
    spad->d[1] = 8;

    sceDmaSend(ch, (void *)0xF0000000U);
    func_002DA610(0, 0);
}
