/* tu_278 0x254a38-0x255a08: low; read_debug (config/tu_map.tsv) */
/* File access for the development (PC) mode of the CD module: files are opened by name with sceOpen instead of by
 * disc sector. It installs itself in the function table of libmscd.c, loads the file index and file name tables for
 * the language, and turns a file number into a name. Its read loop serves the read queue: first from files installed
 * on the hard disk, then through the CD and HDD reader or from the named file. */
#include "ffx/source_lines.h"
#include "common.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"
#include "ffx/status_history.h"
#include "ffx/particle_light.h"
#include "ffx/tex_anim.h"

#ifndef NULL
#define NULL ((void *)0)
#endif


void read_chgname_init(void)
{
    int i;

    if (g_ReadChgNameInited == 0) {
        g_ReadChgNameInited = 1;
        for (i = 0; i < 16; i++) {
            g_ReadChgNamePatterns[i] = 0;
            g_ReadChgNameReplacements[i] = 0;
        }
    }
}

extern char g_ReadChgNameAssertTblNotFull[];
s32 set_read_chgname(char *pattern, char *replacement) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (g_ReadChgNamePatterns[i] == 0) {
            break;
        }
    }
    if (i == 16) {
        movie_err(g_ReadChgNameAssertTblNotFull, g_ReadDebugSrcFileName, 0x50 + READ_DEBUG_LINE);
    }
    g_ReadChgNamePatterns[i] = pattern;
    g_ReadChgNameReplacements[i] = replacement;
    return i;
}

void clear_read_chgname(int i)
{
    g_ReadChgNamePatterns[i] = 0;
    g_ReadChgNameReplacements[i] = 0;
}

s32 *PcGetFileNameTable(void)
{
    return GetCD()->fileNames;
}

extern char g_PcFileNameBuf[];
extern char *Sg_GetUserName2(void);

char *PcFileName(int idx)
{
    s32 *tbl = PcGetFileNameTable();
    char *src = 0;

    if (tbl != 0 && idx < tbl[0]) {
        s32 ofs = tbl[idx + 1];
        s32 next_ofs = tbl[idx + 2];
        if (next_ofs - ofs > 0) {
            src = (char *)tbl + ofs;
        }
    }
    if (src != 0) {
        char *user = Sg_GetUserName2();
        s32 k;
        s32 dst_i = 0;
        s32 src_i = 0;
        s32 j;
        s32 m;

        for (; g_PcFileNameBuf[dst_i] = src[src_i], src[src_i] != '\0'; src_i++, dst_i++) {
            if (src[src_i] == '$' && src[src_i + 1] == 'U' && src[src_i + 2] == 'S' &&
                src[src_i + 3] == 'E' && src[src_i + 4] == 'R' && src[src_i + 5] == '$') {
                if (user != 0) {
                    for (k = 0; ; k++) {
                        g_PcFileNameBuf[dst_i++] = user[k];
                        if (user[k] == '\0') {
                            break;
                        }
                    }
                    src_i += 5;
                    dst_i -= 2;
                }
            } else {
                for (j = 0; j < 16; j++) {
                    if (g_ReadChgNamePatterns[j] != 0) {
                        char *pat = g_ReadChgNamePatterns[j];
                        for (k = 0; src[src_i + k] != '\0' && pat[k] != '\0' && src[src_i + k] == pat[k]; k++) {
                        }
                        if (pat[k] == '\0') {
                            pat = g_ReadChgNameReplacements[j];
                            for (m = 0; ; m++) {
                                g_PcFileNameBuf[dst_i++] = pat[m];
                                if (pat[m] == '\0') {
                                    break;
                                }
                            }
                            src_i += k - 1;
                            dst_i -= 2;
                        }
                    }
                }
            }
        }
        src = g_PcFileNameBuf;
    }
    return src;
}

char *CDfileName_PC(int a)
{
    SysVt *vt = GetCD();

    return PcFileName(vt->groupBase + a);
}

char *pc_module_file_name(int i, int a)
{
    return PcFileName(g_CdModuleFileTable[i] + a);
}

/* libmscd / sce file I/O */
int CDfileSize_CD(int i);
int Cd_GetHddInstallSize(int type, int id);
void *user_mallocD(s32 size, s32 owner, u8 *name, s32 line);
extern s32 g_CdModuleId;

