/* HDD.IRX - file operations of the "hdd" device and module start. */
#include "hdd.h"

typedef struct {
    const char *name;
    u16 version;
} ModuleInfo;

typedef struct {
    iop_file_t *f;
    u32 post;
    u16 nsub;
    u16 type;
    apa_id_t id;
    apa_sub_t parts[APA_MAXSUB + 1];
} hdd_file_slot_t;

typedef struct {
    apa_sub_t s[APA_MAXSUB];
} apa_subs_t;

typedef struct {
    u32 sub;
    u32 sector;
    u32 size;
    u32 mode;
    void *buffer;
} hddIoctl2Transfer_t;

typedef struct {
    char *desc;
    u16 type;
} fs_type_t;

ModuleInfo Module = { "hdd", APA_MODVER };

hdd_device_t hddDevices[2] = {
    { 0, 0, 0, 3 },
    { 0, 0, 0, 3 },
};

static int maxOpen = 1;

static hdd_file_slot_t *fileSlots;
static int fioSema;
static char *myName;

extern void __main(void);

static void fioEncrypt(u64 *id, u64 *out, u64 *in)
{
    apaEncrypt(*id, out, *in);
}

static int fioPassCmp(const u8 *a, const u8 *b)
{
    if (memcmp(a, b, APA_PASSMAX) != 0)
        return -EACCES;
    return 0;
}

static int fioCheckSize(int device, u32 size)
{
    if (hddDevices[device].partitionMaxSize < size)
        return -EINVAL;
    return 0;
}

static int fioGetSize(char *str)
{
    char *sizeList[] = { "128M", "256M", "512M", "1G", "2G", "4G", "8G", "16G", "32G" };
    int i;

    for (i = 0; i < 9; i++) {
        if (strcmp(sizeList[i], str) == 0)
            return 0x40000 << i;
    }
    printf("hdd: error: Invalid partition size, %s.\n", str);
    return -EINVAL;
}

static int fioGetStr(char **pp, char *dst, u32 max)
{
    char *end;
    u32 len;

    end = strchr(*pp, ',');
    if (end == NULL) {
        len = strlen(*pp);
        if (max < len)
            return -EINVAL;
        memcpy(dst, *pp, len);
        *pp += len;
    } else {
        len = end - *pp;
        if (max < len)
            return -EINVAL;
        memcpy(dst, *pp, len);
        *pp = end + 1;
        while (**pp == ' ')
            (*pp)++;
    }
    return 0;
}

static inline int fioGetFsType(char *str)
{
    fs_type_t fsTypes[] = {
        { "PFS", 0x0100 },
        { "CFS", 0x0101 },
        { "EXT2", 0x0083 },
        { "EXT2SWAP", 0x0082 },
    };
    u32 i;

    for (i = 0; i < 4; i++) {
        if (strcmp(fsTypes[i].desc, str) == 0)
            return fsTypes[i].type;
    }
    printf("hdd: error: Invalid fstype, %s.\n", str);
    return -EINVAL;
}

static int fioGetInput(char *arg, apa_params_t *params)
{
    char szBuf[16];
    int rv;

    if (arg == NULL)
        return -EINVAL;
    memset(params, 0, sizeof(apa_params_t));
    while (*arg == ' ')
        arg++;
    if (*arg == 0 || *arg == ',')
        return -EINVAL;
    if ((rv = fioGetStr(&arg, params->id.str, APA_IDMAX)) != 0)
        return rv;
    if (*arg == 0)
        return 0;
    if ((rv = fioGetStr(&arg, (char *)params->fpwd.str, APA_PASSMAX)) != 0)
        return rv;
    if (params->fpwd.str[0] != 0)
        fioEncrypt((u64 *)params, (u64 *)&params->fpwd, (u64 *)&params->fpwd);
    if (*arg == 0)
        return 0;
    if ((rv = fioGetStr(&arg, (char *)params->rpwd.str, APA_PASSMAX)) != 0)
        return rv;
    if (params->rpwd.str[0] != 0)
        fioEncrypt((u64 *)params, (u64 *)&params->rpwd, (u64 *)&params->rpwd);
    if (*arg == 0)
        return 0;
    memset(szBuf, 0, sizeof(szBuf));
    if ((rv = fioGetStr(&arg, szBuf, sizeof(szBuf))) != 0)
        return rv;
    if ((rv = fioGetSize(szBuf)) < 0)
        return rv;
    params->size = rv;
    if (*arg == 0)
        return 0;
    memset(szBuf, 0, sizeof(szBuf));
    if ((rv = fioGetStr(&arg, szBuf, sizeof(szBuf))) != 0)
        return rv;
    if ((rv = fioGetFsType(szBuf)) < 0)
        return rv;
    params->type = rv;
    return 0;
}

