#include "dev9.h"

typedef struct {
    u32 attr;
    u32 option;
    int initial;
    int max;
} iop_sema_t;

static int dma_lock_sem;
static dev9_intr_cb_t dev9_intr_cbs[16];

void dev9RegisterIntrCb(int intr, dev9_intr_cb_t cb)
{
    dev9_intr_cbs[intr] = cb;
}

static int dev9_intr_dispatch(int flag)
{
    int i;

    if (flag) {
        for (i = 0; i < 16; i++)
            if (dev9_intr_cbs[i])
                dev9_intr_cbs[i](flag);
    }
    while (SPD_REG16(0x28) & SPD_REG16(0x2a)) {
        for (i = 0; i < 16; i++) {
            if (dev9_intr_cbs[i] && (((SPD_REG16(0x28) & SPD_REG16(0x2a)) >> i) & 1))
                dev9_intr_cbs[i](flag);
        }
    }
    return 0;
}

int dev9DmaTransfer(int ctrl, void *buf, int bcr, int dir)
{
    int res;

    if ((res = WaitSema(dma_lock_sem)) < 0)
        return res;
    if (SPD_REG16(0x02) <= 16)
        SPD_REG16(0x24) = (ctrl & 3) | 4;
    else
        SPD_REG16(0x24) = (ctrl & 1) | 6;
    IOP_REG32(0x1574) &= ~0x20000;
    IOP_REG32(0x1570) |= 0x80;
    IOP_REG32(0x1510) = (u32)buf;
    IOP_REG32(0x1514) = bcr;
    IOP_REG32(0x1518) = dir | 0x41000200;
    while (IOP_REG32(0x1518) & 0x01000000)
        ;
    SignalSema(dma_lock_sem);
    return 0;
}

int dev9Init(void)
{
    iop_sema_t sema;
    int flags;
    int i;
    u16 mask;

    sema.attr = 1;
    sema.initial = 1;
    sema.max = 1;
    sema.option = 0;
    if ((dma_lock_sem = CreateSema(&sema)) <= 0)
        return -1;
    dev9IntrEnable(0x103);
    CpuSuspendIntr(&flags);
    mask = SPD_REG16(0x2a);
    SPD_REG16(0x2a) = 0;
    SPD_REG16(0x2a);
    CpuResumeIntr(flags);
    dev9SetCardCallback((dev9_card_cb_t)dev9_intr_dispatch);
    for (i = 0; i < 16; i++)
        dev9_intr_cbs[i] = 0;
    return 0;
}

int speedDeviceInit(void)
{
    int idx;
    u16 spdrev;

    if (dev9DeviceProbe() < 0) {
        printf("dev9: no card\n");
        return -1;
    }
    dev9DeviceReset();
    if (dev9FindManfid(0xf15300)) {
        printf("dev9: SPEED Lite not found\n");
        dev9Shutdown();
        return -1;
    }
    if (dev9SsbusMode(5)) {
        printf("dev9: can not change ssbus mode\n");
        dev9Shutdown();
        return -1;
    }
    spdrev = SPD_REG16(0x02);
    {
        const char *spdnames[] = { "unknown", "TS", "ES1", "ES2" };

        idx = spdrev;
        switch (idx) {
        case 9:
            idx = 1;
            break;
        case 16 ... 17:
            idx -= 14;
            break;
        default:
            idx = 0;
            break;
        }
        printf("dev9: Speed chip: %s\n", spdnames[idx]);
    }
    return 0;
}
