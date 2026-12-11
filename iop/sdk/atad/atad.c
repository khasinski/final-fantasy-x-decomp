/* ATAD.IRX - Sony SDK "atad" 1.3: ATA (hard disk) driver on the DEV9 expansion bay */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    const char *name;
    unsigned short version;
} ModuleInfo;

ModuleInfo Module = { "atad", 0x0103 };

typedef struct {
    u32 lo;
    u32 hi;
} iop_sys_clock_t;

typedef struct {
    u32 attr;
    u32 option;
    u32 bits;
} iop_event_t;

extern int printf(const char *, ...);                              /* stdio 4 */
extern void *memset(void *, int, unsigned int);                    /* sysclib 14 */
extern int RegisterLibraryEntries(void *);                         /* loadcore 6 */
extern int DelayThread(int);                                       /* thbase 33 */
extern int SetAlarm(iop_sys_clock_t *, unsigned int (*)(void *), void *); /* thbase 35 */
extern int CancelAlarm(unsigned int (*)(void *), void *);          /* thbase 37 */
extern void USec2SysClock(u32, iop_sys_clock_t *);                 /* thbase 39 */
extern int CreateEventFlag(iop_event_t *);                         /* thevent 4 */
extern int iSetEventFlag(int, u32);                                /* thevent 7 */
extern int WaitEventFlag(int, u32, int, u32 *);                    /* thevent 10 */
extern int CpuSuspendIntr(int *);                                  /* intrman 17 */
extern int CpuResumeIntr(int);                                     /* intrman 18 */
extern void dev9RegisterIntrCb(int, int (*)(int));                 /* dev9 4 */
extern int dev9DmaTransfer(int, void *, int, int);                 /* dev9 5 */

extern void ata_set_dir(int dir);
extern void ata_pio_mode(int mode);
extern void ata_multiword_dma_mode(int mode);
extern void ata_ultra_dma_mode(int mode);

extern char _exp_atad[];

/* Speed (expansion bay) registers. */
#define SPD_REG8(off)  (*(volatile u8 *)(0xb0000000 + (off)))
#define SPD_REG16(off) (*(volatile u16 *)(0xb0000000 + (off)))
#define SPD_R_INTR_STAT 0x28
#define SPD_R_INTR_MASK 0x2a
#define SPD_R_PIO_DIR   0x2c
#define SPD_R_PIO_DATA  0x2e
#define SPD_R_DBUF_STAT 0x38
#define SPD_R_IF_CTRL   0x64

/* ATA task file. The registers after the data port are addressed through a struct. */
typedef struct {
    u16 error; /* feature on write */
    u16 nsector;
    u16 sector;
    u16 lcyl;
    u16 hcyl;
    u16 select;
    u16 command;
} ata_regs_t;

#define ATA_DATA    (*(volatile u16 *)0xb0000040)
#define ATA         ((volatile ata_regs_t *)0xb0000042)
#define ATA_STATUS  (*(volatile u16 *)0xb000004e)
#define ATA_CONTROL (*(volatile u16 *)0xb000005c)

#define ATA_RES_ERR_NOTREADY -501
#define ATA_RES_ERR_TIMEOUT  -502
#define ATA_RES_ERR_IO       -503
#define ATA_RES_ERR_NODATA   -504
#define ATA_RES_ERR_NODEV    -505
#define ATA_RES_ERR_CMD      -506
#define ATA_RES_ERR_LOCKED   -509

#define INTR_ENABLE(mask) \
    { \
        int state; \
        CpuSuspendIntr(&state); \
        SPD_REG16(SPD_R_INTR_MASK) |= (mask); \
        SPD_REG16(SPD_R_INTR_MASK); \
        CpuResumeIntr(state); \
    }

typedef struct {
    u8 command;
    u8 type;
} ata_cmd_info_t;

