/* tu_108 0x162618-0x165eb8: high; libmscd (config/tu_map.tsv) */
/* File reading from the game disc. Requests go into a queue of 64 entries; a task takes them one by one, reads
 * sectors from the DVD or the installed copy on the hard disk (hddcopy.c), retries on errors, unpacks compressed
 * files and runs the callback. Callers use the function table that GetCD returns; CdEnvInit fills it and loads the
 * file tables, which differ per language. At the end is a separate printf replacement that keeps the last 128 lines. */
#include "common.h"
#include "ffx/yi_map.h"
#include "ffx/atel_movie.h"
#include "ffx/tex_anim.h"
#include "ffx/assert_funcs.h"
#include "ffx/cd_hdd_install.h"
#include "ffx/movie_work.h"
#include "ffx/source_lines.h"

/* Single-language releases use a fixed disc layout. */
#if defined(FFX_MSG_US) || defined(FFX_MSG_EARLY)
#define dvd_cd_modulesize_file() 16
#define dvd_cd_sizetbl_file() 15
#define dvd_cd_id_sector() 279
#define dvd_cd_fat_sector() 280
#define dvd_cd_fid_sector() 344
#define dvd_cd_fat_size() 0x20000
#define dvd_cd_id_size() 48
#define dvd_cd_fid_size() 130
#define dvd_cd_fat_data_size() 2
#else
int dvd_cd_modulesize_file(void) {
    if (MsGetSaveConfigEnglish() == 0) {
        switch (FFXGetLang()) {
        case 2:
            return dvd_cd_modulesize_file_lang2();
        case 3:
            return dvd_cd_modulesize_file_lang3();
        case 4:
            return dvd_cd_modulesize_file_lang4();
        case 5:
            return dvd_cd_modulesize_file_lang5();
        case 6:
            return dvd_cd_modulesize_file_lang6();
        case 0:
        default:
            return dvd_cd_modulesize_file_lang0();
        case 1:
            return dvd_cd_modulesize_file_english();
        }
    }
    return dvd_cd_modulesize_file_english();
}

int dvd_cd_sizetbl_file(void) {
    if (MsGetSaveConfigEnglish() == 0) {
        switch (FFXGetLang()) {
        case 2:
            return dvd_cd_sizetbl_file_lang2();
        case 3:
            return dvd_cd_sizetbl_file_lang3();
        case 4:
            return dvd_cd_sizetbl_file_lang4();
        case 5:
            return dvd_cd_sizetbl_file_lang5();
        case 6:
            return dvd_cd_sizetbl_file_lang6();
        case 0:
        default:
            return dvd_cd_sizetbl_file_lang0();
        case 1:
            return dvd_cd_sizetbl_file_english();
        }
    }
    return dvd_cd_sizetbl_file_english();
}

int dvd_cd_id_sector(void) {
    if (MsGetSaveConfigEnglish() == 0) {
        switch (FFXGetLang()) {
        case 2:
            return dvd_cd_id_sector_lang2();
        case 3:
            return dvd_cd_id_sector_lang3();
        case 4:
            return dvd_cd_id_sector_lang4();
        case 5:
            return dvd_cd_id_sector_lang5();
        case 6:
            return dvd_cd_id_sector_lang6();
        case 0:
        default:
            return dvd_cd_id_sector_lang0();
        case 1:
            return dvd_cd_id_sector_english();
        }
    }
    return dvd_cd_id_sector_english();
}

int dvd_cd_fat_sector(void) {
    if (MsGetSaveConfigEnglish() == 0) {
        switch (FFXGetLang()) {
        case 2:
            return dvd_cd_fat_sector_lang2();
        case 3:
            return dvd_cd_fat_sector_lang3();
        case 4:
            return dvd_cd_fat_sector_lang4();
        case 5:
            return dvd_cd_fat_sector_lang5();
        case 6:
            return dvd_cd_fat_sector_lang6();
        case 0:
        default:
            return dvd_cd_fat_sector_lang0();
        case 1:
            return dvd_cd_fat_sector_english();
        }
    }
    return dvd_cd_fat_sector_english();
}

int dvd_cd_fid_sector(void) {
    if (MsGetSaveConfigEnglish() == 0) {
        switch (FFXGetLang()) {
        case 2:
            return dvd_cd_fid_sector_lang2();
        case 3:
            return dvd_cd_fid_sector_lang3();
        case 4:
            return dvd_cd_fid_sector_lang4();
        case 5:
            return dvd_cd_fid_sector_lang5();
        case 6:
            return dvd_cd_fid_sector_lang6();
        case 0:
        default:
            return dvd_cd_fid_sector_lang0();
        case 1:
            return dvd_cd_fid_sector_english();
        }
    }
    return dvd_cd_fid_sector_english();
}

int dvd_cd_fat_size(void) {
    if (MsGetSaveConfigEnglish() == 0) {
        switch (FFXGetLang()) {
        case 2:
            return dvd_cd_fat_size_lang2();
        case 3:
            return dvd_cd_fat_size_lang3();
        case 4:
            return dvd_cd_fat_size_lang4();
        case 5:
            return dvd_cd_fat_size_lang5();
        case 6:
            return dvd_cd_fat_size_lang6();
        case 0:
        default:
            return dvd_cd_fat_size_lang0();
        case 1:
            return dvd_cd_fat_size_english();
        }
    }
    return dvd_cd_fat_size_english();
}

int dvd_cd_id_size(void) {
    if (MsGetSaveConfigEnglish() == 0) {
        switch (FFXGetLang()) {
        case 2:
            return dvd_cd_id_size_lang2();
        case 3:
            return dvd_cd_id_size_lang3();
        case 4:
            return dvd_cd_id_size_lang4();
        case 5:
            return dvd_cd_id_size_lang5();
        case 6:
            return dvd_cd_id_size_lang6();
        case 0:
        default:
            return dvd_cd_id_size_lang0();
        case 1:
            return dvd_cd_id_size_english();
        }
    }
    return dvd_cd_id_size_english();
}

int dvd_cd_fid_size(void) {
    if (MsGetSaveConfigEnglish() == 0) {
        switch (FFXGetLang()) {
        case 2:
            return dvd_cd_fid_size_lang2();
        case 3:
            return dvd_cd_fid_size_lang3();
        case 4:
            return dvd_cd_fid_size_lang4();
        case 5:
            return dvd_cd_fid_size_lang5();
        case 6:
            return dvd_cd_fid_size_lang6();
        case 0:
        default:
            return dvd_cd_fid_size_lang0();
        case 1:
            return dvd_cd_fid_size_english();
        }
    }
    return dvd_cd_fid_size_english();
}

int dvd_cd_fat_data_size(void) {
    if (MsGetSaveConfigEnglish() == 0) {
        switch (FFXGetLang()) {
        case 2:
            return dvd_cd_fat_data_size_lang2();
        case 3:
            return dvd_cd_fat_data_size_lang3();
        case 4:
            return dvd_cd_fat_data_size_lang4();
        case 5:
            return dvd_cd_fat_data_size_lang5();
        case 6:
            return dvd_cd_fat_data_size_lang6();
        case 0:
        default:
            return dvd_cd_fat_data_size_lang0();
        case 1:
            return dvd_cd_fat_data_size_english();
        }
    }
    return dvd_cd_fat_data_size_english();
}
#endif

void disk_open_check_set(u8 v) {
    g_CdDiskOpenCheck = v;
}

void Cd_AllocHddInstallTable(void) {
    g_CdHddInstallCount = 0;
    g_CdHddInstallTable = user_malloc(512 * sizeof(HddInstallEntry), MEM_OWNER_SASA, g_CdSrcFileName, 0x203 + CD_PC_LINE);
    memset(g_CdHddInstallTable, 0, 512 * sizeof(HddInstallEntry));
}

