/* tu_109 0x165eb8-0x1691c8: medium; hddcopy (config/tu_map.tsv) */
/* Installs the game's disc files on the PS2 hard disk. A background thread creates the partition, copies each file
 * from the DVD with a compare after every write, and writes the browser icon data. libmscd.c uses the other parts:
 * mounting, the check of an existing install, and reads from the installed files. Also here: the two pictures the
 * menu (sa_menu.c) draws while installing, and a test that compares the installed files with the DVD. */
#include "common.h"
#include "ffx/gs_psm.h"
#include "ffx/dma_channel.h"
#include "ffx/yi_map.h"
#include "ffx/atel_movie.h"
#include "ffx/assert_funcs.h"
#include "ffx/cd_hdd_install.h"
#include "ffx/movie_work.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/globals.h"
#include "vu0.h"
#include "ffx/source_lines.h"

extern s8 g_CdBGRequest; /* DEBT(TYPE): the HDD functions read this flag without volatile, the header has it volatile. */
int hdd_ReadModuleFiles(void);

extern s8 g_CdFatLoadedFromHdd;
extern u8 *g_HddCopyBuf0;
extern int g_HddFreeSpaceError;
extern u8 *g_HddProgressPicData;
extern s8 g_HddDvdReadCmd;
extern int g_HddCopyLsn;
extern int g_HddCopySectors;
extern int g_HddInstallSavedHddMode;
typedef struct HddVerifyEnt {
    s8 complete, failed, readError, mismatch, sizeMismatch;
    u8 pad[3];
    s32 readErrorLba, mismatchLba;
} HddVerifyEnt;

extern HddVerifyEnt *g_HddVerifyResults;
extern s8 *g_HddVerifyMarks;
extern int g_HddVerifyMarkLine;
extern s32 g_CdReadFuncsMode;
extern char g_HddProductPassPathFmt[];
extern char g_HddFileCheckInMsg[];
extern char g_HddFileCheckOutMsg[];
extern s32 *g_HddModuleSectorCounts; /* size in sectors of every module file */
extern s32 g_HddWallNextProgress;
extern s32 g_HddWallFrameIndex;
extern int g_HddProgressFrame;
s32 sceIoctl2(s32 fd, s32 command, void *arg, u32 argBytes, s32 buffer, u32 bufferBytes);
int hdd_ins_check(HddInstallEntry *out);
void hdd_HelpPicture(int a, int b);
void hdd_WallFrame(int a, int b);
void HddKabe_FramePacket(u32 *pkt, int x, int y, int w, int h);
void hdd_DrawBarSprite(void);
void hdd_DrawWallSprite(void);

#ifdef FFX_HDD_NO_TRACE
#define TkyiAssert(msg) ((void)0)
#else
void TkyiAssert(const char *msg)
{
    if (g_HddInstallBusy == 0) {
        TkPrintMsgStub(msg);
    }
}
#endif

int get_hdd_err(void) {
    return g_HddErr;
}

void set_hdd_err(s8 v) {
    g_HddErr = v;
}

void hdd_head_reset(void) {
    int i;

    for (i = 0; i < 51; i++) {
        g_HddHeads[i].lba = 0;
        g_HddHeads[i].size = 0;
        g_HddHeads[i].rmode = 1;
    }
}

void hdd_rmode_set(int i, int v) {
    HddHead *r = &g_HddHeads[i];

    r->rmode = v;
}

int hdd_rmode_get(int i) {
    HddHead *r = &g_HddHeads[i];

    return r->rmode;
}

s64 hdd_head_sectors(s32 module) {
    s64 m1 = -1;
    s64 v = g_HddHeads[module].size;
    s64 v2 = v + 0x7FF;
    if (m1 < v) {
        v2 = v;
    }
    return (v2 << 21) >> 32;
}

int hdd_head_init(void)
{
    int i;
    u8 *discOnly = TkGetFFXCofingAdrs()->discOnlyGroups;
    HddHead *r = g_HddHeads;

    for (i = 0; i < 50; i++, r++) {
        int bit = discOnly[i / 8] & (1 << (i & 7));
        hdd_rmode_set(i, bit == 0);
        r->size = (s64)g_HddModuleSectorCounts[i] << 11;
        g_CdSys.selectGroup(i);
        r->lba = (u32)g_CdSys.fileSector(0);
    }
    g_HddHeadCount = 50;
    return 0;
}

void Thunk_hdd_ReadModuleFiles(void) {
    hdd_ReadModuleFiles();
}

void hdd_IopInitHookStub(void) {
}

void hdd_set_pass_names_x(void)
{
    int i;
    int k;

    g_HddPassNameF[0] = -0x62;
    g_HddPassNameF[1] = -0x63;
    g_HddPassNameF[2] = -0x57;
    g_HddPassNameF[3] = -0x69;
    g_HddPassNameF[4] = -0x66;
    g_HddPassNameF[5] = -0x60;
    g_HddPassNameF[6] = -0x66;
    g_HddPassNameF[7] = -0x58;
    g_HddPassNameR[0] = -0x5F;
    g_HddPassNameR[1] = -0x6B;
    g_HddPassNameR[2] = -0x59;
    g_HddPassNameR[3] = -0x61;
    g_HddPassNameR[4] = -0x5E;
    g_HddPassNameR[5] = -0x63;
    g_HddPassNameR[6] = -0x59;
    g_HddPassNameR[7] = 0x6B;
    for (i = 0; i < 8; i++) {
        k = i + 0x33;
        g_HddPassNameF[i] -= k;
        g_HddPassNameR[i] -= k;
    }
}

void hdd_set_pass_names(void)
{
    g_HddPassNameF[0] = 'f';
    g_HddPassNameF[1] = 'f';
    g_HddPassNameF[2] = 'x';
    g_HddPassNameF[3] = 'p';
    g_HddPassNameF[4] = 'a';
    g_HddPassNameF[5] = 's';
    g_HddPassNameF[6] = 's';
    g_HddPassNameF[7] = 'f';
    g_HddPassNameR[0] = 'f';
    g_HddPassNameR[1] = 'f';
    g_HddPassNameR[2] = 'x';
    g_HddPassNameR[3] = 'p';
    g_HddPassNameR[4] = 'a';
    g_HddPassNameR[5] = 's';
    g_HddPassNameR[6] = 's';
    g_HddPassNameR[7] = 'r';
}

char *get_hdd_name(int a) {
    sprintf(g_HddNameBuf, g_HddModuleFilePathFmt, a);
    return g_HddNameBuf;
}

int hdd_module_file_sector_rel(int i, int offset)
{
    return cd_module_file_sector(i, offset) - (int)g_HddHeads[i].lba;
}

void hdd_ModeToString(int v)
{
    char buf[16];
    char *p = buf;
    int mode = (u16)v;
    int i;

    for (i = 9; i >= 0; i--) {
        if ((mode >> i) & 1) {
            if (i == 9) {
                *p++ = 's';
            } else if (i % 3 == 2) {
                *p++ = 'r';
            } else if (i % 3 == 1) {
                *p++ = 'w';
            } else if (i % 3 == 0) {
                *p++ = 'x';
            }
        } else {
            *p++ = '-';
        }
    }
    *p = 0;
}