static const ata_cmd_info_t ata_cmd_table[] = {
    { 0x00, 1 }, { 0x03, 1 }, { 0x08, 5 }, { 0x20, 2 }, { 0x30, 3 }, { 0x32, 8 }, { 0x38, 3 }, { 0x40, 1 },
    { 0x70, 1 }, { 0x87, 2 }, { 0x8e, 7 }, { 0x90, 6 }, { 0x91, 1 }, { 0x92, 3 }, { 0xa1, 2 }, { 0xb0, 7 },
    { 0xc0, 1 }, { 0xc4, 2 }, { 0xc5, 3 }, { 0xc6, 1 }, { 0xc8, 4 }, { 0xca, 4 }, { 0xcd, 3 }, { 0xda, 1 },
    { 0xde, 1 }, { 0xdf, 1 }, { 0xe0, 1 }, { 0xe1, 1 }, { 0xe2, 1 }, { 0xe3, 1 }, { 0xe4, 2 }, { 0xe5, 1 },
    { 0xe6, 1 }, { 0xe7, 1 }, { 0xe8, 3 }, { 0xec, 2 }, { 0xed, 1 }, { 0xef, 1 }, { 0xf1, 3 }, { 0xf2, 3 },
    { 0xf3, 1 }, { 0xf4, 3 }, { 0xf5, 1 }, { 0xf6, 3 }, { 0xf8, 1 }, { 0xf9, 1 }
};

static const ata_cmd_info_t sec_ctrl_cmd_table[] = {
    { 0xec, 2 }, { 0xf3, 1 }, { 0xf4, 1 }, { 0xf5, 1 }, { 0xf1, 3 }, { 0xf2, 3 }, { 0x30, 3 }, { 0x20, 2 }
};

static const ata_cmd_info_t smart_cmd_table[] = {
    { 0xd0, 2 }, { 0xd2, 1 }, { 0xd3, 1 }, { 0xd4, 1 }, { 0xd5, 2 }, { 0xd6, 3 }, { 0xd8, 1 }, { 0xd9, 1 },
    { 0xda, 1 }
};

typedef struct {
    int exists;
    int has_packet;
    u32 total_sectors;
    u32 security_status;
} ata_devinfo_t;

typedef struct {
    u32 type;
    union {
        void *buf;
        u8 *buf8;
        u16 *buf16;
    } u;
    u32 blkcount;
    int dir;
} ata_cmd_state_t;

static int ata_devinfo_init = 0;
static int ata_evflg;
static ata_devinfo_t atad_devinfo[2];
static ata_cmd_state_t atad_cmd_state;
static u16 ata_param[256];

int ata_io_start(void *buf, u32 blkcount, u16 feature, u16 nsector, u16 sector, u16 lcyl, u16 hcyl, u16 select,
                 u16 command);
int ata_io_finish(void);
static int ata_check_status(void);

static inline u32 ata_sec_ctrl_cmd_type(u16 feature)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        if (sec_ctrl_cmd_table[i].command == feature)
            return sec_ctrl_cmd_table[i].type;
    }
    return 0;
}

static inline u32 ata_smart_cmd_type(u16 feature)
{
    u32 i;

    for (i = 0; i < 9; i++) {
        if (smart_cmd_table[i].command == feature)
            return smart_cmd_table[i].type;
    }
    return 0;
}

static inline u32 ata_cmd_type(u16 command)
{
    u32 i;

    for (i = 0; i < 46; i++) {
        if (ata_cmd_table[i].command == command)
            return ata_cmd_table[i].type;
    }
    return 0;
}

static inline void ata_set_cmd_type(u16 command, u16 feature)
{
    /* The security and SMART commands are looked up by the subcommand in the feature register. */
    switch (command) {
    case 0x8e:
        atad_cmd_state.type = ata_sec_ctrl_cmd_type(feature);
        break;
    case 0xb0:
        atad_cmd_state.type = ata_smart_cmd_type(feature);
        break;
    default:
        atad_cmd_state.type = ata_cmd_type(command);
        break;
    }
}

static int ata_intr_cb(int flag)
{
    if (flag == 1) {
        int i;

        for (i = 0; i < 2; i++)
            memset(&atad_devinfo[i], 0, sizeof(ata_devinfo_t));
    } else {
        int state;

        CpuSuspendIntr(&state);
        SPD_REG16(SPD_R_INTR_MASK) &= ~3;
        SPD_REG16(SPD_R_INTR_MASK);
        CpuResumeIntr(state);
        iSetEventFlag(ata_evflg, 2);
    }
    return 1;
}

static unsigned int ata_alarm_cb(void *unused)
{
    iSetEventFlag(ata_evflg, 1);
    return 0;
}

int ata_get_error(void)
{
    return ATA->error & 0xff;
}