static int fioGetSlot(apa_params_t *params, hdd_file_slot_t **slot)
{
    int i;

    for (i = 0; i < maxOpen; i++) {
        if (fileSlots[i].f != NULL) {
            if (memcmp(fileSlots[i].id.str, params->id.str, APA_IDMAX) == 0)
                return -EBUSY;
        }
    }
    for (i = 0; i < maxOpen; i++) {
        if (fileSlots[i].f == NULL) {
            *slot = &fileSlots[i];
            return 0;
        }
    }
    return -EMFILE;
}

static apa_cache_t *apaInsertPartition(int device, apa_params_t *params, u32 sector, u32 next, u32 prev,
                                       u32 length, int *err)
{
    apa_cache_t *clink;
    apa_header_t *header;

    if ((clink = apaCacheGetHeader(device, sector, 1, err)) == NULL)
        return NULL;
    memset(clink->header, 0, sizeof(apa_header_t));
    clink->header->magic = APA_MAGIC;
    clink->header->start = sector;
    clink->header->next = next;
    clink->header->prev = prev;
    clink->header->length = length;
    clink->header->type = params->type;
    clink->header->flags = params->flags;
    clink->header->modver = APA_MODVER;
    clink->header->id = params->id;
    header = clink->header;
    if (params->flags & APA_FLAG_SUB) {
        header->main = params->main;
        clink->header->number = params->number;
    } else {
        if (strncmp(header->id.str, "_tmp", APA_IDMAX) != 0) {
            clink->header->rpwd = params->rpwd;
            clink->header->fpwd = params->fpwd;
        }
    }
    apaGetTime(&clink->header->created.t);
    clink->flags |= APA_CACHE_DIRTY;
    return clink;
}

static apa_cache_t *apaFindEmptyBlock(int device, apa_params_t *params, u32 sector, int *err)
{
    apa_cache_t *clink_empty;
    apa_cache_t *clink_this;
    apa_cache_t *clink_next;
    u32 start;

    if ((clink_this = apaCacheGetHeader(device, sector, 0, err)) == NULL)
        return NULL;
    while (clink_this->header->length != params->size) {
        if ((clink_next = apaCacheGetHeader(device, clink_this->header->next, 0, err)) == NULL) {
            apaCacheFree(clink_this);
            return NULL;
        }
        clink_this->header->length /= 2;
        clink_empty = apaFillHeader(device, clink_this->header->start + clink_this->header->length,
                                    clink_this->header->next, clink_this->header->start,
                                    clink_this->header->length);
        start = clink_empty->header->start;
        clink_this->header->next = start;
        clink_this->flags |= APA_CACHE_DIRTY;
        start = clink_empty->header->start;
        clink_next->header->prev = start;
        clink_next->flags |= APA_CACHE_DIRTY;
        apaCacheFlushAllDirty(device);
        apaCacheFree(clink_empty);
        apaCacheFree(clink_next);
    }
    apaCacheFree(clink_this);
    clink_this = apaInsertPartition(device, params, clink_this->header->start, clink_this->header->next,
                                    clink_this->header->prev, params->size, err);
    apaCacheFlushAllDirty(device);
    return clink_this;
}

static apa_cache_t *apaFindPartition(int device, char *id, int *err)
{
    apa_cache_t *clink;

    clink = apaCacheGetHeader(device, 0, 0, err);
    while (clink != NULL) {
        if (!(clink->header->flags & APA_FLAG_SUB)) {
            if (memcmp(clink->header->id.str, id, APA_IDMAX) == 0)
                return clink;
        }
        clink = apaGetNextHeader(clink, err);
    }
    *err = *err == 0 ? -ENOENT : *err;
    return NULL;
}

static void apaAddEmptyBlock(apa_header_t *header, u32 *emptyBlocks)
{
    int i;

    if (header->type == 0) {
        for (i = 0; i < 32; i++) {
            if (header->length == (1 << i)) {
                if (emptyBlocks[i] == 0) {
                    emptyBlocks[i] = header->start;
                    return;
                }
            }
        }
    }
}

