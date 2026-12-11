#include "dev9.h"

static int using_aif = 0;
static int pc_card_type;
static int pc_card_voltage;

static int pcic_get_cardtype(void)
{
    int val = DEV9_REG16(0x1462) & 0x03;

    switch (val) {
    case 1:
    case 2:
        return 2;
    case 0:
        return 1;
    default:
        return 0;
    }
}

static int pcic_get_voltage(void)
{
    int val = DEV9_REG16(0x1462) & 0x0c;

    switch (val) {
    case 0x00:
    case 0x08:
        return 1;
    case 0x04:
        return 3;
    case 0x0c:
        return 2;
    }
    return 0;
}

static int pcic_power(int voltage, int flag)
{
    u16 val = DEV9_REG16(0x146c) & ~0x3c;

    DEV9_REG16(0x146c) = val;
    if (voltage == 1)
        val |= 0x04;
    if (voltage == 2)
        val |= 0x08;
    if (flag == 1)
        val |= 0x10;
    DEV9_REG16(0x146c) = val;
    DelayThread(22000);
    if (DEV9_REG16(0x1462) & 0x100)
        return 0;
    DEV9_REG16(0x146c) &= ~0x3c;
    DEV9_REG16(0x1464) = DEV9_REG16(0x1464);
    DEV9_REG16(0x1466) = DEV9_REG16(0x1466);
    return -1;
}

void pcmciaSetStat(int stat)
{
    DEV9_REG16(0x1460) = stat & 3;
}

void pcmciaIntrEnable(int mask)
{
    u8 val = 0;

    if (mask & 0x01)
        val |= 0x01;
    if (mask & 0x10)
        val |= 0x01;
    if (mask & 0x02)
        val |= 0x02;
    if (mask & 0x20)
        val |= 0x02;
    if (mask & 0x04)
        val |= 0x08;
    if (mask & 0x08)
        val |= 0x10;
    if (mask & 0x200)
        val |= 0x20;
    if (mask & 0x100)
        val |= 0x40;
    if (mask & 0x400)
        val |= 0x80;
    if (mask & 0x800)
        val |= 0x04;
    DEV9_REG16(0x1476) = val;
}

int pcmciaSsbusMode(int mode)
{
    u16 stat = DEV9_REG16(0x1474) & 7;

    switch (mode) {
    case 3:
        pcmciaSetStat(2);
        if (stat)
            return -1;
        DEV9_REG16(0x1474) = 1;
        pcmciaSetStat(1);
        SPD_REG8(0x20) = 1;
        DEV9_REG16(0x1474) = mode;
        IOP_REG32(0x1418) = 0xe01a3043;
        break;
    case 5:
        pcmciaSetStat(2);
        if (stat)
            return -1;
        DEV9_REG16(0x1474) = mode;
        pcmciaSetStat(1);
        SPD_REG8(0x20) = 1;
        DEV9_REG16(0x1474) = 7;
        IOP_REG32(0x1418) = 0xe01a3043;
        break;
    default:
        return -1;
    }
    DelayThread(5000);
    DEV9_REG16(0x146c) &= ~1;
    return 0;
}

int pcmciaDeviceProbe(void)
{
    pc_card_voltage = pcic_get_voltage();
    pc_card_type = pcic_get_cardtype();
    printf("dev9: %s pcmcia card detected. vcc = %dV\n",
           pc_card_type == 2 ? "CardBus" : pc_card_type == 1 ? "16bit" : "no",
           pc_card_voltage == 2 ? 5 : pc_card_voltage == 1 ? 3 : 0);
    if (pc_card_voltage == 3)
        return -1;
    if (pc_card_type != 1)
        return -1;
    return 0;
}

int pcmciaDeviceReset(void)
{
    if (DEV9_REG16(0x1462) & 0x03)
        return -1;
    DEV9_REG16(0x147e) = 1;
    if (pcic_power(pc_card_voltage, 1) < 0)
        return -1;
    DEV9_REG16(0x146c) |= 0x02;
    DelayThread(500000);
    DEV9_REG16(0x146c) |= 0x01;
    DEV9_REG16(0x1464) = DEV9_REG16(0x1464);
    DEV9_REG16(0x1466) = DEV9_REG16(0x1466);
    return 0;
}

void pcmciaOff(void)
{
    DEV9_REG16(0x146c) = 0;
}