s32 CDfileSize_PC(s32 id) {
    SysVt *cd = GetCD();
    s32 size = Cd_GetHddInstallSize(g_CdModuleId, id);
    s32 idx;
    char *name;
    s32 fd;

    if (size != 0) {
        return size;
    }
    if (g_HddMode != 0) {
        size = CDfileSize_CD(id);
    } else {
        idx = cd->groupBase + id;
        if (PcGetFileNameTable() != 0) {
            name = PcFileName(idx);
            if (name != 0) {
                fd = sceOpen(name, 1);
                if (fd < 0) {
                    return 0;
                }
                size = sceLseek(fd, 0, 2);
                size = ((size + 0xF) / 16) * 0x10;
                sceClose(fd);
            }
        }
    }
    return size;
}

int pc_module_file_sector_rel(int a)
{
    return cd_file_sector(g_CdModuleFileBase + a);
}

void HddRead_Check(int fd, const char *name)
{
    if (fd < 0) {
        movie_err(g_ReadDebugAssertFdValid, g_ReadDebugSrcFileName, 0x14D + READ_DEBUG_LINE);
    }
}

/* load a whole host file into a new buffer */
void *pc_ReadWholeFile(const char *name, s32 *size_out) {
    s32 fd = sceOpen(name, 1);
    s32 size;
    void *buf;

    HddRead_Check(fd, name);
    size = sceLseek(fd, 0, 2);
    sceLseek(fd, 0, 0);
    buf = user_malloc((size + 3) / 4 * 4, MEM_OWNER_SASA, g_ReadDebugSrcFileName, 0x165 + READ_DEBUG_LINE);
    FlushCache(0);
    sceRead(fd, buf, size);
    sceClose(fd);
    FlushCache(0);
    if (size_out != 0) {
        *size_out = size;
    }
    return buf;
}

void *pc_ReadWholeFileDebugMem(const char *name, s32 *size_out) {
    s32 fd = sceOpen(name, 1);
    s32 size;
    void *buf;

    HddRead_Check(fd, name);
    size = sceLseek(fd, 0, 2);
    sceLseek(fd, 0, 0);
    if (FFXIsPC() == 1 && ffx_debugmode == 0) {
        buf = user_malloc((size + 3) / 4 * 4, MEM_OWNER_SASA, g_ReadDebugSrcFileName, 0x188 + READ_DEBUG_LINE);
    } else {
        buf = user_mallocD((size + 3) / 4 * 4, MEM_OWNER_SASA, (u8 *)g_ReadDebugSrcFileName, 0x18A + READ_DEBUG_LINE);
    }
    FlushCache(0);
    sceRead(fd, buf, size);
    sceClose(fd);
    FlushCache(0);
    if (size_out != 0) {
        *size_out = size;
    }
    return buf;
}


typedef struct {
    u8 pad00[0xC];
    s32 offset;
    s32 size;
    u8 pad14[0x10];
    char name[1];
} PcFileEntry;

extern char g_SaHddExFilePath[];
extern char g_SaHddExFilePathFmt[];

extern u8 *get_read_buffer(void);
extern void cd_channel_clear(int);
extern PcFileEntry *hdd_install_find(int, int);
extern int Sa_CdRead_task(int, int, void *, void *, int);

static inline void set_reading(SysVt *cd, int reading, int index)
{
    cd->request_index = index;
    cd->reading = reading;
}