static apa_cache_t *apaAddPartitionHere(int device, apa_params_t *params, u32 *emptyBlocks, u32 sector,
                                        int *err)
{
    apa_cache_t *clink_this;
    apa_cache_t *clink_next;
    apa_cache_t *clink_new;
    u32 i;
    u32 tmp;
    u32 part_end;
    u32 start;

    /* walk the empty blocks */
    for (i = 0; i < 32; i++) {
        if ((1 << i) >= params->size) {
            if (emptyBlocks[i] != 0)
                return apaFindEmptyBlock(device, params, emptyBlocks[i], err);
        }
    }
    clink_this = apaCacheGetHeader(device, sector, 0, err);
    part_end = clink_this->header->start + clink_this->header->length;
    tmp = part_end % params->size ? params->size - part_end % params->size : 0;
    if (part_end + params->size + tmp > hddDevices[device].totalLBA) {
        *err = -ENOSPC;
        apaCacheFree(clink_this);
        return NULL;
    }
    if ((clink_next = apaCacheGetHeader(device, 0, 0, err)) == NULL) {
        apaCacheFree(clink_this);
        return NULL;
    }
    while (part_end % params->size) {
        i = params->size >> 1;
        while (0x3FFFF < i) {
            if (!(part_end % i)) {
                clink_new = apaFillHeader(device, part_end, 0, clink_this->header->start, i);
                clink_this->header->next = part_end;
                clink_this->flags |= APA_CACHE_DIRTY;
                start = clink_new->header->start;
                clink_next->header->prev = start;
                part_end += i;
                clink_next->flags |= APA_CACHE_DIRTY;
                apaCacheFlushAllDirty(device);
                apaCacheFree(clink_this);
                clink_this = clink_new;
                break;
            }
            i >>= 1;
        }
    }
    if ((clink_new = apaInsertPartition(device, params, part_end, 0, clink_this->header->start, params->size,
                                        err)) != NULL) {
        clink_this->header->next = part_end;
        clink_this->flags |= APA_CACHE_DIRTY;
        start = clink_new->header->start;
        clink_next->header->prev = start;
        clink_next->flags |= APA_CACHE_DIRTY;
        apaCacheFlushAllDirty(device);
    }
    apaCacheFree(clink_this);
    apaCacheFree(clink_next);
    return clink_new;
}

static int apaOpen(int device, hdd_file_slot_t *fileSlot, apa_params_t *params, int mode)
{
    u32 emptyBlocks[32];
    int rv;
    apa_cache_t *clink;
    apa_cache_t *clink2;
    u32 sector = 0;
    u32 start;
    u32 sector1;
    u32 sector2;

    clink = apaCacheGetHeader(device, 0, 0, &rv);
    memset(emptyBlocks, 0, sizeof(emptyBlocks));
    while (clink != NULL) {
        sector = clink->sector;
        if (!(clink->header->flags & APA_FLAG_SUB)
            && memcmp(clink->header->id.str, params->id.str, APA_IDMAX) == 0)
            break;
        apaAddEmptyBlock(clink->header, emptyBlocks);
        clink = apaGetNextHeader(clink, &rv);
    }
    if (rv != 0)
        return rv;
    if (clink == NULL && (mode & O_CREAT)) {
        if ((rv = fioCheckSize(device, params->size)) < 0)
            return rv;
        if (*(u16 *)params->id.str == 0x5F5F) /* "__" */
            return -EINVAL;
        if ((clink = apaAddPartitionHere(device, params, emptyBlocks, sector, &rv)) == NULL)
            return rv;
        start = clink->header->start;
        sector1 = start + 8;
        sector2 = start + 0x2000;
        clink2 = apaCacheAlloc();
        memset(clink2->header, 0, sizeof(apa_header_t));
        fioSectorIo(device, clink2->header, sector1, 2, 1);
        fioSectorIo(device, clink2->header, sector2, 2, 1);
        apaCacheFree(clink2);
    } else {
        rv = -ENOENT;
    }
    if (clink != NULL) {
        fileSlot->parts[0].start = clink->header->start;
        fileSlot->parts[0].length = clink->header->length;
        *(apa_subs_t *)&fileSlot->parts[1] = *(apa_subs_t *)clink->header->subs;
        fileSlot->type = clink->header->type;
        fileSlot->nsub = clink->header->nsub;
        fileSlot->id = clink->header->id;
        apaCacheFree(clink);
        if ((rv = fioPassCmp(clink->header->fpwd.str, params->fpwd.str)) == 0)
            return 0;
        if (mode & O_WRONLY)
            return -EACCES;
        rv = fioPassCmp(clink->header->rpwd.str, params->rpwd.str);
    }
    return rv;
}

static inline int fioIsOpen(char *id)
{
    int i;

    for (i = 0; i < maxOpen; i++) {
        if (fileSlots[i].f != NULL) {
            if (memcmp(fileSlots[i].id.str, id, APA_IDMAX) == 0)
                return 1;
        }
    }
    return 0;
}

static int apaRemove(int device, char *id, u8 *fpwd)
{
    int rv;
    apa_cache_t *clink;
    apa_cache_t *clink_sub;
    int i;

    if (fioIsOpen(id))
        return -EBUSY;
    if (id[0] == '_' && id[1] == '_')
        return -EACCES;
    if ((clink = apaFindPartition(device, id, &rv)) != NULL) {
        if ((rv = fioPassCmp(clink->header->fpwd.str, fpwd)) == 0) {
            i = clink->header->nsub;
            clink->header->nsub = 0;
            clink->flags |= APA_CACHE_DIRTY;
            apaCacheFlushAllDirty(device);
            for (i--; i != -1; i--) {
                if ((clink_sub = apaCacheGetHeader(device, clink->header->subs[i].start, 0, &rv)) != NULL) {
                    if ((rv = apaDelete(clink_sub)) != 0)
                        break;
                }
            }
            if (rv == 0)
                return apaDelete(clink);
        }
        apaCacheFree(clink);
    }
    return rv;
}

