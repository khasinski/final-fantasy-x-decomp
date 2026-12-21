/* tu_354 0x2e06d0-0x2e2220: medium; libcdvd (config/tu_map.tsv) */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/sif_rpc.h"

void sceCdDelayThread(u16 ms)
{
    SemaParam sema;
    int id;

    sema.maxCount = 1;
    sema.initCount = 0;
    sema.option = 0;
    id = CreateSema(&sema);
    SetAlarm(ms, func_002E06A8, id);
    func_002F8420(id);
    func_002F83F0(id);
}

CdCallback func_002E0738(CdCallback cb)
{
    CdCallback old;

    if (sceCdSync(1) != 0) {
        return 0;
    }
    func_00300280();
    old = D_0078D600;
    D_0078D600 = cb;
    func_003002C8();
    return old;
}

void _sceCd_cd_callback(volatile void *arg) /* volatile: CDVD SIF RPC async callback arg */
{
    volatile int *p = arg; /* volatile: CDVD SIF RPC async callback arg */

    D_00566414 = *p;
    D_00566418 = D_00566414;
    if (D_00566414 == 0xB) {
        D_00566414 = 0;
        *(volatile int *)&D_005663F0 = 0; /* volatile: CDVD SIF RPC async semaphore/busy state */
        return;
    }
    func_002F8410(*(volatile int *)&D_005663E8); /* volatile: CDVD SIF RPC async semaphore/busy state */
    if (D_005663D4 != 0 && D_0078D600 != 0) {
        func_002F8410(*(volatile int *)&D_005663E0); /* volatile: CDVD SIF RPC async semaphore/busy state */
    } else {
        D_005663F0 = 0;
    }
    D_00566414 = 0;
}

void _Cdvd_cbLoop(void *arg)
{
    while (1) {
        func_002F8420(D_005663E0);
        if (D_00566414 == -1) {
            D_005663F0 = 0;
            D_00566414 = 0;
            D_005663D4 = 0;
            D_0078D60C = 0;
            ExitDeleteThread();
        }
        if (D_005663D0 > 0) {
            func_002FA4E0(D_00576BC8, D_0078D600, *(int *)&D_00566418);
        }
        if (D_0078D600 != 0) {
            if (D_00566418 != 0) {
                D_0078D600(*(int *)&D_00566418);
            }
        }
        __asm__(""); /* DEBT(ORDER): keep busy flag clear at loop back-edge rather than hoisted into if delay slot */
        D_005663F0 = 0;
    }
}

int sceCdInitEeCB(int prio, void *stack, int size)
{
    int ret = 1;

    if (D_005663D4 == 0) {
        D_0078D610 = func_002F82D0();
        func_002F82E0(D_0078D610, &D_0078D618);
        D_0078D648.stackSize = size;
        D_0078D648.gpReg = D_00584670;
        D_0078D648.entry = _Cdvd_cbLoop;
        D_0078D648.stack = stack;
        D_0078D648.initPriority = prio;
        D_005663D4 = func_002F81E0(&D_0078D648);
        func_002F8200(D_005663D4, 0);
    } else {
        func_002F8270(D_005663D4, prio);
        ret = 0;
    }
    return ret;
}

void _sceCd_cd_read_intr(volatile void *data) /* volatile: CDVD SIF RPC async callback arg */
{
    SifReadCompletion *u = UNCACHED(data);
    u8 *dst;
    int i;

    if (u->size1 > 0) {
        dst = u->dest1;
        for (i = 0; i < u->size1; i++) {
            dst[i] = u->buf1[i];
        }
    }
    if (u->size2 > 0) {
        dst = u->dest2;
        for (i = 0; i < u->size2; i++) {
            dst[i] = u->buf2[i];
        }
    }
    _sceCd_cd_callback(&D_00566414);
}

