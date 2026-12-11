#include "dev9.h"

typedef struct {
    const char *name;
    unsigned short version;
} ModuleInfo;

typedef struct {
    const char *name;
    unsigned int type;
    unsigned int version;
    const char *desc;
    void *ops;
} iop_device_t;

ModuleInfo Module = { "dev9", 0x0103 };

int dev9type = 0;
dev9_card_cb_t dev9_card_cb = 0;

static int dev9x_dummy(void);
static int dev9x_devctl(void *f, const char *name, int cmd);

/* iomanX operations; only devctl (entry 23) does anything */
static void *dev9x_ops[27] = {
    dev9x_dummy, dev9x_dummy, dev9x_dummy, dev9x_dummy, dev9x_dummy, dev9x_dummy,
    dev9x_dummy, dev9x_dummy, dev9x_dummy, dev9x_dummy, dev9x_dummy, dev9x_dummy,
    dev9x_dummy, dev9x_dummy, dev9x_dummy, dev9x_dummy, dev9x_dummy, dev9x_dummy,
    dev9x_dummy, dev9x_dummy, dev9x_dummy, dev9x_dummy, dev9x_dummy, dev9x_devctl,
    0, 0, 0
};

static iop_device_t dev9x_device = { "dev9x", 0x10000010, 1, "DEV9", dev9x_ops };

void dev9SetStat(int stat)
{
    if (dev9type == 0)
        pcmciaSetStat(stat);
}

void dev9IntrEnable(int mask)
{
    switch (dev9type) {
    case 0:
        pcmciaIntrEnable(mask);
        break;
    case 1:
        expbayIntrEnable(mask);
        break;
    }
}

int dev9SsbusMode(int mode)
{
    switch (dev9type) {
    case 0:
        return pcmciaSsbusMode(mode);
    case 1:
        return 0;
    }
    return -1;
}

int dev9DeviceProbe(void)
{
    switch (dev9type) {
    case 0:
        return pcmciaDeviceProbe();
    case 1:
        return expbayDeviceProbe();
    }
    return -1;
}

int dev9DeviceReset(void)
{
    switch (dev9type) {
    case 0:
        return pcmciaDeviceReset();
    case 1:
        return expbayDeviceReset();
    }
    return -1;
}

void dev9Shutdown(void)
{
    switch (dev9type) {
    case 0:
        pcmciaOff();
        break;
    case 1:
        expbayOff();
        break;
    }
    DelayThread(1000000);
}

int dev9FindManfid(u32 manfid)
{
    switch (dev9type) {
    case 0:
        return pcmciaFindManfid(manfid);
    case 1:
        return 0;
    }
    return -1;
}

void dev9SetCardCallback(dev9_card_cb_t cb)
{
    dev9_card_cb = cb;
}

static int dev9x_devctl(void *f, const char *name, int cmd)
{
    switch (cmd) {
    case 0x4401:
        return dev9type;
    case 0x4402:
        dev9Shutdown();
        return 0;
    }
    return 0;
}

static int dev9x_dummy(void)
{
    return 0;
}

int dev9Exit(void)
{
    return 0;
}

int _start(void)
{
    int res;

    switch (DEV9_REG16(0x146e) & 0xf0) {
    case 0x20:
        dev9type = 0;
        printf("dev9: CXD9566 detected.\n");
        res = pcmciaInit();
        break;
    case 0x30:
        dev9type = 1;
        printf("dev9: CXD9611 detected.\n");
        res = expbayInit();
        break;
    default:
        printf("dev9: unknown dev9 hardware.\n");
        res = 1;
        break;
    }
    if (res == 0) {
        DelDrv("dev9x");
        if (AddDrv(&dev9x_device))
            res = 1;
    }
    return res;
}