static int ata_wait_busy(void)
{
    u32 i;
    int delay;

    for (i = 0; i < 80; i++) {
        if (!(ATA_CONTROL & 0x80))
            return 0;
        switch (i / 10) {
        case 0:
            continue;
        case 1:
            delay = 100;
            break;
        case 2:
            delay = 1000;
            break;
        case 3:
            delay = 10000;
            break;
        case 4:
            delay = 100000;
            break;
        default:
            delay = 1000000;
        }
        DelayThread(delay);
    }
    printf("ATA: error: wait busy, timedout.\n");
    return ATA_RES_ERR_TIMEOUT;
}

static int ata_wait_bus_busy(void)
{
    u32 i;
    int delay;

    for (i = 0; i < 80; i++) {
        if (!(ATA_CONTROL & 0x88))
            return 0;
        switch (i / 10) {
        case 0:
            continue;
        case 1:
            delay = 100;
            break;
        case 2:
            delay = 1000;
            break;
        case 3:
            delay = 10000;
            break;
        case 4:
            delay = 100000;
            break;
        default:
            delay = 1000000;
        }
        DelayThread(delay);
    }
    printf("ATA: error: wait busbusy, timedout.\n");
    return ATA_RES_ERR_TIMEOUT;
}

static int ata_device_select(int device)
{
    int res;

    if ((res = ata_wait_bus_busy()) < 0)
        return res;
    if (((ATA->select >> 4) & 1) == device)
        return 0;
    ATA->select = (device != 0) << 4;
    ATA_CONTROL;
    return ata_wait_bus_busy();
}

int ata_io_start(void *buf, u32 blkcount, u16 feature, u16 nsector, u16 sector, u16 lcyl, u16 hcyl, u16 select,
                 u16 command)
{
    iop_sys_clock_t cmd_timeout;
    int res, using_timeout;

    if (!atad_devinfo[(select & 0x10) >> 4].exists)
        return ATA_RES_ERR_NODEV;
    if ((res = ata_device_select((select >> 4) & 1)) != 0)
        return res;

    ata_set_cmd_type(command, feature);
    {
        ata_cmd_state_t *cmd_state = &atad_cmd_state;

        if (!cmd_state->type)
            return ATA_RES_ERR_CMD;
        cmd_state->u.buf = buf;
        cmd_state->blkcount = blkcount;
    }

    if (!(ATA_CONTROL & 0x40)) {
        switch (command) {
        case 0x08:
        case 0x90:
        case 0x91:
        case 0xa0:
        case 0xa1:
            break;
        default:
            printf("ATA: error: device not ready\n");
            return ATA_RES_ERR_NOTREADY;
        }
    }

    switch (atad_cmd_state.type) {
    case 1:
    case 4:
    case 6:
        using_timeout = 1;
        break;
    default:
        using_timeout = 0;
        break;
    }
    if (atad_cmd_state.type == 1)
        INTR_ENABLE(1);

    ATA_CONTROL = (using_timeout == 0) << 1;
    ATA->error = feature;
    ATA->nsector = nsector;
    ATA->sector = sector;
    ATA->lcyl = lcyl;
    ATA->hcyl = hcyl;
    ATA->select = select;

    if (using_timeout) {
        if (command == 0x8e && feature == 0xf4) {
            USec2SysClock(180000000, &cmd_timeout);
        } else {
            cmd_timeout.hi = 0;
            cmd_timeout.lo = 0x41eb0000;
        }
        if ((res = SetAlarm(&cmd_timeout, ata_alarm_cb, 0)) < 0)
            return res;
    }

    ATA->command = command;
    SPD_REG8(SPD_R_PIO_DIR) = 1;
    SPD_REG8(SPD_R_PIO_DATA) = 0;
    return 0;
}

static int ata_check_status(void)
{
    u16 status = ATA_STATUS;
    int res;

    SPD_REG8(SPD_R_PIO_DIR) = 1;
    SPD_REG8(SPD_R_PIO_DATA) = 1;
    if (status & 0x80) {
        if ((res = ata_wait_busy()) < 0)
            return res;
        status = ATA_STATUS;
    }
    if (status & 1) {
        printf("ATA: error: cmd err 0x%02x, 0x%02x\n", (char)status, ata_get_error() & 0xff);
        return ATA_RES_ERR_IO;
    }
    return 0;
}