void cmd_sem_init(void)
{
    SemaParam sema;

    if (D_005663E8 == -1 || D_005663EC == -1) {
        sema.initCount = 1;
        sema.maxCount = 1;
        sema.option = 0;
        *(volatile int *)&D_005663E8 = CreateSema(&sema); /* volatile: CDVD SIF RPC async semaphore/busy state */
        D_005663EC = CreateSema(&sema);
        sema.initCount = 0;
        *(volatile int *)&D_005663E0 = CreateSema(&sema); /* volatile: CDVD SIF RPC async semaphore/busy state */
        *(volatile int *)&D_005663F0 = 0; /* volatile: CDVD SIF RPC async semaphore/busy state */
    }
}

void cdvd_exit(void) {
    if (D_005663D4 != 0) {
        D_00566414 = -1;
        func_002F8400(*(volatile int *)&D_005663E0); /* volatile: CDVD SIF RPC async semaphore/busy state */
    }
    func_002F83F0(D_005663E8);
    func_002F83F0(D_005663EC);
    func_002F83F0(D_005663E0);
    func_00300280();
    func_002FA8D0(0x80000012U);
    func_003002C8();
}

void *sceCdPOffCallback(void (*func)(int), int arg)
{
    void (*old)(int);

    if (D_005663FC < 0) {
        func_002E0C30();
    }
    func_00300280();
    old = D_0078D604;
    D_0078D608 = arg;
    D_0078D604 = func;
    func_003002C8();
    return old;
}

void _sceCd_Poff_Intr(void *packet, void *context)
{
    if (D_0078D604 != 0 && D_005663E4 == 0) {
        D_0078D604(D_0078D608);
    }
}

s32 func_002E0C30(void)
{
    D_005663E4 = 1;
    func_00300280();
    func_002FA8A0(0x80000012U, _sceCd_Poff_Intr, 0);
    CALL_func_003002C8_INT();
    D_005663E4 = 0;
    D_005663FC = 1;
    return 1;
}

typedef struct CdFileInfo {
    u32 lsn;
    u32 size;
    char name[16];
    u8 date[8];
    u32 flag;
} CdFileInfo;

typedef struct CdFileBuf {
    CdFileInfo info;
    char path[0x100];
    void *self;
} CdFileBuf;

extern int D_005663DC;
extern int D_005663F8;
extern int D_00566400;
extern int D_00566404;
extern int D_0056640C;
extern int D_00566410;
extern CdFileBuf D_0078D680;
extern int D_0078D7C0[];
extern SifClientData D_0078D800;
extern SifClientData D_0078D828;
extern SifClientData D_0078D850;
extern int D_0078D880[];
extern int D_0078D890[];
extern char D_00576BF0[];
extern char D_00576C10[];
extern char D_00576C28[];
extern char D_00576C38[];
extern char D_00576C48[];
extern char D_00576D00[];
extern char D_00576D20[];
extern char D_00576D30[];
extern char D_00576D40[];
extern char D_00576D60[];
void sceSifInitRpc(int mode);
int func_002F8430(int sid);

