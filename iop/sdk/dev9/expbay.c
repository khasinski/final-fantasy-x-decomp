#include "dev9.h"

void expbayIntrEnable(int mask)
{
    DEV9_REG16(0x1464) = mask & 0x3f;
}

int expbayDeviceProbe(void)
{
    if (DEV9_REG16(0x1462) & 0x01)
        return -1;
    return 0;
}

int expbayDeviceReset(void)
{
    if (dev9DeviceProbe())
        return -1;
    DEV9_REG16(0x146c) = 0;
    DEV9_REG16(0x146c) |= 0x04;
    DelayThread(500000);
    DEV9_REG16(0x1460) |= 0x01;
    DEV9_REG16(0x146c) |= 0x01;
    DelayThread(500000);
    return 0;
}

void expbayOff(void)
{
    DEV9_REG16(0x1466) = 1;
    DEV9_REG16(0x1460) = DEV9_REG16(0x1464) = DEV9_REG16(0x146c) = 0;
}

/* Both paths acknowledge the interrupt on their own: the compiler merges the two tails only after
 * scheduling, which is what places the return value ahead of the register writes. */
static int expbay_intr(void *unused)
{
    if (dev9_card_cb) {
        dev9_card_cb(0);
        DEV9_REG16(0x1466) = 1;
        DEV9_REG16(0x1466) = 0;
        return 1;
    }
    DEV9_REG16(0x1466) = 1;
    DEV9_REG16(0x1466) = 0;
    return 1;
}

int expbayInit(void)
{
    IOP_REG32(0x1020) = (IOP_REG32(0x1020) & 0xffff0fff) | 0x2000;
    IOP_REG32(0x1420) = 0x51011;
    IOP_REG32(0x1418) = 0xe01a3043;
    IOP_REG32(0x141c) = 0xef1a3043;
    if (DEV9_REG16(0x146c) == 0) {
        DEV9_REG16(0x1466) = 1;
        DEV9_REG16(0x1460) = DEV9_REG16(0x1464) = DEV9_REG16(0x146c) = 0;
        if (speedDeviceInit())
            return 1;
    }
    if (dev9Init())
        return 1;
    CpuDisableIntr();
    RegisterIntrHandler(13, 1, expbay_intr, 0);
    EnableIntr(13);
    CpuEnableIntr();
    DEV9_REG16(0x1466) = 0;
    if (RegisterLibraryEntries(_exp_dev9))
        return 1;
    printf("dev9: CXD9611(ssbus buffer) driver start\n");
    return 0;
}