static int ata_pio_transfer(ata_cmd_state_t *cmd_state)
{
    int res, i;

    if ((res = ata_check_status()) != 0)
        return res;

    switch (cmd_state->type) {
    case 3:
        if (!(ATA_STATUS & 8))
            return ATA_RES_ERR_NODATA;
        for (i = 0; i < 256; i++)
            ATA_DATA = *cmd_state->u.buf16++;
        break;
    case 2:
        if (!(ATA_STATUS & 8))
            return ATA_RES_ERR_NODATA;
        for (i = 0; i < 256; i++)
            *cmd_state->u.buf16++ = ATA_DATA;
        break;
    case 8:
        if (!(ATA_STATUS & 8))
            return ATA_RES_ERR_NODATA;
        for (i = 0; i < 256; i++)
            ATA_DATA = *cmd_state->u.buf16++;
        for (i = 0; i < 4; i++)
            ATA_DATA = *cmd_state->u.buf8++;
        break;
    }
    return res;
}

int ata_io_finish(void)
{
    ata_cmd_state_t *cmd_state = &atad_cmd_state;
    volatile int stat; /* the control register is read once into a stack slot and never used */
    u32 bits;
    int res = 0, err;
    u32 type = cmd_state->type;

    if (type == 1 || type == 4 || type == 6) {
        WaitEventFlag(ata_evflg, 3, 0x11, &bits);
        if (bits & 1) {
            printf("ATA: error: ata timedout, buffer stat %04x\n", SPD_REG16(SPD_R_DBUF_STAT));
            printf("ATA: error: istat %x, ienable %x\n", SPD_REG16(SPD_R_INTR_STAT), SPD_REG16(SPD_R_INTR_MASK));
            res = ata_check_status();
            if (res != 0)
                err = res;
            else
                err = ATA_RES_ERR_TIMEOUT;
            res = err;
        } else {
            CancelAlarm(ata_alarm_cb, 0);
            res = ata_pio_transfer(&atad_cmd_state);
        }
    } else {
        stat = ATA_CONTROL;
        while (--atad_cmd_state.blkcount != -1) {
            if ((res = ata_wait_busy()) < 0)
                break;
            if ((res = ata_pio_transfer(&atad_cmd_state)) < 0)
                break;
        }
        if (atad_cmd_state.type == 3 && res == 0) {
            if ((res = ata_wait_busy()) == 0)
                res = ata_check_status();
        }
        if (atad_cmd_state.type == 8 && res == 0) {
            if ((res = ata_wait_busy()) == 0)
                res = ata_check_status();
        }
        CancelAlarm(ata_alarm_cb, 0);
    }
    return res;
}

static int ata_bus_reset(void)
{
    SPD_REG16(SPD_R_IF_CTRL) = 0x80;
    DelayThread(100);
    SPD_REG16(SPD_R_IF_CTRL) = 0x48;
    DelayThread(3000);
    return ata_wait_busy();
}

int ata_reset_devices(void)
{
    if (ATA_CONTROL & 0x80)
        return ATA_RES_ERR_NOTREADY;
    ATA_CONTROL = 6;
    DelayThread(100);
    ATA_CONTROL = 2;
    DelayThread(3000);
    return ata_wait_busy();
}

int ata_device_idle(int device, int period)
{
    int res;

    if ((res = ata_io_start(0, 1, 0, period & 0xff, 0, 0, 0, device << 4, 0xe3)) != 0)
        return res;
    return ata_io_finish();
}

static int ata_device_identify(int device, void *info)
{
    int res;

    if ((res = ata_io_start(info, 1, 0, 0, 0, 0, 0, device << 4, 0xec)) != 0)
        return res;
    return ata_io_finish();
}

static int ata_device_pkt_identify(int device, void *info)
{
    int res;

    if ((res = ata_io_start(info, 1, 0, 0, 0, 0, 0, device << 4, 0xa1)) != 0)
        return res;
    return ata_io_finish();
}

int ata_device_sce_identify_drive(int device, void *data)
{
    int res;

    if ((res = ata_io_start(data, 1, 0xec, 0, 0, 0, 0, device << 4, 0x8e)) != 0)
        return res;
    return ata_io_finish();
}

static int ata_device_smart_enable(int device)
{
    int res;

    if ((res = ata_io_start(0, 1, 0xd8, 0, 0, 0x4f, 0xc2, device << 4, 0xb0)) != 0)
        return res;
    return ata_io_finish();
}