int sceCdSearchFile(CdFileInfo *fp, const u8 *name)
{
    int i;
    int j;
    int ret;

    cmd_sem_init();
    ret = func_002F8430(*(volatile int *)&D_005663E8); /* volatile: CDVD SIF RPC async semaphore/busy state */
    if (D_005663E8 != ret) {
        return 0;
    }
    D_005663DC = 1;
    func_002F82E0(D_0078D610, &D_0078D618);
    if (sceCdSync(1) != 0) {
        func_002F8400(D_005663E8);
        return 0;
    }
    sceSifInitRpc(0);
    if (D_00566400 < 0) {
        while (1) {
            if (sceSifBindRpc(&D_0078D800, 0x80000597, 0) < 0) {
                if (D_005663D0 > 0) {
                    func_002FA4E0(D_00576BF0);
                }
                i = 0x100000;
                while (i--) {
                }
                continue;
            }
            if (D_0078D800.serve != 0) {
                D_00566400 = 0;
                break;
            }
            i = 0x100000;
            while (i--) {
            }
        }
    }
    for (j = 0; j < 0x100; j++) {
        if ((D_0078D680.path[j] = name[j]) == '\0') {
            break;
        }
    }
    if (j == 0x100) {
        D_0078D680.path[0xFF] = '\0';
    }
    D_0078D680.self = &D_0078D680;
    if (D_005663D0 > 0) {
        func_002FA4E0(D_00576C10, D_0078D680.path);
    }
    func_002FABD8(&D_0078D680, sizeof(D_0078D680));
    if (func_002FB4C8(&D_0078D800, 0, 0, &D_0078D680, sizeof(D_0078D680), D_0078D7C0, 4, 0, 0) < 0) {
        func_002F8400(*(volatile int *)&D_005663E8); /* volatile: CDVD SIF RPC async semaphore/busy state */
        return 0;
    }
    __builtin_memcpy(fp, UNCACHED(&D_0078D680), sizeof(CdFileInfo));
    if (D_005663D0 > 0) {
        ((void (*)(const char *, ...))func_002FA4E0)(D_00576C28, fp->name);
    }
    if (D_005663D0 > 0) {
        ((void (*)(const char *, ...))func_002FA4E0)(D_00576C38, fp->size);
    }
    if (D_005663D0 > 0) {
        ((void (*)(const char *, ...))func_002FA4E0)(D_00576C48, fp->lsn);
    }
    ret = *(int *)UNCACHED(D_0078D7C0);
    func_002F8400(D_005663E8);
    return ret;
}

extern char D_00576C60[];
extern char D_00576C88[];
void sceSifInitRpc(int mode);
int func_002F8430(int sid);

int _sceCd_ncmd_prechk(int cmd)
{
    int i;
    int ret;

    cmd_sem_init();
    ret = func_002F8430(*(volatile int *)&D_005663E8); /* volatile: CDVD SIF RPC async semaphore/busy state */
    if (D_005663E8 != ret) {
        if (D_005663D0 > 0) {
            func_002FA4E0(D_00576C60, cmd, D_005663DC);
        }
        return 0;
    }
    D_005663DC = cmd;
    func_002F82E0(D_0078D610, &D_0078D618);
    if (sceCdSync(1) != 0) {
        func_002F8400(*(volatile int *)&D_005663E8); /* volatile: CDVD SIF RPC async semaphore/busy state */
        return 0;
    }
    sceSifInitRpc(0);
    if (D_005663F8 < 0) {
        while (1) {
            if (sceSifBindRpc(&D_00567590, 0x80000595, 0) < 0) {
                if (D_005663D0 > 0) {
                    func_002FA4E0(D_00576C88);
                }
                i = 0x100000;
                while (i--) {
                }
                continue;
            }
            if (D_00567590.serve != 0) {
                break;
            }
            i = 0x100000;
            while (i--) {
            }
        }
        D_005663F8 = 0;
    }
    return 1;
}

int sceCdNcmdDiskReady(void)
{
    int ret;

    if (_sceCd_ncmd_prechk(2) == 0) {
        return 0;
    }
    if (func_002FB4C8(&D_00567590, 0xE, 0, 0, 0, &D_00566440, 4, 0, 0) < 0) {
        func_002F8400(D_005663E8);
        return 0;
    }
    ret = *(int *)UNCACHED(&D_00566440);
    func_002F8400(D_005663E8);
    return ret;
}

int sceCdSync(int mode)
{
    if (mode == 0) {
        if (D_005663D0 > 0) {
            func_002FA4E0(D_00576CA0);
        }
        while (D_005663F0 != 0 || sceSifCheckStatRpc(&D_00567590) != 0) {
            sceCdDelayThread(0x3C);
        }
        return 0;
    }
    if (D_005663F0 != 0 || sceSifCheckStatRpc(&D_00567590) != 0) {
        return 1;
    }
    return 0;
}

int sceCdSyncS(int mode)
{
    if (mode == 0) {
        if (D_005663D0 > 0) {
            func_002FA4E0(D_00576CB0);
        }
        while (sceSifCheckStatRpc(&D_00567E08) != 0) {
            sceCdDelayThread(0x3C);
        }
        return 0;
    }
    return sceSifCheckStatRpc(&D_00567E08);
}