void hdd_StatModeToString(u16 *p) {
    hdd_ModeToString(*p);
}

void hdd_PathModeToString(u8 *path) {
    u16 buf[0x20];

    if (sceGetstat(path, buf) >= 0) {
        hdd_StatModeToString(buf);
    }
}

#ifdef FFX_HDD_NO_TRACE
/* Early installers use the original Japanese partition name even on demo discs. */
extern char g_HddProductCodeSlps25050[];
#define HDD_PRODUCT_CODE g_HddProductCodeSlps25050
#define HDD_SUBPARTITION_MB 256
#else
#define HDD_PRODUCT_CODE GetSaveProductCode()
#define HDD_SUBPARTITION_MB 128
#endif

int hdd_mount_flg_get(void) {
    return g_HddMounted;
}

int hdd_mount_dev(void)
{
    char path[0x80];

    if (g_HddMounted == 0) {
        hdd_set_pass_names_x();
        sprintf(path, g_HddPartitionNameFmt, HDD_PRODUCT_CODE, g_HddPassNameF);
        hdd_set_pass_names();
        TkyiAssert(g_HddMountInMsg);
        if (sceMount(g_HddPfsMountPoint, path, 0, 0, 0) < 0) {
            TkyiAssert(g_HddMountOutErrMsg);
            return 1;
        }
        TkyiAssert(g_HddMountOutOkMsg);
        g_HddMounted = 1;
    }
    return 0;
}

int hdd_unmount_dev(void)
{
    int r;

    if (g_HddMounted != 0) {
        TkyiAssert(g_HddUnmountInMsg);
        r = sceUmount(g_HddPfsMountPoint);
        if (r == 0) {
            TkyiAssert(g_HddUnmountOutOkMsg);
            g_HddMounted = 0;
            return 0;
        }
#ifndef FFX_HDD_NO_TRACE
        TkyiAssert(g_HddUnmountOutErrMsg);
        return r;
#endif
    }
    return 1;
}

int hd_file_read(u32 sector, u8 *buf, int size, int i)
{
    int busy;
    char *path;
    s64 offset;
    int fd;
    int r;

    if (g_HddHeads[i].size == 0) {
        return 0;
    }
    path = get_hdd_name(i);
    offset = ((u64)sector - g_HddHeads[i].lba) << 11;
    fd = sceOpen(path, 0x8001);
    g_CdSys.hddFile = fd;
    if (fd < 0) {
        BREAK();
    }
    if (offset > 0x7FFFFFFF) {
        r = sceLseek64(fd, offset, 0);
    } else {
        r = sceLseek(fd, offset, 0);
    }
    if (r < 0) {
        BREAK();
    }
    while (sceIoctl(g_CdSys.hddFile, 1, &busy), busy != 0) {
        task_wait(1);
    }
    if (sceRead(g_CdSys.hddFile, (char *)buf, size) < 0) {
        g_HddErr = 1;
    }
    while (sceIoctl(g_CdSys.hddFile, 1, &busy), busy != 0) {
        task_wait(1);
    }
    sceClose(g_CdSys.hddFile);
    g_CdSys.hddFile = -1;
    return 0;
}

int hd_file_read_th(u32 sector, u8 *buf, int size, int i)
{
    int j;
    char *path;

    if (g_HddHeads[i].size == 0) {
        return 0;
    }
    path = get_hdd_name(i);
    g_HddReadReqOffset = (sector - g_HddHeads[i].lba) << 11;
    j = 0;
    g_HddReadReqPath[0] = path[0];
    while (path[j] != 0) {
        j++;
        g_HddReadReqPath[j] = path[j];
    }
    g_HddReadReqBuf = buf;
    g_HddReadReqSize = size;
    while (g_CdBGRequest != 0) {
        task_wait(1);
    }
    g_CdBGRequest = 3;
    TkSignalSemaBGThread();
    while (g_CdBGRequest != 0) {
        task_wait(1);
    }
    return 0;
}

void hd_file_read_ex_th_main(char *path, u8 *buf, int size, s64 offset)
{
    int i = 0;

    g_HddReadReqPath[0] = path[0];
    while (path[i] != 0) {
        i++;
        g_HddReadReqPath[i] = path[i];
    }
    g_HddReadReqBuf = buf;
    g_HddReadReqSize = size;
    g_HddReadReqOffset = offset;
    while (g_CdBGRequest != 0) {
        task_wait(1);
    }
    g_CdBGRequest = 3;
    TkSignalSemaBGThread();
    while (g_CdBGRequest != 0) {
        task_wait(1);
    }
}

void hd_file_read_th_main(void)
{
    u8 *buf = g_HddReadReqBuf;
    int size = g_HddReadReqSize;
    char *path = g_HddReadReqPath;
    s64 offset = g_HddReadReqOffset;
    int fd;
    int r;

    fd = sceOpen(path, 1);
    g_CdSys.hddFile = fd;
    if (fd < 0) {
        g_HddErr = 1;
        return;
    }
    if (offset > 0x7FFFFFFF) {
        r = sceLseek64(fd, offset, 0);
    } else {
        r = sceLseek(fd, offset, 0);
    }
    if (r < 0 || sceRead(g_CdSys.hddFile, (char *)buf, size) < 0) {
        g_HddErr = 1;
    }
    sceClose(g_CdSys.hddFile);
    g_CdSys.hddFile = -1;
}

int hd_file_read_no_wait(int unused, char *buf, int size, int i, int fd)
{
    if (g_HddHeads[i].size == 0) {
        return 0;
    }
    sceRead(fd, buf, size);
    return 0;
}

int movie_hdd_file_open(int i, u64 sector) {
    int fd;
    int busy;
    char *path;
    s64 offset;

    if (g_HddHeads[i].size == 0) {
        return -1;
    }
    path = get_hdd_name(i);
    offset = (sector - g_HddHeads[i].lba) << 11;
    fd = sceOpen(path, 0x8001);
    if (fd < 0) {
        BREAK();
        return -1;
    }
    if ((int)sceLseek64(fd, offset, 0) < 0) {
        BREAK();
        return -1;
    }
    while (sceIoctl(fd, 1, &busy), busy != 0) {
        task_wait(1);
    }
    return fd;
}

typedef struct {
    char name[0x80];
    s32 is_dir;
} DirListEnt;

extern char g_HddCopySrcFileName[];
extern char g_HddPathJoinSlashFmt[];
extern char g_HddPathJoinFmt[];