void CdAssertPcFileTblSet(void) {
    movie_err(g_CdAssertDvdModeOnlyPcFileTblSet, g_CdSrcFileName, 0x20C + CD_PC_LINE);
}

void CdAssertPcLoad(void) {
    movie_err(g_CdAssertDvdModeOnlyPcLoad, g_CdSrcFileName, 0x211 + CD_PC_LINE);
}

u8 *get_read_buffer(void) {
    return g_CdReadBuffer;
}

void Cd_ProcessBGRequest(void) {
    switch (g_CdBGRequest) {
    case 1:
        cd_decode_data(g_CdDecodeWork.request);
        break;
    case 3:
        hd_file_read_th_main();
        break;
    default:
        return;
    }
    g_CdBGRequest = 0;
}

int read_thread_init(void) {
    TkRegistBGThreadFunc(Cd_ProcessBGRequest);
    NO_RESULT;
}

SysVt *GetCD(void) {
    return &g_CdSys;
}

void cd_channel_clear(int i)
{
    if (g_CdReadFuncsMode == 0) {
        g_CdChannelNames[i][0] = 0;
    }
    g_CdChannels[i].file_id = 0;
    g_CdChannels[i].buffer.address = 0;
    g_CdChannels[i].size = 0;
    g_CdChannels[i].kind = 0;
    g_CdChannels[i].active = 0;
    g_CdChannels[i].id = 0;
    g_CdChannels[i].cancel = 0;
    g_CdChannels[i].compressed = 0;
}

void Cd_ResetChannels(void)
{
    int i;

    for (i = 0; i < 0x40; i++) {
        cd_channel_clear(i);
    }
    D_0030DDFC = 0;
    g_CdSavedReadSector = 0;
    g_CdSavedReadSize = 0;
    g_CdReadElapsedTicks = 0;
    g_CdReadLastSize = 0;
    g_CdSavedReadBuffer = 0;
    g_CdReadId = 0;
    sa_read_flag_init();
}

int Cd_GetHddInstallSize(int type, int id);

int CDfileSize_CD(int i)
{
    int idx = g_CdSys.groupBase + i;
    int off = idx * (int)sizeof(CdPackedSize);
    int ret = Cd_GetHddInstallSize(g_CdSys.group, i);
    u32 *p;

    if (ret != 0) {
        return ret;
    }
    p = (u32 *)(idx * 4 + (sptr)g_CdSys.fat);
    if (!(*p & 0x800000)) {
        if (*p & 0x400000) {
            CdPackedSize *size = (CdPackedSize *)(g_CdPackedSizes + off);
            ret = size->lo;
            ret += size->mid << 8;
            ret += size->hi << 16;
            ret <<= 3;
        } else {
            ret = (((p[1] & 0x3FFFFF) - (*p & 0x3FFFFF)) << 11) - ((*p >> 24) << 3);
        }
    }
    return ret;
}

int CDfileSize_CD_EX(int a, int b)
{
    int idx = g_CdSys.groupOffsets[a] + b;
    int off = idx * (int)sizeof(CdPackedSize);
    int ret = Cd_GetHddInstallSize(a, b);
    u32 *p;

    if (ret != 0) {
        return ret;
    }
    p = (u32 *)(idx * 4 + (sptr)g_CdSys.fat);
    if (!(*p & 0x800000)) {
        if (*p & 0x400000) {
            CdPackedSize *size = (CdPackedSize *)(g_CdPackedSizes + off);
            ret = size->lo;
            ret += size->mid << 8;
            ret += size->hi << 16;
            ret <<= 3;
        } else {
            ret = (((p[1] & 0x3FFFFF) - (*p & 0x3FFFFF)) << 11) - ((*p >> 24) << 3);
        }
    }
    return ret;
}

int cd_file_size_bytes(int i)
{
    int ret = 0;
    u32 *p = (u32 *)((g_CdSys.groupBase + i) * 4 + (sptr)g_CdSys.fat);

    if (!(*p & 0x800000)) {
        ret = (((p[1] & 0x3FFFFF) - (*p & 0x3FFFFF)) << 11) - ((*p >> 24) << 3);
    }
    return ret;
}

int cd_size_from_table(int i)
{
    u32 *p = (u32 *)((g_CdSys.groupBase + i) * 4 + (sptr)g_CdSys.fat);

    if (!(*p & 0x800000)) {
        if (*p & 0x400000) {
            return 1;
        }
    }
    return 0;
}

int cd_file_sector(int index) {
    int sector = g_CdFileSectorTable[index] & 0x3FFFFF;
#ifdef FFX_TARGET_JP
    return sector;
#else
    return sector + g_CdSectorBase;
#endif
}

int cd_module_file_sector(int i, int off) {
    return cd_file_sector(g_CdModuleFileTable[i] + off);
}

int cd_module_file_sector_rel(int a) {
    return cd_file_sector(g_CdModuleFileBase + a);
}

void read_err_disp_set(u8 v) {
    g_CdReadErrDisp = v;
}

typedef struct {
    u8 a[4];
} Mode1631F0;

extern Mode1631F0 g_CdReadMode;
extern s32 g_CdReadRetryCount;
int sceCdRead(int lbn, int sectors, void *buf, sceCdRMode *mode);

int CdReadDirect(int a0, int a1, void *a2, void *a3)
{
    int s0;

    g_CdReadErrDisp = 0;
    g_CdReadRetryCount = 0;
    g_CdSavedReadSector = a0;
    g_CdSavedReadSize = a1;
    g_CdSavedReadBuffer = a2;
    g_CdReadMode = *(Mode1631F0 *)a3;
    sa_read_flag_init();
    s0 = a1 / 2048;
    FlushCache(0);
    return sceCdRead(a0, s0, a2, a3);
}

int read_err_disp_check(void) {
#ifdef FFX_MSG_US
    extern char g_CdShellOpenMsg[], g_CdReadErrorFmt[];

    if (g_CdReadErrDisp != 0 && TODebugGetPadPrintFlag() != 0) {
        TODapsSetPos(8, 404);
        switch (g_CdReadErrDisp) {
        case 1:
            TODapsPrintf(g_CdShellOpenMsg);
            break;
        case 2:
            TODapsPrintf(g_CdReadErrorFmt, g_CdReadRetryCount);
            break;
        }
    }
#else
    if (g_CdReadErrDisp != 0) {
        return TODebugGetPadPrintFlag();
    }
#endif
    HOST_ONLY(return 0;) /* EE callers ignore the result. */
}

extern u8 *dvd_hdd_copy_system_cnf_buff;

int CdWaitDisc(void)
{
    int s;
    int r;

    if (sceCdStatus() == 1) {
    next_outer:
        for (;;) {
            if (sceCdDiskReady(1) == 2) {
                if (sceCdStatus() != 1) {
                check_de25:
                    if (g_CdDiskOpenCheck == 0) {
                        return 0;
                    }
                    if (dvd_hdd_copy_system_cnf_buff == 0) {
                        return 1;
                    }
                    task_wait(1);
                    sa_read_flag_init();
                    s = cd_module_file_sector(1, 1);
                    FlushCache(0);
                    if (sceCdRead(s, 1, g_CdReadBuffer, &g_CdDefaultReadMode) == 0) {
                        goto next_outer; /* DEBT(GOTO): preserve ee-gcc CFG */
                    }
                    while ((r = MovieCdGetReadStatus()) != 0) {
                        if (r != -1) {
                            goto next_outer; /* DEBT(GOTO): preserve ee-gcc CFG */
                        }
                        task_wait(1);
                    }
                    FlushCache(0);
                    g_CdReadBuffer[0x20] = 0;
                    if (memcmp(g_CdReadBuffer, dvd_hdd_copy_system_cnf_buff, 0x20) == 0) {
                        return 0;
                    }
                    for (;;) {
                        if (sceCdDiskReady(1) == 2) {
                            if (sceCdStatus() == 1) {
                                goto next_outer; /* DEBT(GOTO): preserve ee-gcc CFG */
                            }
                            goto check_de25; /* DEBT(GOTO): preserve ee-gcc CFG */
                        }
                        task_wait(1);
                    }
                } else {
                    g_CdReadErrDisp = 1;
                    task_wait(1);
                }
            } else {
                g_CdReadErrDisp = 1;
                task_wait(1);
            }
        }
    }
    return 1;
}

