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

/* sceOpen modes, with the names of the SDK */
#define SCE_RDONLY 0x1
#define SCE_WRONLY 0x2
#define SCE_CREAT  0x200
#define SCE_TRUNC  0x400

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

#define CD_READ_BUFFER_BYTES 0x1800 /* three sectors */
#define CD_INSTALL_ENTRIES 512

void disk_open_check_set(u8 v) {
    g_CdDiskOpenCheck = v;
}

void Cd_AllocHddInstallTable(void) {
    g_CdHddInstallCount = 0;
    g_CdHddInstallTable = user_malloc(CD_INSTALL_ENTRIES * sizeof(HddInstallEntry), MEM_OWNER_SASA, g_CdSrcFileName, 0x203 + CD_PC_LINE);
    memset(g_CdHddInstallTable, 0, CD_INSTALL_ENTRIES * sizeof(HddInstallEntry));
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

/* Work for the background thread. */
enum { CD_BG_NONE, CD_BG_UNPACK, CD_BG_HDD_READ = 3 };

void Cd_ProcessBGRequest(void) {
    switch (g_CdBGRequest) {
    case CD_BG_UNPACK:
        cd_decode_data(g_CdDecodeWork.request);
        break;
    case CD_BG_HDD_READ:
        hd_file_read_th_main();
        break;
    default:
        return;
    }
    g_CdBGRequest = CD_BG_NONE;
}

int read_thread_init(void) {
    TkRegistBGThreadFunc(Cd_ProcessBGRequest);
    NO_RESULT;
}

SysVt *GetCD(void) {
    return &g_CdSys;
}

void cd_channel_clear(int slot)
{
    if (g_CdReadFuncsMode == 0) {
        g_CdChannelNames[slot][0] = 0;
    }
    g_CdChannels[slot].file_id = 0;
    g_CdChannels[slot].buffer.address = 0;
    g_CdChannels[slot].size = 0;
    g_CdChannels[slot].kind = 0;
    g_CdChannels[slot].active = 0;
    g_CdChannels[slot].id = 0;
    g_CdChannels[slot].cancel = 0;
    g_CdChannels[slot].compressed = 0;
}

void Cd_ResetChannels(void)
{
    int i;

    for (i = 0; i < CD_QUEUE_LENGTH; i++) {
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

int Cd_GetHddInstallSize(int group, int index);

int CDfileSize_CD(int index)
{
    int entry = g_CdSys.groupBase + index;
    int sizeOffset = entry * (int)sizeof(CdPackedSize);
    int size = Cd_GetHddInstallSize(g_CdSys.group, index);
    u32 *p;

    if (size != 0) {
        return size;
    }
    p = (u32 *)(entry * 4 + (sptr)g_CdSys.fat);
    if (!(*p & CD_FAT_EMPTY)) {
        if (*p & CD_FAT_COMPRESSED) {
            CdPackedSize *packed = (CdPackedSize *)(g_CdPackedSizes + sizeOffset);
            size = packed->lo;
            size += packed->mid << 8;
            size += packed->hi << 16;
            size <<= 3;
        } else {
            size = CD_FAT_BYTES(*p);
        }
    }
    return size;
}

int CDfileSize_CD_EX(int group, int index)
{
    int entry = g_CdSys.groupOffsets[group] + index;
    int sizeOffset = entry * (int)sizeof(CdPackedSize);
    int size = Cd_GetHddInstallSize(group, index);
    u32 *p;

    if (size != 0) {
        return size;
    }
    p = (u32 *)(entry * 4 + (sptr)g_CdSys.fat);
    if (!(*p & CD_FAT_EMPTY)) {
        if (*p & CD_FAT_COMPRESSED) {
            CdPackedSize *packed = (CdPackedSize *)(g_CdPackedSizes + sizeOffset);
            size = packed->lo;
            size += packed->mid << 8;
            size += packed->hi << 16;
            size <<= 3;
        } else {
            size = CD_FAT_BYTES(*p);
        }
    }
    return size;
}

int cd_file_size_bytes(int index)
{
    int size = 0;
    u32 *p = (u32 *)((g_CdSys.groupBase + index) * 4 + (sptr)g_CdSys.fat);

    if (!(*p & CD_FAT_EMPTY)) {
        size = CD_FAT_BYTES(*p);
    }
    return size;
}

int cd_size_from_table(int index)
{
    u32 *p = (u32 *)((g_CdSys.groupBase + index) * 4 + (sptr)g_CdSys.fat);

    if (!(*p & CD_FAT_EMPTY)) {
        if (*p & CD_FAT_COMPRESSED) {
            return 1;
        }
    }
    return 0;
}

int cd_file_sector(int index) {
    int sector = CD_FAT_SECTOR(g_CdFileSectorTable[index]);
#ifdef FFX_TARGET_JP
    return sector;
#else
    return sector + g_CdSectorBase;
#endif
}

int cd_module_file_sector(int group, int index) {
    return cd_file_sector(g_CdModuleFileTable[group] + index);
}

int cd_module_file_sector_rel(int index) {
    return cd_file_sector(g_CdModuleFileBase + index);
}

void read_err_disp_set(u8 v) {
    g_CdReadErrDisp = v;
}

/* sceCdRMode and its padding byte, copied as a whole */
typedef struct {
    u8 bytes[4];
} CdReadModeCopy;

extern CdReadModeCopy g_CdReadMode;
extern s32 g_CdReadRetryCount;
int sceCdRead(int lbn, int sectors, void *buf, sceCdRMode *mode);

int CdReadDirect(int sector, int size, void *dst, void *mode)
{
    int sectors;

    g_CdReadErrDisp = 0;
    g_CdReadRetryCount = 0;
    g_CdSavedReadSector = sector;
    g_CdSavedReadSize = size;
    g_CdSavedReadBuffer = dst;
    g_CdReadMode = *(CdReadModeCopy *)mode;
    sa_read_flag_init();
    sectors = size / CD_SECTOR_BYTES;
    FlushCache(0);
    return sceCdRead(sector, sectors, dst, mode);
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
    int sector;
    int status;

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
                    sector = cd_module_file_sector(1, 1);
                    FlushCache(0);
                    if (sceCdRead(sector, 1, g_CdReadBuffer, &g_CdDefaultReadMode) == 0) {
                        goto next_outer; /* DEBT(GOTO): preserve ee-gcc CFG */
                    }
                    while ((status = MovieCdGetReadStatus()) != 0) {
                        if (status != -1) {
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
int hd_file_read_th(int sector, void *buf, int size, int group);
int get_hdd_err(void);

int Sa_CdRead_task(int sector, int size, void *buf, void *mode, int group)
{
    int sectors;
    int useHdd;
    int retry;
    int readTries;
    int syncTries;
    int i;

    while (TkSndIsRead_thunk() != 0) {
        task_wait(1);
    }
    g_CdSavedReadSector = sector;
    g_CdSavedReadSize = size;
    g_CdSavedReadBuffer = buf;
    g_CdReadMode = *(CdReadModeCopy *)mode;
    sectors = size / CD_SECTOR_BYTES;
    useHdd = hdd_rmode_get(group);
    if (g_HddMode != 0 && useHdd != 0) {
        sa_read_flag_init();
        hd_file_read_th(sector, buf, sectors * CD_SECTOR_BYTES, group);
        if (get_hdd_err() == 0) {
            return 1;
        }
        g_HddMode = 0;
        TkRefreshHDDMode();
    }
    g_CdReadRetryCount = 0;
    g_CdReadErrDisp = 0;
    retry = 0;
    readTries = 60;
    syncTries = 450;
    for (;;) {
        for (i = 0; i < readTries; i++) {
            if (sceCdDiskReady(1) == 2) {
                sa_read_flag_init();
                FlushCache(0);
                if (sceCdRead(sector, sectors, buf, mode) == 1) {
                    for (i = 0; i < syncTries; i++) {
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
            readTries = 120;
            syncTries = 600;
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
    int status = MovieCdGetReadStatus();

    if (status == 0) {
        return 0;
    }
    if (status == -1) {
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

/* Unpacks a file in place: the end of the packed data goes to the read buffer, the rest to the end of the output, which
 * the unpacked data reaches last. */
void cd_decode_data(CdReadRequest *rec)
{
    u8 *src = rec->buffer.dst;
    u32 stored = rec->stored_size;
    int unpacked = src[1] + (src[2] << 8) + (src[3] << 16) + (src[4] << 24);

    if (stored <= CD_READ_BUFFER_BYTES) {
        memcpy(g_CdReadBuffer, src, stored);
        sa_decode(src, g_CdReadBuffer);
    } else {
        int split = stored - CD_READ_BUFFER_BYTES;
        u8 *dst;
        int i;

        __builtin_memcpy(g_CdReadBuffer, src + split, CD_READ_BUFFER_BYTES);
        dst = src + unpacked - 1;
        i = 0;
        if (split > 0) {
            do {
                *dst-- = src[split - i - 1];
                i++;
            } while (i < split);
        }
        dst++;
        switch (*dst) {
        case 1:
            sa_meth01dec_split(dst, src, split, g_CdReadBuffer);
            break;
        case 2:
            sa_meth02dec_split(dst, src, split, g_CdReadBuffer);
            break;
        }
    }
}

void sa_read_callback(CdReadRequest *request) {
    SaCallOnStack(g_SaReadBuf, 0x4000, request->completion.callback, request);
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
extern u8 g_CdBGRequestPlain __asm__("g_CdBGRequest"); /* DEBT(TYPE): cd_read_thread_file stores it in a delay slot, so not volatile there; 5 off with the type of the header */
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
HddInstallEntry *hdd_install_find(int group, int index);

void cd_read_thread_file(SysVt *cd, CdReadRequest *rec, int idx)
{
    int aligned;
    SysVt *reader = cd;
    CdReadRequest *request = rec;
    int start_tick;
    int len;
    HddInstallEntry *hdd;

    if (reader->reading != 0) {
        return;
    }
    reader->request_index = idx;
    reader->reading = 1;
    reader->hddFile = 0;
    start_tick = ((SaTaskGroup *)g_SaTaskGroupAddr)->count;
    len = request->stored_size;
    hdd = hdd_install_find(request->file_type, request->file_id);
    if (hdd != 0) {
        sprintf(g_CdFileNameBuf, g_HddExFilePathFmt, hdd->name);
        hd_file_read_ex_th_main(g_CdFileNameBuf, request->buffer.dst, hdd->size, hdd->offset);
        if (get_hdd_err() == 0) {
            goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        g_HddMode = 0;
        TkRefreshHDDMode();
    }
    if (request->compressed != 0 && (u32)request->size < (u32)len) {
        int whole;

        len = request->size + 5;
        whole = len / CD_SECTOR_BYTES;
        if (whole != 0 && len > 0) {
            Sa_CdRead_task(request->lsn, len, request->buffer.dst, &g_CdDefaultReadMode, request->file_type);
            FlushCache(0);
            if (*(s8 *)request->buffer.dst == 0) {
                aligned = whole << 11;

                memcpy(request->buffer.dst, request->buffer.dst + 5, aligned);
                len -= aligned;
                Sa_CdRead_task(request->lsn + whole, CD_SECTOR_BYTES, g_CdReadBuffer, &g_CdDefaultReadMode, request->file_type);
                FlushCache(0);
                memcpy(request->buffer.dst + aligned, g_CdReadBuffer, len - 5);
                goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            goto read_rem; /* DEBT(GOTO): preserve ee-gcc CFG */
        } else {
            Sa_CdRead_task(request->lsn, CD_SECTOR_BYTES, g_CdReadBuffer, &g_CdDefaultReadMode, request->file_type);
            FlushCache(0);
            if (*(s8 *)g_CdReadBuffer == 0) {
                memcpy(request->buffer.dst, g_CdReadBuffer + 5, len - 5);
                goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            goto copy_rem; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
    }
    if (len / CD_SECTOR_BYTES != 0) {
        Sa_CdRead_task(request->lsn, request->stored_size, request->buffer.dst, &g_CdDefaultReadMode, request->file_type);
    read_rem:
        if ((len & (CD_SECTOR_BYTES - 1)) != 0) {
            Sa_CdRead_task(request->lsn + len / CD_SECTOR_BYTES, CD_SECTOR_BYTES, g_CdReadBuffer, &g_CdDefaultReadMode, request->file_type);
            goto copy_rem; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        FlushCache(0);
    } else {
        Sa_CdRead_task(request->lsn, CD_SECTOR_BYTES, g_CdReadBuffer, &g_CdDefaultReadMode, request->file_type);
    copy_rem:
        {
            int lastBytes = len & (CD_SECTOR_BYTES - 1);
            int rest;
            FlushCache(0);
            aligned = lastBytes;
            rest = aligned;
            memcpy(request->buffer.dst + len - aligned, g_CdReadBuffer, rest);
        }
    }
    if (request->compressed != 0) {
        if (((FfxConfig *)TkGetFFXCofingAdrs())->thread != 0) {
            while (g_CdBGRequestPlain != 0) {
                task_wait(1);
            }
            g_CdDecodeWork.request = rec;
            g_CdBGRequestPlain = CD_BG_UNPACK;
            TkSignalSemaBGThread();
            while (g_CdBGRequestPlain != 0) {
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
    if (request->completion.address != 0) {
        sa_read_callback(rec);
    }
    reader->reading = 0;
    reader->request_index = -1;
    reader->hddFile = -1;
    request->active = 0;
    request->id = 0;
}


void cd_read_thread_sector(SysVt *cd, CdReadRequest *rec, int idx)
{
    int i;
    int j;
    int cnt;

    if (g_HddMode == 0) {
        cd->request_index = idx;
        cnt = 0;
        for (i = 0; i < CD_QUEUE_LENGTH; i++) {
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
                    for (i = 0; i < CD_QUEUE_LENGTH; i++) {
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
        for (i = 0; i < CD_QUEUE_LENGTH; i++) {
            CdReadRequest *rec = &g_CdChannels[i];

            if (rec->active != 0) {
                switch (rec->kind) {
                case CD_REQUEST_READ:
                    if (rec->cancel != 0) {
                        while (sceCdBreak() == 0) {
                            task_wait(1);
                        }
                        rec->cancel = 0;
                        cd_channel_clear(cd->request_index);
                        {
                            int j;
                            for (j = 0; j < CD_QUEUE_LENGTH; j++) {
                                if (g_CdChannels[j].active != 0) {
                                    break;
                                }
                            }
                            if (j == CD_QUEUE_LENGTH) {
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
                case CD_REQUEST_SEEK:
                    cd_read_thread_sector(cd, rec, i);
                    break;
                }
            }
        }
        task_wait(1);
    }
}

extern char g_CdAssertSaFileReadInitSet[];
s16 CdSetModule(s32 group) {
    s16 firstFile;

    if (g_CdSaFileReadInit == 0) {
        movie_err(g_CdAssertSaFileReadInitSet, g_CdSrcFileName, 0x534 + CD_QUEUE_LINE);
    }
    firstFile = g_CdSys.groupOffsets[group];
    g_CdSys.group = group;
    g_CdSys.groupBase = firstFile;
    if (firstFile < 0) {
        g_CdSys.groupBase = 0;
        firstFile = -1;
    }
    return firstFile;
}

extern char g_CdAssertQueueCountNotFull[];
extern char g_CdDvdFileLabel[];

int Cd_QueueRead(int index, void *dst, CdCompletion callback, const CdReadArgs *args)
{
    int slot;
    CdReadRequest *rec;
    char *name = 0;

    for (slot = 0; slot < CD_QUEUE_LENGTH && g_CdChannels[slot].active != 0; slot++)
        ;
    if (slot == CD_QUEUE_LENGTH) {
        movie_err(g_CdAssertQueueCountNotFull, g_CdSrcFileName, 0x550 + CD_QUEUE_LINE);
    }
    rec = &g_CdChannels[slot];
    rec->active = 1;
    rec->buffer.dst = dst;
    rec->file_type = g_CdSys.group;
    rec->file_id = index;
    if (args == 0) {
        rec->user.words[0] = 0;
        rec->user.words[1] = 0;
        rec->user.words[2] = 0;
        rec->user.words[3] = 0;
    } else {
        rec->user.words[0] = args->key;
        rec->user.words[1] = args->value;
        rec->user.words[2] = args->kind;
        rec->user.words[3] = args->index;
    }
    rec->kind = CD_REQUEST_READ;
    rec->completion.callback = callback;
    g_CdReadId++;
    if (g_CdReadId > 0xFFFF) {
        g_CdReadId = 1;
    }
    rec->id = g_CdReadId;
    switch (g_CdSys.mode) {
    case CD_MODE_PC:
        if (g_HddMode == 0) {
            rec->stored_size = rec->size = CDfileSize_PC(index);
        } else {
            rec->size = CDfileSize_CD(index);
        }
        rec->lsn = 0;
        if (g_HddMode == 0) {
            name = CDfileName_PC(index);
            TkSyncV(2);
        } else {
            rec->lsn = cd_module_file_sector_rel(index);
            rec->stored_size = cd_file_size_bytes(index);
            name = g_CdHddFileLabel;
        }
        {
            int j;
            for (j = 0; j < 0x80; j++) {
                g_CdChannelNames[slot][j] = name[j];
                if (name[j] == 0) {
                    break;
                }
            }
        }
        break;
    case CD_MODE_DISC:
        rec->size = CDfileSize_CD(index);
        rec->lsn = cd_module_file_sector_rel(index);
        rec->stored_size = cd_file_size_bytes(index);
        name = g_CdDvdFileLabel;
        break;
    }
    if (MovieIsActive() != 0) {
        yiAssert(1, g_CdMovieRunningAssertFmt, g_CdNameModuleAssertFmt, name, g_CdSys.group, index);
    }
    rec->compressed = cd_size_from_table(index);
    rec->unused34 = 0;
    return g_CdReadId;
}

int cd_ModuleFileRead(int index, u8 *dst, int offset, int size, CdCompletion callback, const CdReadArgs *args)
{
    int slot;
    CdReadRequest *rec;
    char *name = 0;

    for (slot = 0; slot < CD_QUEUE_LENGTH && g_CdChannels[slot].active != 0; slot++)
        ;
    if (slot == CD_QUEUE_LENGTH) {
        movie_err(g_CdAssertQueueCountNotFull, g_CdSrcFileName, 0x5AA + CD_QUEUE_LINE);
    }
    rec = &g_CdChannels[slot];
    rec->active = 1;
    rec->buffer.dst = dst;
    rec->file_type = g_CdSys.group;
    rec->file_id = index;
    if (args == 0) {
        rec->user.words[0] = 0;
        rec->user.words[1] = 0;
        rec->user.words[2] = 0;
        rec->user.words[3] = 0;
    } else {
        rec->user.words[0] = args->key;
        rec->user.words[1] = args->value;
        rec->user.words[2] = args->kind;
        rec->user.words[3] = args->index;
    }
    rec->kind = CD_REQUEST_READ;
    rec->completion.callback = callback;
    g_CdReadId++;
    if (g_CdReadId > 0xFFFF) {
        g_CdReadId = 1;
    }
    rec->id = g_CdReadId;
    switch (g_CdSys.mode) {
    case CD_MODE_PC:
        if (g_HddMode == 0) {
            rec->size = size;
            rec->stored_size = size;
        } else {
            rec->size = size;
        }
        if (g_HddMode == 0) {
            rec->lsn = offset / CD_SECTOR_BYTES;
            name = CDfileName_PC(index);
            TkSyncV(2);
        } else {
            rec->lsn = cd_module_file_sector_rel(index) + offset / CD_SECTOR_BYTES;
            rec->stored_size = size;
            name = g_CdHddFileLabel;
        }
        {
            int j;
            for (j = 0; j < 0x80; j++) {
                g_CdChannelNames[slot][j] = name[j];
                if (name[j] == 0) {
                    break;
                }
            }
        }
        break;
    case CD_MODE_DISC:
        rec->size = size;
        rec->lsn = cd_module_file_sector_rel(index) + offset / CD_SECTOR_BYTES;
        rec->stored_size = size;
        name = g_CdDvdFileLabel;
        break;
    }
    if (MovieIsActive() != 0) {
        yiAssert(1, g_CdMovieRunningAssertFmt, g_CdNameModuleAssertFmt, name, g_CdSys.group, index);
    }
    rec->compressed = cd_size_from_table(index);
    rec->unused34 = 0;
    return g_CdReadId;
}

int CDfileReadSector_CD(int sector, u8 *dst, int size, CdCompletion callback, const CdReadArgs *args)
{
    int slot;
    CdReadRequest *rec;
    char *name;

    for (slot = 0; slot < CD_QUEUE_LENGTH && g_CdChannels[slot].active != 0; slot++)
        ;
    if (slot == CD_QUEUE_LENGTH) {
        movie_err(g_CdAssertQueueCountNotFull, g_CdSrcFileName, 0x604 + CD_QUEUE_LINE);
    }
    rec = &g_CdChannels[slot];
    rec->active = 1;
    rec->buffer.dst = dst;
    rec->file_id = CD_NO_FILE;
    rec->file_type = CD_NO_FILE;
    if (args == 0) {
        rec->user.words[0] = 0;
        rec->user.words[1] = 0;
        rec->user.words[2] = 0;
        rec->user.words[3] = 0;
    } else {
        rec->user.words[0] = args->key;
        rec->user.words[1] = args->value;
        rec->user.words[2] = args->kind;
        rec->user.words[3] = args->index;
    }
    rec->completion.callback = callback;
    g_CdReadId++;
    if (g_CdReadId > 0xFFFF) {
        g_CdReadId = 1;
    }
    rec->id = g_CdReadId;
    rec->size = size;
    rec->stored_size = size;
    rec->lsn = sector;
    name = g_CdDvdFileLabel;
    if (g_CdSys.mode == CD_MODE_PC) {
        int j;

        for (j = 0; j < 0x80; j++) {
            if ((g_CdChannelNames[slot][j] = name[j]) == 0) {
                break;
            }
        }
    }
    rec->compressed = 0;
    rec->unused34 = 0;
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

/* The first slot of the queue in use, or CD_QUEUE_LENGTH. Reading files while a voice is standing by is an error. */
static __inline__ int cdCheckQueue(void)
{
    int i;

    for (i = 0; i < CD_QUEUE_LENGTH; i++) {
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
    while (cdCheckQueue() != CD_QUEUE_LENGTH) {
        g_CdTaskGroup->enter.fn();
        TkSyncV(0);
    }
}

int cd_channel_state(int group, int index)
{
    int i;

    for (i = 0; i < CD_QUEUE_LENGTH; i++) {
        if (g_CdChannels[i].active != 0 && g_CdChannels[i].file_type == group && g_CdChannels[i].file_id == index) {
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
        for (i = 0; i < CD_QUEUE_LENGTH; i++) {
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

/* Results of sceCdGetDiskType for a CD in place of the DVD of the game: the tables come from the hard disk. */
enum { CD_DISC_PS2_CD = 0x12, CD_DISC_PS2_CDDA = 0x13 };

void CdEnvInit(int mode)
{
    SysVt *reader;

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
    reader = &g_CdSys;
    reader->w50 = 0;
    reader->idSector = dvd_cd_id_sector();
    reader->fatSector = dvd_cd_fat_sector();
    reader->fidSector = dvd_cd_fid_sector();
    reader->idBytes = dvd_cd_id_size();
    reader->fatBytes = dvd_cd_fat_size();
    reader->fidBytes = dvd_cd_fid_size();
    reader->fatDataSize = dvd_cd_fat_data_size();
    CdSetReadModeSpindle(0);
    Sg_MemSetAlign(0x40);
    g_CdReadBuffer = user_malloc(CD_READ_BUFFER_BYTES, MEM_OWNER_SASA, (char *)g_CdSrcFileName, 0x6C9 + CD_INIT_LINE);
    hdd_head_reset();
    g_CdFatLoadedFromHdd = 0;
    g_CdDiskOpenCheck = 0;
    if (mode == CD_MODE_PC) {
        read_chgname_init();
        pc_fat_index_filename_set();
        g_CdPackedSizes = pc_module_sizetbl_set();
        g_HddModuleSectorCounts = pc_sizetbl_set();
        hdd_head_init();
    } else {
        int file;
        u32 size;
        int sector;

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
        case CD_DISC_PS2_CD:
        case CD_DISC_PS2_CDDA:
            CD_TRACE(g_CdDiskTypeCdMsg);
            if (hdd_mount_dev() == 0) {
                /* Keep this flag separate from the earlier read-init flag. */
                s8 loadedFromHdd = 1;

                g_CdFatLoadedFromHdd = loadedFromHdd;
                file = sceOpen(g_HddCdromMdgPath, SCE_RDONLY);
                if (file < 0) {
                    yiAssert(1, g_HddErrAssertTag, g_HddOpenErrCdromMdgMsg);
                    BREAK();
                }
                size = sceLseek(file, 0, 2);
                Sg_MemSetAlign(0x40);
                g_CdSys.fat = user_malloc(size, MEM_OWNER_SASA, (char *)g_CdSrcFileName, 0x702 + CD_HDD_LINE);
                sceLseek(file, 0, 0);
                if (sceRead(file, (char *)g_CdSys.fat, size) != size) {
                    BREAK();
                }
                sceClose(file);

                file = sceOpen(g_HddCdromFidPath, SCE_RDONLY);
                if (file < 0) {
                    yiAssert(1, g_HddErrAssertTag, g_HddOpenErrCdromFidMsg);
                    BREAK();
                }
                size = sceLseek(file, 0, 2);
                Sg_MemSetAlign(0x40);
                g_CdSys.groupOffsets = user_malloc(size, MEM_OWNER_SASA, (char *)g_CdSrcFileName, 0x712 + CD_HDD_LINE);
                sceLseek(file, 0, 0);
                if (sceRead(file, (char *)g_CdSys.groupOffsets, size) != size) {
                    BREAK();
                }
                sceClose(file);

                file = sceOpen(g_HddSizeTblPath, SCE_RDONLY);
                if (file < 0) {
                    yiAssert(1, g_HddErrAssertTag, g_HddOpenErrSizeTblMsg);
                    BREAK();
                }
                size = sceLseek(file, 0, 2);
                Sg_MemSetAlign(0x40);
                g_CdPackedSizes = user_malloc(size, MEM_OWNER_SASA, (char *)g_CdSrcFileName, 0x722 + CD_HDD_LINE);
                sceLseek(file, 0, 0);
                if (sceRead(file, g_CdPackedSizes, size) != size) {
                    BREAK();
                }
                sceClose(file);

                file = sceOpen(g_HddModuleSizePath, SCE_RDONLY);
                if (file < 0) {
                    yiAssert(1, g_HddErrAssertTag, g_HddOpenErrModuleSizeMsg);
                    BREAK();
                }
                size = sceLseek(file, 0, 2);
                Sg_MemSetAlign(0x40);
                g_HddModuleSectorCounts = user_malloc(size, MEM_OWNER_SASA, (char *)g_CdSrcFileName, 0x732 + CD_HDD_LINE);
                sceLseek(file, 0, 0);
                if (sceRead(file, g_HddModuleSectorCounts, size) != size) {
                    BREAK();
                }
                sceClose(file);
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
                size = dvd_cd_fat_size();
                sector = dvd_cd_fat_sector();
            } else {
                size = CD_SEARCH_INFO(1);
                sector = CD_SEARCH_INFO(0);
            }
            size += (CD_SECTOR_BYTES - 1);
            Sg_MemSetAlign(0x40);
            g_CdSys.fat = user_malloc(size & ~(CD_SECTOR_BYTES - 1U), MEM_OWNER_SASA, (char *)g_CdSrcFileName, 0x75B + CD_FAT_LINE);
            while (CdReadDirect(sector, size, g_CdSys.fat, &g_CdDefaultReadMode) == 0) {
                do {
                    TkSyncV(0);
                } while (sceCdDiskReady(1) != 2);
            }
            while (cd_CheckDisk() != 0) {
                TkSyncV(0);
            }

            if (CD_SEARCH_INFO(2) == 0) {
                size = dvd_cd_fid_size();
                sector = dvd_cd_fid_sector();
            } else {
                size = CD_SEARCH_INFO(3);
                sector = CD_SEARCH_INFO(2);
            }
            size += (CD_SECTOR_BYTES - 1);
            Sg_MemSetAlign(0x40);
            g_CdSys.groupOffsets = user_malloc(size & ~(CD_SECTOR_BYTES - 1U), MEM_OWNER_SASA, (char *)g_CdSrcFileName, 0x772 + CD_FID_LINE);
            while (CdReadDirect(sector, size, g_CdSys.groupOffsets, &g_CdDefaultReadMode) == 0) {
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
            size = CDfileSize_CD(dvd_cd_sizetbl_file());
            Sg_MemSetAlign(0x40);
            size += (CD_SECTOR_BYTES - 1);
            g_CdPackedSizes = user_malloc(size & ~(CD_SECTOR_BYTES - 1U), MEM_OWNER_SASA, (char *)g_CdSrcFileName, 0x78D + CD_SIZE_LINE);
            while (CdReadDirect(cd_file_sector(dvd_cd_sizetbl_file()), size, g_CdPackedSizes, &g_CdDefaultReadMode) == 0) {
                do {
                    TkSyncV(0);
                } while (sceCdDiskReady(1) != 2);
            }
            while (cd_CheckDisk() != 0) {
                TkSyncV(0);
            }

            size = CDfileSize_CD(dvd_cd_modulesize_file());
            Sg_MemSetAlign(0x40);
            size += (CD_SECTOR_BYTES - 1);
            g_HddModuleSectorCounts = user_malloc(size & ~(CD_SECTOR_BYTES - 1U), MEM_OWNER_SASA, (char *)g_CdSrcFileName, 0x79C + CD_MODULE_LINE);
            while (CdReadDirect(cd_file_sector(dvd_cd_modulesize_file()), size, g_HddModuleSectorCounts, &g_CdDefaultReadMode) == 0) {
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
        for (i = 0; i < CD_QUEUE_LENGTH; i++) {
            if (g_CdChannels[i].active) {
                g_CdChannels[i].cancel = 1;
            }
        }
    } else {
        for (i = 0; i < CD_QUEUE_LENGTH; i++) {
            if (g_CdChannels[i].active && g_CdChannels[i].id == id) {
                g_CdChannels[i].cancel = 1;
            }
        }
    }
}

void CdSetReadModeSpindle(int constantSpeed)
{
    switch (constantSpeed) {
    case 0:
    default:
        g_CdDefaultReadMode.spindlctrl = 1;
        break;
    case 1:
        g_CdDefaultReadMode.spindlctrl = 0;
        break;
    }
}

void cd_SetBlockFlag(int constantSpeed)
{
    switch (constantSpeed) {
    case 0:
    default:
        MovieGetCdModeTable()->spindlctrl = 1;
        break;
    case 1:
        MovieGetCdModeTable()->spindlctrl = 0;
        break;
    }
}

s32 CdQueueSectorRead(s32 sector, s32 group, s32 index) {
    CdReadRequest *rec;
    s32 id;
    s32 slot;

    slot = 0;
    if (g_CdChannels[0].active != 0) {
        do {
            slot++;
        } while (slot < CD_QUEUE_LENGTH && g_CdChannels[slot].active != 0);
    }
    if (slot == CD_QUEUE_LENGTH) {
        movie_err(g_CdAssertQueueCountNotFull, g_CdSrcFileName, 0x816 + CD_LOG_LINE);
    }
    rec = &g_CdChannels[slot];
    rec->file_id = index;
    rec->active = 1;
    rec->buffer.address = 0;
    id = g_CdReadId + 1;
    rec->file_type = group;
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
    rec->lsn = sector;
    rec->compressed = 0;
    rec->unused34 = 0;
    rec->stored_size = 0;
    rec->kind = CD_REQUEST_SEEK;
    return g_CdReadId;
}

int CdQueueSector(int sector) {
    return CdQueueSectorRead(sector, 0, 0);
}

int cd_QueueModuleRead(int group, int index) {
    return CdQueueSectorRead(cd_module_file_sector(group, index), group, index);
}

void PcReadFunc_set(void);

void CdSetReadFuncs(int mode)
{
    g_CdSys.mode = mode;
    if (mode == CD_MODE_PC) {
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

/* What happens to the output, printf_init_over: written to a file at the end or line by line. */
enum { PRINTF_LOG_OFF, PRINTF_LOG_FILE, PRINTF_LOG_MEMORY, PRINTF_LOG_TAG, PRINTF_LOG_APPEND };
#define PRINTF_LOG_LINES 0x80
#define PRINTF_LINE_CHARS 0x27

void printf2_dump(void *buf, int size)
{
    int fd;

    if (g_PrintfDumpAppend == 0) {
        fd = sceOpen(g_PrintfLogPath, SCE_TRUNC | SCE_CREAT | SCE_WRONLY);
        if (fd < 0) {
            return;
        }
        sceLseek(fd, 0, 0);
    } else {
        fd = sceOpen(g_PrintfLogPath, SCE_TRUNC | SCE_WRONLY);
        if (fd < 0) {
            return;
        }
        sceLseek(fd, 0, 2);
    }
    sceWrite(fd, buf, size);
    sceClose(fd);
}

void printf_mask_set(char *mask, u8 mode)
{
    int i;

    g_PrintfMaskMode = mode;
    if (mask == 0) {
        g_PrintfMaskString[0] = 0;
        return;
    }
    g_PrintfMaskString[0] = mask[0];
    for (i = 0; mask[i] != 0; ) {
        i++;
        g_PrintfMaskString[i] = mask[i];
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
    strncpy(slot, buf, PRINTF_LINE_CHARS);
    slot[PRINTF_LINE_CHARS] = 0;
    g_PrintfLogRingIndex = (g_PrintfLogRingIndex + 1) & (PRINTF_LOG_LINES - 1);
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
    } else if (((FfxConfig *)TkGetFFXCofingAdrs())->dvd != 0) {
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
    case PRINTF_LOG_TAG: {
        int len = strlen(slot);
        if (len != 0) {
            TkDebugTagPrintNop(g_PrintfDebugTag, slot, len);
        }
        break;
    }
    case PRINTF_LOG_APPEND:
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

void printf_init_over(int mode)
{
    if (mode != 0 && g_PrintfInitDone == 0) {
        memset(g_PrintfLogRing, 0, sizeof(g_PrintfLogRing));
        g_PrintfMaskString[0] = 0;
        g_PrintfMaskMode = 0;
        g_PrintfInitDone = 1;
        printf_hook_set((void (*)(void))sa_printf); /* DEBT(CAST): prototype of printf_hook_set takes void (*)(void) */
        FlushCache(0);
        FlushCache(2);
    }
    g_PrintfOutputMode = mode;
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
    int lineIndex;
    int i;
    int fd;
    int len;
    int total;
    char *line;
    char *buf;
    char *dst;

    if (FFXIsPC() == 1 && g_PrintfDumpAppend != 0) {
        switch (g_PrintfOutputMode) {
        case PRINTF_LOG_OFF:
            break;
        case PRINTF_LOG_FILE:
            lineIndex = g_PrintfLogRingIndex;
            fd = sceOpen(g_PrintfLogPath, SCE_TRUNC | SCE_CREAT | SCE_WRONLY);
            if (fd < 0) {
                return;
            }
            for (i = 0; i < PRINTF_LOG_LINES; i++) {
                line = g_PrintfLogRing[lineIndex];
                len = strlen(line);
                if (len != 0) {
                    sceWrite(fd, line, len);
                }
                lineIndex++;
                lineIndex &= PRINTF_LOG_LINES - 1;
            }
            sceClose(fd);
            break;
        case PRINTF_LOG_MEMORY:
            lineIndex = g_PrintfLogRingIndex;
            total = 0;
            for (i = 0; i < PRINTF_LOG_LINES; i++) {
                char *s0 = g_PrintfLogRing[lineIndex];
                lineIndex++;
                lineIndex &= PRINTF_LOG_LINES - 1;
                total += strlen(s0);
            }
            if (total != 0) {
                buf = (char *)user_malloc(total, MEM_OWNER_SASA, (const char *)g_CdSrcFileName, 0x928 + CD_LOG_LINE);
                lineIndex = g_PrintfLogRingIndex;
                dst = buf;
                for (i = 0; i < PRINTF_LOG_LINES; i++) {
                    line = g_PrintfLogRing[lineIndex];
                    len = strlen(line);
                    if (len != 0) {
                        strncpy(dst, line, len);
                        dst += len;
                    }
                    lineIndex++;
                    lineIndex &= PRINTF_LOG_LINES - 1;
                }
                user_free(buf, MEM_OWNER_SASA);
            }
            break;
        }
        g_PrintfLogRingIndex = 0;
    }
}

HddInstallEntry *hdd_install_find(int group, int index)
{
    int i;
    HddInstallEntry *e;

    if (g_CdHddInstallCount == 0 || group == -1 || index == -1) {
        return 0;
    }
    e = g_CdHddInstallTable;
    for (i = 0; i < g_CdHddInstallCount; i++, e++) {
        if (e->type == group && e->id == index) {
            return e;
        }
    }
    return 0;
}

int Cd_GetHddInstallSize(int group, int index)
{
    int i;
    HddInstallEntry *e;

    if (g_CdHddInstallCount == 0) {
        return 0;
    }
    e = g_CdHddInstallTable;
    for (i = 0; i < g_CdHddInstallCount; i++, e++) {
        if (e->type == group && e->id == index) {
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