int hdd_WalkInstallDir(char *path, int *cnt, HddInstallEntry *out)
{
    DirEnt dent;
    int fd;
    int n;
    int i;
    int ret = 0;
    DirListEnt *list;
    char *tmp;

    fd = sceDopen(path);
    if (fd < 0) {
        return 1;
    }
    n = 0;
    while (sceDread(fd, &dent) > 0) {
        n++;
    }
    sceDclose(fd);
    if (n == 0) {
        return 0;
    }
    fd = sceDopen(path);
    if (fd < 0) {
        return 1;
    }
    list = (DirListEnt *)user_malloc(n * sizeof(DirListEnt), MEM_OWNER_SASA, g_HddCopySrcFileName, 0x480 + HDD_DIR_LINE);
    n = 0;
    while (sceDread(fd, &dent) > 0) {
        list[n].is_dir = dent.attr & 0x20;
        for (i = 0; ; i++) {
            list[n].name[i] = dent.name[i];
            if (dent.name[i] == 0) {
                break;
            }
        }
        n++;
    }
    sceDclose(fd);
    tmp = (char *)user_malloc(0x100, MEM_OWNER_SASA, g_HddCopySrcFileName, 0x48C + HDD_DIR_LINE);
    for (i = 0; i < n; i++) {
        if (list[i].is_dir != 0) {
            if (list[i].name[0] != '.') {
                memset(tmp, 0, 0x100);
                sprintf(tmp, g_HddPathJoinSlashFmt, path, list[i].name);
                ret = hdd_WalkInstallDir(tmp, cnt, out);
                if (ret != 0) {
                    break;
                }
            }
        } else {
            HddInstallEntry *ent;
            int j;
            memset(tmp, 0, 0x100);
            sprintf(tmp, g_HddPathJoinFmt, path, list[i].name);
            ent = &out[*cnt];
            for (j = 0; ; j++) {
                ent->name[j] = tmp[9 + j];
                if (tmp[9 + j] == 0) {
                    break;
                }
            }
            (*cnt)++;
        }
    }
    user_free(tmp, MEM_OWNER_SASA);
    user_free(list, MEM_OWNER_SASA);
    return ret;
}

extern char g_HddInsCheckInMsg[];
extern char g_HddShowPartitionInMsg[];
extern char g_HddExDirPath[];
extern char g_HddShowPartitionOutMsg[];
extern char g_HddExFilePathFmt2[];
extern char g_HddInsCheckOutMsg[];

int hdd_ins_check(HddInstallEntry *out)
{
    char buf[0x100];
    int count;
    int subcount;
    HddInstallEntry *tmp;
    int i;
    int j;
    int k;
    int fd;
    int total = 0;

    TkyiAssert(g_HddInsCheckInMsg);
    count = 0;
    TkyiAssert(g_HddShowPartitionInMsg);
    hdd_WalkInstallDir(g_HddExDirPath, &count, out);
    TkyiAssert(g_HddShowPartitionOutMsg);
    if (count == 0) {
        return 0;
    }
    tmp = (HddInstallEntry *)user_malloc(count * sizeof(HddInstallEntry), MEM_OWNER_SASA, g_HddCopySrcFileName, 0x4BA + HDD_CHECK_LINE);
    memcpy(tmp, out, count * sizeof(HddInstallEntry));
    for (i = 0; i < count; i++) {
        sprintf(buf, g_HddExFilePathFmt2, tmp[i].name);
        fd = sceOpen(buf, 1);
        if (fd >= 0) {
            sceRead(fd, &subcount, 4);
            for (j = 0; j < subcount; j++) {
                sceRead(fd, &out[total], offsetof(HddInstallEntry, name));
                memset(out[total].name, 0, sizeof(out[total].name));
                k = 0;
                out[total].name[0] = tmp[i].name[0];
                while (tmp[i].name[k] != 0) {
                    k++;
                    out[total].name[k] = tmp[i].name[k];
                }
                total++;
            }
            sceClose(fd);
        }
    }
    user_free(tmp, MEM_OWNER_SASA);
    TkyiAssert(g_HddInsCheckOutMsg);
    return total;
}

int hdd_format_check(void)
{
    int r;

    TkyiAssert(g_HddFormatCheckInMsg);
    r = sceDevctl(g_HddDeviceName, 0x4807, 0, 0, 0, 0);
    TkyiAssert(g_HddFormatCheckOutMsg);
    return r;
}

extern char g_HddFormatPartitionFmt[];
extern char g_HddPfsDeviceName[];
extern char g_HddSubPartitionSize[];
int sceSync(const char *path, int arg);

#if defined(FFX_TARGET_USA) || defined(FFX_TARGET_OCT26)
/* The US installer records a stage number and the last result for diagnostics. */
extern s32 g_HddInstallStage;
extern s32 g_HddInstallResult;
#define HDD_INSTALL_TRACE(stage, result) (g_HddInstallStage = (stage), g_HddInstallResult = (result))
#else
#define HDD_INSTALL_TRACE(stage, result) ((void)(result))
#endif

#if defined(FFX_HDD_NO_TRACE) || defined(FFX_TARGET_USA) || defined(FFX_TARGET_OCT26)
#define HDD_ICON_PATCH_SIZE 20
#define HDD_ICON_PATCH g_HddResourcePatch20
#else
#define HDD_ICON_PATCH_SIZE 31
#define HDD_ICON_PATCH g_HddResourcePatch31
#endif

