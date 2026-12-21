/* tu_278 0x254a38-0x255a08: low; read_debug (config/tu_map.tsv) */
#define func_00255020 _hdr_func_00255020
#define func_00255100 _hdr_func_00255100
#define set_read_chgname _hdr_set_read_chgname
#define CDfileSize_PC _hdr_CDfileSize_PC
#include "common.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"
#include "ffx/status_history.h"
#include "ffx/particle_light.h"
#undef func_00255020
#undef func_00255100
#undef set_read_chgname
#undef CDfileSize_PC

#ifndef NULL
#define NULL ((void *)0)
#endif


void func_00254A38(void)
{
    int i;

    if (D_003271BC == 0) {
        D_003271BC = 1;
        for (i = 0; i < 16; i++) {
            D_006A3190[i] = 0;
            D_006A31D0[i] = 0;
        }
    }
}

extern char D_00573830[];
s32 set_read_chgname(s32 arg0, s32 arg1) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (D_006A3190[i] == 0) {
            break;
        }
    }
    if (i == 16) {
        func_001577A8(D_00573830, D_00573850, 0x50);
    }
    D_006A3190[i] = arg0;
    D_006A31D0[i] = arg1;
    return i;
}

void func_00254B68(int i)
{
    D_006A3190[i] = 0;
    D_006A31D0[i] = 0;
}

s32 *func_00254B90(void)
{
    return GetCD()->fileNames;
}

extern char D_006A3210[];
extern char *func_0011A480(void);

