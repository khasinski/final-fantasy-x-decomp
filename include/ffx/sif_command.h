#ifndef FFX_SIF_COMMAND_H
#define FFX_SIF_COMMAND_H

#include "common.h"

/* SIF command types adapted from the ICO decompilation, sce/libkernl/sifcmd.c,
 * sifcmd.h and sifrpc.h, as documented in src/sdk/libkernl/tty_io.c.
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

/* SIF uses a 32-bit EE source address and an IOP destination address. */
typedef enum {
    SIF_DMA_NORMAL = 0,
    SIF_DMA_COMMAND = 0x44
} SifDmaAttributes;

typedef struct SifDmaTransfer {
    u32 eeAddress;
    u32 iopAddress;
    s32 size;
    union {
        s32 word;
        SifDmaAttributes mode;
    } attributes;
} SifDmaTransfer;

typedef enum {
    SIF_CMD_CHANGE_ADDR = 0x80000000U,
    SIF_CMD_SET_SREG = 0x80000001U,
    SIF_CMD_INIT = 0x80000002U,
    SIF_CMD_RESET = 0x80000003U
} SifCmdId;

typedef struct SifCmdHeader {
    unsigned int psize : 8;
    unsigned int dsize : 24;
    void *dest;
    SifCmdId cid;
    u32 opt;
} SifCmdHeader;

typedef void (*SifCmdHandler)(void *packet, void *context);

typedef struct SifCmdSlot {
    SifCmdHandler fn;
    void *data;
} SifCmdSlot;

typedef struct SifCmdState {
    u32 sendbuf;
    u32 ackbuf;
    u32 iopbuf;
    SifCmdSlot *systbl;
    int nsys;
    SifCmdSlot *usrtbl;
    int nusr;
    int *sreg;
} SifCmdState;

typedef struct SifCmdSetReg {
    SifCmdHeader header;
    int index;
    int value;
} SifCmdSetReg;

typedef struct SifCmdAddress {
    SifCmdHeader header;
    u32 address;
} SifCmdAddress;

#endif