static int ioctl2AddSub(hdd_file_slot_t *fileSlot, char *argp)
{
    apa_params_t params;
    u32 emptyBlocks[32];
    int rv;
    apa_cache_t *clink;
    u32 sector = 0;
    u32 length;
    u32 number;
    int device = fileSlot->f->unit;

    if (!(fileSlot->f->mode & O_WRONLY))
        return -EACCES;
    if (!(fileSlot->nsub < APA_MAXSUB))
        return -EFBIG;
    memset(&params, 0, sizeof(apa_params_t));
    if ((rv = fioGetSize(argp)) < 0)
        return rv;
    params.size = rv;
    params.flags = APA_FLAG_SUB;
    params.type = fileSlot->type;
    number = fileSlot->nsub + 1;
    params.main = fileSlot->parts[0].start;
    params.number = number;
    if ((rv = fioCheckSize(device, params.size)) < 0)
        return rv;
    memset(emptyBlocks, 0, sizeof(emptyBlocks));
    clink = apaCacheGetHeader(device, 0, 0, &rv);
    while (clink != NULL) {
        sector = clink->sector;
        apaAddEmptyBlock(clink->header, emptyBlocks);
        clink = apaGetNextHeader(clink, &rv);
    }
    if (rv != 0)
        return rv;
    if ((clink = apaAddPartitionHere(device, &params, emptyBlocks, sector, &rv)) == NULL)
        return rv;
    sector = clink->header->start;
    length = clink->header->length;
    apaCacheFree(clink);
    if ((clink = apaCacheGetHeader(device, fileSlot->parts[0].start, 0, &rv)) == NULL)
        return rv;
    clink->header->subs[clink->header->nsub].start = sector;
    clink->header->subs[clink->header->nsub].length = length;
    clink->header->nsub++;
    fileSlot->nsub++;
    fileSlot->parts[fileSlot->nsub].start = sector;
    fileSlot->parts[fileSlot->nsub].length = length;
    clink->flags |= APA_CACHE_DIRTY;
    apaCacheFlushAllDirty(device);
    apaCacheFree(clink);
    return rv;
}

static int ioctl2DeleteLastSub(hdd_file_slot_t *fileSlot)
{
    int rv;
    int device = fileSlot->f->unit;
    apa_cache_t *mainPart;
    apa_cache_t *subPart;

    if (!(fileSlot->f->mode & O_WRONLY))
        return -EACCES;
    if (fileSlot->nsub == 0)
        return -ENOENT;
    if ((mainPart = apaCacheGetHeader(device, fileSlot->parts[0].start, 0, &rv)) == NULL)
        return rv;
    if ((subPart = apaCacheGetHeader(device, mainPart->header->subs[mainPart->header->nsub - 1].start, 0,
                                     &rv)) != NULL) {
        fileSlot->nsub--;
        mainPart->header->nsub--;
        mainPart->flags |= APA_CACHE_DIRTY;
        apaCacheFlushAllDirty(device);
        rv = apaDelete(subPart);
    }
    apaCacheFree(mainPart);
    return rv;
}

static void fioGetStatFromHeader(apa_cache_t *clink, iox_stat_t *stat)
{
    stat->mode = clink->header->type;
    stat->attr = clink->header->flags;
    stat->size = clink->header->length;
    stat->hisize = 0;
    stat->ctime = clink->header->created;
    stat->atime = clink->header->created;
    stat->mtime = clink->header->created;
    if (clink->header->flags & APA_FLAG_SUB)
        stat->private_0 = clink->header->number;
    else
        stat->private_0 = clink->header->nsub;
    stat->private_1 = 0;
    stat->private_2 = 0;
    stat->private_3 = 0;
    stat->private_4 = 0;
    stat->private_5 = 0;
}

