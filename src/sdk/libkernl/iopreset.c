/* tu_374 0x2fffd0-0x300500: medium; libkernl/iopreset (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/sif_rpc.h"
#include "ffx/platform_libc_ext.h"

typedef struct {
    u64 psize : 8;
    u64 dsize : 24;
    u32 dest;
    u32 cid;
    u32 opt;
    s32 size;
    s32 mode;
    char arg[0x50];
} IopResetCmd;

extern IopResetCmd D_795380;

int func_002FFFD0(const char *arg, int mode)
{
    SifDmaTransfer dma;
    int i;
    u32 dst;

    iCpuConfig();
    dst = sceSifSetReg(0x80000000U);
    D_795380.mode = mode;
    for (i = 0; arg[i] != '\0'; i++) {
        D_795380.arg[i] = arg[i];
    }
    D_795380.size = i;
    D_795380.dest = 0;
    D_795380.cid = SIF_CMD_RESET;
    D_795380.dsize = 0;
    D_795380.psize = sizeof(D_795380);
    dma.eeAddress = (u32)&D_795380;
    dma.iopAddress = dst;
    dma.size = sizeof(D_795380);
    dma.attributes.word = SIF_DMA_COMMAND;
    func_002FABD8(&D_795380, sizeof(D_795380));
    isceSifSetDChain(4, 0x40000);
    if (isceSifDmaStat(&dma, 1) != 0) {
        isceSifSetDChain(4, 0x10000);
        isceSifSetDChain(4, 0x20000);
        isceSifSetDChain(0x80000002, 0);
        isceSifSetDChain(0x80000000, 0);
        return 1;
    }
    return 0;
}

int func_00300110(void)
{
    if (sceSifSetReg(4) & 0x10000) {
        return 1;
    }
    return 0;
}

int func_00300138(void)
{
    if (sceSifSetReg(4) & 0x40000) {
        GetMemorySize();
        return 1;
    }
    return 0;
}

/*
 * Adapted from the ICO decompilation (third-party code; notice below).
 *
 * func_00300170 (sceSifRebootIop) is adapted from the ICO decompilation's
 * sce/libkernl/iopreset.c: renamed to this project's names. The notice
 * applies to this function only; it does not relicense the rest of this
 * file or the repository.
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

extern char D_00578D70[];
extern char D_00578D80[];
void sceSifInitRpc(int);
void sceSifExitRpc(void);

int func_00300170(const char *img)
{
    char buf[0x50];
    char *s = D_00578D70;
    char *q;
    char *p;

    for (p = (char *)img; *p != 0; p++) {
    }
    if ((u32)(p + 11 - (char *)img) > 0x50) {
        func_002EF240(D_00578D80, img);
        return 0;
    }
    sceSifInitRpc(0);
    sceSifExitRpc();
    q = buf;
    while (*s != 0) {
        *q++ = *s++;
    }
    while (*img != 0) {
        *q++ = *img++;
    }
    *q = 0;
    return func_002FFFD0(buf, 0);
}

int func_00300280(void)
{
    int initialStatus;
    int status;

    __asm__ volatile("mfc0 %0, $12" : "=r"(initialStatus));
    initialStatus &= 0x10000;
    if (initialStatus) {
        do {
            DI();
            SYNC_P();
            __asm__ volatile("mfc0 %0, $12" : "=r"(status));
        } while (status & 0x10000);
    }
    return initialStatus != 0;
}

int func_003002C8_(void) __asm__("func_003002C8"); /* the header declares it void; callers that need the result cast */
int func_003002C8_(void)
{
    int st;
    __asm__ volatile("mfc0 %0, $12" : "=r"(st));
    st &= 0x10000;
    EI();
    return st != 0;
}

void func_003002E0(void)
{
    SemaParam a;
    SemaParam b;

    a.maxCount = 1;
    a.initCount = 1;
    b.maxCount = 1;
    b.initCount = 1;
    D_00568E94 = RFU063(&a);
    D_00568E98 = RFU063(&b);
}

void func_00300328(void)
{
    func_003002E0();
    func_002F9090();
    func_002F9240();
}

long long func_00300350(double a)
{
    if (func_002EC198(a, 0) < 0) {
        return -func_003003B0(func_002EBC08(0, a));
    }
    return func_003003B0(a);
}

unsigned long func_003003B0(double value)
{
    unsigned long high;

    if (value < 0) {
        return 0;
    }
    high = (unsigned long)(unsigned int)(value * (1.0 / 4294967296.0)) << 32;
    value -= (double)high;
    if (value < 0) {
        high -= (unsigned int)-value;
    } else {
        high += (unsigned int)value;
    }
    return high;
}