int pcmciaFindManfid(u32 manfid)
{
    u8 *base, *addr, *end, *next;
    u32 id;
    u8 type, len;

    pcmciaSetStat(2);
    IOP_REG32(0x1418) = 0x1a00bb;
    base = (u8 *)0xb0000000;
    addr = base;
    end = (u8 *)0xb0001000;
    while (addr < end) {
        type = *addr;
        addr += 2;
        if (type == 0)
            continue;
        if (type == 0xff)
            break;
        if (addr >= end) {
        invalid:
            printf("dev9: invalid tuples (off=0x%x)\n", addr - base);
            return -1;
        }
        len = *addr;
        addr += 2;
        if (len == 0xff)
            break;
        next = addr + len * 2;
        if (next > end)
            goto invalid;
        if (type == 0x20) {
            if (addr + 8 > end)
                goto invalid;
            id = (addr[2] << 24) | (addr[0] << 16) | (addr[6] << 8) | addr[4];
            if (id == manfid)
                return 0;
            printf("dev9: unexpected MANFID (0x%08x)\n", id);
            return -1;
        }
        addr = next;
    }
    printf("dev9: MANFID not found\n");
    return -1;
}

static int pcmcia_intr(void *unused)
{
    u16 cstc1 = DEV9_REG16(0x1464);
    u16 cstc2 = DEV9_REG16(0x1466);

    if (using_aif) {
        if (!(AIF_REG16(0x04) & 0x04)) {
            printf("dev9: unknown dev9 interrupt\n");
            return 0;
        }
        AIF_REG16(0x04) = 0x04;
    }
    DEV9_REG16(0x1464) = DEV9_REG16(0x1464);
    DEV9_REG16(0x1466) = DEV9_REG16(0x1466);
    if ((cstc1 & 0x03) || (cstc2 & 0x03)) {
        if (dev9_card_cb)
            dev9_card_cb(1);
        pcmciaOff();
        pcmciaDeviceProbe();
    }
    if ((cstc1 & 0x80) || (cstc2 & 0x80)) {
        if (dev9_card_cb)
            dev9_card_cb(0);
    } else {
        printf("dev9: dev9 interrupt, CSTC1:%04x, CSTC2:%04x\n", cstc1, cstc2);
    }
    DEV9_REG16(0x147e) = 1;
    DEV9_REG16(0x147e) = 0;
    return 1;
}

int pcmciaInit(void)
{
    int *mode;

    IOP_REG32(0x1020) = (IOP_REG32(0x1020) & 0xffff0fff) | 0x2000;
    IOP_REG32(0x1420) = 0x51011;
    IOP_REG32(0x1418) = 0x1a00bb;
    IOP_REG32(0x141c) = 0xef1a3043;
    if ((mode = QueryBootMode(6)) != 0) {
        if ((*(u16 *)mode & 0xfe) == 0x60) {
            printf("dev9: T10K detected\n");
            if (AIF_REG16(0x00) == 0xa1) {
                AIF_REG16(0x06) = 0x04;
                using_aif = 1;
            } else {
                printf("dev9: cannot detect AIF.\n");
                return 1;
            }
        }
    }
    if (DEV9_REG16(0x146c) == 0) {
        DEV9_REG16(0x146c) = 0;
        DEV9_REG16(0x147e) = 1;
        DEV9_REG16(0x1460) = 0;
        DEV9_REG16(0x1474) = 0;
        DEV9_REG16(0x1464) = DEV9_REG16(0x1464);
        DEV9_REG16(0x1466) = DEV9_REG16(0x1466);
        DEV9_REG16(0x1468) = 0x10;
        DEV9_REG16(0x146a) = 0x90;
        DEV9_REG16(0x147a) = DEV9_REG16(0x147c) = 1;
        pc_card_voltage = pcic_get_voltage();
        pc_card_type = pcic_get_cardtype();
        if (speedDeviceInit())
            return 1;
    } else {
        IOP_REG32(0x1418) = 0xe01a3043;
    }
    if (dev9Init())
        return 1;
    CpuDisableIntr();
    RegisterIntrHandler(13, 1, pcmcia_intr, 0);
    EnableIntr(13);
    CpuEnableIntr();
    DEV9_REG16(0x147e) = 0;
    if (RegisterLibraryEntries(_exp_dev9))
        return 1;
    printf("dev9: CXD9566(pcmcia) driver start\n");
    return 0;
}