static int devctlSwapTemp(int device, char *argp)
{
    apa_params_t params;
    char szBuf[APA_IDMAX];
    int rv;
    apa_cache_t *partTemp;
    apa_cache_t *partNew;

    if ((rv = fioGetInput(argp, &params)) < 0)
        return rv;
    if (*(u16 *)params.id.str == 0x5F5F) /* "__" */
        return -EINVAL;
    memset(szBuf, 0, APA_IDMAX);
    strcpy(szBuf, "_tmp");
    if ((partTemp = apaFindPartition(device, szBuf, &rv)) == NULL)
        return rv;
    if ((partNew = apaFindPartition(device, params.id.str, &rv)) != NULL) {
        if ((rv = fioPassCmp(partNew->header->fpwd.str, params.fpwd.str)) == 0) {
            partTemp->header->id = partNew->header->id;
            partTemp->header->rpwd = partNew->header->rpwd;
            partTemp->header->fpwd = partNew->header->fpwd;
            memset(partNew->header->id.str, 0, 8);
            strcpy(partNew->header->id.str, "_tmp");
            memset(partNew->header->rpwd.str, 0, APA_PASSMAX);
            memset(partNew->header->fpwd.str, 0, APA_PASSMAX);
            partTemp->flags |= APA_CACHE_DIRTY;
            partNew->flags |= APA_CACHE_DIRTY;
            apaCacheFlushAllDirty(device);
        }
        apaCacheFree(partNew);
    }
    apaCacheFree(partTemp);
    return rv;
}

static void fioSetPartError(int device, u32 lba)
{
    apa_cache_t *clink;

    clink = apaCacheAlloc();
    apaSetPartErrorSector(device, clink->header, APA_SECTOR_SECTOR_ERROR, lba);
    apaCacheFree(clink);
}

static int fioGetPartError(int device, u32 lba, u32 *lba_out)
{
    apa_cache_t *clink;
    int rv;

    if ((clink = apaCacheAlloc()) == NULL)
        return -ENOMEM;
    rv = fioSectorIo(device, clink->header, lba, 1, 0);
    if (rv == 0) {
        if (lba_out != NULL)
            *lba_out = clink->header->checksum;
        if (clink->header->checksum != 0)
            rv = 1;
    }
    apaCacheFree(clink);
    return rv;
}

static int fioDataTransfer(iop_file_t *f, void *buf, int size, int mode)
{
    hdd_file_slot_t *fileSlot = f->privdata;
    u32 nsectors;
    int rv;

    nsectors = (u32)size / 512;
    if (size & 0x1FF)
        return -EINVAL;
    if (fileSlot->post + nsectors >= 0x1FF9)
        nsectors = 0x1FF8 - fileSlot->post;
    if (nsectors == 0)
        return 0;
    WaitSema(fioSema);
    rv = fioSectorIo(f->unit, buf, fileSlot->post + fileSlot->parts[0].start + 8, nsectors, mode);
    SignalSema(fioSema);
    if (rv == 0) {
        fileSlot->post += nsectors;
        rv = nsectors << 9;
    }
    return rv;
}

static int ioctl2Transfer(int device, hdd_file_slot_t *fileSlot, hddIoctl2Transfer_t *arg)
{
    u32 sub = arg->sub;
    u32 sector = arg->sector;
    u32 size = arg->size;

    if (fileSlot->nsub < sub)
        return -ENODEV;
    /* the main partition can only be accessed after its first 4 MB, sub partitions after their header */
    if (sub == 0 ? sector < 0x2000 : sector < 2)
        return -ENXIO;
    if (fileSlot->parts[sub].length < sector + size)
        return -ENXIO;
    return fioSectorIo(device, arg->buffer, fileSlot->parts[sub].start + sector, size, arg->mode);
}

static int hddInit(iop_device_t *dev)
{
    iop_sema_t sema;

    sema.attr = 1;
    sema.initial = 1;
    sema.max = 1;
    sema.option = 0;
    fioSema = CreateSema(&sema);
    return 0;
}

static int hddDeinit(iop_device_t *dev)
{
    DeleteSema(fioSema);
    return 0;
}

static inline u32 fioPartitionMax(int device)
{
    return hddDevices[device].partitionMaxSize;
}