void sa_HddExFileRead(void)
{
    u8 read_mode[0x10];
    int status;
    u8 *scratch_payload;
    SysVt *cd;
    u8 *scratch;
    int i;
    CdCompletion callback;

    cd = GetCD();
    scratch = get_read_buffer();
    scratch_payload = scratch + 5;
    for (i = 0; i < 64; i++) {
        CdReadRequest *req = &g_CdChannels[i];
        if (req->active == 0) {
            continue;
        }
        if (req->cancel != 0) {
            cd_channel_clear(i);
            continue;
        }
        set_reading(cd, 1, i);
        {
            PcFileEntry *entry = hdd_install_find(req->file_type, req->file_id);
            if (entry != 0) {
                int fd;
                sprintf(g_SaHddExFilePath, g_SaHddExFilePathFmt, entry->name);
                fd = sceOpen(g_SaHddExFilePath, 0x8001);
                if (fd < 0) {
                    BREAK();
                }
                while (1) {
                    sceIoctl(fd, 1, &status);
                    if (status == 0)
                        break;
                    task_wait(1);
                }
                sceLseek(fd, entry->offset, 0);
                while (1) {
                    sceIoctl(fd, 1, &status);
                    if (status == 0)
                        break;
                    task_wait(1);
                }
                FlushCache(0);
                sceRead(fd, req->buffer.dst, entry->size);
                while (1) {
                    sceIoctl(fd, 1, &status);
                    if (status == 0)
                        break;
                    task_wait(1);
                }
                sceClose(fd);
                FlushCache(0);
            } else if (g_HddMode != 0) {
                int total;
                int sectors;
                int rest;

                total = req->stored_size;
                if (req->compressed != 0 && (u32)req->size < (u32)total) {
                    total = req->size + 5;
                    sectors = total / 0x800;
                    if (sectors != 0 && total > 0) {
                        rest = sectors << 11;
                        Sa_CdRead_task(req->lsn, total, req->buffer.dst, read_mode, req->file_type);
                        total -= rest;
                        FlushCache(0);
                        memcpy(req->buffer.dst, req->buffer.dst + 5, rest);
                        Sa_CdRead_task(req->lsn + sectors, 0x800, scratch, read_mode, req->file_type);
                        FlushCache(0);
                        memcpy(req->buffer.dst + rest, scratch, total - 5);
                    } else {
                        Sa_CdRead_task(req->lsn, 0x800, scratch, read_mode, req->file_type);
                        FlushCache(0);
                        memcpy(req->buffer.dst, scratch_payload, total - 5);
                    }
                } else {
                    sectors = total / 0x800;
                    if (sectors != 0) {
                        Sa_CdRead_task(req->lsn, req->stored_size, req->buffer.dst, read_mode, req->file_type);
                        if ((total & 0x7FF) != 0) {
                            Sa_CdRead_task(req->lsn + sectors, 0x800, scratch, read_mode, req->file_type);
                        } else {
                            FlushCache(0);
                            goto after_copy; /* DEBT(GOTO): the flush without a copy */
                        }
                    } else {
                        Sa_CdRead_task(req->lsn, 0x800, scratch, read_mode, req->file_type);
                    }
                    rest = total & 0x7FF;
                    FlushCache(0);
                    memcpy(req->buffer.dst + total - rest, scratch, rest);
                after_copy:
                    if (req->compressed != 0) {
                        if (TkGetFFXCofingAdrs()->thread != 0) {
                            while (g_CdBGRequest != 0) {
                                task_wait(1);
                            }
                            g_CdBGRequest = 1;
                            g_CdDecodeWork.request = req;
                            EE_PROTO(int (*)(void), TkSignalSemaBGThread)();
                            while (g_CdBGRequest != 0) {
                                task_wait(1);
                            }
                        } else {
                            cd_decode_data(req);
                        }
                    }
                    total = 0; /* DEBT(FAKE): not used; something stood here, or the jumps to this place would go on to the end */
                }
            } else {
                if (req->lsn != 0) {
                    char *path = g_CdChannelNames[i];
                    int fd = sceOpen(path, 1);
                    cd->hddFile = fd;
                    HddRead_Check(fd, path);
                    sceLseek(cd->hddFile, req->lsn << 11, 0);
                    FlushCache(0);
                    sceRead(cd->hddFile, req->buffer.dst, req->size);
                    sceClose(cd->hddFile);
                    FlushCache(0);
                } else {
                    char *path = g_CdChannelNames[i];
                    int fd = sceOpen(path, 0x8001);
                    cd->hddFile = fd;
                    HddRead_Check(fd, path);
                    FlushCache(0);
                    sceRead(cd->hddFile, req->buffer.dst, req->size);
                    while (1) {
                        sceIoctl(cd->hddFile, 1, &status);
                        if (status == 0)
                            break;
                        task_wait(1);
                    }
                    sceClose(cd->hddFile);
                    FlushCache(0);
                }
            }
        }
        callback = req->completion.callback;
        if (callback != 0) {
            sa_read_callback(req);
        }
        cd->reading = 0;
        cd->request_index = -1;
        cd->hddFile = -1;
        req->active = 0;
    }
}

void PcFileTblSet(const char *name)
{
    if (g_CdSys.fileNames != 0) {
        user_free(g_CdSys.fileNames, MEM_OWNER_SASA);
    }
    g_CdSys.fileNames = pc_ReadWholeFileDebugMem(name, 0);
}

