/* tu_109 0x165eb8-0x1691c8: medium; hddcopy (config/tu_map.tsv) */
#define func_00168B88 _hdr_func_00168B88
#define D_005661F4 _hdr_D_005661F4
#define D_0030E0BC _hdr_D_0030E0BC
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
#undef D_0030E0BC
#undef D_005661F4
#undef func_00168B88

extern s8 D_0030DE34; /* DEBT(TYPE): HDD polling uses a signed, nonvolatile view of the decode flag. */
int func_00168B88(void);

extern s8 D_005661F4;
extern s8 D_0030DDFE;
extern u8 *D_0030DE84;
extern int D_0030DE8C;
extern u8 *D_0030E0BC;
extern u8 *D_0030E0D0;
extern s8 D_005979D8;
extern int D_005979DC;
extern int D_005979E0;
extern int D_005979E4;
typedef struct HddVerifyEnt {
    s8 complete, failed, readError, mismatch, sizeMismatch;
    u8 pad[3];
    s32 readErrorLba, mismatchLba;
} HddVerifyEnt;

extern HddVerifyEnt *D_005979E8;
extern s8 *D_005979EC;
extern int D_005979F0;
extern s32 D_0078E4B0;
extern char D_0056BFD0[];
extern char D_0056BFE0[];
extern char D_0056BFF8[];
extern s32 *D_0057CB84 __asm__("D_0057CB80+4");
extern s32 D_0057CB88 __asm__("D_0057CB80+8");
extern s32 D_0057CB8C __asm__("D_0057CB80+12");
extern int D_0057CB94;
s32 func_002FD3A0(s32 fd, s32 arg1, void *arg2, u32 arg3, s32 arg4, u32 arg5);
int hdd_ins_check(HddInstallEntry *out);
void func_00168608(int a, int b);
void func_00168760(int a, int b);
void func_0016C920(u32 *pkt, int x, int y, int w, int h);
void func_00170A90(void);
void func_00170B10(void);
int func_002DA928(void *buf, short tbp, s16 bw, s16 psm, s16 x, s16 y, s16 w, s16 h);
int func_002DAC50(void *buf, void *src);

void TkyiAssert(const char *msg)
{
    if (D_0030DE58 == 0) {
        func_00125558(msg);
    }
}

int get_hdd_err(void) {
    return D_0030DE50;
}

void func_00165EE8(s8 v) {
    D_0030DE50 = v;
}

void func_00165EF8(void) {
    int i;

    for (i = 0; i < 51; i++) {
        D_00597490[i].q00 = 0;
        D_00597490[i].q08 = 0;
        D_00597490[i].b10 = 1;
    }
}

void func_00165F30(int i, int v) {
    Rec597490 *r = &D_00597490[i];

    r->b10 = v;
}

int hdd_rmode_get(int i) {
    Rec597490 *r = &D_00597490[i];

    return r->b10;
}

s64 func_00165F70(s32 arg0) {
    s64 m1 = -1;
    s64 v = D_00597490[arg0].q08;
    s64 v2 = v + 0x7FF;
    if (m1 < v) {
        v2 = v;
    }
    return (v2 << 21) >> 32;
}

int func_00165FA8(void)
{
    int i;
    u8 *cfg = TkGetFFXCofingAdrs() + 0x11;
    Rec597490 *r = D_00597490;

    for (i = 0; i < 50; i++, r++) {
        int bit = cfg[i / 8] & (1 << (i & 7));
        func_00165F30(i, bit == 0);
        r->q08 = (s64)D_0057CB84[i] << 11;
        D_0078E498.f10(i);
        r->q00 = (u32)D_0078E498.f04(0);
    }
    D_0030DE54 = 50;
    return 0;
}

void func_001660B0(void) {
    func_00168B88();
}

void func_001660B8(void) {
}

void func_001660C0(void)
{
    int i;
    int k;

    D_0030DE68[0] = -0x62;
    D_0030DE68[1] = -0x63;
    D_0030DE68[2] = -0x57;
    D_0030DE68[3] = -0x69;
    D_0030DE68[4] = -0x66;
    D_0030DE68[5] = -0x60;
    D_0030DE68[6] = -0x66;
    D_0030DE68[7] = -0x58;
    D_0030DE78[0] = -0x5F;
    D_0030DE78[1] = -0x6B;
    D_0030DE78[2] = -0x59;
    D_0030DE78[3] = -0x61;
    D_0030DE78[4] = -0x5E;
    D_0030DE78[5] = -0x63;
    D_0030DE78[6] = -0x59;
    D_0030DE78[7] = 0x6B;
    for (i = 0; i < 8; i++) {
        k = i + 0x33;
        D_0030DE68[i] -= k;
        D_0030DE78[i] -= k;
    }
}