static inline int fioFormat(int device)
{
    apa_params_t params;
    u32 emptyBlocks[32];
    int rv;
    apa_cache_t *clink;
    u32 i;

    /* clear the error sectors and the partition headers */
    clink = apaCacheAlloc();
    memset(clink->header, 0, sizeof(apa_header_t));
    if ((rv = fioSectorIo(device, clink->header, APA_SECTOR_PART_ERROR, 1, 1)) != 0)
        goto fail;
    if ((rv = fioSectorIo(device, clink->header, APA_SECTOR_SECTOR_ERROR, 1, 1)) != 0)
        goto fail;
    for (i = 0; i + 0x2000 < hddDevices[device].totalLBA; i += 0x40000)
        fioSectorIo(device, clink->header, i + 0x2000, 2, 1);
    apaCacheFree(clink);
    if ((rv = apaJournalReset(device)) != 0)
        return rv;
    if ((clink = apaCacheGetHeader(device, 0, 1, &rv)) != NULL) {
        memset(clink->header, 0, sizeof(apa_header_t));
        clink->header->magic = APA_MAGIC;
        clink->header->length = 0x40000;
        clink->header->type = APA_TYPE_MBR;
        strcpy(clink->header->id.str, "__mbr");
        strncpy(clink->header->mbr.magic, "Sony Computer Entertainment Inc.", 32);
        clink->header->mbr.version = 2;
        clink->header->mbr.nsector = 0;
        apaGetTime(&clink->header->created.t);
        apaGetTime(&clink->header->mbr.created.t);
        clink->header->checksum = apaCheckSum(clink->header);
        clink->flags |= APA_CACHE_DIRTY;
        apaCacheFlushDirty(clink);
        apaFlushCache(device);
        apaCacheFree(clink);
        hddDevices[device].status = 0;
        hddDevices[device].format = 2;
    }
    memset(emptyBlocks, 0, sizeof(emptyBlocks));
    memset(&params, 0, sizeof(apa_params_t));
    params.type = APA_TYPE_PFS;
    params.size = 0x40000;
    strcpy(params.id.str, "__net");
    if ((clink = apaAddPartitionHere(device, &params, emptyBlocks, 0, &rv)) == NULL)
        return rv;
    apaCacheFree(clink);
    params.size *= 2;
    if (fioPartitionMax(device) < params.size)
        params.size = fioPartitionMax(device);
    strcpy(params.id.str, "__system");
    if ((clink = apaAddPartitionHere(device, &params, emptyBlocks, clink->sector, &rv)) == NULL)
        return rv;
    apaCacheFree(clink);
    params.size *= 2;
    if (fioPartitionMax(device) < params.size)
        params.size = fioPartitionMax(device);
    strcpy(params.id.str, "__sysconf");
    if ((clink = apaAddPartitionHere(device, &params, emptyBlocks, clink->sector, &rv)) == NULL)
        return rv;
    apaCacheFree(clink);
    params.size *= 2;
    if (fioPartitionMax(device) < params.size)
        params.size = fioPartitionMax(device);
    memset(params.id.str, 0, APA_IDMAX);
    strcpy(params.id.str, "__common");
    if ((clink = apaAddPartitionHere(device, &params, emptyBlocks, clink->sector, &rv)) != NULL) {
fail:
        apaCacheFree(clink);
    }
    return rv;
}

static int hddFormat(iop_file_t *f)
{
    int device = f->unit;

    if (device >= 2)
        return -ENXIO;
    return fioFormat(device);
}

static int hddOpen(iop_file_t *f, char *name, int mode)
{
    apa_params_t params;
    hdd_file_slot_t *fileSlot;
    int rv;

    if (f->unit >= 2 || hddDevices[f->unit].status != 0)
        return -ENODEV;
    if (!(f->mode & O_DIROPEN)) {
        if ((rv = fioGetInput(name, &params)) < 0)
            return rv;
    }
    WaitSema(fioSema);
    if ((rv = fioGetSlot(&params, &fileSlot)) == 0) {
        if (!(f->mode & O_DIROPEN))
            rv = apaOpen(f->unit, fileSlot, &params, mode);
        if (rv == 0) {
            fileSlot->f = f;
            f->privdata = fileSlot;
        }
    }
    SignalSema(fioSema);
    return rv;
}

static int hddClose(iop_file_t *f)
{
    hdd_file_slot_t *fileSlot = f->privdata;

    WaitSema(fioSema);
    memset(fileSlot, 0, sizeof(hdd_file_slot_t));
    SignalSema(fioSema);
    return 0;
}

static int hddRead(iop_file_t *f, void *buf, int size)
{
    return fioDataTransfer(f, buf, size, 0);
}

static int hddWrite(iop_file_t *f, void *buf, int size)
{
    if (!(f->mode & O_WRONLY))
        return -EACCES;
    return fioDataTransfer(f, buf, size, 1);
}

static int hddLseek(iop_file_t *f, int post, int whence)
{
    hdd_file_slot_t *fileSlot;
    u32 base;
    u32 pos;
    int nsectors;
    int rv;

    WaitSema(fioSema);
    base = 0;
    fileSlot = f->privdata;
    nsectors = post / 512;
    if (post % 512) {
        rv = -EINVAL;
    } else {
        switch (whence) {
        case 0:
            break;
        case 1:
            base = fileSlot->post;
            break;
        case 2:
            base = 0x1FF8;
            break;
        default:
            rv = -EINVAL;
            goto out;
        }
        pos = base + nsectors;
        if (nsectors < 0 && base < pos)
            rv = -EINVAL;
        else if (nsectors > 0 && pos < base)
            rv = -EINVAL;
        else if (pos > 0x1FF8)
            rv = -EINVAL;
        else {
            fileSlot->post = pos;
            rv = pos << 9;
        }
    }
out:
    SignalSema(fioSema);
    return rv;
}

