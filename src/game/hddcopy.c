/* tu_109 0x165eb8-0x1691c8: medium; hddcopy (config/tu_map.tsv) */
#define hdd_ReadModuleFiles _hdr_hdd_ReadModuleFiles
#define D_005661F4 _hdr_D_005661F4
#define g_HelpPictureBuf _hdr_g_HelpPictureBuf
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/yi_map.h"
#include "ffx/atel_movie.h"
#include "ffx/assert_funcs.h"
#include "ffx/cd_hdd_install.h"
#include "ffx/movie_work.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/globals.h"
#undef g_HelpPictureBuf
#undef D_005661F4
#undef hdd_ReadModuleFiles

extern s8 g_CdBGRequest; /* DEBT(TYPE): HDD polling uses a signed, nonvolatile view of the decode flag. */
int hdd_ReadModuleFiles(void);

extern s8 D_005661F4;
extern s8 g_CdFatLoadedFromHdd;
extern u8 *g_HddCopyBuf0;
extern int g_HddFreeSpaceError;
extern u8 *g_HelpPictureBuf;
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
extern s32 *D_0057CB84 __asm__("g_CdDecodeWork+4");
extern s32 D_0057CB88 __asm__("g_CdDecodeWork+8");
extern s32 D_0057CB8C __asm__("g_CdDecodeWork+12");
extern int g_HddProgressFrame;
s32 sceIoctl2(s32 fd, s32 arg1, void *arg2, u32 arg3, s32 arg4, u32 arg5);
int hdd_ins_check(HddInstallEntry *out);
void hdd_HelpPicture(int a, int b);
void hdd_WallFrame(int a, int b);
void HddKabe_FramePacket(u32 *pkt, int x, int y, int w, int h);
void hdd_DrawBarSprite(void);
void hdd_DrawWallSprite(void);
int sceGsSetDefLoadImage(void *buf, short tbp, s16 bw, s16 psm, s16 x, s16 y, s16 w, s16 h);
int sceGsExecLoadImage(void *buf, void *src);

void TkyiAssert(const char *msg)
{
    if (g_HddInstallBusy == 0) {
        TkPrintMsgStub(msg);
    }
}

int get_hdd_err(void) {
    return D_0030DE50;
}

void set_hdd_err(s8 v) {
    D_0030DE50 = v;
}

void hdd_head_reset(void) {
    int i;

    for (i = 0; i < 51; i++) {
        D_00597490[i].q00 = 0;
        D_00597490[i].q08 = 0;
        D_00597490[i].b10 = 1;
    }
}

void hdd_rmode_set(int i, int v) {
    Rec597490 *r = &D_00597490[i];

    r->b10 = v;
}

int hdd_rmode_get(int i) {
    Rec597490 *r = &D_00597490[i];

    return r->b10;
}

s64 hdd_head_sectors(s32 arg0) {
    s64 m1 = -1;
    s64 v = D_00597490[arg0].q08;
    s64 v2 = v + 0x7FF;
    if (m1 < v) {
        v2 = v;
    }
    return (v2 << 21) >> 32;
}

int hdd_head_init(void)
{
    int i;
    u8 *cfg = TkGetFFXCofingAdrs() + 0x11;
    Rec597490 *r = D_00597490;

    for (i = 0; i < 50; i++, r++) {
        int bit = cfg[i / 8] & (1 << (i & 7));
        hdd_rmode_set(i, bit == 0);
        r->q08 = (s64)D_0057CB84[i] << 11;
        D_0078E498.f10(i);
        r->q00 = (u32)D_0078E498.f04(0);
    }
    g_HddHeadCount = 50;
    return 0;
}

void Thunk_hdd_ReadModuleFiles(void) {
    hdd_ReadModuleFiles();
}

void func_001660B8(void) {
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
    func_002F0008(g_HddNameBuf, g_HddModuleFilePathFmt, a);
    return g_HddNameBuf;
}