int ata_device_smart_get_status(int device)
{
    int res;

    if ((res = ata_io_start(0, 1, 0xda, 0, 0, 0x4f, 0xc2, device << 4, 0xb0)) == 0) {
        if ((res = ata_io_finish()) == 0) {
            if ((ATA->lcyl & 0xff) != 0x4f || (ATA->hcyl & 0xff) != 0xc2) {
                printf("ATA: error: SMART report exceeded threshold.\n");
                res = 1;
            }
        }
    }
    return res;
}

static int ata_device_set_transfer_mode(int device, u8 type, u8 mode)
{
    int res;

    if ((res = ata_io_start(0, 1, 3, (mode | type) & 0xff, 0, 0, 0, device << 4, 0xef)) != 0)
        return res;
    if ((res = ata_io_finish()) != 0)
        return res;
    switch (type) {
    case 8:
        ata_pio_mode(mode);
        break;
    case 0x20:
        ata_multiword_dma_mode(mode);
        break;
    case 0x40:
        ata_ultra_dma_mode(mode);
        break;
    }
    return 0;
}

static int ata_dma_run(void **buf, u32 blkcount, int dir)
{
    u32 bits;
    u32 count, nbytes;
    int i, res, err, stat;

    while (blkcount) {
        for (i = 0; i < 20; i++) {
            if ((count = SPD_REG16(SPD_R_DBUF_STAT) & 0x1f) != 0)
                break;
        }
        if (count)
            goto next_transfer;

        INTR_ENABLE(3);
        WaitEventFlag(ata_evflg, 3, 0x11, &bits);
        if (bits & 1) {
            printf("ATA: error: DmaRun, ata timedout\n");
            res = ata_check_status();
            if (res != 0)
                err = res;
            else
                err = ATA_RES_ERR_TIMEOUT;
            return err;
        }
        if (!(SPD_REG16(SPD_R_INTR_STAT) & 2)) {
            if (ATA_CONTROL & 1) {
                printf("ATA: error: error detected while DmaRun.\n");
                goto finish;
            }
            printf("ATA: warning: ata intr without error.\n");
            continue;
        }
        count = SPD_REG16(SPD_R_DBUF_STAT) & 0x1f;

    next_transfer:
        if (count > blkcount)
            count = blkcount;
        nbytes = count * 512;
        if ((res = dev9DmaTransfer(0, *buf, ((nbytes / 128) << 16) | 32, dir)) < 0)
            return res;
        *buf = (u8 *)*buf + nbytes;
        blkcount -= count;
    }

    for (i = 0; i < 100; i++) {
        if ((stat = SPD_REG16(SPD_R_INTR_STAT) & 1) != 0)
            break;
    }
    if (!stat) {
        INTR_ENABLE(1);
        return ata_io_finish();
    }

finish:
    CancelAlarm(ata_alarm_cb, 0);
    return ata_check_status();
}

int ata_device_dma_transfer(int device, void *buf, u32 lba, u32 nsectors, int dir)
{
    int res = 0;

    do {
        u32 len;

        if (nsectors == 0)
            break;
        len = nsectors;
        if (len > 256)
            len = 256;
        ata_set_dir(dir);
        if ((res = ata_io_start(buf, 1, 0, len & 0xff, lba & 0xff, (lba >> 8) & 0xff, (lba >> 16) & 0xff,
                                ((lba >> 24) & 0xf) | (device << 4) | 0x40, dir ? 0xca : 0xc8)) == 0)
            res = ata_dma_run(&buf, len, dir);
        lba += len;
        nsectors -= len;
    } while (res == 0);
    return res;
}

static void ata_get_security_status(int device)
{
    if (ata_device_identify(device, ata_param) == 0)
        atad_devinfo[device].security_status = ata_param[128];
}

int ata_device_sce_sec_set_password(int device, void *password)
{
    int res;

    if (atad_devinfo[device].security_status & 2)
        return 0;
    printf("ATA: warning: lock hdd.\n");
    memset(ata_param, 0, 512);
    memcpy(&ata_param[1], password, 32);
    if ((res = ata_io_start(ata_param, 1, 0xf1, 0, 0, 0, 0, device << 4, 0x8e)) == 0)
        res = ata_io_finish();
    ata_get_security_status(device);
    return res;
}