void pc_fat_index_filename_set(void)
{
#ifndef FFX_TARGET_JP
    u8 language[3]; /* two-letter code and the terminating NUL */
    MsSetCountryName(language);
#endif
    if (g_HddMode == 0)
    {
#ifndef FFX_TARGET_JP
        g_BtlFatIndexFileName[BATTLE_LANG_OFFSET] = language[0];
        g_BtlFatIndexFileName[BATTLE_LANG_OFFSET + 1] = language[1];
        g_BtlGroupOffsetsFileName[BATTLE_LANG_OFFSET] = language[0];
        g_BtlGroupOffsetsFileName[BATTLE_LANG_OFFSET + 1] = language[1];
        g_BtlFileNamesFileName[BATTLE_LANG_OFFSET] = language[0];
        g_BtlFileNamesFileName[BATTLE_LANG_OFFSET + 1] = language[1];
#endif
        g_CdSys.fat = pc_ReadWholeFile(g_BtlFatIndexFileName, 0);
        g_CdSys.groupOffsets = pc_ReadWholeFile(g_BtlGroupOffsetsFileName, 0);
        g_CdSys.fileNames = pc_ReadWholeFileDebugMem(g_BtlFileNamesFileName, 0);
        return;
    }
#ifndef FFX_TARGET_JP
    g_CdIdxFatFileName[CDIDX_LANG_OFFSET] = language[0];
    g_CdIdxFatFileName[CDIDX_LANG_OFFSET + 1] = language[1];
    g_CdIdxGroupOffsetsFileName[CDIDX_LANG_OFFSET] = language[0];
    g_CdIdxGroupOffsetsFileName[CDIDX_LANG_OFFSET + 1] = language[1];
#endif
    g_CdSys.fat = pc_ReadWholeFile(g_CdIdxFatFileName, 0);
    g_CdSys.groupOffsets = pc_ReadWholeFile(g_CdIdxGroupOffsetsFileName, 0);
    g_CdSys.fileNames = 0;
}

u8 *pc_module_sizetbl_set(void)
{
#ifndef FFX_TARGET_JP
    u8 buf[2];

    MsSetCountryName(buf);
    {
        u8 first = buf[0];
        g_CdIdxSizeTblFileName[CDIDX_LANG_OFFSET] = first;
    }
    g_CdIdxSizeTblFileName[CDIDX_LANG_OFFSET + 1] = buf[1];
#endif
    return pc_ReadWholeFile(g_CdIdxSizeTblFileName, 0);
}

s32 *pc_sizetbl_set(void)
{
#ifndef FFX_TARGET_JP
    u8 buf[2];

    MsSetCountryName(buf);
    {
        u8 first = buf[0];
        g_CdIdxModuleSizeFileName[CDIDX_LANG_OFFSET] = first;
    }
    g_CdIdxModuleSizeFileName[CDIDX_LANG_OFFSET + 1] = buf[1];
#endif
    return pc_ReadWholeFile(g_CdIdxModuleSizeFileName, 0);
}

int CDfileReadSector_PC(int sector, u8 *dst, int size, CdCompletion callback, const CdReadArgs *args)
{
    return CDfileReadSector_CD(sector, dst, size, callback, args);
}

int PcQueueModuleReadStub(int group, int index)
{
    return -1;
}

int PcQueueSectorStub(int sector)
{
    return -1;
}

void PcReadFunc_set(void)
{
    T6_VT->fileSize = CDfileSize_PC;
    T6_VT->fileName.pc = CDfileName_PC;
    T6_VT->loadFile.pc = pc_ReadWholeFile;
    T6_VT->runQueue = sa_HddExFileRead;
    T6_VT->setFileTable.pc = PcFileTblSet;
    T6_VT->readSectors = CDfileReadSector_PC;
    T6_VT->seekFile = PcQueueModuleReadStub;
    T6_VT->seekSector = PcQueueSectorStub;
    T6_VT->fileSector = pc_module_file_sector_rel;
}

#ifndef FFX_PARTIAL_EE
/* The debug loader rewrites the language directory in each writable path
 * at BATTLE_LANG_OFFSET or CDIDX_LANG_OFFSET before opening the file. */
#define BATTLE_FILES "host:/ffx/proj/battle/jp/cddata/"
#define CDIDX_FILES "host:/ffx/proj/prog/cdidx/jp/"
char g_BtlFatIndexFileName[] PAL_DATA("btl_fat_path") = BATTLE_FILES "cdrom.mdg";
char g_BtlGroupOffsetsFileName[] PAL_DATA("btl_offsets_path") = BATTLE_FILES "cdrom.fid";
char g_BtlFileNamesFileName[] PAL_DATA("btl_names_path") = BATTLE_FILES "cdrom.fnd";
char g_CdIdxFatFileName[] PAL_DATA("cdidx_fat_path") = CDIDX_FILES "cdrom.mdg";
char g_CdIdxGroupOffsetsFileName[] PAL_DATA("cdidx_offsets_path") = CDIDX_FILES "cdrom.fid";
char g_CdIdxSizeTblFileName[] PAL_DATA("cdidx_sizes_path") = CDIDX_FILES "sizetbl.bin";
char g_CdIdxModuleSizeFileName[] PAL_DATA("cdidx_modules_path") = CDIDX_FILES "modulesize.bin";
#undef CDIDX_FILES
#undef BATTLE_FILES
#endif