static int hddIoctl2(iop_file_t *f, int req, void *argp, u32 arglen, void *bufp, u32 buflen)
{
    u32 err_lba;
    hdd_file_slot_t *fileSlot = f->privdata;
    int rv = 0;

    WaitSema(fioSema);
    switch (req) {
    case 0x6801: /* add a sub partition */
        rv = ioctl2AddSub(fileSlot, argp);
        break;
    case 0x6802: /* delete the last sub partition */
        rv = ioctl2DeleteLastSub(fileSlot);
        break;
    case 0x6803: /* number of sub partitions */
        rv = fileSlot->nsub;
        break;
    case 0x6804: /* flush the drive cache */
        rv = apaFlushCache(f->unit);
        break;
    case 0x6832: /* raw sector transfer */
        rv = ioctl2Transfer(f->unit, fileSlot, argp);
        break;
    case 0x6833: /* size of a (sub) partition */
        rv = fileSlot->parts[*(u32 *)argp].length;
        break;
    case 0x6834: /* mark the partition as bad */
        fioSetPartError(f->unit, fileSlot->parts[0].start);
        break;
    case 0x6835: /* is the partition marked as bad */
        if ((rv = fioGetPartError(f->unit, APA_SECTOR_SECTOR_ERROR, &err_lba)) > 0) {
            if (err_lba == fileSlot->parts[0].start)
                fioSetPartError(f->unit, 0);
            rv = 0;
        }
        break;
    default:
        rv = -EINVAL;
        break;
    }
    SignalSema(fioSema);
    return rv;
}

static int hddRemove(iop_file_t *f, char *name)
{
    apa_params_t params;
    int rv;

    if ((rv = fioGetInput(name, &params)) < 0)
        return rv;
    WaitSema(fioSema);
    rv = apaRemove(f->unit, params.id.str, params.fpwd.str);
    SignalSema(fioSema);
    return rv;
}

static int hddGetStat(iop_file_t *f, char *name, iox_stat_t *stat)
{
    apa_params_t params;
    int rv;
    apa_cache_t *clink;

    if ((rv = fioGetInput(name, &params)) < 0)
        return rv;
    WaitSema(fioSema);
    if ((clink = apaFindPartition(f->unit, params.id.str, &rv)) != NULL) {
        if ((rv = fioPassCmp(clink->header->rpwd.str, params.rpwd.str)) == 0
            || (rv = fioPassCmp(clink->header->fpwd.str, params.fpwd.str)) == 0)
            fioGetStatFromHeader(clink, stat);
        apaCacheFree(clink);
    }
    SignalSema(fioSema);
    return rv;
}

static int hddDread(iop_file_t *f, iox_dirent_t *dirent)
{
    int rv;
    hdd_file_slot_t *fileSlot = f->privdata;
    apa_cache_t *clink;
    apa_cache_t *clink_main;

    if (!(f->mode & O_DIROPEN))
        return -ENOTDIR;
    if (fileSlot->parts[0].start == -1)
        return 0;
    WaitSema(fioSema);
    if ((clink = apaCacheGetHeader(f->unit, fileSlot->parts[0].start, 0, &rv)) != NULL) {
        if (clink->header->length != 0) {
            if (clink->header->flags & APA_FLAG_SUB) {
                /* a sub partition is listed with the name of its main partition */
                if ((clink_main = apaCacheGetHeader(f->unit, clink->header->main, 0, &rv)) != NULL) {
                    rv = strlen(clink_main->header->id.str);
                    strcpy(dirent->name, clink_main->header->id.str);
                    apaCacheFree(clink_main);
                }
            } else {
                rv = strlen(clink->header->id.str);
                strcpy(dirent->name, clink->header->id.str);
            }
            fioGetStatFromHeader(clink, &dirent->stat);
            if (clink->header->next == 0)
                fileSlot->parts[0].start = -1;
            else
                fileSlot->parts[0].start = clink->header->next;
        }
        apaCacheFree(clink);
    }
    SignalSema(fioSema);
    return rv;
}

static int hddDevctl(iop_file_t *f, const char *name, int cmd, void *arg, u32 arglen, void *bufp, u32 buflen)
{
    int rv = 0;

    WaitSema(fioSema);
    switch (cmd) {
    case 0x4801: /* largest partition size */
        rv = hddDevices[f->unit].partitionMaxSize;
        break;
    case 0x4802: /* size of the drive */
        rv = hddDevices[f->unit].totalLBA;
        break;
    case 0x4803: /* idle timer */
        rv = ata_device_idle(f->unit, *(u8 *)arg);
        break;
    case 0x4804: /* flush the drive cache */
        rv = apaFlushCache(f->unit);
        break;
    case 0x4805: /* swap a partition with "_tmp" */
        rv = devctlSwapTemp(f->unit, arg);
        break;
    case 0x4806: /* power off */
        apaSmartSaveAttr(f->unit);
        dev9Shutdown();
        break;
    case 0x4807: /* drive status */
        rv = hddDevices[f->unit].status;
        break;
    case 0x4808: /* format version */
        rv = hddDevices[f->unit].format;
        break;
    case 0x4809: /* S.M.A.R.T. status */
        rv = ata_device_smart_return_status(f->unit);
        break;
    case 0x480A: /* free sectors */
        rv = apaGetFreeSectors(f->unit, bufp, hddDevices);
        break;
    case 0x6832: /* current time */
        rv = apaGetTime(bufp);
        break;
    default:
        rv = -EINVAL;
        break;
    }
    SignalSema(fioSema);
    return rv;
}

