#include "common.h"
#include "ffx/dma_channel.h"

#include "ovl_qword.h"
#include "ovl_resident.h"


void effect_gs_set_test_tex1_zbuf_clamp(void) {
    DmaChannel *ch;
    Qword *p;

    func_002DA610(0, 0);
    ch = sceDmaGetChan(2);

    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000005;
    p++;

    p->q = 0;
    p->d[0] = 0x1000000000008004ULL;
    p->d[1] = 0xEULL;
    p++;

    p->d[0] = 0x0005000DULL;
    p->d[1] = 0x47ULL;
    p++;

    p->d[0] = 0x21ULL;
    p->d[1] = 0x14ULL;
    p++;

    p->d[0] = 0x31000108ULL;
    p->d[1] = 0x4EULL;
    p++;

    p->d[0] = 0x5ULL;
    p->d[1] = 0x8ULL;

    sceDmaSend(ch, (void *)0xF0000000U);
    func_002DA610(0, 0);
}