extern int D_005663D8;
extern int D_00566408;
extern char D_00576CC0[];
extern char D_00576CE8[];

int _sceCd_scmd_prechk(int cmd)
{
    int i;
    int ret;

    cmd_sem_init();
    ret = func_002F8430(*(volatile int *)&D_005663EC); /* volatile: CDVD SIF RPC async semaphore/busy state */
    if (D_005663EC != ret) {
        if (D_005663D0 > 0) {
            func_002FA4E0(D_00576CC0, cmd, D_005663D8);
        }
        return 0;
    }
    D_005663D8 = cmd;
    func_002F82E0(D_0078D610, &D_0078D618);
    if (sceCdSyncS(1) != 0) {
        func_002F8400(*(volatile int *)&D_005663EC); /* volatile: CDVD SIF RPC async semaphore/busy state */
        return 0;
    }
    sceSifInitRpc(0);
    if (D_00566408 < 0) {
        while (1) {
            if (sceSifBindRpc(&D_00567E08, 0x80000593, 0) < 0) {
                if (D_005663D0 > 0) {
                    func_002FA4E0(D_00576CE8);
                }
                i = 0x100000;
                while (i--) {
                }
                continue;
            }
            if (D_00567E08.serve != 0) {
                break;
            }
            i = 0x100000;
            while (i--) {
            }
        }
        D_00566408 = 0;
    }
    return 1;
}

/*
 * Adapted from the ICO decompilation (third-party code; notice below).
 *
 * func_002E1420 (sceCdInit) is adapted from the ICO decompilation's
 * sce/libcdvd/cdvd000.c: renamed to this project's names and written with this
 * unit's existing declarations.
 * The notice applies to these parts only; it does not relicense the rest of
 * this file or the repository.
 *
 * Source: https://github.com/nathanialf/ico.git, commit 5ebb9a4bd285ff63dac17ad5689a41c1a8663442,
 * LICENSE sha256 5863dd400e983ed3da8f00cca4ed44da13df942968a806a6d7834d2f7ca3547a
 *
 * MIT License
 *
 * Copyright (c) 2026 the ico decompilation contributors
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
int func_002E1420(int mode)
{
    int *p;
    int ver;
    int r;
    int w;
    int type;
    int v1;
    int v2;

    if (sceCdSyncS(1) != 0) {
        return 0;
    }
    sceSifInitRpc(0);
    D_0078D610 = func_002F82D0();
    *(volatile int *)&D_005663E4 = 1; /* volatile: CDVD SIF RPC async init/busy flag */
    /* DEBT(ORDER): D_005663FC is reset after D_0056640C to match the original's store schedule */
    D_00566400 = -1;
    D_005663F8 = -1;
    D_00566408 = -1;
    D_00566404 = -1;
    D_0056640C = -1;
    D_005663FC = -1;
    /* DEBT(FAKE): volatile only so that this store keeps its place in the first scheduling pass */
    *(volatile int *)&D_005663F4 = 0;
    D_00566410++;
    while (1) {
        r = sceSifBindRpc(&D_0078D828, 0x80000592, 0);
        if (r < 0) {
            if (D_005663D0 > 0) {
                func_002FA4E0(D_00576D00, r, D_00566410);
            }
            w = 0x100000;
            while (w--) {
            }
            continue;
        }
        if (D_0078D828.serve != 0) {
            D_0078D880[0] = mode;
            D_0056640C = 0;
            func_002FABD8(D_0078D880, 4);
            p = D_005675C0;
            if (func_002FB4C8(&D_0078D828, 0, 0, D_0078D880, 4, p, 16, 0, 0) < 0) {
                *(volatile int *)&D_005663E4 = 0; /* volatile: CDVD SIF RPC async init/busy flag */
                return 0;
            }
            break;
        }
        w = 0x100000;
        while (w--) {
        }
    }
    v1 = *(int *)((int)(p + 1) | 0x20000000);
    v2 = *(int *)((int)(p + 2) | 0x20000000);
    type = *(int *)((int)(p + 3) | 0x20000000);
    ver = 1;
    if (type == 0xFF) {
    } else if (type == 0xFE) {
        D_005663D0 = 1;
    } else if (v1 / 256 < 2 || v2 / 256 < 2) {
        ver = 2;
    }
    *(volatile int *)&D_005663E4 = 0; /* volatile: CDVD SIF RPC async init/busy flag */
    switch (mode) {
    case 5:
        if (D_005663D0 > 0) {
            func_002FA4E0(D_00576D20);
        }
        cdvd_exit();
        *(volatile int *)&D_005663E8 = -1; /* volatile: CDVD SIF RPC async semaphore/busy state */
        *(volatile int *)&D_005663EC = -1; /* volatile: CDVD SIF RPC async semaphore/busy state */
        *(volatile int *)&D_005663E0 = -1; /* volatile: CDVD SIF RPC async semaphore/busy state */
        break;
    case 0:
    case 1:
    default:
        cmd_sem_init();
        func_002E0C30();
        break;
    }
    return ver;
}

