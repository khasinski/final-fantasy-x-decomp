/* tu_278 0x254a38-0x255a08: low; read_debug (config/tu_map.tsv) */
#define pc_ReadWholeFile _hdr_pc_ReadWholeFile
#define pc_ReadWholeFileDebugMem _hdr_pc_ReadWholeFileDebugMem
#define set_read_chgname _hdr_set_read_chgname
#define CDfileSize_PC _hdr_CDfileSize_PC
#include "common.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"
#include "ffx/status_history.h"
#include "ffx/particle_light.h"
#undef pc_ReadWholeFile
#undef pc_ReadWholeFileDebugMem
#undef set_read_chgname
#undef CDfileSize_PC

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
s32 set_read_chgname(s32 arg0, s32 arg1) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (g_ReadChgNamePatterns[i] == 0) {
            break;
        }
    }
    if (i == 16) {
        movie_err(g_ReadChgNameAssertTblNotFull, g_ReadDebugSrcFileName, 0x50);
    }
    g_ReadChgNamePatterns[i] = arg0;
    g_ReadChgNameReplacements[i] = arg1;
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

int PcFileName(int idx)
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
                        char *pat = (char *)g_ReadChgNamePatterns[j];
                        for (k = 0; src[src_i + k] != '\0' && pat[k] != '\0' && src[src_i + k] == pat[k]; k++) {
                        }
                        if (pat[k] == '\0') {
                            pat = (char *)g_ReadChgNameReplacements[j];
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
    return (int)src;
}

int CDfileName_PC(int a)
{
    SysVt *vt = GetCD();

    return PcFileName(vt->groupBase + a);
}

int pc_module_file_name(int i, int a)
{
    return PcFileName(g_CdModuleFileTable[i] + a);
}

/* libmscd / sce file I/O */
int CDfileSize_CD(int i);
int Cd_GetHddInstallSize(int type, int id);
extern int sceOpen(const char *, int, ...);
extern int sceRead(int, void *, int);
void *user_mallocD(s32 size, s32 align, u8 *name, s32 line);
extern s32 g_CdModuleId;