int hdd_module_file_sector_rel(int i, int unused)
{
    return cd_module_file_sector(i) - (int)D_00597490[i].q00;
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

int hdd_mount_flg_get(void) {
    return g_HddMounted;
}

int hdd_mount_dev(void)
{
    char path[0x80];

    if (g_HddMounted == 0) {
        hdd_set_pass_names_x();
        func_002F0008(path, g_HddPartitionNameFmt, GetSaveProductCode(), g_HddPassNameF);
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
        TkyiAssert(g_HddUnmountOutErrMsg);
        return r;
    }
    return 1;
}

int hd_file_read(u32 sector, u8 *buf, int size, int i)
{
    int busy;
    char *path;
    s64 offset;
    int fd;
    s64 r;

    if (D_00597490[i].q08 == 0) {
        return 0;
    }
    path = get_hdd_name(i);
    offset = ((u64)sector - D_00597490[i].q00) << 11;
    fd = sceOpen(path, 0x8001);
    D_0078E498.fd5C = fd;
    if (fd < 0) {
        BREAK();
    }
    if (offset > 0x7FFFFFFF) {
        r = sceLseek64(fd, offset, 0) << 32;
        __asm__("" :  : "r"(r));
        r >>= 32;
    } else {
        r = sceLseek(fd, offset, 0);
    }
    if (r < 0) {
        BREAK();
    }
    while (sceIoctl(D_0078E498.fd5C, 1, &busy), busy != 0) {
        task_wait(1);
    }
    if (sceRead(D_0078E498.fd5C, (char *)buf, size) < 0) {
        D_0030DE50 = 1;
    }
    while (sceIoctl(D_0078E498.fd5C, 1, &busy), busy != 0) {
        task_wait(1);
    }
    sceClose(D_0078E498.fd5C);
    D_0078E498.fd5C = -1;
    return 0;
}

int hd_file_read_th(u32 sector, u8 *buf, int size, int i)
{
    int j;
    char *path;

    if (D_00597490[i].q08 == 0) {
        return 0;
    }
    path = get_hdd_name(i);
    g_HddReadReqOffset = (sector - D_00597490[i].q00) << 11;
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
    s64 r;

    fd = sceOpen(path, 1);
    D_0078E498.fd5C = fd;
    if (fd < 0) {
        D_0030DE50 = 1;
        return;
    }
    if (offset > 0x7FFFFFFF) {
        r = sceLseek64(fd, offset, 0) << 32;
        __asm__("" :  : "r"(r));
        r >>= 32;
    } else {
        r = sceLseek(fd, offset, 0);
    }
    if (r < 0 || sceRead(D_0078E498.fd5C, (char *)buf, size) < 0) {
        D_0030DE50 = 1;
    }
    sceClose(D_0078E498.fd5C);
    D_0078E498.fd5C = -1;
}

int hd_file_read_no_wait(int unused, char *buf, int size, int i, int fd)
{
    if (D_00597490[i].q08 == 0) {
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

    if (D_00597490[i].q08 == 0) {
        return -1;
    }
    path = get_hdd_name(i);
    offset = (sector - D_00597490[i].q00) << 11;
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

typedef struct {
    s32 w00;
    s32 mode;
    u8 pad08[0x38];
    char name[0x110];
} HddDent;

int hdd_WalkInstallDir(char *path, int *cnt, HddInstallEntry *out)
{
    HddDent dent;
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
    list = (DirListEnt *)user_malloc(n * sizeof(DirListEnt), 10, g_HddCopySrcFileName, 0x480);
    n = 0;
    while (sceDread(fd, &dent) > 0) {
        list[n].is_dir = dent.mode & 0x20;
        for (i = 0; ; i++) {
            list[n].name[i] = dent.name[i];
            if (dent.name[i] == 0) {
                break;
            }
        }
        n++;
    }
    sceDclose(fd);
    tmp = (char *)user_malloc(0x100, 10, g_HddCopySrcFileName, 0x48C);
    for (i = 0; i < n; i++) {
        if (list[i].is_dir != 0) {
            if (list[i].name[0] != '.') {
                func_002EF0D0(tmp, 0, 0x100);
                func_002F0008(tmp, g_HddPathJoinSlashFmt, path, list[i].name);
                ret = hdd_WalkInstallDir(tmp, cnt, out);
                if (ret != 0) {
                    break;
                }
            }
        } else {
            HddInstallEntry *ent;
            int j;
            func_002EF0D0(tmp, 0, 0x100);
            func_002F0008(tmp, g_HddPathJoinFmt, path, list[i].name);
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
    user_free(tmp, 10);
    user_free(list, 10);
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
    tmp = (HddInstallEntry *)user_malloc(count * sizeof(HddInstallEntry), 10, g_HddCopySrcFileName, 0x4BA);
    func_002EEF1C(tmp, out, count * sizeof(HddInstallEntry));
    for (i = 0; i < count; i++) {
        func_002F0008(buf, g_HddExFilePathFmt2, tmp[i].name);
        fd = sceOpen(buf, 1);
        if (fd >= 0) {
            sceRead(fd, &subcount, 4);
            for (j = 0; j < subcount; j++) {
                sceRead(fd, &out[total], offsetof(HddInstallEntry, name));
                func_002EF0D0(out[total].name, 0, sizeof(out[total].name));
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
    user_free(tmp, 10);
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

int hdd_init_sub(void)
{
    char path[0x80];
    int arg = 0x2000;
    int fd;
    int retry_busy;
    int retry_io;
    int i;
    int n;

    hdd_set_pass_names_x();
    hdd_unmount_dev();
    func_002F0008(path, g_HddPartitionNameFmt, GetSaveProductCode(), g_HddPassNameF);
    fd = sceOpen(path, 2);
    if (fd >= 0) {
        sceIoctl2(fd, 0x6802, 0, 0, 0, 0);
        sceClose(fd);
        sceRemove(path);
    }
    retry_busy = 0;
    retry_io = 0;
retry: /* DEBT(GOTO): original retries partition open/create via backward goto (no loop hoisting) */
    func_002F0008(path, g_HddFormatPartitionFmt, GetSaveProductCode(), g_HddPassNameF, g_HddPassNameR);
    fd = sceOpen(path, 0x203);
    if (fd < 0) {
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
    n = hdd_InstalledMb(0) / 128;
    for (i = 0; i < n; i++) {
        if (sceIoctl2(fd, 0x6801, g_HddSubPartitionSize, func_002F0840(g_HddSubPartitionSize) + 1, 0, 0) < 0) {
            sceIoctl2(fd, 0x6802, 0, 0, 0, 0);
            retry_io++;
            sceClose(fd);
            sceRemove(path);
            if (retry_io < 2) {
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            return 2;
        }
    }
    sceClose(fd);
    func_002F0008(path, g_HddPartitionNameFmt, GetSaveProductCode(), g_HddPassNameF);
    if (sceFormat(g_HddPfsDeviceName, path, (u8 *)&arg, 4) < 0) {
        hdd_set_pass_names();
        return 1;
    }
    sceSync(path, 0);
    hdd_set_pass_names();
    return 0;
}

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

void hdd_DvdReadThreadMain(void)
{
    SysVt *ops = &D_0078E498;

    while (1) {
        while (g_HddDvdReadCmd == 0) {
            task_wait(1);
        }
        switch (g_HddDvdReadCmd) {
        case 1:
            ops->readSectors(g_HddCopyLsn, g_HddCopyBuf0, g_HddCopySectors, 0, 0);
            while (D_0078E498.f8(1) != 0) {
                task_wait(1);
            }
            break;
        case 2:
            ops->readSectors(ops->groupSectorOf(1, 1), g_HddCopyBuf0, 0x800, 0, 0);
            while (D_0078E498.f8(1) != 0) {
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
extern Rec597490 _D_00597498[] __asm__("D_00597490+8");

int hdd_CopyDvdFiles(void)
{
    char path[0x40];
    char *fname;
    void *buf1;
    void *buf2;
    int n;
    int file_retry;
    int write_retry;
    int i;
    int j;
    int fd;
    int ret;
    s64 rem;
    s64 lba;
    register s32 lba32 __asm__("$19");
    Rec597490 *rec_base;
    s32 prog;
    register s32 chunk __asm__("$20");
    register s32 chunk2 __asm__("$21");
    s64 max_chunk;
    register int off __asm__("$17");
    s32 stride = 24;

    func_002F0008(path, g_HddPartitionNameFmt, GetSaveProductCode(), g_HddPassNameF);
    n = g_HddHeadCount;
    for (i = 0; i < n; i++) {
        if (hdd_rmode_get(i) != 0) {
            g_HddInstallTotal += D_00597490[i].q08;
        }
    }
    if (0) {
    err_break:
        BREAK();
        return 0;
    }
    {
        void *b2 = g_HddCopyBuf1;
        buf2 = b2;
        buf1 = g_HddCopyBuf0;
    }

    i = 0;
    goto loop_test; /* DEBT(GOTO): preserve ee-gcc CFG */

    do {
        {
            s32 d2;
            if (func_002EEE88(g_HddCopyBuf0, dvd_hdd_copy_system_cnf_buff, 0x20) != 0) {
                i = 0;
                goto restart_file; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        {
            char *fn = get_hdd_name(i);
            fname = fn;
            fd = sceOpen(fn, 0x603, 0x1FF);
        }
        if (fd < 0) {
            goto err_break; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        {
            Rec597490 *rp = (Rec597490 *)(off + (uptr)rec_base);
            lba = rp->q00;
            __asm__("" : "+r"(fd) : "r"(off), "r"(lba));
        }
        prog = 0;
        write_retry = 0;
        {
            u8 *base = (u8 *)_D_00597498;
            for (j = 0; j < i; j++) {
                s64 sz = *(s64 *)(base + j * stride);
                if (sz != 0 && hdd_rmode_get(j) != 0) {
                    prog += (s32)sz;
                }
            }
        }
        lba32 = (s32)lba;
        max_chunk = 0x100000;
        goto chunk_check; /* DEBT(GOTO): preserve ee-gcc CFG */

        do {
            {
                s32 neg_c2 = -chunk2;
                ret = sceLseek(fd, neg_c2, 1);
                if (ret < 0) {
                    continue;
                }
                ret = sceRead(fd, buf2, chunk2);
                if (ret != rem) {
                    break;
                }
                if (func_002EEE88(buf1, buf2, chunk2) == 0) {
                    break;
                }
                ret = sceLseek(fd, neg_c2, 1);
                if (ret < 0) {
                    continue;
                }
            }
            {
                int wr = write_retry + 1;
                write_retry = wr;
                if (wr < 4) {
                    goto small_chunk_write; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
            }
            sceClose(fd);
            __asm__("");
            goto unlink_and_retry; /* DEBT(GOTO): preserve ee-gcc CFG */

        big_chunk:
            prog += 0x100000;
            if (g_HddInstallDone < prog) {
                g_HddInstallDone += max_chunk;
            }
            *(volatile s32 *)&g_HddCopyLsn = lba32;
            *(s32 *)&g_HddCopySectors = 0x100000;
            {
                register s32 one __asm__("$3");
                __asm__("" : "=r"(one) : "m"(*(volatile s32 *)&g_HddCopySectors)); /* DEBT(FAKE): memory operand that orders the reload */
                one = 1;
                g_HddDvdReadCmd = one;
            }
            TkWaitSemaBGThread();
        big_chunk_write:
            ret = sceWrite(fd, buf1, 0x100000);
            if (ret < 0) {
                continue;
            }
            ret = sceLseek(fd, -0x100000, 1);
            if (ret < 0) {
                continue;
            }
            ret = sceRead(fd, buf2, 0x100000);
            if (ret != max_chunk) {
                break;
            }
            if (func_002EEE88(buf1, buf2, 0x100000) != 0) {
                ret = sceLseek(fd, -0x100000, 1);
                if (ret < 0) {
                    continue;
                }
                {
                    register int wr __asm__("$2") = write_retry;
                    __asm__("" :  : "r"(chunk2));
                    wr = wr + 1;
                    write_retry = wr;
                    if (wr < 4) {
                        goto big_chunk_write; /* goto: retry a short write */
                    }
                }
                sceClose(fd);
                goto unlink_and_retry; /* goto: shared cleanup: unlink the partial file and retry */

            }
            rem -= 0x100000;
            lba += 0x200;
            if (rem <= 0) {
                break;
            }
            lba32 = (s32)lba;

        chunk_check:
            if (rem > max_chunk) {
                goto big_chunk; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            chunk = (s32)rem;
            chunk2 = chunk;
            if (g_HddInstallDone < prog + chunk) {
                g_HddInstallDone += rem;
            }
            *(volatile s32 *)&g_HddCopyLsn = lba32;
            *(volatile s8 *)&g_HddDvdReadCmd = 1;
            {
                register s32 d2 __asm__("$2");
                __asm__("" : "=r"(d2) : "m"(*(s8 *)&g_HddDvdReadCmd));
                g_HddCopySectors = chunk;
                __asm__("" : "+r"(fd) : "r"(d2));
            }
            TkWaitSemaBGThread();
        small_chunk_write:
            ret = sceWrite(fd, buf1, chunk);
        } while (ret >= 0);

        sceClose(fd);
        sceSync(path, 0);
        if (ret == 0) {
            goto next_file; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (ret >= 0) {
            goto next_file; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        {
            int fr = file_retry + 1;
            file_retry = fr;
            fr = (fr < 3);
            if (!fr) {
                return 1;
            }
        }
    unlink_and_retry:
        if (sceRemove(fname) != 0) {
            return 1;
        }
        goto retry_file; /* DEBT(GOTO): preserve ee-gcc CFG */

    next_file:
        i++;
    loop_test:
        {
            int nv = n;
            int c = (i < nv);
            if (!c) {
                return 0;
            }
        }
    restart_file:
        file_retry = 0;
    retry_file:
        {
            int k24 = stride;
            off = i * k24;
            rec_base = D_00597490;
            rem = *(s64 *)((u8 *)_D_00597498 + off);
        }
        if (rem == 0) {
            goto next_file; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (hdd_rmode_get(i) == 0) {
            goto next_file; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        g_HddDvdReadCmd = 2;
        TkWaitSemaBGThread();
    } while (dvd_hdd_copy_system_cnf_buff != 0);
    BREAK();
    return 0;
}


int hdd_InstalledMb(void)
{
    u32 total = 0;
    int n = g_HddHeadCount;
    int i;

    for (i = 0; i < n; i++) {
        if (hdd_rmode_get(i)) {
            total += (u32)D_00597490[i].q08;
        }
    }
    return ((total >> 20) + 0xFF & 0x1F80) + 0x80;
}

int hdd_InstalledMb2(void)
{
    u32 total = 0;
    int n = g_HddHeadCount;
    int i;

    for (i = 0; i < n; i++) {
        if (hdd_rmode_get(i)) {
            total += (u32)D_00597490[i].q08;
        }
    }
    return ((total >> 20) + 0xFF & 0x1F80) + 0x100;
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
        if (ent.w0 == 0 && ent.size == mode) {
            n++;
        }
    }
    sceDclose(fd);
    return n;
}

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

int hdd_FreeSpaceOk(char *dev, u32 need)
{
    u32 st[4];

    if (sceDevctl(dev, 0x480A, 0, 0, st, 4) != 0) {
        return 0;
    }
    return (st[0] >> 18) >= need;
}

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
    func_002F0008(path, g_HddProductPassPathFmt, GetSaveProductCode(), g_HddPassNameR);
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
    need = ((u32)((int (*)())hdd_InstalledMb2)(0) >> 7) - cur_size;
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

    g_HddInstallSavedHddMode = D_005661F4;
    g_HddInstallState = 0;
    g_HddInstallTotal = 0;
    g_HddInstallDone = 0;
    D_005661F4 = 0;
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
    D_005661F4 = g_HddInstallSavedHddMode;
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
    pct = func_002E9C38(g_HddInstallDone * 100, g_HddInstallTotal);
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
        size = D_00597490[i].q08;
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
    if (D_0030DE50 != 0) {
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
            D_005661F4 = 0;
        } else if (hdd_VerifyFiles() != 0) {
            g_HddInstallInfo = 2;
            D_005661F4 = 0;
            hdd_unmount_dev();
        } else {
            ret = hdd_ins_check(a);
            g_HddInstallInfo = 1;
            if (g_CdFatLoadedFromHdd != 0 && g_CdReadFuncsMode == 1) {
                D_005661F4 = 1;
                TkRefreshHDDMode();
            }
        }
        if (g_HddHeadCount == 0) {
            ret = 0;
            hdd_unmount_dev();
            D_005661F4 = 0;
        }
        break;
    case 1:
    case 2:
    case 3:
        D_005661F4 = 0;
        break;
    }
    return ret;
}

typedef struct {
    u8 b[31];
} HddPatch31;

typedef struct {
    char magic[12];
    s32 unk0C;
    struct {
        s32 off;
        s32 sz;
    } ent[3];
    s32 off28;
    s32 sz2C;
    u8 pad30[0x1D0];
} HddMetaHdr;

extern char g_HddIconMagic[];
extern char g_HddIconSysText[];
extern HddPatch31 g_HddResourcePatch31;
extern void *g_HddResourceData;
int sceWrite(int, void *, int);
int sceLseek(int, int, int);

int HddResourceWrite(int fd)
{
    HddMetaHdr hdr;
    u8 *buf = g_HddCopyBuf0;
    register int len __asm__("$17");
    int off2;
    int ret;
    int i;

    func_002F0C10(hdr.magic, g_HddIconMagic, 9);
    func_002EF0D0(hdr.magic + 9, 0, 3);
    hdr.ent[0].off = 0x200;
    len = g_HddSystemCnfSize;
    hdr.ent[0].sz = len;
    hdr.unk0C = 0;
    hdr.ent[1].off = ((len + 0x1FF) / 0x200) * 0x200 + 0x200;
    len = func_002F0840(g_HddIconSysText);
    hdr.ent[1].sz = len;
    off2 = hdr.ent[1].off + ((len + 0x1FF) / 0x200) * 0x200;
    len = g_HddResourceSize;
    hdr.ent[2].off = off2;
    hdr.ent[2].sz = len;
    hdr.off28 = off2;
    hdr.sz2C = len;
    func_002EF0D0(hdr.pad30, 0, 0x1D0);
    ret = sceWrite(fd, &hdr, 0x200);
    if (ret < 0) {
        return ret;
    }
    for (i = 0; i < 3; i++) {
        int off = hdr.ent[i].off;
        int sz = hdr.ent[i].sz;
        {
            register int tmp __asm__("$3") = (sz + 0x1FF) / 0x200;
            len = tmp * 0x200;
        }

        func_002EF0D0(buf, 0, len);
        {
            register int one __asm__("$2") = 1;
            if (i == one) {
                goto case1; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            if (i < 2) {
                if (i == 0) {
                    goto case0; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                goto sw_done; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            if (i == 2) {
                goto case2; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            goto sw_done; /* DEBT(GOTO): preserve ee-gcc CFG */
        case0:
            func_002EEF1C(buf, dvd_hdd_copy_system_cnf_buff, sz);
            goto sw_done; /* DEBT(GOTO): preserve ee-gcc CFG */
        case1:
            {
                void *r = (void *)func_002EEF1C(buf, g_HddIconSysText, sz);
                *(HddPatch31 *)(buf + 0xE) = g_HddResourcePatch31;
                __asm__("" : : "r"(r));
                goto sw_done; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        case2:
            func_002EEF1C(buf, g_HddResourceData, sz);
        sw_done:;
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
    g_HddInstallBusy = 1;
    ret = hdd_init_sub();
    if (ret == 0) {
        int saved = D_0078E498.mode;

        D_0078E498.setMode(1);
        hdd_mount_dev();
        ret = hdd_CopyDvdFiles();
        if (ret == 0) {
            int fd;

            hdd_unmount_dev();
            hdd_set_pass_names_x();
            func_002F0008(path, g_HddFormatPartitionFmt, GetSaveProductCode(), g_HddPassNameF, g_HddPassNameR);
            hdd_set_pass_names();
            fd = sceOpen(path, 3);
            if (fd >= 0) {
                HddResourceWrite(fd);
                sceClose(fd);
            }
            hdd_mount_dev();
        }
        D_0078E498.setMode(saved);
    }
    if (g_HddCopyBuf0 != 0) {
        user_free(g_HddCopyBuf0, 10);
        g_HddCopyBuf0 = 0;
    }
    if (g_HddCopyBuf1 != 0) {
        user_free(g_HddCopyBuf1, 10);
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
    g_HddInstallBusy = 0;
}

extern void hdd_DvdReadThreadMain(void);
extern void hdd_thread_main(void);

void hdd_inst_start_sub(void)
{
    if (g_HddInstallState != 0) {
        return;
    }
    D_0030DE50 = 0;
    g_HddInstallDone = 0;
    g_HddInstallTotal = 0;
    g_HddDvdReadCmd = 0;
    Sg_MemSetAlign(0x40);
    g_HddCopyBuf0 = user_malloc(0x100800, 10, g_HddCopySrcFileName, 0x9B2);
    Sg_MemSetAlign(0x40);
    g_HddCopyBuf1 = user_malloc(0x100800, 10, g_HddCopySrcFileName, 0x9B4);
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
    func_002EF0D0(g_HelpPictureBuf, 0, 0x4000);
    for (y = 0; y < 0x61; y++) {
        for (x = 0; x < 0x61; x++) {
            g_HelpPictureBuf[(y << 7) + x] = *src++;
        }
    }
    sceGsSetDefLoadImage(buf, tbp, 1, 0, 0, 0, 0x10, 0x10);
    FlushCache(0);
    sceGsExecLoadImage(buf, pal);
    func_002DA610(0, 0);
    sceGsSetDefLoadImage(buf, tbp + 4, 2, 0x13, 0, 0, 0x80, 0x80);
    FlushCache(0);
    sceGsExecLoadImage(buf, g_HelpPictureBuf);
    func_002DA610(0, 0);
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
    func_002EF0D0(g_HelpPictureBuf, 0, 0x40000);
    i = 0;
    for (y = 0; y < g_HddWallFrameH[idx]; y++) {
        for (x = 0; x < g_HddWallFrameW[idx]; x++) {
            g_HelpPictureBuf[(y << 9) + x] = *src++;
        }
    }
    sceGsSetDefLoadImage(buf, tbp, 1, 0, 0, 0, 0x10, 0x10);
    FlushCache(0);
    sceGsExecLoadImage(buf, pal);
    func_002DA610(0, 0);
    sceGsSetDefLoadImage(buf, tbp + 4, 8, 0x13, 0, 0, 0x200, 0x200);
    FlushCache(0);
    sceGsExecLoadImage(buf, g_HelpPictureBuf);
    func_002DA610(i, 0);
}

void hdd_DrawProgress(void)
{
    int pct;

    if (g_HddInstallTotal == 0) {
        pct = 0;
    } else {
        pct = func_002E9C38(g_HddInstallDone << 6, g_HddInstallTotal);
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
        pct = func_002E9C38(g_HddInstallDone << 6, g_HddInstallTotal);
    }
    if (D_0057CB88 == pct) {
        D_0057CB88 += 14;
        hdd_WallFrame(D_0057CB8C, g_HddMenuTexVramBase + 0x44);
        D_0057CB8C++;
        if (D_0057CB8C >= 5) {
            D_0057CB88 = 9999;
        }
    }
    hdd_DrawWallSprite();
}

/* DEBT(FAKE): reproduce the discarded status reads and four explicit nops per display row. */
void hdd_VerifyDispThreadMain(void)
{
    int cnt = g_HddHeadCount;

    for (;;) {
        u32 *pkt;
        DmaChannel *ch;
        int i;

        if (g_HddVerifyResults == 0) {
            return;
        }
        pkt = Sg_PacketGetPtr();
        ch = sceDmaGetChan(2);
        HddKabe_FramePacket(pkt, 0, 0, 0x200, 0x1A0);
        FlushCache(0);
        sceDmaSend(ch, pkt);
        func_002DA610(0, 0);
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
        if (*g_HddVerifyMarks != 0) {
            int n = g_HddVerifyMarkLine;
            if (n >= 0) {
                i = n + 1;
                do {
                    i--;
                    __asm__ volatile("nop");
                    __asm__ volatile("nop");
                    __asm__ volatile("nop");
                    __asm__ volatile("nop");
                } while (i != 0);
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
    g_HddVerifyResults = user_malloc(n * sizeof(HddVerifyEnt), 10, g_HddCopySrcFileName, 0xAA2);
    for (i = 0; i < n; i++) {
        g_HddVerifyResults[i].complete = 0;
        g_HddVerifyResults[i].failed = 0;
        g_HddVerifyResults[i].readError = 0;
        g_HddVerifyResults[i].mismatch = 0;
        g_HddVerifyResults[i].sizeMismatch = 0;
    }
    Sg_MemSetAlign(0x40);
    buf_dvd = user_malloc(0x100800, 10, g_HddCopySrcFileName, 0xAAD);
    Sg_MemSetAlign(0x40);
    buf_hdd = user_malloc(0x100800, 10, g_HddCopySrcFileName, 0xAAF);
    g_HddVerifyMarks = user_malloc(0x1000, 10, g_HddCopySrcFileName, 0xAB0);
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
        rem = D_00597490[i].q08;
        if (rem == 0) {
            continue;
        }
        if (hdd_rmode_get(i) == 0) {
            continue;
        }
        lba = D_00597490[i].q00;
        fd = sceOpen(get_hdd_name(i), 1);
        fsize = sceLseek64(fd, 0, 2);
        sceLseek(fd, 0, 0);
        if (rem != fsize) {
            g_HddVerifyResults[i].failed = 1;
            g_HddVerifyResults[i].sizeMismatch = 1;
        }
        while (1) {
            s32 r;
            register s32 lba_cur __asm__("$19"); /* DEBT(REG): keep the full chunk sector in s3 across the comparison */
            err = 0;
            if (rem <= 0x100000) {
                s32 chunk = (s32)rem;
                r = sceRead(fd, buf_hdd, chunk);
                if (r == 0 || ({  r < 0; })) {
                    if (r == 0) {
                        break;
                    }
                    goto read_err; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                {
                    register s32 lba_cur_s __asm__("$18") = (s32)lba; /* DEBT(REG): keep the final sector in s2 until the mismatch report */
                    {
                        D_0078E498.readSectors(lba_cur_s, buf_dvd, chunk, 0, 0);
                    }
                    while (D_0078E498.f8(1) != 0) {
                        task_wait(1);
                    }
                    FlushCache(0);
                    if (func_002EEE88(buf_dvd, buf_hdd, chunk) != 0) {
                        g_HddVerifyResults[i].failed = 1;
                        g_HddVerifyResults[i].mismatch = 1;
                        g_HddVerifyResults[i].mismatchLba = lba_cur_s;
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
                            g_HddVerifyMarks[pos] = 0;
                            g_HddVerifyMarks[pos + 1] = 0;
                            g_HddVerifyMarkLine++;
                        }
                    }
                }
                break;
            } else {
                r = sceRead(fd, buf_hdd, 0x100000);
                if (r == 0) {
                    break;
                }
                if (r < 0) {
                    goto read_err; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                lba_cur = (s32)lba;
                {
                    SysVt *ops1 = &D_0078E498;
                    int dummy_ret = ops1->readSectors(lba_cur, buf_dvd, 0x100000, 0, 0);
                    __asm__("" :  : "r"(lba)); /* DEBT(ORDER): advance the sector after submitting the DVD read */
                }
                lba += 0x200;
                while (({
                    SysVt *ops2 = &D_0078E498;
                    __asm__ volatile("" : "+r"(ops2)); /* DEBT(ORDER): materialize the callback table on each busy poll */
                    ops2->f8(1);
                }) != 0) {
                    task_wait(1);
                }
                FlushCache(0);
                if (func_002EEE88(buf_dvd, buf_hdd, 0x100000) != 0) {
                    g_HddVerifyResults[i].failed = 1;
                    g_HddVerifyResults[i].mismatch = 1;
                    g_HddVerifyResults[i].mismatchLba = lba_cur;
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
            }
        }
        if (0) {
        read_err:
            {
                s32 lba32 = (s32)lba;
                g_HddVerifyResults[i].failed = 1;
                g_HddVerifyResults[i].readError = 1;
                g_HddVerifyResults[i].readErrorLba = lba32;
            }
        }
        sceClose(fd);
        g_HddVerifyResults[i].complete = 1;
        task_wait(1);
    }

    *g_HddVerifyMarks = 0;
    while ((TkGetControlerTrigHist(0, 0, 0) & 0x40) == 0) {
        task_wait(1);
    }
    user_free(g_HddVerifyMarks, 10);
    user_free(buf_hdd, 10);
    user_free(buf_dvd, 10);
    user_free(g_HddVerifyResults, 10);
    g_HddVerifyResults = 0;
    return 0;
}