extern s8 g_CdSaFileReadInit;
extern s8 g_CdFatLoadedFromHdd;
int hd_file_read_th(int lbn, void *buf, int size, int a3);
int get_hdd_err(void);

int Sa_CdRead_task(int lbn, int size, void *buf, void *mode, int a4)
{
    int sectors;
    int rmode;
    int retry;
    int wait1;
    int wait2;
    int i;

    while (TkSndIsRead_thunk() != 0) {
        task_wait(1);
    }
    g_CdSavedReadSector = lbn;
    g_CdSavedReadSize = size;
    g_CdSavedReadBuffer = buf;
    g_CdReadMode = *(Mode1631F0 *)mode;
    sectors = size / 2048;
    rmode = hdd_rmode_get(a4);
    if (g_HddMode != 0 && rmode != 0) {
        sa_read_flag_init();
        hd_file_read_th(lbn, buf, sectors * 2048, a4);
        if (get_hdd_err() == 0) {
            return 1;
        }
        g_HddMode = 0;
        TkRefreshHDDMode();
    }
    g_CdReadRetryCount = 0;
    g_CdReadErrDisp = 0;
    retry = 0;
    wait1 = 60;
    wait2 = 450;
    for (;;) {
        for (i = 0; i < wait1; i++) {
            if (sceCdDiskReady(1) == 2) {
                sa_read_flag_init();
                FlushCache(0);
                if (sceCdRead(lbn, sectors, buf, mode) == 1) {
                    for (i = 0; i < wait2; i++) {
                        if (cd_CheckDisk() == 0) {
                            return 1;
                        }
                        task_wait(1);
                    }
                    break;
                }
            }
            CdWaitDisc();
            g_CdReadErrDisp = 2;
            g_CdReadRetryCount++;
            task_wait(1);
        }
        sceCdBreak();
        g_CdReadErrDisp = 2;
        task_wait(1);
        if (retry >= 3) {
            wait1 = 120;
            wait2 = 600;
            for (i = 0; i < 60; i++) {
                if (sceCdStandby() != 0) {
                    break;
                }
                task_wait(1);
            }
            for (i = 0; i < 120; i++) {
                if (sceCdSync(1) == 0) {
                    break;
                }
                task_wait(1);
            }
            mode = g_CdRetryReadMode;
        } else {
            retry++;
        }
    }
}

int cd_CheckDisk(void)
{
    int s = MovieCdGetReadStatus();

    if (s == 0) {
        return 0;
    }
    if (s == -1) {
        return 1;
    }
    if (sceCdDiskReady(1) != 2) {
        return -1;
    }
    sceCdBreak();
    CdReadDirect(g_CdSavedReadSector, g_CdSavedReadSize, g_CdSavedReadBuffer, g_CdRetryReadMode);
    return 1;
}

int sa_meth01dec_split(u8 *dst, u8 *src, int len, u8 *buf);
int sa_meth02dec_split(u8 *dst, u8 *src, int len, u8 *buf);

void cd_decode_data(CdReadRequest *rec)
{
    u8 *p = rec->buffer.dst;
    u32 sz = rec->stored_size;
    int out_sz = p[1] + (p[2] << 8) + (p[3] << 16) + (p[4] << 24);

    if (sz <= 0x1800) {
        memcpy(g_CdReadBuffer, p, sz);
        sa_decode(p, g_CdReadBuffer);
    } else {
        int rem = sz - 0x1800;
        u8 *dst;
        int i;

        __builtin_memcpy(g_CdReadBuffer, p + rem, 0x1800);
        dst = p + out_sz - 1;
        i = 0;
        if (rem > 0) {
            do {
                *dst-- = p[rem - i - 1];
                i++;
            } while (i < rem);
        }
        dst++;
        switch (*dst) {
        case 1:
            sa_meth01dec_split(dst, p, rem, g_CdReadBuffer);
            break;
        case 2:
            sa_meth02dec_split(dst, p, rem, g_CdReadBuffer);
            break;
        }
    }
}

void sa_read_callback(CdReadRequest *o) {
    SaCallOnStack(g_SaReadBuf, 0x4000, o->completion.callback, o);
}

#ifdef FFX_TARGET_JP
void CdWaitReadMode(int index)
{
    int mode = hdd_rmode_get(index);

    if (g_HddMode == 0 || mode == 0) {
        while (cd_CheckDisk() != 0) {
            task_wait(1);
        }
    }
}
#endif

extern char g_CdFileNameBuf[];
extern char g_HddExFilePathFmt[];
extern char g_CdHddFileLabel[];
extern char g_CdMovieRunningAssertFmt[];
extern char g_CdNameModuleAssertFmt[];
extern char g_CdAssertSaFileReadInitClear[];
extern char g_HddCdromMdgPath[];
extern char g_HddErrAssertTag[];
extern char g_HddOpenErrCdromMdgMsg[];
extern char g_HddCdromFidPath[];
extern char g_HddOpenErrCdromFidMsg[];
extern char g_HddSizeTblPath[];
extern char g_HddOpenErrSizeTblMsg[];
extern char g_HddModuleSizePath[];
extern char g_HddOpenErrModuleSizeMsg[];
extern char g_HddMountErrMsg[];
extern u8 _mscd_g_CdBGRequest_nv __asm__("g_CdBGRequest"); /* DEBT(TYPE): cd_read_thread_file stores it in a delay slot, so not volatile there; 5 off with the type of the header */
void hd_file_read_ex_th_main(char *path, u8 *buf, int size, s64 offset);
int CDfileSize_PC(int a);
void hdd_head_reset(void);
int hdd_head_init(void);
int hdd_unmount_dev(void);
int hdd_mount_flg_get(void);
void read_chgname_init(void);
void pc_fat_index_filename_set(void);
void hdd_install_init(int a);
void CdSetReadModeSpindle(int v);
void CdSetReadFuncs(int a);
u8 *pc_module_sizetbl_set(void);
s32 *pc_sizetbl_set(void);
HddInstallEntry *hdd_install_find(int type, int id);