s32 CDfileSize_PC(s32 id) {
    SysVt *cd = GetCD();
    s32 size = Cd_GetHddInstallSize(g_CdModuleId, id);
    s32 idx;
    s32 name;
    s32 fd;

    if (size != 0) {
        return size;
    }
    if (D_005661F4 != 0) {
        size = CDfileSize_CD(id);
    } else {
        idx = cd->groupBase + id;
        if (PcGetFileNameTable() != 0) {
            name = PcFileName(idx);
            if (name != 0) {
                fd = sceOpen((const char *)name, 1);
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
        movie_err(g_ReadDebugAssertFdValid, g_ReadDebugSrcFileName, 0x14D);
    }
}

/* load a whole host file into a new buffer; returns the buffer as an int handle (DEBT(TYPE), see funcs.h) */
s32 pc_ReadWholeFile(const char *name, s32 *size_out) {
    s32 fd = sceOpen(name, 1);
    s32 size;
    s32 buf;

    HddRead_Check(fd, name);
    size = sceLseek(fd, 0, 2);
    sceLseek(fd, 0, 0);
    buf = (s32)user_malloc((size + 3) / 4 * 4, 0xA, g_ReadDebugSrcFileName, 0x165);
    FlushCache(0);
    sceRead(fd, (void *)buf, size);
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
        buf = user_malloc((size + 3) / 4 * 4, 0xA, g_ReadDebugSrcFileName, 0x188);
    } else {
        buf = user_mallocD((size + 3) / 4 * 4, 0xA, (u8 *)g_ReadDebugSrcFileName, 0x18A);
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

extern char g_CdChannelNames[][0x80];
extern char g_SaHddExFilePath[];
extern char g_SaHddExFilePathFmt[];
extern volatile u8 g_CdBGRequest; /* volatile: CD/decode busy-wait completion flag */

extern s32 get_read_buffer(void);
extern void cd_channel_clear(int);
extern PcFileEntry *hdd_install_find(int, int);
extern int Sa_CdRead_task(int, int, void *, void *, int);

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
    scratch = (u8 *)get_read_buffer();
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
        {
            int one = 1;
            cd->request_index = i;
            cd->reading = one;
        }
        {
            PcFileEntry *entry = hdd_install_find(req->file_type, req->file_id);
            if (entry != 0) {
                int fd;
                func_002F0008(g_SaHddExFilePath, g_SaHddExFilePathFmt, entry->name);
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
                goto check_callback; /* DEBT(GOTO): preserve ee-gcc CFG */
            } else if (D_005661F4 != 0) {
                int total;
                int sectors;
                int remainder;
                if (req->compressed != 0 && (u32)req->size < (u32)req->stored_size) {
                    total = req->size + 5;
                    sectors = total / 0x800;
                    if (sectors != 0 && total > 0) {
                        remainder = sectors << 11;
                        Sa_CdRead_task(req->lsn, total, req->buffer.dst, read_mode, req->file_type);
                        total -= remainder;
                        FlushCache(0);
                        func_002EEF1C(req->buffer.dst, req->buffer.dst + 5, remainder);
                        Sa_CdRead_task(req->lsn + sectors, 0x800, scratch, read_mode,
                                       req->file_type);
                        FlushCache(0);
                        func_002EEF1C(req->buffer.dst + remainder, scratch, total - 5);
                        goto check_callback; /* DEBT(GOTO): preserve ee-gcc CFG */
                    } else {
                        Sa_CdRead_task(req->lsn, 0x800, scratch, read_mode, req->file_type);
                        FlushCache(0);
                        func_002EEF1C(req->buffer.dst, scratch_payload, total - 5);
                        goto check_callback; /* DEBT(GOTO): preserve ee-gcc CFG */
                    }
                } else {
                    total = req->stored_size;
                    sectors = total / 0x800;
                    if (sectors != 0) {
                        Sa_CdRead_task(req->lsn, *(volatile int *)&req->stored_size, req->buffer.dst, /* DEBT(FAKE): forces a second read of stored_size */
                                       read_mode, req->file_type);
                        remainder = total & 0x7FF;
                        if (remainder != 0) {
                            Sa_CdRead_task(req->lsn + sectors, 0x800, scratch, read_mode,
                                           req->file_type);
                        } else {
                            FlushCache(0);
                            goto after_copy; /* DEBT(GOTO): preserve ee-gcc CFG */
                        }
                    } else {
                        int lsn = req->lsn;
                        int bytes = 0x800;
                        __asm__("" : "+r"(bytes) : "r"(lsn)); /* DEBT(ORDER): keep argument setup order for Sa_CdRead_task */
                        Sa_CdRead_task(lsn, bytes, scratch, read_mode, req->file_type);
                        __asm__(""); /* DEBT(ORDER): keep remainder mask after Sa_CdRead_task delay slot */
                        remainder = total & 0x7FF;
                    }
                    FlushCache(0);
                    func_002EEF1C(req->buffer.dst + total - remainder, scratch, remainder);
                after_copy:
                    if (req->compressed == 0) {
                        goto sync_callback; /* DEBT(GOTO): preserve ee-gcc CFG */
                    }
                    if (*((s8 *)TkGetFFXCofingAdrs() + 0x10) != 0) {
                        while (g_CdBGRequest != 0) {
                            task_wait(1);
                        }
                        {
                            g_CdBGRequest = 1;
                            g_CdDecodeWork.request = req;
                            ((int (*)(void))TkSignalSemaBGThread)();
                            if (g_CdBGRequest) {
                                do {
                                    task_wait(1);
                                } while (g_CdBGRequest);
                                goto check_callback; /* DEBT(GOTO): preserve ee-gcc CFG */
                            }
                        }
                    } else {
                        cd_decode_data(req);
                        __asm__("");
                    }
                }
            } else {
                if (req->lsn != 0) {
                    char *path = g_CdChannelNames[i];
                    int fd = sceOpen(path, 1);
                    cd->fd5C = fd;
                    HddRead_Check(fd, path);
                    sceLseek(cd->fd5C, req->lsn << 11, 0);
                    FlushCache(0);
                    sceRead(cd->fd5C, req->buffer.dst, req->size);
                    sceClose(cd->fd5C);
                    FlushCache(0);
                    goto check_callback; /* DEBT(GOTO): preserve ee-gcc CFG */
                } else {
                    char *path = g_CdChannelNames[i];
                    int fd = sceOpen(path, 0x8001);
                    cd->fd5C = fd;
                    HddRead_Check(fd, path);
                    FlushCache(0);
                    sceRead(cd->fd5C, req->buffer.dst, req->size);
                    while (1) {
                        sceIoctl(cd->fd5C, 1, &status);
                        if (status == 0)
                            break;
                        task_wait(1);
                    }
                    sceClose(cd->fd5C);
                    FlushCache(0);
                }
            }
        }
    sync_callback:
        /* DEBT(ORDER): reload the callback on paths that can complete through the background reader. */
        __asm__("");
    check_callback:
        callback = req->completion.callback;
        if (callback != 0) {
            sa_read_callback(req);
        }
        cd->reading = 0;
        cd->request_index = -1;
        cd->fd5C = -1;
        req->active = 0;
    }
}

void PcFileTblSet(int name) /* DEBT(TYPE): funcs.h declares the path as int */
{
    if (D_0078E498.fileNames != 0) {
        user_free(D_0078E498.fileNames, 10);
    }
    D_0078E498.fileNames = pc_ReadWholeFileDebugMem((const char *)name, 0);
}

void pc_fat_index_filename_set(void)
{
    u8 language[3]; /* two-letter code and the terminating NUL */
    CALL_MsSetCountryName_INT(language);
    /* DEBT(ORDER): independent configuration writes retain original scheduling. */
    if (D_005661F4 == 0)
    {
        g_BtlFatIndexFileName[BATTLE_LANG_OFFSET] = language[0];
        g_BtlFatIndexFileName[BATTLE_LANG_OFFSET + 1] = language[1];
        g_BtlGroupOffsetsFileName[BATTLE_LANG_OFFSET] = language[0];
        g_BtlGroupOffsetsFileName[BATTLE_LANG_OFFSET + 1] = language[1];
        g_BtlFileNamesFileName[BATTLE_LANG_OFFSET] = language[0];
        g_BtlFileNamesFileName[BATTLE_LANG_OFFSET + 1] = language[1];
        D_0078E498.fat = (u32 *)pc_ReadWholeFile(g_BtlFatIndexFileName, 0);
        D_0078E498.groupOffsets = (s16 *)pc_ReadWholeFile(g_BtlGroupOffsetsFileName, 0);
        D_0078E498.fileNames = pc_ReadWholeFileDebugMem(g_BtlFileNamesFileName, 0);
        return;
    }
    g_CdIdxFatFileName[CDIDX_LANG_OFFSET] = language[0];
    g_CdIdxFatFileName[CDIDX_LANG_OFFSET + 1] = language[1];
    g_CdIdxGroupOffsetsFileName[CDIDX_LANG_OFFSET] = language[0];
    g_CdIdxGroupOffsetsFileName[CDIDX_LANG_OFFSET + 1] = language[1];
    D_0078E498.fat = (u32 *)pc_ReadWholeFile(g_CdIdxFatFileName, 0);
    D_0078E498.groupOffsets = (s16 *)pc_ReadWholeFile(g_CdIdxGroupOffsetsFileName, 0);
    D_0078E498.fileNames = 0;
}

u8 *pc_module_sizetbl_set(void)
{
    u8 buf[2];

    MsSetCountryName(buf);
    {
        u8 first = buf[0];
        g_CdIdxSizeTblFileName[CDIDX_LANG_OFFSET] = first;
    }
    g_CdIdxSizeTblFileName[CDIDX_LANG_OFFSET + 1] = buf[1];
    return (u8 *)pc_ReadWholeFile(g_CdIdxSizeTblFileName, 0);
}

s32 pc_sizetbl_set(void)
{
    u8 buf[2];

    MsSetCountryName(buf);
    {
        u8 first = buf[0];
        g_CdIdxModuleSizeFileName[CDIDX_LANG_OFFSET] = first;
    }
    g_CdIdxModuleSizeFileName[CDIDX_LANG_OFFSET + 1] = buf[1];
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
    T6_VT->f14 = CDfileSize_PC;
    T6_VT->fileName.pc = CDfileName_PC;
    T6_VT->loadFile.pc = pc_ReadWholeFile;
    T6_VT->f68 = sa_HddExFileRead;
    T6_VT->setFileTable.pc = PcFileTblSet;
    T6_VT->readSectors = CDfileReadSector_PC;
    T6_VT->f88 = PcQueueModuleReadStub;
    T6_VT->f8C = PcQueueSectorStub;
    T6_VT->f04 = pc_module_file_sector_rel;
}