int ata_device_sce_sec_unlock(int device, void *password)
{
    int res;

    if (!(atad_devinfo[device].security_status & 4))
        return 0;
    memset(ata_param, 0, 512);
    ata_param[0] = 0;
    memcpy(&ata_param[1], password, 32);
    if ((res = ata_io_start(ata_param, 1, 0xf2, 0, 0, 0, 0, device << 4, 0x8e)) != 0)
        return res;
    if ((res = ata_io_finish()) != 0)
        return res;
    ata_get_security_status(device);
    if (!(atad_devinfo[device].security_status & 4))
        return 0;
    return ATA_RES_ERR_LOCKED;
}

int ata_device_sce_sec_erase(int device)
{
    int res;

    if (!(atad_devinfo[device].security_status & 2) || !(atad_devinfo[device].security_status & 4))
        return 0;
    printf("ATA: warning: raw format.\n");
    if ((res = ata_io_start(0, 1, 0xf3, 0, 0, 0, 0, device << 4, 0x8e)) != 0)
        goto done;
    if ((res = ata_io_finish()) != 0)
        goto done;
    if ((res = ata_io_start(0, 1, 0xf4, 0, 0, 0, 0, device << 4, 0x8e)) != 0)
        goto done;
    res = ata_io_finish();
done:
    ata_get_security_status(device);
    return res;
}

static void ata_device_probe(ata_devinfo_t *devinfo)
{
    u8 nsector, sector, lcyl, hcyl, select;

    devinfo->exists = 0;
    devinfo->has_packet = 2;
    if (ATA_CONTROL & 0x88)
        return;
    nsector = ATA->nsector;
    sector = ATA->sector;
    lcyl = ATA->lcyl;
    hcyl = ATA->hcyl;
    select = ATA->select;
    if (nsector != 1 || sector != 1)
        return;
    devinfo->exists = 1;
    if (lcyl == 0 && hcyl == 0)
        devinfo->has_packet = 0;
    if (lcyl == 0x14 && hcyl == 0xeb)
        devinfo->has_packet = 1;
}

static int ata_init_devices(ata_devinfo_t *devinfo)
{
    int i, res;

    if ((res = ata_reset_devices()) != 0)
        return res;
    ata_device_probe(&devinfo[0]);
    if (!devinfo[0].exists) {
        printf("ATA: error: there is no device0\n");
        devinfo[1].exists = 0;
        return 0;
    }
    if ((res = ata_device_select(1)) != 0)
        return res;
    if ((ATA_CONTROL & 0xff) == 0)
        devinfo[1].exists = 0;
    else
        ata_device_probe(&devinfo[1]);

    for (i = 0; i < 2; i++) {
        if (!devinfo[i].exists)
            continue;
        if (!devinfo[i].has_packet)
            devinfo[i].exists = (ata_device_identify(i, ata_param) == 0);
        if (devinfo[i].has_packet == 1)
            devinfo[i].exists = (ata_device_pkt_identify(i, ata_param) == 0);
        /* The rest is for hard disks only. */
        if (!devinfo[i].exists || devinfo[i].has_packet)
            continue;
        devinfo[i].total_sectors = (ata_param[61] << 16) | ata_param[60];
        devinfo[i].security_status = ata_param[128];
        ata_device_set_transfer_mode(i, 0x40, 4);
        ata_device_smart_enable(i);
        ata_device_idle(i, 0xff);
        if (ata_device_sce_identify_drive(i, ata_param) != 0) {
            printf("ATA: error: This is not SCE genuine Hdd\n");
            memset(&devinfo[i], 0, sizeof(ata_devinfo_t));
        }
    }
    return 0;
}

ata_devinfo_t *ata_get_devinfo(int device)
{
    if (ata_devinfo_init)
        return &atad_devinfo[device];
    ata_devinfo_init = 1;
    if (ata_bus_reset() != 0)
        return 0;
    if (ata_init_devices(atad_devinfo) != 0)
        return 0;
    return &atad_devinfo[device];
}

static int ata_create_event_flag(void)
{
    iop_event_t event;

    event.attr = 2;
    event.bits = 0;
    return CreateEventFlag(&event);
}

int _start(void)
{
    if (!(SPD_REG16(0x04) & 2) || !(SPD_REG16(0x0e) & 2)) {
        printf("ATA: error: there is no hdd\n");
        return 1;
    }
    ata_pio_mode(0);
    dev9RegisterIntrCb(1, ata_intr_cb);
    dev9RegisterIntrCb(0, ata_intr_cb);
    if ((ata_evflg = ata_create_event_flag()) < 0)
        return 1;
    return RegisterLibraryEntries(_exp_atad) != 0;
}

void ata_shutdown(void)
{
}