void cd_read_thread_file(SysVt *cd, CdReadRequest *rec, int idx)
{
    int aligned;
    SysVt *vcd = cd;
    CdReadRequest *vrec = rec;
    int start_tick;
    int len;
    HddInstallEntry *hdd;

    if (vcd->reading != 0) {
        return;
    }
    vcd->request_index = idx;
    vcd->reading = 1;
    vcd->hddFile = 0;
    start_tick = ((SaTaskGroup *)g_SaTaskGroupAddr)->count;
    len = vrec->stored_size;
    hdd = hdd_install_find(vrec->file_type, vrec->file_id);
    if (hdd != 0) {
        sprintf(g_CdFileNameBuf, g_HddExFilePathFmt, hdd->name);
        hd_file_read_ex_th_main(g_CdFileNameBuf, vrec->buffer.dst, hdd->size, hdd->offset);
        if (get_hdd_err() == 0) {
            goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        g_HddMode = 0;
        TkRefreshHDDMode();
    }
    if (vrec->compressed != 0 && (u32)vrec->size < (u32)len) {
        int s4;

        len = vrec->size + 5;
        s4 = len / 2048;
        if (s4 != 0 && len > 0) {
            Sa_CdRead_task(vrec->lsn, len, vrec->buffer.dst, &g_CdDefaultReadMode, vrec->file_type);
            FlushCache(0);
            if (*(s8 *)vrec->buffer.dst == 0) {
                aligned = s4 << 11;

                memcpy(vrec->buffer.dst, vrec->buffer.dst + 5, aligned);
                len -= aligned;
                Sa_CdRead_task(vrec->lsn + s4, 0x800, g_CdReadBuffer, &g_CdDefaultReadMode, vrec->file_type);
                FlushCache(0);
                memcpy(vrec->buffer.dst + aligned, g_CdReadBuffer, len - 5);
                goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            goto read_rem; /* DEBT(GOTO): preserve ee-gcc CFG */
        } else {
            Sa_CdRead_task(vrec->lsn, 0x800, g_CdReadBuffer, &g_CdDefaultReadMode, vrec->file_type);
            FlushCache(0);
            if (*(s8 *)g_CdReadBuffer == 0) {
                memcpy(vrec->buffer.dst, g_CdReadBuffer + 5, len - 5);
                goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            goto copy_rem; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
    }
    if (len / 2048 != 0) {
        Sa_CdRead_task(vrec->lsn, vrec->stored_size, vrec->buffer.dst, &g_CdDefaultReadMode, vrec->file_type);
    read_rem:
        if ((len & 0x7FF) != 0) {
            Sa_CdRead_task(vrec->lsn + len / 2048, 0x800, g_CdReadBuffer, &g_CdDefaultReadMode, vrec->file_type);
            goto copy_rem; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        FlushCache(0);
    } else {
        Sa_CdRead_task(vrec->lsn, 0x800, g_CdReadBuffer, &g_CdDefaultReadMode, vrec->file_type);
    copy_rem:
        {
            int rem0 = len & 0x7FF;
            int a2;
            FlushCache(0);
            aligned = rem0;
            a2 = aligned;
            memcpy(vrec->buffer.dst + len - aligned, g_CdReadBuffer, a2);
        }
    }
    if (vrec->compressed != 0) {
        if (((s8 *)TkGetFFXCofingAdrs())[0x10] != 0) {
            while (_mscd_g_CdBGRequest_nv != 0) {
                task_wait(1);
            }
            g_CdDecodeWork.request = rec;
            _mscd_g_CdBGRequest_nv = 1;
            TkSignalSemaBGThread();
            while (_mscd_g_CdBGRequest_nv != 0) {
                task_wait(1);
            }
        } else {
            cd_decode_data(rec);
        }
    }
done:
    start_tick = ((SaTaskGroup *)g_SaTaskGroupAddr)->count - start_tick;
    g_CdReadElapsedTicks = start_tick;
    g_CdReadLastSize = g_CdSavedReadSize;
    if (vrec->completion.address != 0) {
        sa_read_callback(rec);
    }
    vcd->reading = 0;
    vcd->request_index = -1;
    vcd->hddFile = -1;
    vrec->active = 0;
    vrec->id = 0;
}


void cd_read_thread_sector(SysVt *cd, CdReadRequest *rec, int idx)
{
    int i;
    int j;
    int cnt;

    if (g_HddMode == 0) {
        cd->request_index = idx;
        cnt = 0;
        for (i = 0; i < 0x40; i++) {
            if (g_CdChannels[i].active != 0) {
                cnt++;
            }
        }
        if (cnt == 1) {
            for (j = 0; j < 16; j++) {
                if (sceCdSeek(rec->lsn) == 1) {
                    break;
                }
                task_wait(1);
            }
            if (j != 16) {
                for (;;) {
                    cnt = 0;
                    for (i = 0; i < 0x40; i++) {
                        if (g_CdChannels[i].active != 0) {
                            cnt++;
                        }
                    }
                    if (cnt != 1) {
                        while (sceCdBreak() == 0) {
                            task_wait(1);
                        }
                        break;
                    }
                    if (cd_CheckDisk() == 0) {
                        break;
                    }
                    task_wait(1);
                }
            }
        }
    }
    cd->reading = 0;
    cd->request_index = -1;
    cd->hddFile = -1;
    rec->active = 0;
    rec->id = 0;
}

void cd_read_thread_file(SysVt *cd, CdReadRequest *rec, int idx);
void cd_read_thread_sector(SysVt *cd, CdReadRequest *rec, int idx);

void cd_read_thread(void)
{
    SysVt *cd = GetCD();
    int i;

    for (;;) {
        for (i = 0; i < 0x40; i++) {
            CdReadRequest *rec = &g_CdChannels[i];

            if (rec->active != 0) {
                switch (rec->kind) {
                case 0:
                    if (rec->cancel != 0) {
                        while (sceCdBreak() == 0) {
                            task_wait(1);
                        }
                        rec->cancel = 0;
                        cd_channel_clear(cd->request_index);
                        {
                            int j;
                            for (j = 0; j < 0x40; j++) {
                                if (g_CdChannels[j].active != 0) {
                                    break;
                                }
                            }
                            if (j == 0x40) {
                                cd->reading = 0;
                                cd->hddFile = -1;
                                sa_read_flag_init();
                            }
                            cd->request_index = -1;
                        }
                    } else {
                        cd_read_thread_file(cd, rec, i);
                    }
                    break;
                case 1:
                    cd_read_thread_sector(cd, rec, i);
                    break;
                }
            }
        }
        task_wait(1);
    }
}

extern char g_CdAssertSaFileReadInitSet[];
s16 CdSetModule(s32 idx) {
    s16 v;

    if (g_CdSaFileReadInit == 0) {
        movie_err(g_CdAssertSaFileReadInitSet, g_CdSrcFileName, 0x534 + CD_QUEUE_LINE);
    }
    v = g_CdSys.groupOffsets[idx];
    g_CdSys.group = idx;
    g_CdSys.groupBase = v;
    if (v < 0) {
        g_CdSys.groupBase = 0;
        v = -1;
    }
    return v;
}

extern char g_CdAssertQueueCountNotFull[];
extern char g_CdDvdFileLabel[];

int Cd_QueueRead(int a0, void *a1, CdCompletion a2, const CdReadArgs *a3)
{
    int i;
    CdReadRequest *rec;
    char *name = 0;

    for (i = 0; i < 0x40 && g_CdChannels[i].active != 0; i++)
        ;
    if (i == 0x40) {
        movie_err(g_CdAssertQueueCountNotFull, g_CdSrcFileName, 0x550 + CD_QUEUE_LINE);
    }
    rec = &g_CdChannels[i];
    rec->active = 1;
    rec->buffer.dst = a1;
    rec->file_type = g_CdSys.group;
    rec->file_id = a0;
    if (a3 == 0) {
        rec->user.words[0] = 0;
        rec->user.words[1] = 0;
        rec->user.words[2] = 0;
        rec->user.words[3] = 0;
    } else {
        rec->user.words[0] = a3->key;
        rec->user.words[1] = a3->value;
        rec->user.words[2] = a3->kind;
        rec->user.words[3] = a3->index;
    }
    rec->kind = 0;
    rec->completion.callback = a2;
    g_CdReadId++;
    if (g_CdReadId > 0xFFFF) {
        g_CdReadId = 1;
    }
    rec->id = g_CdReadId;
    switch (g_CdSys.mode) {
    case 0:
        if (g_HddMode == 0) {
            rec->stored_size = rec->size = CDfileSize_PC(a0);
        } else {
            rec->size = CDfileSize_CD(a0);
        }
        rec->lsn = 0;
        if (g_HddMode == 0) {
            name = CDfileName_PC(a0);
            TkSyncV(2);
        } else {
            rec->lsn = cd_module_file_sector_rel(a0);
            rec->stored_size = cd_file_size_bytes(a0);
            name = g_CdHddFileLabel;
        }
        {
            int j;
            for (j = 0; j < 0x80; j++) {
                g_CdChannelNames[i][j] = name[j];
                if (name[j] == 0) {
                    break;
                }
            }
        }
        break;
    case 1:
        rec->size = CDfileSize_CD(a0);
        rec->lsn = cd_module_file_sector_rel(a0);
        rec->stored_size = cd_file_size_bytes(a0);
        name = g_CdDvdFileLabel;
        break;
    }
    if (MovieIsActive() != 0) {
        yiAssert(1, g_CdMovieRunningAssertFmt, g_CdNameModuleAssertFmt, name, g_CdSys.group, a0);
    }
    rec->compressed = cd_size_from_table(a0);
    rec->b34 = 0;
    return g_CdReadId;
}

int cd_ModuleFileRead(int a0, u8 *a1, int a2, int a3, CdCompletion a4, const CdReadArgs *a5)
{
    int i;
    CdReadRequest *rec;
    char *name = 0;

    for (i = 0; i < 0x40 && g_CdChannels[i].active != 0; i++)
        ;
    if (i == 0x40) {
        movie_err(g_CdAssertQueueCountNotFull, g_CdSrcFileName, 0x5AA + CD_QUEUE_LINE);
    }
    rec = &g_CdChannels[i];
    rec->active = 1;
    rec->buffer.dst = a1;
    rec->file_type = g_CdSys.group;
    rec->file_id = a0;
    if (a5 == 0) {
        rec->user.words[0] = 0;
        rec->user.words[1] = 0;
        rec->user.words[2] = 0;
        rec->user.words[3] = 0;
    } else {
        rec->user.words[0] = a5->key;
        rec->user.words[1] = a5->value;
        rec->user.words[2] = a5->kind;
        rec->user.words[3] = a5->index;
    }
    rec->kind = 0;
    rec->completion.callback = a4;
    g_CdReadId++;
    if (g_CdReadId > 0xFFFF) {
        g_CdReadId = 1;
    }
    rec->id = g_CdReadId;
    switch (g_CdSys.mode) {
    case 0:
        if (g_HddMode == 0) {
            rec->size = a3;
            rec->stored_size = a3;
        } else {
            rec->size = a3;
        }
        if (g_HddMode == 0) {
            rec->lsn = a2 / 2048;
            name = CDfileName_PC(a0);
            TkSyncV(2);
        } else {
            rec->lsn = cd_module_file_sector_rel(a0) + a2 / 2048;
            rec->stored_size = a3;
            name = g_CdHddFileLabel;
        }
        {
            int j;
            for (j = 0; j < 0x80; j++) {
                g_CdChannelNames[i][j] = name[j];
                if (name[j] == 0) {
                    break;
                }
            }
        }
        break;
    case 1:
        rec->size = a3;
        rec->lsn = cd_module_file_sector_rel(a0) + a2 / 2048;
        rec->stored_size = a3;
        name = g_CdDvdFileLabel;
        break;
    }
    if (MovieIsActive() != 0) {
        yiAssert(1, g_CdMovieRunningAssertFmt, g_CdNameModuleAssertFmt, name, g_CdSys.group, a0);
    }
    rec->compressed = cd_size_from_table(a0);
    rec->b34 = 0;
    return g_CdReadId;
}

int CDfileReadSector_CD(int a0, u8 *a1, int a2, CdCompletion a3, const CdReadArgs *a4)
{
    int i;
    CdReadRequest *rec;
    char *s;

    for (i = 0; i < 0x40 && g_CdChannels[i].active != 0; i++)
        ;
    if (i == 0x40) {
        movie_err(g_CdAssertQueueCountNotFull, g_CdSrcFileName, 0x604 + CD_QUEUE_LINE);
    }
    rec = &g_CdChannels[i];
    rec->active = 1;
    rec->buffer.dst = a1;
    rec->file_id = -1;
    rec->file_type = -1;
    if (a4 == 0) {
        rec->user.words[0] = 0;
        rec->user.words[1] = 0;
        rec->user.words[2] = 0;
        rec->user.words[3] = 0;
    } else {
        rec->user.words[0] = a4->key;
        rec->user.words[1] = a4->value;
        rec->user.words[2] = a4->kind;
        rec->user.words[3] = a4->index;
    }
    rec->completion.callback = a3;
    g_CdReadId++;
    if (g_CdReadId > 0xFFFF) {
        g_CdReadId = 1;
    }
    rec->id = g_CdReadId;
    rec->size = a2;
    rec->stored_size = a2;
    rec->lsn = a0;
    s = g_CdDvdFileLabel;
    if (g_CdSys.mode == 0) {
        int j;

        for (j = 0; j < 0x80; j++) {
            if ((g_CdChannelNames[i][j] = s[j]) == 0) {
                break;
            }
        }
    }
    rec->compressed = 0;
    rec->b34 = 0;
    return g_CdReadId;
}

extern char g_CdAssertReadTaskBuffNotNull[];
extern char g_CdAssertZeroStr[];
int TkSndIsStandbyVoice(void);

#ifdef FFX_TARGET_JP
/* JP-only increment helper. Its original name and callers are unknown. */
int CdNextReadIndex(int index)
{
    return index + 1;
}
#endif

static __inline__ int check_4840(void)
{
    int i;

    for (i = 0; i < 0x40; i++) {
        if (g_CdChannels[i].active != 0) {
            if (TkSndIsStandbyVoice() != 0) {
                movie_err(g_CdAssertZeroStr, (char *)g_CdSrcFileName, 0x642 + CD_READ_LINE);
            }
            break;
        }
    }
    return i;
}

void MovieCdReadTaskLoop(void)
{
    if (g_CdTaskGroup == 0) {
        movie_err(g_CdAssertReadTaskBuffNotNull, (char *)g_CdSrcFileName, 0x63B + CD_READ_LINE);
    }
    while (check_4840() != 0x40) {
        g_CdTaskGroup->enter.fn();
        TkSyncV(0);
    }
}

int cd_channel_state(int a, int b)
{
    int i;

    for (i = 0; i < 0x40; i++) {
        if (g_CdChannels[i].active != 0 && g_CdChannels[i].file_type == a && g_CdChannels[i].file_id == b) {
            if (g_CdSys.reading != 0 && g_CdSys.request_index == i) {
                return 2;
            }
            return 1;
        }
    }
    return 0;
}

int TkSndIsStandbyVoice(void);
void MovieCdReadTaskLoop(void);

int CdReadSync(int mode)
{
    int i;

    switch (mode) {
    case 0:
    default:
        MovieCdReadTaskLoop();
        return 0;
    case 1:
        for (i = 0; i < 0x40; i++) {
            if (g_CdChannels[i].active != 0) {
                if (TkSndIsStandbyVoice() != 0) {
                    movie_err(g_CdAssertZeroStr, (char *)g_CdSrcFileName, 0x67E + CD_READ_LINE);
                }
                return 1;
            }
        }
        return 0;
    }
}

void *CDfileName_CD(void) {
    return g_CdMediaNameDvdFile;
}

void cd_read_thread_loop(void)
{
    for (;;) {
        g_CdSys.runQueue();
        task_wait(1);
    }
}

int CdSetHddAvailable(int vArg) {
    u8 v = vArg;
    g_CdHddAvailable = v;
    NO_RESULT;
}

#ifndef FFX_MSG_EARLY
void CdSetInitStandbyFlag(int v) {
    g_CdInitStandbyFlag = v;
}
#endif

#ifdef FFX_MSG_US
void TkConfig_SetByteC(s32 v);
extern char g_CdEnvInitInMsg[], g_CdEnvInitOutMsg[];
extern char g_CdStandbyStartMsg[], g_CdStandbyInMsg[], g_CdStandbyOutMsg[];
extern char g_CdSyncInMsg[], g_CdSyncOutMsg[], g_CdDiskTypeCdMsg[];
extern char g_CdIndexReadInMsg[], g_CdIndexReadOutMsg[];
extern char g_CdInstallCheckInMsg[], g_CdInstallCheckOutMsg[];
#define CD_TRACE(msg) TkPrintMsgStub(msg)
#else
#define CD_TRACE(msg) ((void)0)
#endif

/* The first Japanese disc has no directory search to override the
 * default FAT and FID locations. */
#ifdef FFX_TARGET_JP
#define CD_SEARCH_INFO(i) 0
#else
#define CD_SEARCH_INFO(i) g_CdSearchFileInfo[i]
#endif

/* Diagnostic line shifts change as standby, tracing and file searching
 * are introduced in successive versions of CdEnvInit. */
#ifdef FFX_TARGET_JP
enum { CD_INIT_LINE = -396, CD_HDD_LINE = -411, CD_FAT_LINE = -422,
       CD_FID_LINE = -430, CD_SIZE_LINE = -439, CD_MODULE_LINE = -438 };
#elif defined(FFX_MSG_EARLY)
enum { CD_INIT_LINE = -379, CD_HDD_LINE = -393, CD_FAT_LINE = -394,
       CD_FID_LINE = -394, CD_SIZE_LINE = -394, CD_MODULE_LINE = -393 };
#else
enum { CD_INIT_LINE = CD_READ_LINE, CD_HDD_LINE = CD_READ_LINE, CD_FAT_LINE = CD_READ_LINE,
       CD_FID_LINE = CD_READ_LINE, CD_SIZE_LINE = CD_READ_LINE, CD_MODULE_LINE = CD_LOG_LINE };
#endif

void CdEnvInit(int mode)
{
    SysVt *vt;

#ifdef FFX_MSG_US
    TkConfig_SetByteC(1);
    CD_TRACE(g_CdEnvInitInMsg);
#endif
    g_CdBGRequest = 0;
    if (g_CdSaFileReadInit != 0) {
        movie_err(g_CdAssertSaFileReadInitClear, (char *)g_CdSrcFileName, 0x6B5 + CD_INIT_LINE);
    }
    g_CdSaFileReadInit = 1;
    g_CdTaskGroup = sa_task_init(1);
    CdSetReadFuncs(mode);
    vt = &g_CdSys;
    vt->w50 = 0;
    vt->idSector = dvd_cd_id_sector();
    vt->fatSector = dvd_cd_fat_sector();
    vt->fidSector = dvd_cd_fid_sector();
    vt->idBytes = dvd_cd_id_size();
    vt->fatBytes = dvd_cd_fat_size();
    vt->fidBytes = dvd_cd_fid_size();
    vt->fatDataSize = dvd_cd_fat_data_size();
    CdSetReadModeSpindle(0);
    Sg_MemSetAlign(0x40);
    g_CdReadBuffer = user_malloc(0x1800, MEM_OWNER_SASA, (char *)g_CdSrcFileName, 0x6C9 + CD_INIT_LINE);
    hdd_head_reset();
    g_CdFatLoadedFromHdd = 0;
    g_CdDiskOpenCheck = 0;
    if (mode == 0) {
        read_chgname_init();
        pc_fat_index_filename_set();
        g_CdPackedSizes = pc_module_sizetbl_set();
        g_HddModuleSectorCounts = pc_sizetbl_set();
        hdd_head_init();
    } else {
        int fd;
        u32 sz;
        int sec;

#ifdef FFX_MSG_EARLY
#ifdef FFX_TARGET_JP
        while (sceCdStandby() == 0) {
            TkSyncV(0);
        }
#endif
        sceCdSync(0);
#else
        if (g_CdInitStandbyFlag != 0) {
            CD_TRACE(g_CdStandbyStartMsg);
            while (sceCdSync(1) != 0) {
                TkSyncV(0);
            }
            CD_TRACE(g_CdStandbyInMsg);
            while (sceCdStandby() == 0) {
                TkSyncV(0);
            }
            CD_TRACE(g_CdStandbyOutMsg);
        }
        CD_TRACE(g_CdSyncInMsg);
        while (sceCdSync(1) != 0) {
            TkSyncV(0);
        }
        CD_TRACE(g_CdSyncOutMsg);
#endif
        switch (sceCdGetDiskType()) {
        case 0x12:
        case 0x13:
            CD_TRACE(g_CdDiskTypeCdMsg);
            if (hdd_mount_dev() == 0) {
                /* Keep this flag separate from the earlier read-init flag. */
                s8 loadedFromHdd = 1;

                g_CdFatLoadedFromHdd = loadedFromHdd;
                fd = sceOpen(g_HddCdromMdgPath, 1);
                if (fd < 0) {
                    yiAssert(1, g_HddErrAssertTag, g_HddOpenErrCdromMdgMsg);
                    BREAK();
                }
                sz = sceLseek(fd, 0, 2);
                Sg_MemSetAlign(0x40);
                g_CdSys.fat = user_malloc(sz, MEM_OWNER_SASA, (char *)g_CdSrcFileName, 0x702 + CD_HDD_LINE);
                sceLseek(fd, 0, 0);
                if (sceRead(fd, (char *)g_CdSys.fat, sz) != sz) {
                    BREAK();
                }
                sceClose(fd);

                fd = sceOpen(g_HddCdromFidPath, 1);
                if (fd < 0) {
                    yiAssert(1, g_HddErrAssertTag, g_HddOpenErrCdromFidMsg);
                    BREAK();
                }
                sz = sceLseek(fd, 0, 2);
                Sg_MemSetAlign(0x40);
                g_CdSys.groupOffsets = user_malloc(sz, MEM_OWNER_SASA, (char *)g_CdSrcFileName, 0x712 + CD_HDD_LINE);
                sceLseek(fd, 0, 0);
                if (sceRead(fd, (char *)g_CdSys.groupOffsets, sz) != sz) {
                    BREAK();
                }
                sceClose(fd);

                fd = sceOpen(g_HddSizeTblPath, 1);
                if (fd < 0) {
                    yiAssert(1, g_HddErrAssertTag, g_HddOpenErrSizeTblMsg);
                    BREAK();
                }
                sz = sceLseek(fd, 0, 2);
                Sg_MemSetAlign(0x40);
                g_CdPackedSizes = user_malloc(sz, MEM_OWNER_SASA, (char *)g_CdSrcFileName, 0x722 + CD_HDD_LINE);
                sceLseek(fd, 0, 0);
                if (sceRead(fd, g_CdPackedSizes, sz) != sz) {
                    BREAK();
                }
                sceClose(fd);

                fd = sceOpen(g_HddModuleSizePath, 1);
                if (fd < 0) {
                    yiAssert(1, g_HddErrAssertTag, g_HddOpenErrModuleSizeMsg);
                    BREAK();
                }
                sz = sceLseek(fd, 0, 2);
                Sg_MemSetAlign(0x40);
                g_HddModuleSectorCounts = user_malloc(sz, MEM_OWNER_SASA, (char *)g_CdSrcFileName, 0x732 + CD_HDD_LINE);
                sceLseek(fd, 0, 0);
                if (sceRead(fd, g_HddModuleSectorCounts, sz) != sz) {
                    BREAK();
                }
                sceClose(fd);
                FlushCache(0);
                hdd_unmount_dev();
            } else {
                yiAssert(1, g_HddErrAssertTag, g_HddMountErrMsg);
                BREAK();
            }
            break;
        default: {
#ifndef FFX_TARGET_JP
            int savedSectorBase;

            CD_TRACE(g_CdIndexReadInMsg);
            savedSectorBase = g_CdSectorBase;

            g_CdSectorBase = 0;
#endif
            if (CD_SEARCH_INFO(0) == 0) {
                sz = dvd_cd_fat_size();
                sec = dvd_cd_fat_sector();
            } else {
                sz = CD_SEARCH_INFO(1);
                sec = CD_SEARCH_INFO(0);
            }
            sz += 0x7FF;
            Sg_MemSetAlign(0x40);
            g_CdSys.fat = user_malloc(sz & 0xFFFFF800U, MEM_OWNER_SASA, (char *)g_CdSrcFileName, 0x75B + CD_FAT_LINE);
            while (CdReadDirect(sec, sz, g_CdSys.fat, &g_CdDefaultReadMode) == 0) {
                do {
                    TkSyncV(0);
                } while (sceCdDiskReady(1) != 2);
            }
            while (cd_CheckDisk() != 0) {
                TkSyncV(0);
            }

            if (CD_SEARCH_INFO(2) == 0) {
                sz = dvd_cd_fid_size();
                sec = dvd_cd_fid_sector();
            } else {
                sz = CD_SEARCH_INFO(3);
                sec = CD_SEARCH_INFO(2);
            }
            sz += 0x7FF;
            Sg_MemSetAlign(0x40);
            g_CdSys.groupOffsets = user_malloc(sz & 0xFFFFF800U, MEM_OWNER_SASA, (char *)g_CdSrcFileName, 0x772 + CD_FID_LINE);
            while (CdReadDirect(sec, sz, g_CdSys.groupOffsets, &g_CdDefaultReadMode) == 0) {
                do {
                    TkSyncV(0);
                } while (sceCdDiskReady(1) != 2);
            }
            while (cd_CheckDisk() != 0) {
                TkSyncV(0);
            }

#ifndef FFX_TARGET_JP
            {
                int base = cd_module_file_sector(1, 0);
                g_CdSectorBase = savedSectorBase;
                if (savedSectorBase != 0) {
                    g_CdSectorBase = savedSectorBase - base;
                }
            }
#endif
            CdSetModule(1);
            sz = CDfileSize_CD(dvd_cd_sizetbl_file());
            Sg_MemSetAlign(0x40);
            sz += 0x7FF;
            g_CdPackedSizes = user_malloc(sz & 0xFFFFF800U, MEM_OWNER_SASA, (char *)g_CdSrcFileName, 0x78D + CD_SIZE_LINE);
            while (CdReadDirect(cd_file_sector(dvd_cd_sizetbl_file()), sz, g_CdPackedSizes, &g_CdDefaultReadMode) == 0) {
                do {
                    TkSyncV(0);
                } while (sceCdDiskReady(1) != 2);
            }
            while (cd_CheckDisk() != 0) {
                TkSyncV(0);
            }

            sz = CDfileSize_CD(dvd_cd_modulesize_file());
            Sg_MemSetAlign(0x40);
            sz += 0x7FF;
            g_HddModuleSectorCounts = user_malloc(sz & 0xFFFFF800U, MEM_OWNER_SASA, (char *)g_CdSrcFileName, 0x79C + CD_MODULE_LINE);
            while (CdReadDirect(cd_file_sector(dvd_cd_modulesize_file()), sz, g_HddModuleSectorCounts, &g_CdDefaultReadMode) == 0) {
                do {
                    TkSyncV(0);
                } while (sceCdDiskReady(1) != 2);
            }
            while (cd_CheckDisk() != 0) {
                TkSyncV(0);
            }
            FlushCache(0);
            CD_TRACE(g_CdIndexReadOutMsg);
            break;
        }
        }
        hdd_head_init();
    }
    Cd_AllocHddInstallTable();
    CD_TRACE(g_CdInstallCheckInMsg);
    {
        HddInstallEntry *entries = g_CdHddInstallTable;
        g_CdHddInstallCount = hdd_install_check(entries);
    }
    CD_TRACE(g_CdInstallCheckOutMsg);
    hdd_install_init(0);
    g_CdSys.hddFile = -1;
    g_CdSys.request_index = -1;
    g_CdSys.reading = 0;
    g_CdSys.resetQueue();
    g_CdTaskGroup->call.start(cd_read_thread_loop, 1, 0);
    hdd_mount_flg_get();
#ifdef FFX_MSG_US
    CD_TRACE(g_CdEnvInitOutMsg);
    TkConfig_SetByteC(0);
#endif
}
#undef CD_SEARCH_INFO
#undef CD_TRACE

void cd_read_q_clear(int id)
{
    int i;

    if (id <= 0) {
        for (i = 0; i < 64; i++) {
            if (g_CdChannels[i].active) {
                g_CdChannels[i].cancel = 1;
            }
        }
    } else {
        for (i = 0; i < 64; i++) {
            if (g_CdChannels[i].active && g_CdChannels[i].id == id) {
                g_CdChannels[i].cancel = 1;
            }
        }
    }
}

void CdSetReadModeSpindle(int v)
{
    switch (v) {
    case 0:
    default:
        g_CdDefaultReadMode.spindlctrl = 1;
        break;
    case 1:
        g_CdDefaultReadMode.spindlctrl = 0;
        break;
    }
}

void cd_SetBlockFlag(int v)
{
    switch (v) {
    case 0:
    default:
        MovieGetCdModeTable()->spindlctrl = 1;
        break;
    case 1:
        MovieGetCdModeTable()->spindlctrl = 0;
        break;
    }
}

s32 CdQueueSectorRead(s32 a, s32 b, s32 c) {
    CdReadRequest *rec;
    s32 id;
    s32 i;

    i = 0;
    if (g_CdChannels[0].active != 0) {
        do {
            i++;
        } while (i < 0x40 && g_CdChannels[i].active != 0);
    }
    if (i == 0x40) {
        movie_err(g_CdAssertQueueCountNotFull, g_CdSrcFileName, 0x816 + CD_LOG_LINE);
    }
    rec = &g_CdChannels[i];
    rec->file_id = c;
    rec->active = 1;
    rec->buffer.address = 0;
    id = g_CdReadId + 1;
    rec->file_type = b;
    rec->user.words[0] = 0;
    rec->user.words[1] = 0;
    rec->user.words[2] = 0;
    rec->user.words[3] = 0;
    rec->size = 0;
    rec->completion.address = 0;
    g_CdReadId = id;
    if (id > 0xFFFF) {
        g_CdReadId = 1;
    }
    rec->id = g_CdReadId;
    rec->lsn = a;
    rec->compressed = 0;
    rec->b34 = 0;
    rec->stored_size = 0;
    rec->kind = 1;
    return g_CdReadId;
}

int CdQueueSector(int a) {
    return CdQueueSectorRead(a, 0, 0);
}

int cd_QueueModuleRead(int a, int b) {
    return CdQueueSectorRead(cd_module_file_sector(a, b), a, b);
}

void PcReadFunc_set(void);

void CdSetReadFuncs(int a)
{
    g_CdSys.mode = a;
    if (a == 0) {
        PcReadFunc_set();
    } else {
        g_CdSys.fileSize = CDfileSize_CD;
        g_CdSys.fileName.dvd = CDfileName_CD;
        g_CdSys.runQueue = cd_read_thread;
        g_CdSys.loadFile.dvd = CdAssertPcLoad;
        g_CdSys.setFileTable.dvd = CdAssertPcFileTblSet;
        g_CdSys.fileSector = cd_module_file_sector_rel;
        g_CdSys.readSectors = CDfileReadSector_CD;
        g_CdSys.seekFile = cd_QueueModuleRead;
        g_CdSys.seekSector = CdQueueSector;
    }
    g_CdSys.sync = CdReadSync;
    g_CdSys.cancel = cd_read_q_clear;
    g_CdSys.readFile = Cd_QueueRead;
    g_CdSys.readRange = cd_ModuleFileRead;
    g_CdSys.resetQueue = Cd_ResetChannels;
    g_CdSys.setMode = CdSetReadFuncs;
    g_CdSys.selectGroup = CdSetModule;
    g_CdSys.setSpindle = CdSetReadModeSpindle;
    g_CdSys.setStreamSpindle = cd_SetBlockFlag;
    g_CdSys.requestState = cd_channel_state;
    g_CdSys.groupSectorOf = cd_module_file_sector;
}

void FileReadMain(void) {
    g_CdTaskGroup->enter.fn();
}

void printf2_dump(void *buf, int size)
{
    int fd;

    if (g_PrintfDumpAppend == 0) {
        fd = sceOpen(g_PrintfLogPath, 0x602);
        if (fd < 0) {
            return;
        }
        sceLseek(fd, 0, 0);
    } else {
        fd = sceOpen(g_PrintfLogPath, 0x402);
        if (fd < 0) {
            return;
        }
        sceLseek(fd, 0, 2);
    }
    sceWrite(fd, buf, size);
    sceClose(fd);
}

void printf_mask_set(char *s, u8 v)
{
    int i;

    g_PrintfMaskMode = v;
    if (s == 0) {
        g_PrintfMaskString[0] = 0;
        return;
    }
    g_PrintfMaskString[0] = s[0];
    for (i = 0; s[i] != 0; ) {
        i++;
        g_PrintfMaskString[i] = s[i];
    }
}

extern char g_PrintfDebugTag[];
int vsprintf(char *, char *, va_list);
void printf_unhooked(char *);

void printf2(char *fmt, va_list ap)
{
    char buf[0x200];
    char *slot;
    int matched;
    int i;

    vsprintf(buf, fmt, ap);
    slot = g_PrintfLogRing[g_PrintfLogRingIndex];
    strncpy(slot, buf, 0x27);
    slot[0x27] = 0;
    g_PrintfLogRingIndex = (g_PrintfLogRingIndex + 1) & 0x7F;
    if (FFXIsPC() == 1) {
        if (g_PrintfMaskString[0] == 0) {
            printf_unhooked(buf);
        } else {
            matched = 0;
            i = 0;
            while (slot[i] != 0) {
                if (g_PrintfMaskString[i] == 0) {
                    matched = 1;
                    break;
                }
                if (slot[i] != g_PrintfMaskString[i]) {
                    break;
                }
                i++;
            }
            if ((s8)g_PrintfMaskMode == matched) {
                printf_unhooked(buf);
            }
        }
    } else if (((s8 *)TkGetFFXCofingAdrs())[0xB] != 0) {
        if (g_PrintfMaskString[0] == 0) {
            printf_unhooked(buf);
        } else {
            matched = 0;
            i = 0;
            while (slot[i] != 0) {
                if (g_PrintfMaskString[i] == 0) {
                    matched = 1;
                    break;
                }
                if (slot[i] != g_PrintfMaskString[i]) {
                    break;
                }
                i++;
            }
            if ((s8)g_PrintfMaskMode == matched) {
                printf_unhooked(buf);
            }
        }
    }
    switch (g_PrintfOutputMode) {
    case 3: {
        int len = strlen(slot);
        if (len != 0) {
            TkDebugTagPrintNop(g_PrintfDebugTag, slot, len);
        }
        break;
    }
    case 4:
        if (FFXIsPC() == 1) {
            int len = strlen(slot);
            if (len != 0) {
                printf2_dump(slot, len);
            }
        }
        break;
    }
    g_PrintfDumpAppend = 1;
}

void sa_printf(char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    printf2(fmt, ap);
    va_end(ap);
}

void printf_init_over(int on)
{
    if (on != 0 && g_PrintfInitDone == 0) {
        memset(g_PrintfLogRing, 0, sizeof(g_PrintfLogRing));
        g_PrintfMaskString[0] = 0;
        g_PrintfMaskMode = 0;
        g_PrintfInitDone = 1;
        printf_hook_set((void (*)(void))sa_printf); /* DEBT(CAST): prototype of printf_hook_set takes void (*)(void) */
        FlushCache(0);
        FlushCache(2);
    }
    g_PrintfOutputMode = on;
}

void printf_cut_nop(void) {
}

void printf_cut(void) {
    printf_hook_set(printf_cut_nop);
    FlushCache(0);
    FlushCache(2);
}


void printf_write(void)
{
    int idx;
    int i;
    int fd;
    int len;
    int total;
    char *s;
    char *buf;
    char *p;

    if (FFXIsPC() == 1 && g_PrintfDumpAppend != 0) {
        switch (g_PrintfOutputMode) {
        case 0:
            break;
        case 1:
            idx = g_PrintfLogRingIndex;
            fd = sceOpen(g_PrintfLogPath, 0x602);
            if (fd < 0) {
                return;
            }
            for (i = 0; i < 0x80; i++) {
                s = g_PrintfLogRing[idx];
                len = strlen(s);
                if (len != 0) {
                    sceWrite(fd, s, len);
                }
                idx++;
                idx &= 0x7F;
            }
            sceClose(fd);
            break;
        case 2:
            idx = g_PrintfLogRingIndex;
            total = 0;
            for (i = 0; i < 0x80; i++) {
                char *s0 = g_PrintfLogRing[idx];
                idx++;
                idx &= 0x7F;
                total += strlen(s0);
            }
            if (total != 0) {
                buf = (char *)user_malloc(total, MEM_OWNER_SASA, (const char *)g_CdSrcFileName, 0x928 + CD_LOG_LINE);
                idx = g_PrintfLogRingIndex;
                p = buf;
                for (i = 0; i < 0x80; i++) {
                    s = g_PrintfLogRing[idx];
                    len = strlen(s);
                    if (len != 0) {
                        strncpy(p, s, len);
                        p += len;
                    }
                    idx++;
                    idx &= 0x7F;
                }
                user_free(buf, MEM_OWNER_SASA);
            }
            break;
        }
        g_PrintfLogRingIndex = 0;
    }
}

HddInstallEntry *hdd_install_find(int type, int id)
{
    int i;
    HddInstallEntry *e;

    if (g_CdHddInstallCount == 0 || type == -1 || id == -1) {
        return 0;
    }
    e = g_CdHddInstallTable;
    for (i = 0; i < g_CdHddInstallCount; i++, e++) {
        if (e->type == type && e->id == id) {
            return e;
        }
    }
    return 0;
}

int Cd_GetHddInstallSize(int type, int id)
{
    int i;
    HddInstallEntry *e;

    if (g_CdHddInstallCount == 0) {
        return 0;
    }
    e = g_CdHddInstallTable;
    for (i = 0; i < g_CdHddInstallCount; i++, e++) {
        if (e->type == type && e->id == id) {
            return e->size;
        }
    }
    return 0;
}

#ifndef FFX_TARGET_JP
/* Same record as sceCdSearchFile in libcdvd. */
struct CdFileInfo {
    u32 lsn;
    u32 size;
    char name[16];
    u8 date[8];
    u32 flag;
};

void file_offset_get(const u8 **src)
{
    struct CdFileInfo file;

    if (src != 0) {
        while (sceCdSearchFile(&file, src[0]) == 0) {
            TkSyncV(1);
        }
        g_CdSectorBase = file.lsn;
        while (sceCdSearchFile(&file, src[1]) == 0) {
            TkSyncV(1);
        }
        g_CdSearchFileInfo[0] = file.lsn;
        g_CdSearchFileInfo[1] = file.size;
        while (sceCdSearchFile(&file, src[2]) == 0) {
            TkSyncV(1);
        }
        g_CdSearchFileInfo[2] = file.lsn;
        g_CdSearchFileInfo[3] = file.size;
    }
}
#endif

#ifndef FFX_PARTIAL_EE
/* CdSetReadModeSpindle updates the second byte of the default mode. */
sceCdRMode g_CdDefaultReadMode PAL_DATA("cd_default_mode") = { 0, 1, 0 };
char g_CdMediaNameDvdFile[] PAL_DATA("cd_dvd_name") = "DVD FILE";
#endif