int func_00254BB0(int idx)
{
    s32 *tbl = func_00254B90();
    char *src = 0;

    if (tbl != 0 && idx < tbl[0]) {
        s32 ofs = tbl[idx + 1];
        s32 next_ofs = tbl[idx + 2];
        if (next_ofs - ofs > 0) {
            src = (char *)tbl + ofs;
        }
    }
    if (src != 0) {
        char *user = func_0011A480();
        s32 k;
        s32 dst_i = 0;
        s32 src_i = 0;
        s32 j;
        s32 m;

        for (; D_006A3210[dst_i] = src[src_i], src[src_i] != '\0'; src_i++, dst_i++) {
            if (src[src_i] == '$' && src[src_i + 1] == 'U' && src[src_i + 2] == 'S' &&
                src[src_i + 3] == 'E' && src[src_i + 4] == 'R' && src[src_i + 5] == '$') {
                if (user != 0) {
                    for (k = 0; ; k++) {
                        D_006A3210[dst_i++] = user[k];
                        if (user[k] == '\0') {
                            break;
                        }
                    }
                    src_i += 5;
                    dst_i -= 2;
                }
            } else {
                for (j = 0; j < 16; j++) {
                    if (D_006A3190[j] != 0) {
                        char *pat = (char *)D_006A3190[j];
                        for (k = 0; src[src_i + k] != '\0' && pat[k] != '\0' && src[src_i + k] == pat[k]; k++) {
                        }
                        if (pat[k] == '\0') {
                            pat = (char *)D_006A31D0[j];
                            for (m = 0; ; m++) {
                                D_006A3210[dst_i++] = pat[m];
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
        src = D_006A3210;
    }
    return (int)src;
}

int CDfileName_PC(int a)
{
    SysVt *vt = GetCD();

    return func_00254BB0(vt->groupBase + a);
}

int func_00254EB8(int i, int a)
{
    return func_00254BB0(D_0078E4C4[i] + a);
}

/* libmscd / sce file I/O */
int func_00162ED8(int i);
int func_00165D90(int type, int id);
extern int func_002FC4E0(const char *, int, ...);
extern int func_002FCB20(int, void *, int);
void *func_0011D420(s32 size, s32 align, u8 *name, s32 line);
extern s32 D_0078E4BC;

s32 CDfileSize_PC(s32 id) {
    SysVt *cd = GetCD();
    s32 size = func_00165D90(D_0078E4BC, id);
    s32 idx;
    s32 name;
    s32 fd;

    if (size != 0) {
        return size;
    }
    if (D_005661F4 != 0) {
        size = func_00162ED8(id);
    } else {
        idx = cd->groupBase + id;
        if (func_00254B90() != 0) {
            name = func_00254BB0(idx);
            if (name != 0) {
                fd = func_002FC4E0((const char *)name, 1);
                if (fd < 0) {
                    return 0;
                }
                size = func_002FC8E8(fd, 0, 2);
                size = ((size + 0xF) / 16) * 0x10;
                func_002FC768(fd);
            }
        }
    }
    return size;
}

int func_00254FD0(int a)
{
    return func_00163158(D_0078E4B8 + a);
}

void func_00254FF8(int fd, const char *name)
{
    if (fd < 0) {
        func_001577A8(D_00573860, D_00573850, 0x14D);
    }
}

/* load a whole host file into a new buffer; returns the buffer as an int handle (DEBT(TYPE), see funcs.h) */
s32 func_00255020(const char *name, s32 *size_out) {
    s32 fd = func_002FC4E0(name, 1);
    s32 size;
    s32 buf;

    func_00254FF8(fd, name);
    size = func_002FC8E8(fd, 0, 2);
    func_002FC8E8(fd, 0, 0);
    buf = (s32)user_malloc((size + 3) / 4 * 4, 0xA, D_00573850, 0x165);
    func_002F8660(0);
    func_002FCB20(fd, (void *)buf, size);
    func_002FC768(fd);
    func_002F8660(0);
    if (size_out != 0) {
        *size_out = size;
    }
    return buf;
}

void *func_00255100(const char *name, s32 *size_out) {
    s32 fd = func_002FC4E0(name, 1);
    s32 size;
    void *buf;

    func_00254FF8(fd, name);
    size = func_002FC8E8(fd, 0, 2);
    func_002FC8E8(fd, 0, 0);
    if (FFXIsPC() == 1 && ffx_debugmode == 0) {
        buf = user_malloc((size + 3) / 4 * 4, 0xA, D_00573850, 0x188);
    } else {
        buf = func_0011D420((size + 3) / 4 * 4, 0xA, (u8 *)D_00573850, 0x18A);
    }
    func_002F8660(0);
    func_002FCB20(fd, buf, size);
    func_002FC768(fd);
    func_002F8660(0);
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

extern char D_0078F330[][0x80];
extern char D_006A3410[];
extern char D_00573868[];
extern volatile u8 D_0030DE34; /* volatile: CD/decode busy-wait completion flag */

extern s32 func_00162D68(void);
extern void func_00162E00(int);
extern PcFileEntry *func_00165D20(int, int);
extern int Sa_CdRead_task(int, int, void *, void *, int);

void func_00255238(void)
{
    u8 read_mode[0x10];
    int status;
    u8 *scratch_payload;
    SysVt *cd;
    u8 *scratch;
    int i;
    CdCompletion callback;

    cd = GetCD();
    scratch = (u8 *)func_00162D68();
    scratch_payload = scratch + 5;
    for (i = 0; i < 64; i++) {
        CdReadRequest *req = &D_0078E530[i];
        if (req->active == 0) {
            continue;
        }
        if (req->cancel != 0) {
            func_00162E00(i);
            continue;
        }
        {
            int one = 1;
            cd->request_index = i;
            cd->reading = one;
        }
        {
            PcFileEntry *entry = func_00165D20(req->file_type, req->file_id);
            if (entry != 0) {
                int fd;
                func_002F0008(D_006A3410, D_00573868, entry->name);
                fd = func_002FC4E0(D_006A3410, 0x8001);
                if (fd < 0) {
                    BREAK();
                }
                while (1) {
                    func_002FD050(fd, 1, &status);
                    if (status == 0)
                        break;
                    func_0017135C(1);
                }
                func_002FC8E8(fd, entry->offset, 0);
                while (1) {
                    func_002FD050(fd, 1, &status);
                    if (status == 0)
                        break;
                    func_0017135C(1);
                }
                func_002F8660(0);
                func_002FCB20(fd, req->buffer.dst, entry->size);
                while (1) {
                    func_002FD050(fd, 1, &status);
                    if (status == 0)
                        break;
                    func_0017135C(1);
                }
                func_002FC768(fd);
                func_002F8660(0);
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
                        func_002F8660(0);
                        func_002EEF1C(req->buffer.dst, req->buffer.dst + 5, remainder);
                        Sa_CdRead_task(req->lsn + sectors, 0x800, scratch, read_mode,
                                       req->file_type);
                        func_002F8660(0);
                        func_002EEF1C(req->buffer.dst + remainder, scratch, total - 5);
                        goto check_callback; /* DEBT(GOTO): preserve ee-gcc CFG */
                    } else {
                        Sa_CdRead_task(req->lsn, 0x800, scratch, read_mode, req->file_type);
                        func_002F8660(0);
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
                            func_002F8660(0);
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
                    func_002F8660(0);
                    func_002EEF1C(req->buffer.dst + total - remainder, scratch, remainder);
                after_copy:
                    if (req->compressed == 0) {
                        goto sync_callback; /* DEBT(GOTO): preserve ee-gcc CFG */
                    }
                    if (*((s8 *)TkGetFFXCofingAdrs() + 0x10) != 0) {
                        while (D_0030DE34 != 0) {
                            func_0017135C(1);
                        }
                        {
                            D_0030DE34 = 1;
                            D_0057CB80.request = req;
                            ((int (*)(void))TkSignalSemaBGThread)();
                            if (D_0030DE34) {
                                do {
                                    func_0017135C(1);
                                } while (D_0030DE34);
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
                    char *path = D_0078F330[i];
                    int fd = func_002FC4E0(path, 1);
                    cd->fd5C = fd;
                    func_00254FF8(fd, path);
                    func_002FC8E8(cd->fd5C, req->lsn << 11, 0);
                    func_002F8660(0);
                    func_002FCB20(cd->fd5C, req->buffer.dst, req->size);
                    func_002FC768(cd->fd5C);
                    func_002F8660(0);
                    goto check_callback; /* DEBT(GOTO): preserve ee-gcc CFG */
                } else {
                    char *path = D_0078F330[i];
                    int fd = func_002FC4E0(path, 0x8001);
                    cd->fd5C = fd;
                    func_00254FF8(fd, path);
                    func_002F8660(0);
                    func_002FCB20(cd->fd5C, req->buffer.dst, req->size);
                    while (1) {
                        func_002FD050(cd->fd5C, 1, &status);
                        if (status == 0)
                            break;
                        func_0017135C(1);
                    }
                    func_002FC768(cd->fd5C);
                    func_002F8660(0);
                }
            }
        }
    sync_callback:
        /* DEBT(ORDER): reload the callback on paths that can complete through the background reader. */
        __asm__("");
    check_callback:
        callback = req->completion.callback;
        if (callback != 0) {
            func_00163958(req);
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
        func_0011D590(D_0078E498.fileNames, 10);
    }
    D_0078E498.fileNames = func_00255100((const char *)name, 0);
}

void pc_fat_index_filename_set(void)
{
    u8 language[3]; /* two-letter code and the terminating NUL */
    CALL_MsSetCountryName_INT(language);
    /* DEBT(ORDER): independent configuration writes retain original scheduling. */
    if (D_005661F4 == 0)
    {
        D_00327080[BATTLE_LANG_OFFSET] = language[0];
        D_00327080[BATTLE_LANG_OFFSET + 1] = language[1];
        D_003270B0[BATTLE_LANG_OFFSET] = language[0];
        D_003270B0[BATTLE_LANG_OFFSET + 1] = language[1];
        D_003270E0[BATTLE_LANG_OFFSET] = language[0];
        D_003270E0[BATTLE_LANG_OFFSET + 1] = language[1];
        D_0078E498.fat = (u32 *)func_00255020(D_00327080, 0);
        D_0078E498.groupOffsets = (s16 *)func_00255020(D_003270B0, 0);
        D_0078E498.fileNames = func_00255100(D_003270E0, 0);
        return;
    }
    D_00327110[CDIDX_LANG_OFFSET] = language[0];
    D_00327110[CDIDX_LANG_OFFSET + 1] = language[1];
    D_00327138[CDIDX_LANG_OFFSET] = language[0];
    D_00327138[CDIDX_LANG_OFFSET + 1] = language[1];
    D_0078E498.fat = (u32 *)func_00255020(D_00327110, 0);
    D_0078E498.groupOffsets = (s16 *)func_00255020(D_00327138, 0);
    D_0078E498.fileNames = 0;
}

u8 *func_002558E0(void)
{
    u8 buf[2];

    MsSetCountryName(buf);
    {
        u8 first = buf[0];
        D_00327160[CDIDX_LANG_OFFSET] = first;
    }
    D_00327160[CDIDX_LANG_OFFSET + 1] = buf[1];
    return (u8 *)func_00255020(D_00327160, 0);
}

s32 func_00255920(void)
{
    u8 buf[2];

    MsSetCountryName(buf);
    {
        u8 first = buf[0];
        D_00327190[CDIDX_LANG_OFFSET] = first;
    }
    D_00327190[CDIDX_LANG_OFFSET + 1] = buf[1];
    return func_00255020(D_00327190, 0);
}

int func_00255960(int sector, u8 *dst, int size, CdCompletion callback, const CdReadArgs *args)
{
    return func_00164648(sector, dst, size, callback, args);
}

int func_00255980(int group, int index)
{
    return -1;
}

int func_00255988(int sector)
{
    return -1;
}

void PcReadFunc_set(void)
{
    T6_VT->f14 = CDfileSize_PC;
    T6_VT->fileName.pc = CDfileName_PC;
    T6_VT->loadFile.pc = func_00255020;
    T6_VT->f68 = func_00255238;
    T6_VT->setFileTable.pc = PcFileTblSet;
    T6_VT->readSectors = func_00255960;
    T6_VT->f88 = func_00255980;
    T6_VT->f8C = func_00255988;
    T6_VT->f04 = func_00254FD0;
}