int sceCdDiskReady(int mode)
{
    int i;
    int ret;
    int *recv;

    if (D_005663D0 > 0) {
        func_002FA4E0(D_00576D30);
    }
    cmd_sem_init();
    ret = func_002F8430(*(volatile int *)&D_005663EC); /* volatile: CDVD SIF RPC async semaphore/busy state */
    if (D_005663EC != ret) {
        return 6;
    }
    if (sceCdSyncS(1) != 0) {
        func_002F8400(D_005663EC);
        return (mode != 8) ? 6 : -1;
    }
    sceSifInitRpc(0);
    if (D_00566404 < 0) {
        while (1) {
            if (sceSifBindRpc(&D_0078D850, 0x8000059A, 0) < 0) {
                if (D_005663D0 > 0) {
                    func_002FA4E0(D_00576D40);
                }
                i = 0x100000;
                while (i--) {
                }
                continue;
            }
            if (D_0078D850.serve != 0) {
                D_00566404 = 0;
                break;
            }
            i = 0x100000;
            while (i--) {
            }
        }
    }
    D_0078D890[0] = mode;
    func_002FABD8(D_0078D890, 4);
    recv = D_005675C0;
    if (func_002FB4C8(&D_0078D850, 0, 0, D_0078D890, 4, recv, 4, 0, 0) < 0) {
        func_002F8400(*(volatile int *)&D_005663EC); /* volatile: CDVD SIF RPC async semaphore/busy state */
        return (mode != 8) ? 6 : -1;
    }
    if (D_005663D0 > 0) {
        func_002FA4E0(D_00576D60);
    }
    ret = *(int *)UNCACHED(recv);
    func_002F8400(D_005663EC);
    return ret;
}

int sceCdMmode(int a)
{
    int *buf = &D_00567A00;
    int *recv;
    int r;

    if (_sceCd_scmd_prechk(0x22) == 0) {
        return 0;
    }
    *buf = a;
    func_002FABD8(buf, 4);
    recv = D_005675C0;
    if (func_002FB4C8(&D_00567E08, 0x22, 0, buf, 4, recv, 4, 0, 0) < 0) {
        func_002F8400(D_005663EC);
        return 0;
    }
    r = *(int *)UNCACHED(recv);
    func_002F8400(D_005663EC);
    return r;
}