void func_001661A8(void)
{
    D_0030DE68[0] = 'f';
    D_0030DE68[1] = 'f';
    D_0030DE68[2] = 'x';
    D_0030DE68[3] = 'p';
    D_0030DE68[4] = 'a';
    D_0030DE68[5] = 's';
    D_0030DE68[6] = 's';
    D_0030DE68[7] = 'f';
    D_0030DE78[0] = 'f';
    D_0030DE78[1] = 'f';
    D_0030DE78[2] = 'x';
    D_0030DE78[3] = 'p';
    D_0030DE78[4] = 'a';
    D_0030DE78[5] = 's';
    D_0030DE78[6] = 's';
    D_0030DE78[7] = 'r';
}

char *get_hdd_name(int a) {
    func_002F0008(D_00597958, D_0056BD60, a);
    return D_00597958;
}

int func_00166258(int i, int unused)
{
    return func_00163188(i) - (int)D_00597490[i].q00;
}

void func_00166298(int v)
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

void func_00166358(u16 *p) {
    func_00166298(*p);
}

void func_00166360(int a) {
    u16 buf[0x20];

    if (func_002FE048((u8 *)a, buf) >= 0) {
        func_00166358(buf);
    }
}

int func_00166390(void) {
    return D_0030DE81;
}

int func_001663A0(void)
{
    char path[0x80];

    if (D_0030DE81 == 0) {
        func_001660C0();
        func_002F0008(path, D_0056BD70, func_001672C0(), D_0030DE68);
        func_001661A8();
        TkyiAssert(D_0056BD80);
        if (func_002FE7D0(D_0056BD90, path, 0, 0, 0) < 0) {
            TkyiAssert(D_0056BD98);
            return 1;
        }
        TkyiAssert(D_0056BDB0);
        D_0030DE81 = 1;
    }
    return 0;
}

int func_00166458(void)
{
    int r;

    if (D_0030DE81 != 0) {
        TkyiAssert(D_0056BDC8);
        r = func_002FEA40(D_0056BD90);
        if (r == 0) {
            TkyiAssert(D_0056BDD8);
            D_0030DE81 = 0;
            return 0;
        }
        TkyiAssert(D_0056BDF0);
        return r;
    }
    return 1;
}

int func_001664D8(u32 sector, u8 *buf, int size, int i)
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
    fd = func_002FC4E0(path, 0x8001);
    D_0078E498.fd5C = fd;
    if (fd < 0) {
        BREAK();
    }
    if (offset > 0x7FFFFFFF) {
        r = func_002FEA60(fd, offset, 0) << 32;
        __asm__("" :  : "r"(r));
        r >>= 32;
    } else {
        r = func_002FC8E8(fd, offset, 0);
    }
    if (r < 0) {
        BREAK();
    }
    while (func_002FD050(D_0078E498.fd5C, 1, &busy), busy != 0) {
        func_0017135C(1);
    }
    if (func_002FCB20(D_0078E498.fd5C, (char *)buf, size) < 0) {
        D_0030DE50 = 1;
    }
    while (func_002FD050(D_0078E498.fd5C, 1, &busy), busy != 0) {
        func_0017135C(1);
    }
    func_002FC768(D_0078E498.fd5C);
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
    D_005979D0 = (sector - D_00597490[i].q00) << 11;
    j = 0;
    D_00597988[0] = path[0];
    while (path[j] != 0) {
        j++;
        D_00597988[j] = path[j];
    }
    D_005979C8 = buf;
    D_005979CC = size;
    while (D_0030DE34 != 0) {
        func_0017135C(1);
    }
    D_0030DE34 = 3;
    TkSignalSemaBGThread();
    while (D_0030DE34 != 0) {
        func_0017135C(1);
    }
    return 0;
}

void func_001667B8(char *path, u8 *buf, int size, s64 offset)
{
    int i = 0;

    D_00597988[0] = path[0];
    while (path[i] != 0) {
        i++;
        D_00597988[i] = path[i];
    }
    D_005979C8 = buf;
    D_005979CC = size;
    D_005979D0 = offset;
    while (D_0030DE34 != 0) {
        func_0017135C(1);
    }
    D_0030DE34 = 3;
    TkSignalSemaBGThread();
    while (D_0030DE34 != 0) {
        func_0017135C(1);
    }
}

void hd_file_read_th_main(void)
{
    u8 *buf = D_005979C8;
    int size = D_005979CC;
    char *path = D_00597988;
    s64 offset = D_005979D0;
    int fd;
    s64 r;

    fd = func_002FC4E0(path, 1);
    D_0078E498.fd5C = fd;
    if (fd < 0) {
        D_0030DE50 = 1;
        return;
    }
    if (offset > 0x7FFFFFFF) {
        r = func_002FEA60(fd, offset, 0) << 32;
        __asm__("" :  : "r"(r));
        r >>= 32;
    } else {
        r = func_002FC8E8(fd, offset, 0);
    }
    if (r < 0 || func_002FCB20(D_0078E498.fd5C, (char *)buf, size) < 0) {
        D_0030DE50 = 1;
    }
    func_002FC768(D_0078E498.fd5C);
    D_0078E498.fd5C = -1;
}