static int hddUnsupported(void)
{
    return -1;
}

static void *hddFioOps[] = {
    hddInit,
    hddDeinit,
    hddFormat,
    hddOpen,
    hddClose,
    hddRead,
    hddWrite,
    hddLseek,
    hddUnsupported, /* ioctl */
    hddRemove,
    hddUnsupported, /* mkdir */
    hddUnsupported, /* rmdir */
    hddOpen,        /* dopen */
    hddClose,       /* dclose */
    hddDread,
    hddGetStat,
    hddUnsupported, /* chstat */
    hddUnsupported, /* rename */
    hddUnsupported, /* chdir */
    hddUnsupported, /* sync */
    hddUnsupported, /* mount */
    hddUnsupported, /* umount */
    hddUnsupported, /* lseek64 */
    hddDevctl,
    hddUnsupported, /* symlink */
    hddUnsupported, /* readlink */
    hddIoctl2,
};

static iop_device_t hddFioDev = { "hdd", 0x10000010, 1, "HDD", hddFioOps };

static int printUsage(void)
{
    printf("hdd: error: Usage: %s [-o <maxopen>]\n", myName);
    return 1;
}

int main(int argc, char *argv[])
{
    ps2time_t tm;
    int i;
    u32 cacheSize = 3;
    ata_devinfo_t *hddInfo;
    int size;
    u32 n;
    char *p;

    myName = (p = strrchr(argv[0], '/')) != NULL ? p + 1 : argv[0];
    argc--;
    argv++;
    while (argc > 0 && argv[0][0] == '-') {
        if (strcmp("-o", argv[0]) == 0) {
            argc--;
            argv++;
            if (argc <= 0)
                return printUsage();
            n = strtol(argv[0], NULL, 10);
            if (n - 1 < 32)
                maxOpen = n;
        } else if (strcmp("-n", argv[0]) == 0) {
            argc--;
            argv++;
            if (argc <= 0)
                return printUsage();
            n = strtol(argv[0], NULL, 10);
            if (cacheSize < n)
                cacheSize = n;
        } else {
            return printUsage();
        }
        argc--;
        argv++;
    }
    printf("hdd: max open = %d, %d buffers\n", maxOpen, cacheSize);
    /* DEBT(FAKE): the message is in the module, the code that printed it is not. */
    if (0)
        printf("hdd: error: Partition = %d\n", 0);
    if (apaGetTime(&tm) != 0) {
        printf("hdd: error: could not get date\n");
        return 1;
    }
    printf("hdd: %02d:%02d:%02d %02d/%02d/%d\n", tm.hour, tm.min, tm.sec, tm.month, tm.day, tm.year);
    for (i = 0; i < 2; i++) {
        if ((hddInfo = ata_get_devinfo(i)) == NULL) {
            printf("hdd: error: ata initialization failed.\n");
            return 1;
        }
        if (hddInfo->exists != 0 && hddInfo->has_packet == 0) {
            hddDevices[i].status--;
            hddDevices[i].totalLBA = hddInfo->total_sectors;
            hddDevices[i].partitionMaxSize = apaGetPartitionMax(hddDevices[i].totalLBA);
            if (apaPassUnlock(i) == 0)
                hddDevices[i].status--;
            printf("hdd: disk%d: 0x%08x sectors, max 0x%08x\n", i, hddDevices[i].totalLBA,
                   hddDevices[i].partitionMaxSize);
        }
    }
    size = maxOpen * sizeof(hdd_file_slot_t);
    if ((fileSlots = apaAllocMem(size)) != NULL)
        memset(fileSlots, 0, size);
    apaCacheInit(cacheSize);
    for (i = 0; i < 2; i++) {
        if (hddDevices[i].status < 2) {
            if (apaJournalRestore(i) != 0)
                return 1;
            if (apaGetFormat(i, &hddDevices[i].format))
                hddDevices[i].status--;
            printf("hdd: drive status %d, format version %08x\n", hddDevices[i].status, hddDevices[i].format);
        }
    }
    DelDrv("hdd");
    if (AddDrv(&hddFioDev) != 0)
        return 1;
    printf("hdd: version %04x driver start.\n", APA_MODVER);
    return 0;
}