int sceCdRead(int lbn, int sectors, void *buf, R7CdMode *mode)
{
    R7CdRead *req = &D_005664C0;
    int size;

    if ((D_005663F4 & 1) == 0) {
        if (sceCdNcmdDiskReady() == 6) {
            return 0;
        }
    }
    if (_sceCd_ncmd_prechk(4) == 0) {
        return 0;
    }
    req->lbn = lbn;
    req->sectors = sectors;
    req->buf = buf;
    req->mode.trycount = mode->trycount;
    req->mode.spindlctrl = mode->spindlctrl;
    req->mode.datapattern = mode->datapattern;
    req->p10 = D_005674C0;
    req->p14 = &D_00567580;
    switch (mode->datapattern) {
    case 0:
        size = sectors * 0x800;
        break;
    case 1:
        size = sectors * 0x918;
        break;
    case 2:
        size = sectors * 0x924;
        break;
    default:
        size = sectors * 0x800;
        break;
    }
    D_00567580 = 0;
    if ((*(volatile s32 *)&D_005663F4 & 2) == 0) { /* volatile: CDVD SIF RPC async semaphore/busy state */
        func_002FABD8(buf, size);
    }
    func_002FABD8(D_005674C0, 0x90);
    func_002FABD8(req, sizeof(D_005664C0));
    func_002FABD8(&D_00567580, 4);
    if (D_005663D0 > 0) {
        func_002FA4E0(D_00576D78);
    }
    {
        s32 one = 1;
        D_00566414 = one;
        *(volatile s32 *)&D_005663F0 = one; /* volatile: CDVD SIF RPC async semaphore/busy state */
    }
    {
        void *p74c0 = D_005674C0;
        if (func_002FB4C8(&D_00567590, 1, 1, req, sizeof(D_005664C0), 0, 0, _sceCd_cd_read_intr, p74c0) < 0) {
            D_00566414 = 0;
            *(volatile int *)&D_005663F0 = 0; /* volatile: CDVD SIF RPC async semaphore/busy state */
            func_002F8400(*(volatile int *)&D_005663E8); /* volatile: CDVD SIF RPC async semaphore/busy state */
            return 0;
        }
    }
    if (D_005663D0 > 0) {
        func_002FA4E0(D_00576D90);
    }
    return 1;
}

int func_002E1BA0(int lbn)
{
    R7CdRead *req = &D_005664C0;

    if (sceCdNcmdDiskReady() == 6) {
        return 0;
    }
    if (_sceCd_ncmd_prechk(9) == 0) {
        return 0;
    }
    req->lbn = lbn;
    func_002FABD8(req, 4);
    {
        D_00566414 = 4;
        *(volatile s32 *)&D_005663F0 = 1; /* volatile: CDVD SIF RPC async semaphore/busy state */
        if (func_002FB4C8(&D_00567590, 5, 1, req, 4, 0, 0, _sceCd_cd_callback, &D_00566414) < 0) {
            D_00566414 = 0;
            *(volatile int *)&D_005663F0 = 0; /* volatile: CDVD SIF RPC async semaphore/busy state */
            func_002F8400(*(volatile int *)&D_005663E8); /* volatile: CDVD SIF RPC async semaphore/busy state */
            return 0;
        }
    }
    return 1;
}

s32 func_002E1C70(void)
{
    if (sceCdNcmdDiskReady() == 6) {
        return 0;
    }
    if (_sceCd_ncmd_prechk(0xA) == 0) {
        return 0;
    }
    D_00566414 = 5;
    *(volatile s32 *)&D_005663F0 = 1; /* volatile: CDVD SIF RPC async semaphore/busy state */
    if (func_002FB4C8(&D_00567590, 6, 1, 0, 0, 0, 0, _sceCd_cd_callback, (void *)&D_00566414) < 0) {
        D_00566414 = 0;
        *(volatile int *)&D_005663F0 = 0; /* volatile: CDVD SIF RPC async semaphore/busy state */
        func_002F8400(*(volatile int *)&D_005663E8); /* volatile: CDVD SIF RPC async semaphore/busy state */
        return 0;
    }
    return 1;
}

s32 func_002E1D20(void)
{
    if (sceCdNcmdDiskReady() == 6) {
        return 0;
    }
    if (_sceCd_ncmd_prechk(0xC) == 0) {
        return 0;
    }
    D_00566414 = 7;
    *(volatile s32 *)&D_005663F0 = 1; /* volatile: CDVD SIF RPC async semaphore/busy state */
    if (func_002FB4C8(&D_00567590, 8, 1, 0, 0, 0, 0, _sceCd_cd_callback, (void *)&D_00566414) < 0) {
        D_00566414 = 0;
        *(volatile int *)&D_005663F0 = 0; /* volatile: CDVD SIF RPC async semaphore/busy state */
        func_002F8400(*(volatile int *)&D_005663E8); /* volatile: CDVD SIF RPC async semaphore/busy state */
        return 0;
    }
    return 1;
}