int hd_file_read_no_wait(int unused, char *buf, int size, int i, int fd)
{
    if (D_00597490[i].q08 == 0) {
        return 0;
    }
    func_002FCB20(fd, buf, size);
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
    fd = func_002FC4E0(path, 0x8001);
    if (fd < 0) {
        BREAK();
        return -1;
    }
    if ((int)func_002FEA60(fd, offset, 0) < 0) {
        BREAK();
        return -1;
    }
    while (func_002FD050(fd, 1, &busy), busy != 0) {
        func_0017135C(1);
    }
    return fd;
}

typedef struct {
    char name[0x80];
    s32 is_dir;
} DirListEnt;

extern char D_0056BE08[];
extern char D_0056BE18[];
extern char D_0056BE20[];

typedef struct {
    s32 w00;
    s32 mode;
    u8 pad08[0x38];
    char name[0x110];
} HddDent;

int func_00166AB0(char *path, int *cnt, HddInstallEntry *out)
{
    HddDent dent;
    int fd;
    int n;
    int i;
    int ret = 0;
    DirListEnt *list;
    char *tmp;

    fd = func_002FDCC0(path);
    if (fd < 0) {
        return 1;
    }
    n = 0;
    while (func_002FDEF0(fd, &dent) > 0) {
        n++;
    }
    func_002FDD88(fd);
    if (n == 0) {
        return 0;
    }
    fd = func_002FDCC0(path);
    if (fd < 0) {
        return 1;
    }
    list = (DirListEnt *)user_malloc(n * sizeof(DirListEnt), 10, D_0056BE08, 0x480);
    n = 0;
    while (func_002FDEF0(fd, &dent) > 0) {
        list[n].is_dir = dent.mode & 0x20;
        for (i = 0; ; i++) {
            list[n].name[i] = dent.name[i];
            if (dent.name[i] == 0) {
                break;
            }
        }
        n++;
    }
    func_002FDD88(fd);
    tmp = (char *)user_malloc(0x100, 10, D_0056BE08, 0x48C);
    for (i = 0; i < n; i++) {
        if (list[i].is_dir != 0) {
            if (list[i].name[0] != '.') {
                func_002EF0D0(tmp, 0, 0x100);
                func_002F0008(tmp, D_0056BE18, path, list[i].name);
                ret = func_00166AB0(tmp, cnt, out);
                if (ret != 0) {
                    break;
                }
            }
        } else {
            HddInstallEntry *ent;
            int j;
            func_002EF0D0(tmp, 0, 0x100);
            func_002F0008(tmp, D_0056BE20, path, list[i].name);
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
    func_0011D590(tmp, 10);
    func_0011D590(list, 10);
    return ret;
}

extern char D_0056BE28[];
extern char D_0056BE40[];
extern char D_0056BE58[];
extern char D_0056BE68[];
extern char D_0056BE80[];
extern char D_0056BE90[];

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

    TkyiAssert(D_0056BE28);
    count = 0;
    TkyiAssert(D_0056BE40);
    func_00166AB0(D_0056BE58, &count, out);
    TkyiAssert(D_0056BE68);
    if (count == 0) {
        return 0;
    }
    tmp = (HddInstallEntry *)user_malloc(count * sizeof(HddInstallEntry), 10, D_0056BE08, 0x4BA);
    func_002EEF1C(tmp, out, count * sizeof(HddInstallEntry));
    for (i = 0; i < count; i++) {
        func_002F0008(buf, D_0056BE80, tmp[i].name);
        fd = func_002FC4E0(buf, 1);
        if (fd >= 0) {
            func_002FCB20(fd, &subcount, 4);
            for (j = 0; j < subcount; j++) {
                func_002FCB20(fd, &out[total], offsetof(HddInstallEntry, name));
                func_002EF0D0(out[total].name, 0, sizeof(out[total].name));
                k = 0;
                out[total].name[0] = tmp[i].name[0];
                while (tmp[i].name[k] != 0) {
                    k++;
                    out[total].name[k] = tmp[i].name[k];
                }
                total++;
            }
            func_002FC768(fd);
        }
    }
    func_0011D590(tmp, 10);
    TkyiAssert(D_0056BE90);
    return total;
}

int func_00166FC0(void)
{
    int r;

    TkyiAssert(D_0056BEA8);
    r = func_002FEC98(D_0056BEC0, 0x4807, 0, 0, 0, 0);
    TkyiAssert(D_0056BEC8);
    return r;
}

extern char D_0056BEE0[];
extern char D_0056BEF8[];
extern char D_0030DE60[];
int func_002FE638(const char *path, int arg);

int func_00167020(void)
{
    char path[0x80];
    int arg = 0x2000;
    int fd;
    int retry_busy;
    int retry_io;
    int i;
    int n;

    func_001660C0();
    func_00166458();
    func_002F0008(path, D_0056BD70, func_001672C0(), D_0030DE68);
    fd = func_002FC4E0(path, 2);
    if (fd >= 0) {
        func_002FD3A0(fd, 0x6802, 0, 0, 0, 0);
        func_002FC768(fd);
        func_002FD720(path);
    }
    retry_busy = 0;
    retry_io = 0;
retry: /* DEBT(GOTO): original retries partition open/create via backward goto (no loop hoisting) */
    func_002F0008(path, D_0056BEE0, func_001672C0(), D_0030DE68, D_0030DE78);
    fd = func_002FC4E0(path, 0x203);
    if (fd < 0) {
        switch (fd) {
        case -0x10:
            func_00166458();
            retry_busy++;
            if (retry_busy < 5) {
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            return 1;
        case -0x1B:
            func_00166458();
            return 2;
        case -0xD:
            return 1;
        default:
            func_001661A8();
            return 1;
        }
    }
    n = func_00167920(0) / 128;
    for (i = 0; i < n; i++) {
        if (func_002FD3A0(fd, 0x6801, D_0030DE60, func_002F0840(D_0030DE60) + 1, 0, 0) < 0) {
            func_002FD3A0(fd, 0x6802, 0, 0, 0, 0);
            retry_io++;
            func_002FC768(fd);
            func_002FD720(path);
            if (retry_io < 2) {
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            return 2;
        }
    }
    func_002FC768(fd);
    func_002F0008(path, D_0056BD70, func_001672C0(), D_0030DE68);
    if (func_002FD910(D_0056BEF8, path, (u8 *)&arg, 4) < 0) {
        func_001661A8();
        return 1;
    }
    func_002FE638(path, 0);
    func_001661A8();
    return 0;
}

char *func_001672C0(void)
{
    switch (FFXGetLang()) {
    case 1:
        return D_0056BF00;
    case 2:
        return D_0056BF18;
    case 3:
        return D_0056BF30;
    case 4:
        return D_0056BF48;
    case 5:
        return D_0056BF60;
    case 6:
        return D_0056BF78;
    case 0:
    default:
        return D_0056BF90;
    }
}

void func_00167358(void)
{
    SysVt *ops = &D_0078E498;

    while (1) {
        while (D_005979D8 == 0) {
            func_0017135C(1);
        }
        switch (D_005979D8) {
        case 1:
            ops->readSectors(D_005979DC, D_0030DE84, D_005979E0, 0, 0);
            while (D_0078E498.f8(1) != 0) {
                func_0017135C(1);
            }
            break;
        case 2:
            ops->readSectors(ops->groupSectorOf(1, 1), D_0030DE84, 0x800, 0, 0);
            while (D_0078E498.f8(1) != 0) {
                func_0017135C(1);
            }
            break;
        }
        D_005979D8 = 0;
        TkSignalSemaBGThread();
    }
}

extern u8 *D_0030DE88;
extern void *dvd_hdd_copy_system_cnf_buff;
extern Rec597490 _D_00597498[] __asm__("D_00597490+8");

int func_00167488(void)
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

    func_002F0008(path, D_0056BD70, func_001672C0(), D_0030DE68);
    n = D_0030DE54;
    for (i = 0; i < n; i++) {
        if (hdd_rmode_get(i) != 0) {
            D_00597978 += D_00597490[i].q08;
        }
    }
    if (0) {
    err_break:
        BREAK();
        return 0;
    }
    {
        void *b2 = D_0030DE88;
        buf2 = b2;
        buf1 = D_0030DE84;
    }

    i = 0;
    goto loop_test; /* DEBT(GOTO): preserve ee-gcc CFG */

    do {
        {
            s32 d2;
            if (func_002EEE88(D_0030DE84, dvd_hdd_copy_system_cnf_buff, 0x20) != 0) {
                i = 0;
                goto restart_file; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        {
            char *fn = get_hdd_name(i);
            fname = fn;
            fd = func_002FC4E0(fn, 0x603, 0x1FF);
        }
        if (fd < 0) {
            goto err_break; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        {
            Rec597490 *rp = (Rec597490 *)(off + (u32)rec_base);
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
                ret = func_002FC8E8(fd, neg_c2, 1);
                if (ret < 0) {
                    continue;
                }
                ret = func_002FCB20(fd, buf2, chunk2);
                if (ret != rem) {
                    break;
                }
                if (func_002EEE88(buf1, buf2, chunk2) == 0) {
                    break;
                }
                ret = func_002FC8E8(fd, neg_c2, 1);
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
            func_002FC768(fd);
            __asm__("");
            goto unlink_and_retry; /* DEBT(GOTO): preserve ee-gcc CFG */

        big_chunk:
            prog += 0x100000;
            if (D_00597980 < prog) {
                D_00597980 += max_chunk;
            }
            *(volatile s32 *)&D_005979DC = lba32;
            *(s32 *)&D_005979E0 = 0x100000;
            {
                register s32 one __asm__("$3");
                __asm__("" : "=r"(one) : "m"(*(volatile s32 *)&D_005979E0)); /* DEBT(FAKE): memory operand that orders the reload */
                one = 1;
                D_005979D8 = one;
            }
            func_002D1FF0();
        big_chunk_write:
            ret = func_002FCD90(fd, buf1, 0x100000);
            if (ret < 0) {
                continue;
            }
            ret = func_002FC8E8(fd, -0x100000, 1);
            if (ret < 0) {
                continue;
            }
            ret = func_002FCB20(fd, buf2, 0x100000);
            if (ret != max_chunk) {
                break;
            }
            if (func_002EEE88(buf1, buf2, 0x100000) != 0) {
                ret = func_002FC8E8(fd, -0x100000, 1);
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
                func_002FC768(fd);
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
            if (D_00597980 < prog + chunk) {
                D_00597980 += rem;
            }
            *(volatile s32 *)&D_005979DC = lba32;
            *(volatile s8 *)&D_005979D8 = 1;
            {
                register s32 d2 __asm__("$2");
                __asm__("" : "=r"(d2) : "m"(*(s8 *)&D_005979D8));
                D_005979E0 = chunk;
                __asm__("" : "+r"(fd) : "r"(d2));
            }
            func_002D1FF0();
        small_chunk_write:
            ret = func_002FCD90(fd, buf1, chunk);
        } while (ret >= 0);

        func_002FC768(fd);
        func_002FE638(path, 0);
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
        if (func_002FD720(fname) != 0) {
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
        D_005979D8 = 2;
        func_002D1FF0();
    } while (dvd_hdd_copy_system_cnf_buff != 0);
    BREAK();
    return 0;
}


int func_00167920(void)
{
    u32 total = 0;
    int n = D_0030DE54;
    int i;

    for (i = 0; i < n; i++) {
        if (hdd_rmode_get(i)) {
            total += (u32)D_00597490[i].q08;
        }
    }
    return ((total >> 20) + 0xFF & 0x1F80) + 0x80;
}

int func_001679A8(void)
{
    u32 total = 0;
    int n = D_0030DE54;
    int i;

    for (i = 0; i < n; i++) {
        if (hdd_rmode_get(i)) {
            total += (u32)D_00597490[i].q08;
        }
    }
    return ((total >> 20) + 0xFF & 0x1F80) + 0x100;
}

int func_00167A30(char *path, int mode)
{
    DirEnt ent;
    int n = 0;
    int fd;

    fd = func_002FDCC0(path);
    if (fd < 0) {
        return 0;
    }
    while (func_002FDEF0(fd, &ent) > 0) {
        if (ent.w0 == 0 && ent.size == mode) {
            n++;
        }
    }
    func_002FDD88(fd);
    return n;
}

int func_00167AB8(char *path)
{
    DirEnt ent;
    int total = 0;
    int fd;

    fd = func_002FDCC0(path);
    if (fd < 0) {
        return 0;
    }
    while (func_002FDEF0(fd, &ent) > 0) {
        total += ent.size;
    }
    func_002FDD88(fd);
    return total;
}

int func_00167B20(char *dev, u32 need)
{
    u32 st[4];

    if (func_002FEC98(dev, 0x480A, 0, 0, st, 4) != 0) {
        return 0;
    }
    return (st[0] >> 18) >= need;
}

void hdd_ins_size_check(void)
{
    char path[0x40];
    int fd;
    int old_mounted = D_0030DE81;
    int cur_size = 0;
    u32 need;

    D_0030DE8C = 0;
    if (old_mounted != 0) {
        func_00166458();
    }
    func_001660C0();
    func_002F0008(path, D_0056BFD0, func_001672C0(), D_0030DE78);
    fd = func_002FC4E0(path, 1);
    if (fd >= 0) {
        cur_size = func_002FD3A0(fd, 0x6803, 0, 0, 0, 0);
        if (cur_size < 0) {
            cur_size = 0;
        }
        func_002FDD88(fd);
        cur_size++;
    }
    func_001661A8();
    need = ((u32)((int (*)())func_001679A8)(0) >> 7) - cur_size;
    if (!func_00167B20(D_0056BEC0, need)) {
        D_0030DE8C = -1;
    }
    if (old_mounted != 0) {
        func_001663A0();
    }
}

void hdd_install_init(int unused)
{
    int r;

    D_005979E4 = D_005661F4;
    D_0030DE51 = 0;
    D_00597978 = 0;
    D_00597980 = 0;
    D_005661F4 = 0;
    D_0030DE90 = 0;
    r = func_00166FC0();
    switch (((r < 0) ? -r : r) & 0xF) {
    case 0:
        if (D_0030DE8C < 0) {
            D_0030DE90 = 5;
        }
        break;
    case 1:
        D_0030DE90 = 1;
        break;
    case 2:
        D_0030DE90 = 2;
        break;
    case 3:
        D_0030DE90 = 3;
        break;
    }
    D_005661F4 = D_005979E4;
}

int func_00167D50(void) {
    return D_0030DE90;
}

void hdd_install_end(void) {
    func_00162CD8(0);
    func_0016BC80(0);
    func_00162DE0();
}

int func_00167D88(void) {
    return D_0030DE90;
}

int func_00167D98(void)
{
    int pct;

    if (D_00597978 == 0) {
        return 0;
    }
    pct = func_002E9C38(D_00597980 * 100, D_00597978);
    if (pct >= 100) {
        pct = 100;
    }
    return pct;
}

void hdd_format_sub(void) {
    if (func_002FD910(D_0056BEC0, 0, 0, 0) < 0) {
        BREAK();
    }
}

int func_00167E30(void)
{
    int err = 0;
    int i;
    int fd;
    s64 size;
    s64 end;

    TkyiAssert(D_0056BFE0);
    for (i = 0; i < D_0030DE54; i++) {
        size = D_00597490[i].q08;
        if (size != 0 && hdd_rmode_get(i) != 0) {
            fd = func_002FC4E0(get_hdd_name(i), 1);
            if (fd < 0) {
                err++;
            } else {
                end = func_002FEA60(fd, 0, 2);
                func_002FC768(fd);
                if (size != end) {
                    err++;
                }
            }
        }
    }
    TkyiAssert(D_0056BFF8);
    return err;
}

int get_hdd_inst_info(void) {
    if (D_0030DE50 != 0) {
        return 2;
    }
    return D_0030DE94;
}

int hdd_install_check(HddInstallEntry *a)
{
    int ret = 0;
    int r;

    D_0030DE8C = 0;
    D_0030DE94 = 0;
    r = func_00166FC0();
    r = (r < 0) ? -r : r;
    r &= 0xF;
    switch (r) {
    case 0:
        if (func_001663A0() != 0) {
            D_005661F4 = 0;
        } else if (func_00167E30() != 0) {
            D_0030DE94 = 2;
            D_005661F4 = 0;
            func_00166458();
        } else {
            ret = hdd_ins_check(a);
            D_0030DE94 = 1;
            if (D_0030DDFE != 0 && D_0078E4B0 == 1) {
                D_005661F4 = 1;
                TkRefreshHDDMode();
            }
        }
        if (D_0030DE54 == 0) {
            ret = 0;
            func_00166458();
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

extern char D_0056C010[];
extern char D_0030DEB8[];
extern HddPatch31 D_0030DE98;
extern void *D_0030E0D8;
int func_002FCD90(int, void *, int);
int func_002FC8E8(int, int, int);

int func_00168090(int fd)
{
    HddMetaHdr hdr;
    u8 *buf = D_0030DE84;
    register int len __asm__("$17");
    int off2;
    int ret;
    int i;

    func_002F0C10(hdr.magic, D_0056C010, 9);
    func_002EF0D0(hdr.magic + 9, 0, 3);
    hdr.ent[0].off = 0x200;
    len = D_0030E05C;
    hdr.ent[0].sz = len;
    hdr.unk0C = 0;
    hdr.ent[1].off = ((len + 0x1FF) / 0x200) * 0x200 + 0x200;
    len = func_002F0840(D_0030DEB8);
    hdr.ent[1].sz = len;
    off2 = hdr.ent[1].off + ((len + 0x1FF) / 0x200) * 0x200;
    len = D_0057CB90;
    hdr.ent[2].off = off2;
    hdr.ent[2].sz = len;
    hdr.off28 = off2;
    hdr.sz2C = len;
    func_002EF0D0(hdr.pad30, 0, 0x1D0);
    ret = func_002FCD90(fd, &hdr, 0x200);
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
                void *r = (void *)func_002EEF1C(buf, D_0030DEB8, sz);
                *(HddPatch31 *)(buf + 0xE) = D_0030DE98;
                __asm__("" : : "r"(r));
                goto sw_done; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        case2:
            func_002EEF1C(buf, D_0030E0D8, sz);
        sw_done:;
        }
        ret = func_002FC8E8(fd, off, 0);
        if (ret < 0) {
            return ret;
        }
        ret = func_002FCD90(fd, buf, len);
        if (ret <= -1) {
            return ret;
        }
    }
    return 0;
}


void func_00168328(void)
{
    char path[0x40];
    int ret;

    D_0030DE51 = 1;
    D_0030DE58 = 1;
    ret = func_00167020();
    if (ret == 0) {
        int saved = D_0078E498.mode;

        D_0078E498.setMode(1);
        func_001663A0();
        ret = func_00167488();
        if (ret == 0) {
            int fd;

            func_00166458();
            func_001660C0();
            func_002F0008(path, D_0056BEE0, func_001672C0(), D_0030DE68, D_0030DE78);
            func_001661A8();
            fd = func_002FC4E0(path, 3);
            if (fd >= 0) {
                func_00168090(fd);
                func_002FC768(fd);
            }
            func_001663A0();
        }
        D_0078E498.setMode(saved);
    }
    if (D_0030DE84 != 0) {
        func_0011D590(D_0030DE84, 10);
        D_0030DE84 = 0;
    }
    if (D_0030DE88 != 0) {
        func_0011D590(D_0030DE88, 10);
        D_0030DE88 = 0;
    }
    switch (ret) {
    case 0:
        D_0030DE94 = 1;
        D_0030DE51 = 2;
        break;
    case 1:
        func_00166458();
        D_0030DE51 = -1;
        break;
    case 2:
        D_0030DE51 = -2;
        break;
    }
    func_00162CD8(0);
    D_0030DE58 = 0;
}

extern void func_00167358(void);
extern void func_00168328(void);

void hdd_inst_start_sub(void)
{
    if (D_0030DE51 != 0) {
        return;
    }
    D_0030DE50 = 0;
    D_00597980 = 0;
    D_00597978 = 0;
    D_005979D8 = 0;
    func_0011C348(0x40);
    D_0030DE84 = user_malloc(0x100800, 10, D_0056BE08, 0x9B2);
    func_0011C348(0x40);
    D_0030DE88 = user_malloc(0x100800, 10, D_0056BE08, 0x9B4);
    func_0016BC80(func_00167358);
    TkRegistBGThreadFunc(func_00168328);
    TkSignalSemaBGThread();
}

int func_001685C8(void) {
    int v = D_0030DE51;

    if (v == 2) {
        return 1;
    }
    if (v == -1) {
        return 2;
    }
    return v == -2 ? 3 : 0;
}

void func_00168608(int idx, int tbp)
{
    u8 buf[0x60];
    u8 *pal;
    u8 *src;
    int y;
    int x;

    pal = D_0030E0D0 + (idx << 10);
    src = D_0030E0D0 + (idx * 0x24C1 + 0x10400);
    func_002EF0D0(D_0030E0BC, 0, 0x4000);
    for (y = 0; y < 0x61; y++) {
        for (x = 0; x < 0x61; x++) {
            D_0030E0BC[(y << 7) + x] = *src++;
        }
    }
    func_002DA928(buf, tbp, 1, 0, 0, 0, 0x10, 0x10);
    func_002F8660(0);
    func_002DAC50(buf, pal);
    func_002DA610(0, 0);
    func_002DA928(buf, tbp + 4, 2, 0x13, 0, 0, 0x80, 0x80);
    func_002F8660(0);
    func_002DAC50(buf, D_0030E0BC);
    func_002DA610(0, 0);
}

extern s16 D_0030E038[];
extern s16 D_0030E048[];
extern u8 *D_0030E0D4;

void func_00168760(int idx, int tbp)
{
    u8 buf[0x60];
    int sum = 0;
    int i;
    u8 *pal;
    u8 *src;
    int y;
    int x;

    for (i = 0; i < idx; i++) {
        int a = D_0030E038[i];
        sum += a * D_0030E048[i];
    }
    pal = D_0030E0D4 + ((idx * 4) << 8);
    src = D_0030E0D4 + (sum + 0x1400);
    func_002EF0D0(D_0030E0BC, 0, 0x40000);
    i = 0;
    for (y = 0; y < D_0030E048[idx]; y++) {
        for (x = 0; x < D_0030E038[idx]; x++) {
            D_0030E0BC[(y << 9) + x] = *src++;
        }
    }
    func_002DA928(buf, tbp, 1, 0, 0, 0, 0x10, 0x10);
    func_002F8660(0);
    func_002DAC50(buf, pal);
    func_002DA610(0, 0);
    func_002DA928(buf, tbp + 4, 8, 0x13, 0, 0, 0x200, 0x200);
    func_002F8660(0);
    func_002DAC50(buf, D_0030E0BC);
    func_002DA610(i, 0);
}

void func_00168968(void)
{
    int pct;

    if (D_00597978 == 0) {
        pct = 0;
    } else {
        pct = func_002E9C38(D_00597980 << 6, D_00597978);
    }
    if (pct != D_0057CB94) {
        D_0057CB94 = pct;
        func_00168608(pct, D_0030E094);
    }
    func_00170A90();
}

void func_001689C8(void)
{
    int pct;

    if (D_00597978 == 0) {
        pct = 0;
    } else {
        pct = func_002E9C38(D_00597980 << 6, D_00597978);
    }
    if (D_0057CB88 == pct) {
        D_0057CB88 += 14;
        func_00168760(D_0057CB8C, D_0030E094 + 0x44);
        D_0057CB8C++;
        if (D_0057CB8C >= 5) {
            D_0057CB88 = 9999;
        }
    }
    func_00170B10();
}

/* DEBT(FAKE): reproduce the discarded status reads and four explicit nops per display row. */
void func_00168A60(void)
{
    int cnt = D_0030DE54;

    for (;;) {
        u32 *pkt;
        DmaChannel *ch;
        int i;

        if (D_005979E8 == 0) {
            return;
        }
        pkt = Sg_PacketGetPtr();
        ch = func_002DB6D8(2);
        func_0016C920(pkt, 0, 0, 0x200, 0x1A0);
        func_002F8660(0);
        func_002DBA28(ch, pkt);
        func_002DA610(0, 0);
        i = 0;
        if (cnt > 0) {
            do {
                register s8 *p __asm__("$2"); /* DEBT(REG): load the completion byte through v0 */
                register int dummy __asm__("$4"); /* DEBT(REG): retain the signed status load in a0 */
                register u32 off __asm__("$3"); /* DEBT(REG): compute the verification record offset in v1 */
                __asm__(""); /* DEBT(ORDER): reload the shared verification table for each file */
                p = &D_005979E8->complete;
                off = i * (int)sizeof(HddVerifyEnt);
                p = (s8 *)(off + (u32)p);
                dummy = *p;
                __asm__("" : : "r"(dummy)); /* DEBT(ORDER): retain the status read even though its result is discarded */
            } while (++i < cnt);
            __asm__(""); /* DEBT(ORDER): keep the message check after the status loop */
        }
        if (*D_005979EC != 0) {
            int n = D_005979F0;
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
        func_0017135C(1);
    }
}

int func_00168B88(void)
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

    func_001663A0();
    n = D_0030DE54;
    D_005979E8 = user_malloc(n * sizeof(HddVerifyEnt), 10, D_0056BE08, 0xAA2);
    for (i = 0; i < n; i++) {
        D_005979E8[i].complete = 0;
        D_005979E8[i].failed = 0;
        D_005979E8[i].readError = 0;
        D_005979E8[i].mismatch = 0;
        D_005979E8[i].sizeMismatch = 0;
    }
    func_0011C348(0x40);
    buf_dvd = user_malloc(0x100800, 10, D_0056BE08, 0xAAD);
    func_0011C348(0x40);
    buf_hdd = user_malloc(0x100800, 10, D_0056BE08, 0xAAF);
    D_005979EC = user_malloc(0x1000, 10, D_0056BE08, 0xAB0);
    *D_005979EC = 0;
    D_005979F0 = 0;
    func_00171A88(func_00168A60, 0, 0);

    for (i = 0; i < n; i++) {
        s64 rem;
        s64 fsize;

        col = 0;
        *D_005979EC = 0;
        D_005979F0 = 0;
        pos = 0;
        rem = D_00597490[i].q08;
        if (rem == 0) {
            continue;
        }
        if (hdd_rmode_get(i) == 0) {
            continue;
        }
        lba = D_00597490[i].q00;
        fd = func_002FC4E0(get_hdd_name(i), 1);
        fsize = func_002FEA60(fd, 0, 2);
        func_002FC8E8(fd, 0, 0);
        if (rem != fsize) {
            D_005979E8[i].failed = 1;
            D_005979E8[i].sizeMismatch = 1;
        }
        while (1) {
            s32 r;
            register s32 lba_cur __asm__("$19"); /* DEBT(REG): keep the full chunk sector in s3 across the comparison */
            err = 0;
            if (rem <= 0x100000) {
                s32 chunk = (s32)rem;
                r = func_002FCB20(fd, buf_hdd, chunk);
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
                        func_0017135C(1);
                    }
                    func_002F8660(0);
                    if (func_002EEE88(buf_dvd, buf_hdd, chunk) != 0) {
                        D_005979E8[i].failed = 1;
                        D_005979E8[i].mismatch = 1;
                        D_005979E8[i].mismatchLba = lba_cur_s;
                        err = 1;
                        D_005979EC[pos] = 'c';
                        D_005979EC[pos + 1] = 0;
                        pos++;
                        col++;
                        if (col >= 41) {
                            col = 0;
                            D_005979EC[pos] = 0;
                            D_005979EC[pos + 1] = 0;
                            pos++;
                            D_005979F0++;
                        }
                    }
                    if (err == 0) {
                        D_005979EC[pos] = 'o';
                        D_005979EC[pos + 1] = 0;
                        pos++;
                        col++;
                        if (col >= 41) {
                            D_005979EC[pos] = 0;
                            D_005979EC[pos + 1] = 0;
                            D_005979F0++;
                        }
                    }
                }
                break;
            } else {
                r = func_002FCB20(fd, buf_hdd, 0x100000);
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
                    func_0017135C(1);
                }
                func_002F8660(0);
                if (func_002EEE88(buf_dvd, buf_hdd, 0x100000) != 0) {
                    D_005979E8[i].failed = 1;
                    D_005979E8[i].mismatch = 1;
                    D_005979E8[i].mismatchLba = lba_cur;
                    err = 1;
                    D_005979EC[pos] = 'c';
                    D_005979EC[pos + 1] = 0;
                    pos++;
                    col++;
                    if (col >= 41) {
                        col = 0;
                        D_005979EC[pos] = 0;
                        D_005979EC[pos + 1] = 0;
                        pos++;
                        D_005979F0++;
                    }
                }
                rem -= 0x100000;
                if (err == 0) {
                    D_005979EC[pos] = 'o';
                    D_005979EC[pos + 1] = 0;
                    pos++;
                    col++;
                    if (col >= 41) {
                        col = 0;
                        D_005979EC[pos] = 0;
                        D_005979EC[pos + 1] = 0;
                        pos++;
                        D_005979F0++;
                    }
                }
            }
        }
        if (0) {
        read_err:
            {
                s32 lba32 = (s32)lba;
                D_005979E8[i].failed = 1;
                D_005979E8[i].readError = 1;
                D_005979E8[i].readErrorLba = lba32;
            }
        }
        func_002FC768(fd);
        D_005979E8[i].complete = 1;
        func_0017135C(1);
    }

    *D_005979EC = 0;
    while ((TkGetControlerTrigHist(0, 0, 0) & 0x40) == 0) {
        func_0017135C(1);
    }
    func_0011D590(D_005979EC, 10);
    func_0011D590(buf_hdd, 10);
    func_0011D590(buf_dvd, 10);
    func_0011D590(D_005979E8, 10);
    D_005979E8 = 0;
    return 0;
}
