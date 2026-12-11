/* HDD.IRX - clock, security unlock, ATA commands, memory, header checks. */
#include "hdd.h"

#define ATA_C_FLUSH_CACHE 0xe7
#define ATA_C_SMART 0xb0
#define ATA_S_SMART_SAVE_ATTR 0xd3

#define btoi(b) ((b) / 16 * 10 + (b) % 16)

static ps2time_t curTime = { 0, 7, 6, 5, 4, 3, 2000 };

int apaGetTime(ps2time_t *tm)
{
    u8 clock[8];

    if (sceCdReadClock(clock) != 0 && clock[0] == 0) {
        curTime.sec = btoi(clock[1]);
        curTime.min = btoi(clock[2]);
        curTime.hour = btoi(clock[3]);
        curTime.day = btoi(clock[5]);
        curTime.month = btoi(clock[6]);
        curTime.year = btoi(clock[7]) + 2000;
    }
    *tm = curTime;
    return 0;
}

static int apaGetIlinkId(u8 *id)
{
    u32 err = 0;

    memset(id, 0, 32);
    if (sceCdRI(id, &err) != 0 && err == 0)
        return 0;
    printf("hdd: error: cannot get ilink id\n");
    return -EIO;
}

int apaPassUnlock(int device)
{
    u8 id[32];
    int rv;

    if ((rv = apaGetIlinkId(id)) == 0)
        rv = ata_device_sce_sec_unlock(device, id);
    return rv;
}

/* Runs one ATA command without data. */
static inline int apaAtaCommand(int device, u16 feature, u16 nsector, u16 sector, u16 lcyl, u16 hcyl, u16 command)
{
    int rv;

    if ((rv = ata_io_start(NULL, 1, feature, nsector, sector, lcyl, hcyl, (device << 4) & 0xffff, command)) != 0)
        return rv;
    return ata_io_finish();
}

int apaFlushCache(int device)
{
    int rv;

    if ((rv = apaAtaCommand(device, 0, 0, 0, 0, 0, ATA_C_FLUSH_CACHE)) != 0)
        rv = -EIO;
    return rv;
}

int apaSmartSaveAttr(int device)
{
    int rv;

    if ((rv = apaAtaCommand(device, ATA_S_SMART_SAVE_ATTR, 0, 0, 0x4f, 0xc2, ATA_C_SMART)) != 0)
        rv = -EIO;
    return rv;
}

void *apaAllocMem(int size)
{
    int intr;
    void *mem;

    intr = CpuDisableIntr();
    if ((mem = AllocSysMemory(0, size, NULL)) == NULL)
        printf("hdd: error: out of memory\n");
    if (intr == 0)
        CpuEnableIntr();
    return mem;
}

u32 apaCheckSum(apa_header_t *header)
{
    u32 *words = (u32 *)header;
    u32 sum = 0;
    u32 i;

    for (i = 1; i < 256; i++)
        sum += words[i];
    return sum;
}

int apaReadHeader(int device, apa_header_t *header, u32 lba)
{
    if (fioSectorIo(device, header, lba, 2, 0))
        return -EIO;
    if (header->magic != APA_MAGIC)
        return -EIO;
    if (header->checksum != apaCheckSum(header))
        return -EIO;
    if (lba == 0) {
        if (strncmp(header->mbr.magic, "Sony Computer Entertainment Inc.", 32) != 0) {
            printf("hdd: error: invalid partition table or version newer than I know.\n");
            return -EIO;
        }
    }
    return 0;
}

int apaWriteHeader(int device, apa_header_t *header, u32 lba)
{
    return fioSectorIo(device, header, lba, 2, 1);
}

int apaGetFormat(int device, int *format)
{
    apa_cache_t *clink;
    u32 *words;
    u32 i;
    int rv;

    clink = apaCacheAlloc();
    *format = 0;
    if ((rv = apaReadHeader(device, clink->header, 0)) == 0) {
        *format = clink->header->mbr.version;
        if ((rv = fioSectorIo(device, clink->header, APA_SECTOR_PART_ERROR, 2, 0)) == 0) {
            words = (u32 *)clink->header;
            for (i = 0; i < 256; i++) {
                if ((i & 0x7f) && words[i] != 0)
                    rv = 1;
            }
        }
    }
    apaCacheFree(clink);
    return rv == 0;
}

void apaSetPartErrorSector(int device, void *buf, u32 lba, u32 value)
{
    memset(buf, 0, 512);
    *(u32 *)buf = value;
    ata_device_sector_io(device, buf, lba, 1, 1);
    apaFlushCache(device);
}

u32 apaGetPartitionMax(u32 totalLBA)
{
    int i;
    u32 size;

    for (i = 31; i != 0; i--) {
        size = 1 << i;
        if (size & (totalLBA >> 6))
            break;
    }
    size = 1 << i;
    if (size < (totalLBA >> 6))
        i++;
    return 1 << i;
}