int sceCdGetDiskType(void)
{
    int *recv;
    int r;

    if (_sceCd_scmd_prechk(1) == 0) {
        return 0;
    }
    recv = D_005675C0;
    if (func_002FB4C8(&D_00567E08, 3, 0, 0, 0, recv, 4, 0, 0) < 0) {
        func_002F8400(D_005663EC);
        return 0;
    }
    r = *(int *)UNCACHED(recv);
    func_002F8400(D_005663EC);
    return r;
}

int sceCdGetError(void)
{
    int *recv;
    int r;

    if (_sceCd_scmd_prechk(3) == 0) {
        return -1;
    }
    recv = D_005675C0;
    if (func_002FB4C8(&D_00567E08, 4, 0, 0, 0, recv, 4, 0, 0) < 0) {
        func_002F8400(D_005663EC);
        return -1;
    }
    r = *(int *)UNCACHED(recv);
    func_002F8400(D_005663EC);
    return r;
}

int sceCdStatus(void)
{
    int *recv;
    int r;

    if (_sceCd_scmd_prechk(2) == 0) {
        return -1;
    }
    recv = D_005675C0;
    if (func_002FB4C8(&D_00567E08, 0xC, 0, 0, 0, recv, 4, 0, 0) < 0) {
        func_002F8400(D_005663EC);
        return -1;
    }
    r = *(int *)UNCACHED(recv);
    func_002F8400(D_005663EC);
    if (D_005663D0 >= 2) {
        func_002FA4E0(D_00576DA0);
    }
    return r;
}

int sceCdBreak(void)
{
    int *recv;
    int r;

    if (_sceCd_scmd_prechk(0x1E) == 0) {
        return 0;
    }
    D_00566414 = 8;
    recv = D_005675C0;
    if (func_002FB4C8(&D_00567E08, 0x16, 0, 0, 0, recv, 4, 0, 0) < 0) {
        func_002F8400(*(volatile int *)&D_005663EC); /* volatile: CDVD SIF RPC async semaphore/busy state */
        D_00566414 = 0;
        return 0;
    }
    D_00566414 = 0;
    r = *(int *)UNCACHED(recv);
    func_002F8400(*(volatile int *)&D_005663EC); /* volatile: CDVD SIF RPC async semaphore/busy state */
    return r;
}

int func_002E2070(int *out)
{
    int *recv;
    int r;

    if (_sceCd_scmd_prechk(0x21) == 0) {
        return 0;
    }
    recv = D_005675C0;
    if (func_002FB4C8(&D_00567E08, 0x21, 0, 0, 0, recv, 8, 0, 0) < 0) {
        func_002F8400(D_005663EC);
        return 0;
    }
    *out = *(int *)UNCACHED(recv + 1);
    r = *(int *)UNCACHED(recv);
    func_002F8400(D_005663EC);
    return r;
}

int func_002E2128(R7Pair *out)
{
    int *recv;
    int r;

    if (_sceCd_scmd_prechk(0xF) == 0) {
        return 0;
    }
    if (D_005663D0 > 0) {
        func_002FA4E0(D_00576DB0);
    }
    recv = D_005675C0;
    if (func_002FB4C8(&D_00567E08, 1, 0, 0, 0, recv, 0x10, 0, 0) < 0) {
        func_002F8400(D_005663EC);
        return 0;
    }
    *out = *(R7Pair *)UNCACHED(recv + 1);
    if (D_005663D0 > 0) {
        func_002FA4E0(D_00576DD0);
    }
    r = *(int *)UNCACHED(recv);
    func_002F8400(D_005663EC);
    return r;
}