int hdd_init_sub(void)
{
    char path[0x80];
#ifdef FFX_HDD_NO_TRACE
    int arg;
#else
    int arg = 0x2000;
#endif
    int fd;
    int retry_busy;
    int retry_io;
    int i;
    int n;
    int ret;

    HDD_INSTALL_TRACE(1, 0);
    hdd_set_pass_names_x();
    ret = hdd_unmount_dev();
    HDD_INSTALL_TRACE(12, ret);
    sprintf(path, g_HddPartitionNameFmt, HDD_PRODUCT_CODE, g_HddPassNameF);
    fd = sceOpen(path, 2);
    if (fd >= 0) {
        HDD_INSTALL_TRACE(13, fd);
        ret = sceIoctl2(fd, 0x6802, 0, 0, 0, 0);
        HDD_INSTALL_TRACE(14, ret);
        sceClose(fd);
        HDD_INSTALL_TRACE(15, 0);
        ret = sceRemove(path);
        HDD_INSTALL_TRACE(16, ret);
    } else {
        HDD_INSTALL_TRACE(2, fd);
    }
    retry_busy = 0;
    retry_io = 0;
retry: /* DEBT(GOTO): original retries partition open/create via backward goto (no loop hoisting) */
    sprintf(path, g_HddFormatPartitionFmt, HDD_PRODUCT_CODE, g_HddPassNameF, g_HddPassNameR);
    HDD_INSTALL_TRACE(17, 0);
    fd = sceOpen(path, 0x203);
    if (fd < 0) {
        HDD_INSTALL_TRACE(3, fd);
        switch (fd) {
        case -0x10:
            hdd_unmount_dev();
            retry_busy++;
            if (retry_busy < 5) {
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            return 1;
        case -0x1B:
            hdd_unmount_dev();
            return 2;
        case -0xD:
            return 1;
        default:
            hdd_set_pass_names();
            return 1;
        }
    }
    HDD_INSTALL_TRACE(4, fd);
    n = hdd_InstalledMb(0) / HDD_SUBPARTITION_MB;
    for (i = 0; i < n; i++) {
        if (sceIoctl2(fd, 0x6801, g_HddSubPartitionSize, strlen(g_HddSubPartitionSize) + 1, 0, 0) < 0) {
            retry_io++;
            HDD_INSTALL_TRACE(18, 0);
            ret = sceIoctl2(fd, 0x6802, 0, 0, 0, 0);
            HDD_INSTALL_TRACE(5, ret);
            sceClose(fd);
            HDD_INSTALL_TRACE(19, 0);
            ret = sceRemove(path);
            HDD_INSTALL_TRACE(20, ret);
            if (retry_io < 2) {
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            return 2;
        }
        HDD_INSTALL_TRACE(100, i);
    }
    sceClose(fd);
    HDD_INSTALL_TRACE(21, 0);
#ifdef FFX_HDD_NO_TRACE
    arg = 0x2000;
#endif
    sprintf(path, g_HddPartitionNameFmt, HDD_PRODUCT_CODE, g_HddPassNameF);
    ret = sceFormat(g_HddPfsDeviceName, path, (u8 *)&arg, 4);
    if (ret < 0) {
        hdd_set_pass_names();
        HDD_INSTALL_TRACE(6, ret);
        return 1;
    }
    sceSync(path, 0);
    hdd_set_pass_names();
    HDD_INSTALL_TRACE(7, 0);
    return 0;
}

#ifndef FFX_HDD_NO_TRACE
char *GetSaveProductCode(void)
{
    switch (FFXGetLang()) {
    case 1:
        return g_SaveProductCodeUS;
    case 2:
        return g_SaveProductCodeSces50492;
    case 3:
        return g_SaveProductCodeSces50491;
    case 4:
        return g_SaveProductCodeSces50493;
    case 5:
        return g_SaveProductCodeSces50494;
    case 6:
        return g_SaveProductCodeSces50490;
    case 0:
    default:
        return g_SaveProductCodeSlps25088;
    }
}
#endif

void hdd_DvdReadThreadMain(void)
{
    SysVt *ops = &g_CdSys;

    while (1) {
        while (g_HddDvdReadCmd == 0) {
            task_wait(1);
        }
        switch (g_HddDvdReadCmd) {
        case 1:
            ops->readSectors(g_HddCopyLsn, g_HddCopyBuf0, g_HddCopySectors, 0, 0);
            while (g_CdSys.sync(1) != 0) {
                task_wait(1);
            }
            break;
        case 2:
            ops->readSectors(ops->groupSectorOf(1, 1), g_HddCopyBuf0, 0x800, 0, 0);
            while (g_CdSys.sync(1) != 0) {
                task_wait(1);
            }
            break;
        }
        g_HddDvdReadCmd = 0;
        TkSignalSemaBGThread();
    }
}

extern u8 *g_HddCopyBuf1;
extern void *dvd_hdd_copy_system_cnf_buff;

int hdd_CopyDvdFiles(void)
{
    char path[0x40];
    char *fname;
    u8 *buf;
    u8 *check;
    int n;
    int file_retry;
    int write_retry;
    int i;
    int j;
    int fd;
    int ret;
    int prog;
    s64 rem;
    s64 lba;

    sprintf(path, g_HddPartitionNameFmt, HDD_PRODUCT_CODE, g_HddPassNameF);
    n = g_HddHeadCount;
    for (i = 0; i < n; i++) {
        if (hdd_rmode_get(i) != 0) {
            g_HddInstallTotal += g_HddHeads[i].size;
        }
    }
    buf = g_HddCopyBuf0;
    check = g_HddCopyBuf1;
    for (i = 0;; i++) {
        if (i >= n) {
            return 0;
        }
    restart_file:
        file_retry = 0;
    retry_file:
        rem = g_HddHeads[i].size;
        if (rem == 0 || hdd_rmode_get(i) == 0) {
            continue;
        }
        g_HddDvdReadCmd = 2;
        TkWaitSemaBGThread();
        if (dvd_hdd_copy_system_cnf_buff == 0) {
            break;
        }
        if (memcmp(g_HddCopyBuf0, dvd_hdd_copy_system_cnf_buff, 0x20) != 0) {
            i = 0;
            goto restart_file; /* DEBT(GOTO): another disc, start again with the first file */
        }
        HDD_INSTALL_TRACE(10, 0);
        fname = get_hdd_name(i);
        fd = sceOpen(fname, 0x603, 0x1FF);
        if (fd < 0) {
            BREAK();
            return 0;
        }
        lba = g_HddHeads[i].lba;
        prog = 0;
        write_retry = 0;
        for (j = 0; j < i; j++) {
            s64 size = g_HddHeads[j].size;

            if (size != 0 && hdd_rmode_get(j) != 0) {
                prog += size;
            }
        }
        for (;;) {
            if (rem <= 0x100000) {
                if (g_HddInstallDone < prog + (int)rem) {
                    g_HddInstallDone += rem;
                }
                g_HddCopyLsn = lba;
                g_HddCopySectors = rem;
                g_HddDvdReadCmd = 1;
                TkWaitSemaBGThread();
            small_chunk_write:
                ret = sceWrite(fd, buf, rem);
                if (ret < 0) {
                    break;
                }
                ret = sceLseek(fd, -(int)rem, 1);
                if (ret < 0) {
                    break;
                }
                ret = sceRead(fd, check, rem);
                if (ret != rem) {
                    break;
                }
                if (memcmp(buf, check, rem) == 0) {
                    break;
                }
                ret = sceLseek(fd, -(int)rem, 1);
                if (ret < 0) {
                    break;
                }
                if (++write_retry < 4) {
                    goto small_chunk_write; /* DEBT(GOTO): write the chunk again; a loop here changes the code */
                }
                sceClose(fd);
                if (sceRemove(fname) != 0) {
                    return 1;
                }
                goto retry_file; /* DEBT(GOTO): copy the file again */
            } else {
                prog += 0x100000;
                if (g_HddInstallDone < prog) {
                    g_HddInstallDone += 0x100000;
                }
                g_HddCopyLsn = lba;
                g_HddCopySectors = 0x100000;
                g_HddDvdReadCmd = 1;
                TkWaitSemaBGThread();
            big_chunk_write:
                ret = sceWrite(fd, buf, 0x100000);
                if (ret < 0) {
                    break;
                }
                ret = sceLseek(fd, -0x100000, 1);
                if (ret < 0) {
                    break;
                }
                ret = sceRead(fd, check, 0x100000);
                if (ret != 0x100000) {
                    break;
                }
                if (memcmp(buf, check, 0x100000) != 0) {
                    ret = sceLseek(fd, -0x100000, 1);
                    if (ret < 0) {
                        break;
                    }
                    if (++write_retry < 4) {
                        goto big_chunk_write; /* DEBT(GOTO): write the chunk again */
                    }
                    sceClose(fd);
                    if (sceRemove(fname) != 0) {
                        return 1;
                    }
                    goto retry_file; /* DEBT(GOTO): copy the file again */
                }
                rem -= 0x100000;
                HDD_INSTALL_TRACE(11, 0);
                lba += 0x200;
                if (rem <= 0) {
                    break;
                }
            }
        }
        sceClose(fd);
        sceSync(path, 0);
        /* The original has both tests. */
        if (ret == 0) {
            continue;
        }
        if (ret >= 0) {
            continue;
        }
        if (++file_retry >= 3) {
            return 1;
        }
        if (sceRemove(fname) != 0) {
            return 1;
        }
        goto retry_file; /* DEBT(GOTO): copy the file again */
    }
    BREAK();
    return 0;
}


int hdd_InstalledMb(int unused)
{
    u32 total = 0;
    int n = g_HddHeadCount;
    int i;

    for (i = 0; i < n; i++) {
        if (hdd_rmode_get(i)) {
            total += (u32)g_HddHeads[i].size;
        }
    }
    return (((total >> 20) + 0xFF) & (0x2000 - HDD_SUBPARTITION_MB)) + HDD_SUBPARTITION_MB;
}

int hdd_InstalledMb2(int unused)
{
    u32 total = 0;
    int n = g_HddHeadCount;
    int i;

    for (i = 0; i < n; i++) {
        if (hdd_rmode_get(i)) {
            total += (u32)g_HddHeads[i].size;
        }
    }
    return (((total >> 20) + 0xFF) & (0x2000 - HDD_SUBPARTITION_MB)) + 2 * HDD_SUBPARTITION_MB;
}

int hdd_CountDirMode0BySize(char *path, int mode)
{
    DirEnt ent;
    int n = 0;
    int fd;

    fd = sceDopen(path);
    if (fd < 0) {
        return 0;
    }
    while (sceDread(fd, &ent) > 0) {
        if (ent.mode == 0 && ent.size == mode) {
            n++;
        }
    }
    sceDclose(fd);
    return n;
}

#ifdef FFX_HDD_NO_TRACE
void hdd_ListPartitionSizes(char *dev)
{
    char label[16];
    u32 sectors;

    for (sectors = sceDevctl(dev, 0x4801, 0, 0, 0, 0); sectors >= 0x40000; sectors >>= 1) {
        if (sectors >= 0x200000) {
            sprintf(label, "%4dGB", sectors >> 21);
        } else {
            sprintf(label, "%4dMB", sectors >> 11);
        }
        hdd_CountDirMode0BySize(dev, sectors);
    }
}
#endif

int hdd_SumDirSizes(char *path)
{
    DirEnt ent;
    int total = 0;
    int fd;

    fd = sceDopen(path);
    if (fd < 0) {
        return 0;
    }
    while (sceDread(fd, &ent) > 0) {
        total += ent.size;
    }
    sceDclose(fd);
    return total;
}

#ifdef FFX_HDD_NO_TRACE
/* Simulate allocation of aligned, power-of-two partitions from the
 * first free sector and count how many 256 MiB units they provide. */
int hdd_FreeSpaceOk(char *dev, int need)
{
    struct {
        int count;
        int mb;
    } partitions[58]; /* extent inferred from the stack frame */
    u32 n = 0;
    u32 total = sceDevctl(dev, 0x4802, 0, 0, 0, 0);
    u32 max = sceDevctl(dev, 0x4801, 0, 0, 0, 0);
    u32 used = hdd_SumDirSizes(dev);
    u32 i, slot; /* i steps through sector sizes, then indexes the finished table. */
    int units;

    for (i = 0x40000; i <= max; i <<= 1) {
        partitions[n].count = 0;
        partitions[n].mb = i >> 11;
        n++;
    }
    do {
        for (slot = n - 1, i = max; i >= 0x40000; i >>= 1, slot--) {
            if (used % i == 0 && used + i < total) {
                partitions[slot].count++;
                used += i;
                break;
            }
        }
    } while (i >= 0x40000);

    units = 0;
    for (i = 0; i < n; i++) {
        int count = partitions[i].count;

        switch (partitions[i].mb) {
        case 128:
            break;
        case 256:
            units += count;
            break;
        case 512:
            units += count * 2;
            break;
        case 1024:
            units += count * 4;
            break;
        }
    }
    return units >= need;
}
#else
int hdd_FreeSpaceOk(char *dev, u32 need)
{
    u32 st[4];

    if (sceDevctl(dev, 0x480A, 0, 0, st, 4) != 0) {
        return 0;
    }
    return (st[0] >> 18) >= need;
}
#endif

void hdd_ins_size_check(void)
{
    char path[0x40];
    int fd;
    int old_mounted = g_HddMounted;
    int cur_size = 0;
    u32 need;

    g_HddFreeSpaceError = 0;
    if (old_mounted != 0) {
        hdd_unmount_dev();
    }
    hdd_set_pass_names_x();
    sprintf(path, g_HddProductPassPathFmt, HDD_PRODUCT_CODE, g_HddPassNameR);
    fd = sceOpen(path, 1);
    if (fd >= 0) {
        cur_size = sceIoctl2(fd, 0x6803, 0, 0, 0, 0);
        if (cur_size < 0) {
            cur_size = 0;
        }
        sceDclose(fd);
        cur_size++;
    }
    hdd_set_pass_names();
    need = ((u32)hdd_InstalledMb2(0) / HDD_SUBPARTITION_MB) - cur_size;
    if (!hdd_FreeSpaceOk(g_HddDeviceName, need)) {
        g_HddFreeSpaceError = -1;
    }
    if (old_mounted != 0) {
        hdd_mount_dev();
    }
}

void hdd_install_init(int unused)
{
    int r;

    g_HddInstallSavedHddMode = g_HddMode;
    g_HddInstallState = 0;
    g_HddInstallTotal = 0;
    g_HddInstallDone = 0;
    g_HddMode = 0;
    g_HddInstallError = 0;
    r = hdd_format_check();
    switch (((r < 0) ? -r : r) & 0xF) {
    case 0:
        if (g_HddFreeSpaceError < 0) {
            g_HddInstallError = 5;
        }
        break;
    case 1:
        g_HddInstallError = 1;
        break;
    case 2:
        g_HddInstallError = 2;
        break;
    case 3:
        g_HddInstallError = 3;
        break;
    }
    g_HddMode = g_HddInstallSavedHddMode;
}

int hdd_install_error_get(void) {
    return g_HddInstallError;
}

void hdd_install_end(void) {
    disk_open_check_set(0);
    menu_task_set(0);
    read_thread_init();
}

int hdd_InstallError(void) {
    return g_HddInstallError;
}

int hdd_InstallPercent(void)
{
    int pct;

    if (g_HddInstallTotal == 0) {
        return 0;
    }
    pct = __divdi3(g_HddInstallDone * 100, g_HddInstallTotal);
    if (pct >= 100) {
        pct = 100;
    }
    return pct;
}

void hdd_format_sub(void) {
    if (sceFormat(g_HddDeviceName, 0, 0, 0) < 0) {
        BREAK();
    }
}

int hdd_VerifyFiles(void)
{
    int err = 0;
    int i;
    int fd;
    s64 size;
    s64 end;

    TkyiAssert(g_HddFileCheckInMsg);
    for (i = 0; i < g_HddHeadCount; i++) {
        size = g_HddHeads[i].size;
        if (size != 0 && hdd_rmode_get(i) != 0) {
            fd = sceOpen(get_hdd_name(i), 1);
            if (fd < 0) {
                err++;
            } else {
                end = sceLseek64(fd, 0, 2);
                sceClose(fd);
                if (size != end) {
                    err++;
                }
            }
        }
    }
    TkyiAssert(g_HddFileCheckOutMsg);
    return err;
}

int get_hdd_inst_info(void) {
    if (g_HddErr != 0) {
        return 2;
    }
    return g_HddInstallInfo;
}

int hdd_install_check(HddInstallEntry *a)
{
    int ret = 0;
    int r;

    g_HddFreeSpaceError = 0;
    g_HddInstallInfo = 0;
    r = hdd_format_check();
    r = (r < 0) ? -r : r;
    r &= 0xF;
    switch (r) {
    case 0:
        if (hdd_mount_dev() != 0) {
            g_HddMode = 0;
        } else if (hdd_VerifyFiles() != 0) {
            g_HddInstallInfo = 2;
            g_HddMode = 0;
            hdd_unmount_dev();
        } else {
            ret = hdd_ins_check(a);
            g_HddInstallInfo = 1;
            if (g_CdFatLoadedFromHdd != 0 && g_CdReadFuncsMode == 1) {
                g_HddMode = 1;
                TkRefreshHDDMode();
            }
        }
        if (g_HddHeadCount == 0) {
            ret = 0;
            hdd_unmount_dev();
            g_HddMode = 0;
        }
        break;
    case 1:
    case 2:
    case 3:
        g_HddMode = 0;
        break;
    }
    return ret;
}

typedef struct {
    u8 b[HDD_ICON_PATCH_SIZE];
} HddIconPatch;

typedef struct {
    char magic[12];
    s32 unk0C;
    struct {
        s32 off;
        s32 sz;
    } ent[3];
    s32 deleteIconOff; /* the same image as the third entry */
    s32 deleteIconSize;
    u8 pad30[0x1D0];
} HddMetaHdr;

extern char g_HddIconMagic[];
extern char g_HddIconSysText[];
extern HddIconPatch HDD_ICON_PATCH;
extern void *g_HddResourceData;
int sceLseek(int, int, int);

/* Replace the title in the browser icon text starting at byte 14. */
static inline void hdd_PatchIconText(u8 *text, const HddIconPatch *patch)
{
    *(HddIconPatch *)(text + 0xE) = *patch;
}

int HddResourceWrite(int fd)
{
    HddMetaHdr hdr;
    u8 *buf = g_HddCopyBuf0;
    int len;
    int off2;
    int ret;
    int i;

    strncpy(hdr.magic, g_HddIconMagic, 9);
    memset(hdr.magic + 9, 0, 3);
    hdr.ent[0].off = 0x200;
    len = g_HddSystemCnfSize;
    hdr.ent[0].sz = len;
    hdr.unk0C = 0;
    hdr.ent[1].off = ((len + 0x1FF) / 0x200) * 0x200 + 0x200;
    len = strlen(g_HddIconSysText);
    hdr.ent[1].sz = len;
    off2 = hdr.ent[1].off + ((len + 0x1FF) / 0x200) * 0x200;
    len = g_HddResourceSize;
    hdr.ent[2].off = off2;
    hdr.ent[2].sz = len;
    hdr.deleteIconOff = off2;
    hdr.deleteIconSize = len;
    memset(hdr.pad30, 0, 0x1D0);
    ret = sceWrite(fd, &hdr, 0x200);
    if (ret < 0) {
        return ret;
    }
    for (i = 0; i < 3; i++) {
        int off = hdr.ent[i].off;
        int sz = hdr.ent[i].sz;
        len = (sz + 0x1FF) / 0x200 * 0x200;

        memset(buf, 0, len);
        switch (i) {
        case 0:
            memcpy(buf, dvd_hdd_copy_system_cnf_buff, sz);
            break;
        case 1:
            memcpy(buf, g_HddIconSysText, sz);
            hdd_PatchIconText(buf, &HDD_ICON_PATCH);
            break;
        case 2:
            memcpy(buf, g_HddResourceData, sz);
            break;
        }
        ret = sceLseek(fd, off, 0);
        if (ret < 0) {
            return ret;
        }
        ret = sceWrite(fd, buf, len);
        if (ret <= -1) {
            return ret;
        }
    }
    return 0;
}


void hdd_thread_main(void)
{
    char path[0x40];
    int ret;

    g_HddInstallState = 1;
#ifndef FFX_HDD_NO_TRACE
    g_HddInstallBusy = 1;
#endif
    ret = hdd_init_sub();
    if (ret == 0) {
        int saved = g_CdSys.mode;

        g_CdSys.setMode(1);
        hdd_mount_dev();
        ret = hdd_CopyDvdFiles();
        HDD_INSTALL_TRACE(9, ret);
        if (ret == 0) {
            int fd;

            hdd_unmount_dev();
            hdd_set_pass_names_x();
            sprintf(path, g_HddFormatPartitionFmt, HDD_PRODUCT_CODE, g_HddPassNameF, g_HddPassNameR);
            hdd_set_pass_names();
            fd = sceOpen(path, 3);
            if (fd >= 0) {
                HddResourceWrite(fd);
                sceClose(fd);
            }
            hdd_mount_dev();
        }
        g_CdSys.setMode(saved);
    } else {
        HDD_INSTALL_TRACE(8, ret);
    }
    if (g_HddCopyBuf0 != 0) {
        user_free(g_HddCopyBuf0, MEM_OWNER_SASA);
        g_HddCopyBuf0 = 0;
    }
    if (g_HddCopyBuf1 != 0) {
        user_free(g_HddCopyBuf1, MEM_OWNER_SASA);
        g_HddCopyBuf1 = 0;
    }
    switch (ret) {
    case 0:
        g_HddInstallInfo = 1;
        g_HddInstallState = 2;
        break;
    case 1:
        hdd_unmount_dev();
        g_HddInstallState = -1;
        break;
    case 2:
        g_HddInstallState = -2;
        break;
    }
    disk_open_check_set(0);
#ifndef FFX_HDD_NO_TRACE
    g_HddInstallBusy = 0;
#endif
}

extern void hdd_DvdReadThreadMain(void);
extern void hdd_thread_main(void);

void hdd_inst_start_sub(void)
{
    if (g_HddInstallState != 0) {
        return;
    }
    g_HddErr = 0;
    g_HddInstallDone = 0;
    g_HddInstallTotal = 0;
    g_HddDvdReadCmd = 0;
    Sg_MemSetAlign(0x40);
    g_HddCopyBuf0 = user_malloc(0x100800, MEM_OWNER_SASA, g_HddCopySrcFileName, 0x9B2 + HDD_INSTALL_LINE);
    Sg_MemSetAlign(0x40);
    g_HddCopyBuf1 = user_malloc(0x100800, MEM_OWNER_SASA, g_HddCopySrcFileName, 0x9B4 + HDD_INSTALL_LINE);
    menu_task_set(hdd_DvdReadThreadMain);
    TkRegistBGThreadFunc(hdd_thread_main);
    TkSignalSemaBGThread();
}

int hdd_InstallResult(void) {
    int v = g_HddInstallState;

    if (v == 2) {
        return 1;
    }
    if (v == -1) {
        return 2;
    }
    return v == -2 ? 3 : 0;
}

void hdd_HelpPicture(int idx, int tbp)
{
    u8 buf[0x60];
    u8 *pal;
    u8 *src;
    int y;
    int x;

    pal = g_HddProgressPicData + (idx << 10);
    src = g_HddProgressPicData + (idx * 0x24C1 + 0x10400);
    memset(g_HelpPictureBuf, 0, 0x4000);
    for (y = 0; y < 0x61; y++) {
        for (x = 0; x < 0x61; x++) {
            g_HelpPictureBuf[(y << 7) + x] = *src++;
        }
    }
    sceGsSetDefLoadImage(buf, tbp, 1, SCE_GS_PSMCT32, 0, 0, 0x10, 0x10);
    FlushCache(0);
    sceGsExecLoadImage(buf, pal);
    sceGsSyncPath(0, 0);
    sceGsSetDefLoadImage(buf, tbp + 4, 2, SCE_GS_PSMT8, 0, 0, 0x80, 0x80);
    FlushCache(0);
    sceGsExecLoadImage(buf, g_HelpPictureBuf);
    sceGsSyncPath(0, 0);
}

extern s16 g_HddWallFrameW[];
extern s16 g_HddWallFrameH[];
extern u8 *g_HddWallPicData;

void hdd_WallFrame(int idx, int tbp)
{
    u8 buf[0x60];
    int sum = 0;
    int i;
    u8 *pal;
    u8 *src;
    int y;
    int x;

    for (i = 0; i < idx; i++) {
        int a = g_HddWallFrameW[i];
        sum += a * g_HddWallFrameH[i];
    }
    pal = g_HddWallPicData + ((idx * 4) << 8);
    src = g_HddWallPicData + (sum + 0x1400);
    memset(g_HelpPictureBuf, 0, 0x40000);
    i = 0;
    for (y = 0; y < g_HddWallFrameH[idx]; y++) {
        for (x = 0; x < g_HddWallFrameW[idx]; x++) {
            g_HelpPictureBuf[(y << 9) + x] = *src++;
        }
    }
    sceGsSetDefLoadImage(buf, tbp, 1, SCE_GS_PSMCT32, 0, 0, 0x10, 0x10);
    FlushCache(0);
    sceGsExecLoadImage(buf, pal);
    sceGsSyncPath(0, 0);
    sceGsSetDefLoadImage(buf, tbp + 4, 8, SCE_GS_PSMT8, 0, 0, 0x200, 0x200);
    FlushCache(0);
    sceGsExecLoadImage(buf, g_HelpPictureBuf);
    sceGsSyncPath(i, 0);
}

void hdd_DrawProgress(void)
{
    int pct;

    if (g_HddInstallTotal == 0) {
        pct = 0;
    } else {
        pct = __divdi3(g_HddInstallDone << 6, g_HddInstallTotal);
    }
    if (pct != g_HddProgressFrame) {
        g_HddProgressFrame = pct;
        hdd_HelpPicture(pct, g_HddMenuTexVramBase);
    }
    hdd_DrawBarSprite();
}

void hdd_kabe_disp(void)
{
    int pct;

    if (g_HddInstallTotal == 0) {
        pct = 0;
    } else {
        pct = __divdi3(g_HddInstallDone << 6, g_HddInstallTotal);
    }
    if (g_HddWallNextProgress == pct) {
        g_HddWallNextProgress += 14;
        hdd_WallFrame(g_HddWallFrameIndex, g_HddMenuTexVramBase + 0x44);
        g_HddWallFrameIndex++;
        if (g_HddWallFrameIndex >= 5) {
            g_HddWallNextProgress = 9999;
        }
    }
    hdd_DrawWallSprite();
}

/* The US builds display the test results. Other builds retain the
 * status loop even though the calls to the debug font are gone. */
void hdd_VerifyDispThreadMain(void)
{
    int cnt = g_HddHeadCount;

    for (;;) {
        u32 *pkt;
        DmaChannel *ch;
        int i;
#ifdef FFX_MSG_US
        int x, y;
#endif

        if (g_HddVerifyResults == 0) {
            return;
        }
        pkt = Sg_PacketGetPtr();
        ch = sceDmaGetChan(2);
        HddKabe_FramePacket(pkt, 0, 0, 0x200, 0x1A0);
        FlushCache(0);
        sceDmaSend(ch, pkt);
        sceGsSyncPath(0, 0);
#ifdef FFX_MSG_US
        y = 40;
        x = 0;
        for (i = 0; i < cnt; i++) {
            if (g_HddVerifyResults[i].complete != 0) {
                TODapsSetPos(x + 16, y);
                TODapsPrintf("ffx%d", i);
                TODapsSetPos(x + 86, y);
                if (g_HddVerifyResults[i].readError == 0 && g_HddVerifyResults[i].mismatch == 0) {
                    TODapsPrintf("ok");
                } else {
                    int off = 0;

                    TODapsPrintf("ng");
                    if (g_HddVerifyResults[i].readError) {
                        TODapsSetPos(x + 116, y);
                        TODapsPrintf("r");
                        off += 16;
                    }
                    if (g_HddVerifyResults[i].mismatch) {
                        TODapsSetPos(x + 116 + off, y);
                        TODapsPrintf("c");
                        off += 16;
                    }
                    if (g_HddVerifyResults[i].sizeMismatch) {
                        TODapsSetPos(x + 116 + off, y);
                        TODapsPrintf("s");
                    }
                }
                y += 16;
                if (y >= 272) {
                    x = 256;
                    y = 40;
                }
            }
        }
#else
        /* DEBT(FAKE): retain the status read after debug printing was removed. */
        i = 0;
        if (cnt > 0) {
            do {
                register s8 *p __asm__("$2"); /* DEBT(REG): load the completion byte through v0 */
                register int dummy __asm__("$4"); /* DEBT(REG): retain the signed status load in a0 */
                register u32 off __asm__("$3"); /* DEBT(REG): compute the verification record offset in v1 */
                __asm__(""); /* DEBT(ORDER): reload the shared verification table for each file */
                p = &g_HddVerifyResults->complete;
                off = i * (int)sizeof(HddVerifyEnt);
                p = (s8 *)(off + (uptr)p);
                dummy = *p;
                __asm__("" : : "r"(dummy)); /* DEBT(ORDER): retain the status read even though its result is discarded */
            } while (++i < cnt);
            __asm__(""); /* DEBT(ORDER): keep the message check after the status loop */
        }
#endif
        if (*g_HddVerifyMarks != 0) {
            for (i = 0; i <= g_HddVerifyMarkLine; i++) {
#ifdef FFX_MSG_US
                TODapsSetPos(16, 400 + 16 * i - g_HddVerifyMarkLine * 16);
                TODapsPrintf((char *)g_HddVerifyMarks + i * 42);
#endif
            }
        }
        task_wait(1);
    }
}

int hdd_ReadModuleFiles(void)
{
    int n;
    s64 lba;
    int i;
    int fd;
    int err;
    void *buf_dvd;
    void *buf_hdd;
    int pos;
    int col;

    hdd_mount_dev();
    n = g_HddHeadCount;
    g_HddVerifyResults = user_malloc(n * sizeof(HddVerifyEnt), MEM_OWNER_SASA, g_HddCopySrcFileName, 0xAA2 + HDD_VERIFY_LINE);
    for (i = 0; i < n; i++) {
        g_HddVerifyResults[i].complete = 0;
        g_HddVerifyResults[i].failed = 0;
        g_HddVerifyResults[i].readError = 0;
        g_HddVerifyResults[i].mismatch = 0;
        g_HddVerifyResults[i].sizeMismatch = 0;
    }
    Sg_MemSetAlign(0x40);
    buf_dvd = user_malloc(0x100800, MEM_OWNER_SASA, g_HddCopySrcFileName, 0xAAD + HDD_VERIFY_LINE);
    Sg_MemSetAlign(0x40);
    buf_hdd = user_malloc(0x100800, MEM_OWNER_SASA, g_HddCopySrcFileName, 0xAAF + HDD_VERIFY_LINE);
    g_HddVerifyMarks = user_malloc(0x1000, MEM_OWNER_SASA, g_HddCopySrcFileName, 0xAB0 + HDD_VERIFY_LINE);
    *g_HddVerifyMarks = 0;
    g_HddVerifyMarkLine = 0;
    task_create_asm_thunk(hdd_VerifyDispThreadMain, 0, 0);

    for (i = 0; i < n; i++) {
        s64 rem;
        s64 fsize;

        col = 0;
        *g_HddVerifyMarks = 0;
        g_HddVerifyMarkLine = 0;
        pos = 0;
        rem = g_HddHeads[i].size;
        if (rem == 0) {
            continue;
        }
        if (hdd_rmode_get(i) == 0) {
            continue;
        }
        lba = g_HddHeads[i].lba;
        fd = sceOpen(get_hdd_name(i), 1);
        fsize = sceLseek64(fd, 0, 2);
        sceLseek(fd, 0, 0);
        if (rem != fsize) {
            g_HddVerifyResults[i].failed = 1;
            g_HddVerifyResults[i].sizeMismatch = 1;
        }
        for (;;) {
            int r;

            err = 0;
            if (rem <= 0x100000) {
                int chunk = rem;
                int sector;

                r = sceRead(fd, buf_hdd, chunk);
                if (r == 0) {
                    goto done; /* DEBT(GOTO): a break here makes the compiler turn the loop round at this test */
                }
                if (r < 0) {
                    g_HddVerifyResults[i].failed = 1;
                    g_HddVerifyResults[i].readError = 1;
                    g_HddVerifyResults[i].readErrorLba = lba;
                    break;
                }
                sector = lba;
                g_CdSys.readSectors(sector, buf_dvd, chunk, 0, 0);
                while (g_CdSys.sync(1) != 0) {
                    task_wait(1);
                }
                FlushCache(0);
                if (memcmp(buf_dvd, buf_hdd, chunk) != 0) {
                    g_HddVerifyResults[i].failed = 1;
                    g_HddVerifyResults[i].mismatch = 1;
                    g_HddVerifyResults[i].mismatchLba = sector;
                    err = 1;
                    g_HddVerifyMarks[pos] = 'c';
                    g_HddVerifyMarks[pos + 1] = 0;
                    pos++;
                    col++;
                    if (col >= 41) {
                        col = 0;
                        g_HddVerifyMarks[pos] = 0;
                        g_HddVerifyMarks[pos + 1] = 0;
                        pos++;
                        g_HddVerifyMarkLine++;
                    }
                }
                if (err == 0) {
                    g_HddVerifyMarks[pos] = 'o';
                    g_HddVerifyMarks[pos + 1] = 0;
                    pos++;
                    col++;
                    if (col >= 41) {
                        col = 0;
                        g_HddVerifyMarks[pos] = 0;
                        g_HddVerifyMarks[pos + 1] = 0;
                        pos++;
                        g_HddVerifyMarkLine++;
                    }
                }
                break;
            } else {
                int sector;

                r = sceRead(fd, buf_hdd, 0x100000);
                if (r == 0) {
                    break;
                }
                if (r < 0) {
                    g_HddVerifyResults[i].failed = 1;
                    g_HddVerifyResults[i].readError = 1;
                    g_HddVerifyResults[i].readErrorLba = lba;
                    break;
                }
                sector = lba;
                g_CdSys.readSectors(sector, buf_dvd, 0x100000, 0, 0);
                while (g_CdSys.sync(1) != 0) {
                    task_wait(1);
                }
                FlushCache(0);
                if (memcmp(buf_dvd, buf_hdd, 0x100000) != 0) {
                    g_HddVerifyResults[i].failed = 1;
                    g_HddVerifyResults[i].mismatch = 1;
                    g_HddVerifyResults[i].mismatchLba = sector;
                    err = 1;
                    g_HddVerifyMarks[pos] = 'c';
                    g_HddVerifyMarks[pos + 1] = 0;
                    pos++;
                    col++;
                    if (col >= 41) {
                        col = 0;
                        g_HddVerifyMarks[pos] = 0;
                        g_HddVerifyMarks[pos + 1] = 0;
                        pos++;
                        g_HddVerifyMarkLine++;
                    }
                }
                rem -= 0x100000;
                if (err == 0) {
                    g_HddVerifyMarks[pos] = 'o';
                    g_HddVerifyMarks[pos + 1] = 0;
                    pos++;
                    col++;
                    if (col >= 41) {
                        col = 0;
                        g_HddVerifyMarks[pos] = 0;
                        g_HddVerifyMarks[pos + 1] = 0;
                        pos++;
                        g_HddVerifyMarkLine++;
                    }
                }
                lba += 0x200;
            }
        }
    done:
        sceClose(fd);
        g_HddVerifyResults[i].complete = 1;
        task_wait(1);
    }

    *g_HddVerifyMarks = 0;
    while ((TkGetControlerTrigHist(0, 0, 0) & 0x40) == 0) {
        task_wait(1);
    }
    user_free(g_HddVerifyMarks, MEM_OWNER_SASA);
    user_free(buf_hdd, MEM_OWNER_SASA);
    user_free(buf_dvd, MEM_OWNER_SASA);
    user_free(g_HddVerifyResults, MEM_OWNER_SASA);
    g_HddVerifyResults = 0;
    return 0;
}

#ifndef FFX_PARTIAL_EE
char g_HddSubPartitionSize[] PAL_DATA("hdd_sub_size") = "128M";
s8 g_HddPassNameF[8] PAL_DATA("hdd_pass_f") = "ffxpassf";
s8 g_HddPassNameR[8] PAL_DATA("hdd_pass_r") = "ffxpassr";

/* HddResourceWrite replaces the 31 stars at byte 14 with this UTF-8 title.
 * The Roman numeral X occupies three bytes in the file. */
HddIconPatch g_HddResourcePatch31 PAL_DATA("hdd_title") = {
    "FINAL FANTASY \xe2\x85\xa9 INTERNATIONAL"
};
char g_HddIconSysText[] PAL_DATA("hdd_icon_text") =
    "PS2X\n"
    "title0 = *******************************\n"
    "title1 = \n"
    "bgcola = 64\n"
    "bgcol0 = 0, 0, 128\n"
    "bgcol1 = 0, 0, 128\n"
    "bgcol2 = 0, 0, 32\n"
    "bgcol3 = 0, 0, 32\n"
    "lightdir0 = 0.5,0.5,0.5\n"
    "lightdir1 = 0.0,-0.4,-0.1\n"
    "lightdir2 = -0.5,-0.5,0.5\n"
    "lightcolamb = 64, 64, 64\n"
    "lightcol0   =  61,  61,  3\n"
    "lightcol1   =  64,  42,  25\n"
    "lightcol2   =  18,  18,  48\n"
    "uninstallmes0 = \n"
    "uninstallmes1 = \n"
    "uninstallmes2 = \n";

/* hdd_WallFrame uses the width and height of each preceding animation frame. */
s16 g_HddWallFrameW[5] PAL_DATA("hdd_frame_w") = { 434, 434, 434, 434, 434 };
s16 g_HddWallFrameH[5] PAL_DATA("hdd_frame_h") = { 416, 416, 416, 416, 416 };
#endif
