/* tu_030 0x11ba20-0x11d598: medium; mem (config/tu_map.tsv) */
/* The memory manager of the game: user_malloc, user_free and their variants. Heap 0 is the normal heap; heap 1 exists
 * only in debug mode. A 16-byte header before each block holds its owner, the address of the caller and its links,
 * and check functions test these headers. Blocks can be moved to close gaps: the character code (chr.c) and the cache
 * (cache.c) use this, and an allocation that finds no space triggers it before it stops the game. */
#include "common.h"
#include "vu0.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/menu_to_ext.h"
#include "ffx/chr_gs_packet.h"

char *Sg_GetFuncName(uptr a);

void Sg_MemSetRtAddr(s32 returnAddress);

/* Debug units keep a table of block names. Entry 0 means that a block has no name. */
#define MEM_DEBUG_NAMES 0x05FB0000
#define MEM_DEBUG_NAME_TABLE ((char (*)[MEM_NAME_LEN])MEM_DEBUG_NAMES)
enum { MEM_NAME_COUNT = 0x800, MEM_NAME_LEN = 0x20 };

/* The name functions mask the whole word that holds sum, name_idx and sub_kind. */
#define MEM_NAME_WORD(blk) (*(u32 *)&(blk)->sum)
#define MEM_NAME_BITS ((MEM_NAME_COUNT - 1) << 16)
#define MEM_NAME_OFFSET(word) (((word) >> 11) & ((MEM_NAME_COUNT - 1) * MEM_NAME_LEN))

#ifdef FFX_TARGET_OPM
void Sg_AssertMsg(int flag, const char *expr, const char *file, int line, char *fmt, int pc, ...);
extern char g_SgMemHeapRangeFmt[], g_SgMemAlignErrorFmt[], g_SgMemOverflowTitle[];
extern char g_SgMemBlockLowFmt[], g_SgMemBlockHighFmt[], g_SgMemNextLowFmt[], g_SgMemNextHighFmt[];
extern char g_SgMemPrevLowFmt[], g_SgMemPrevHighFmt[], g_SgMemPtrLowFmt[], g_SgMemPtrHighFmt[];
extern char g_SgMemSeparator[], g_SgMemErrorFmt[], g_SgMemBlockFmt[], g_SgMemNullBlockFmt[];
extern char g_SgMemManagerErrorFmt[], g_SgMemChecksumMsg[], g_SgMemErrorEnd[];
extern char g_SgMemManagerError2Fmt[], g_SgMemChecksumMsg2[], g_SgMemErrorEnd2[];
extern char g_SgMemManagerNextFmt[], g_SgMemNextBrokenFmt[];
extern char g_SgMemFreeExpr[], g_SgMemNotPrevExpr[], g_SgMemNotNextExpr[], g_SgMemDistinctExpr[];
extern char g_SgMemAbovePrevExpr[], g_SgMemBelowNextExpr[], g_SgMemInOrderExpr[];
extern char g_SgMemInUseExpr[], g_SgMemValidExpr[], g_SgMemMovedExpr[];
extern char g_SgMemDumpPtrFmt[], g_SgMemDumpBlank[], g_SgMemDumpSizeFmt[], *g_SgMemOwnerNames[];
extern char g_SgMemDumpFree[], g_SgMemDumpEnd[], g_SgMemDumpFuncFmt[], g_SgMemDumpNameFmt[];
extern char g_SgMemDumpNewline[], g_SgMemDumpHeader[], g_SgMemDumpFooter[];

/* The OPM diagnostics read the two byte flags as signed char. */
#define SG_MEM_CHECK (*(s8 *)&g_SgMemCheck)
#define SG_MEM_FAST (*(s8 *)&g_SgMemFast)
#define SG_MEM_TRACE DebugPrintf
#define SG_MEM_ASSERT(test, expr, line) { \
    if (!(test)) { \
        s32 ra; \
        MIPS_STORE_RA_T7(&ra); \
        Sg_AssertMsg(1, expr, g_SgMemUsageSrcPath, line, 0, ra); \
    } \
}
#else
#define SG_MEM_TRACE(args...) ((void)0)
#define SG_MEM_ASSERT(test, expr, line) ((void)0)
#endif

void Sg_MemClearStrAll(void)
{
    s32 i;
    u8 *p;

    if (ffx_debugmode) {
        p = (u8 *)MEM_DEBUG_NAME_TABLE[MEM_NAME_COUNT - 1];
        for (i = MEM_NAME_COUNT - 1; i >= 0; i--) {
            *p = 0;
            p -= MEM_NAME_LEN;
        }
    }
}

void Sg_MemClearStr(void *p) {
    MemBlk *hdr = (MemBlk *)p - 1;
    u32 word;

    if ((ffx_debugmode != 0) && (p != 0)) {
        word = MEM_NAME_WORD(hdr);
        if (word & MEM_NAME_BITS) {
            ((u8 *)MEM_DEBUG_NAME_TABLE)[MEM_NAME_OFFSET(word)] = 0;
            MEM_NAME_WORD(hdr) &= ~MEM_NAME_BITS;
        }
    }
}

char *Sg_MemGetStr(void *p)
{
    MemBlk *b = (MemBlk *)p - 1;
    u32 word;
    u32 offset;

    if (ffx_debugmode == 0) {
        return g_SgMemEmptyName;
    }
    if (p == 0) {
        return g_SgMemEmptyName;
    }
    word = MEM_NAME_WORD(b);
    if ((word & MEM_NAME_BITS) == 0) {
        return g_SgMemEmptyName;
    }
    offset = MEM_NAME_OFFSET(word);
    word = MEM_DEBUG_NAMES;
    return (char *)(uptr)(offset | word);
}

extern char g_SgMemLineNumFmt[];
extern char g_SgMemNameLineFmt[];
extern char g_SgMemLineStrFmt[];
extern char g_SgMemNotEnoughFmt[];
extern char g_SgMemDebugPrefix[];

void Sg_MemSetStr(void *p, u8 *name, s32 line)
{
    char buf[0x30];
    char linebuf[0x10];
    MemBlk *hdr = (MemBlk *)p - 1;
    u8 *rname = name;
    s32 idx = 0;
    int i; /* separator behind the file name, then the slot */
    char (*table)[MEM_NAME_LEN] = MEM_DEBUG_NAME_TABLE;

    if (ffx_debugmode == 0 || p == 0) {
        return;
    }
    if (rname != 0) {
        i = ' ';
        if (line >= 1) {
            i = ':';
        }
        if (line > 0) {
            sprintf(linebuf, g_SgMemLineNumFmt, line);
        } else {
            linebuf[0] = 0;
        }
        if (rname != 0) {
            int off = strlen(rname) + strlen(linebuf) - 0x1E;

            if (off < 0) {
                off = 0;
            }
            sprintf(buf, g_SgMemNameLineFmt, rname + off, i, linebuf);
            if (off != 0) {
                buf[0] = '*';
            }
        } else {
            sprintf(buf, g_SgMemLineStrFmt, linebuf);
        }
        if ((MEM_NAME_WORD(hdr) & MEM_NAME_BITS) != 0) {
            memset((void *)(MEM_NAME_OFFSET(MEM_NAME_WORD(hdr)) | (uptr)table), 0, MEM_NAME_LEN);
            strncpy(table[hdr->name_idx], buf, MEM_NAME_LEN - 1);
            table[hdr->name_idx][MEM_NAME_LEN - 1] = 0;
            idx = (MEM_NAME_WORD(hdr) >> 16) & (MEM_NAME_COUNT - 1);
        } else {
            i = 1;
            do {
                if (table[i][0] == 0) {
                    memset(table[i], 0, MEM_NAME_LEN);
                    idx = i;
                    strncpy(table[i], buf, MEM_NAME_LEN - 1);
                    table[i][MEM_NAME_LEN - 1] = 0;
                    break;
                }
                i++;
            } while (i < MEM_NAME_COUNT);
        }
    }
    hdr->name_idx = idx;
}

void Sg_MemSetCurrentAddr(void *p)
{
    s32 ra_save;
    MemBlk *hdr = (MemBlk *)p - 1;

    if (p != 0) {
        MIPS_STORE_RA_T7(&ra_save);
        Sg_MemSetRtAddr(ra_save);
        hdr->pc = g_SgMemRtAddr;
    }
}

/* Outside OPM both flags are only written: 0 or 1 by the program, Sg_MemSetFast also takes a value from a script. */
void Sg_MemSetCheck(u8 on)
{
    g_SgMemCheck = on;
}

void Sg_MemSetFast(int on)
{
    g_SgMemFast = on;
}

void Sg_MemInit(int id, uptr start, uptr end)
{
    SgMemHeap *h = &g_SgMemHeaps[id];
    MemBlk *first;
    MemBlk *last;
    s8 active = 1;

    SG_MEM_TRACE(g_SgMemHeapRangeFmt, start, end);
    start &= ~3;
    end &= ~3;
    h->size = (u8 *)(end - start);
    first = (MemBlk *)start;
    end -= MEM_HEADER;
    h->first = first;
    h->last = (MemBlk *)end;
    h->id = id;
    *(u_long128 *)first = 0;
    first->end = (MemBlk *)end;
    first->next = 0;
    first->kind = MEM_KIND_FREE;
    first->heap_id = id;
    last = h->last;
    *(u_long128 *)last = 0;
    last->next = first;
    last->end = 0;
    last->kind = MEM_KIND_END;
    last->heap_id = id;
    h->active = active;
    h->needsRelink = 0;
    h->free_min = h->first;
}

void Sg_MemSetup(void)
{
    g_SgMemAlignMask = 0;
    g_SgMemHeaps[0].active = 0;
    g_SgMemHeaps[1].active = 0;
    Sg_MemSetCheck(1U);
    Sg_MemSetFast(0);
    if (ffx_debugmode != 0)
    {
        Sg_MemInit(0, 0xA00000, 0x01B00000);
        Sg_MemInit(1, 0x03000000, 0x05D00000);
        Sg_MemClearStrAll();
    }
    else
    {
        Sg_MemInit(0, 0xA00000, 0x01B00000);
    }
    Sg_MemSetMoveHeapStartAddr(g_SgMemHeaps[0].first);
}

int Sg_MemGetSize(u8 *p)
{
    if (p == 0) {
        return 0;
    }
    return (u8 *)((MemBlk *)p - 1)->end - p;
}

void Sg_MemFill(MemBlk *b, u32 value)
{
    int n = ((uptr)b->end - (uptr)b - sizeof(MemBlk)) >> 4;
    u32 *q = (u32 *)(b + 1);

    while (n-- != 0) {
        q[3] = value;
        q[2] = value;
        q[1] = value;
        q[0] = value;
        q += 4;
    }
}

void Sg_MemSetErrorIgnore(s32 on)
{
    g_SgMemErrorIgnore = on;
}

void Ch_MemRelinkBack(SgMemHeap *h)
{
    MemBlk *b = h->first;

    while (b->kind != MEM_KIND_END) {
        while (b->kind == MEM_KIND_FREE && b->end->kind == MEM_KIND_FREE) {
            b->end = b->end->end;
        }
        b->end->next = b;
        b = b->end;
    }
    h->needsRelink = 0;
}

void Sg_MemRelinkHeap0(void)
{
    Ch_MemRelinkBack(&g_SgMemHeaps[0]);
}

void Sg_MemSetRtAddr(s32 returnAddress)
{
    g_SgMemRtAddr = ((returnAddress - 8) >> 2) & 0x7FFFFF;
}

int Sg_MemCheckMCB(MemBlk *b)
{
    SgMemHeap *h = &g_SgMemHeaps[b->heap_id];

    if ((sptr)b < (sptr)h->first) {
        SG_MEM_TRACE(g_SgMemBlockLowFmt, b, h->first);
        return -1;
    }
    if ((sptr)h->last < (sptr)b) {
        SG_MEM_TRACE(g_SgMemBlockHighFmt, b, h->last, b->heap_id);
        return -2;
    }
    if ((sptr)b->end < (sptr)h->first && b->kind != MEM_KIND_END) {
        SG_MEM_TRACE(g_SgMemNextLowFmt, b->end, h->first);
        return -3;
    }
    if ((sptr)h->last < (sptr)b->end) {
        SG_MEM_TRACE(g_SgMemNextHighFmt, b->end, h->last);
        return -4;
    }
    if ((sptr)b->next < (sptr)h->first && b->next != 0) {
        SG_MEM_TRACE(g_SgMemPrevLowFmt, b->kind, b->heap_id, b, b->next, h->first);
        return -5;
    }
    if ((sptr)h->last < (sptr)b->next) {
        SG_MEM_TRACE(g_SgMemPrevHighFmt, b->next, h->last);
        return -6;
    }
    return 0;
}

int Sg_MemCheckPtr(u8 *p)
{
    SgMemHeap *h = &g_SgMemHeaps[0];

    if (p == 0) {
        return 0;
    }
    if ((sptr)p < (sptr)h->first) { /* DEBT(CAST): compared signed */
        SG_MEM_TRACE(g_SgMemPtrLowFmt, p, h->first);
        return -10;
    }
    if ((sptr)h->last < (sptr)p) {
        SG_MEM_TRACE(g_SgMemPtrHighFmt, p, h->last);
        return -20;
    }
    return Sg_MemCheckMCB((MemBlk *)p - 1);
}

void _Sg_MemCheckMCBerr(MemBlk *b)
{
    int v = Sg_MemCheckMCB(b);

    if (v) {
        yiAssert(0, g_SgMemCheckMcbAssertName, g_SgMemMcbBrokenFmt, v);
    }
}

void Sg_MemErrMCB(MemBlk *blk, char *msg, int line)
{
    SG_MEM_TRACE(g_SgMemSeparator);
    SG_MEM_TRACE(g_SgMemErrorFmt, msg, line);
    Sg_MemDumpMCB(blk, 0);
    SG_MEM_TRACE(g_SgMemSeparator);
    _Sg_MemDump(&g_SgMemHeaps[blk->heap_id]);
}

u16 Sg_MemGetSum(MemBlk *b)
{
    int n = ((uptr)b->end - (uptr)b - sizeof(MemBlk)) >> 1;
    u16 *q = (u16 *)(b + 1);
    u16 sum = 0;

    while (n--) {
        sum += *q++;
    }
    return sum;
}

void Sg_MemCheckHeap(struct SgMemHeap *h, void *file, s32 line)
{
    SgMemHeap *heap = h;
    MemBlk *blk = heap->first;

    if (heap->active != 0 && blk != 0) {
        do {
            if (blk->chk) {
                if (blk->sum != Sg_MemGetSum(blk)) {
                    SG_MEM_TRACE(g_SgMemManagerErrorFmt, file, line);
                    SG_MEM_TRACE(g_SgMemChecksumMsg);
                    Sg_MemDumpMCB(blk, 0);
                    SG_MEM_TRACE(g_SgMemErrorEnd);
                    Ch_FunctionHistoryDump();
                    _Sg_MemDump(&g_SgMemHeaps[blk->heap_id]);
                    SG_MEM_TRACE(g_SgMemManagerError2Fmt, file, line);
                    SG_MEM_TRACE(g_SgMemChecksumMsg2);
                    Sg_MemDumpMCB(blk, 0);
                    SG_MEM_TRACE(g_SgMemErrorEnd2);
                    yiAssert(0, g_SgMemCheckHeapAssertName, g_SgMemChecksumErrorMsg);
                }
            }
            if (blk->end != 0) {
                int error = Sg_MemCheckMCB(blk->end);

                if (error != 0) {
                    SG_MEM_TRACE(g_SgMemManagerNextFmt, file, line);
                    SG_MEM_TRACE(g_SgMemNextBrokenFmt, error);
                    Sg_MemDumpMCB(blk, 0);
                    SG_MEM_TRACE(g_SgMemErrorEnd);
                    Ch_FunctionHistoryDump();
                    _Sg_MemDump(&g_SgMemHeaps[blk->heap_id]);
                    SG_MEM_TRACE(g_SgMemManagerErrorFmt, file, line);
                    SG_MEM_TRACE(g_SgMemNextBrokenFmt, error);
                    Sg_MemDumpMCB(blk, 0);
                    SG_MEM_TRACE(g_SgMemErrorEnd);
                    yiAssert(0, g_SgMemCheckHeapAssertName, g_SgMemBrokenMsg);
                }
            }
            blk = blk->end;
        } while (blk != 0);
    }
}

void Sg_MemCheck(s32 heap_id, void *file, s32 line)
{
    Sg_MemCheckHeap(&g_SgMemHeaps[heap_id], file, line);
}

#ifdef FFX_TARGET_OPM
void Sg_MemPrintBlock(MemBlk *blk, char *label)
{
    if (blk != 0) {
        DebugPrintf(g_SgMemBlockFmt, label ? label : g_SgMemEmptyName, blk, blk->next, blk->end,
                    (u8 *)blk->end - (u8 *)blk - sizeof(*blk), blk->kind);
    } else {
        DebugPrintf(g_SgMemNullBlockFmt, label);
    }
}
#else
void Sg_MemPrintBlock(void) {
}
#endif

void Sg_MemSetAlign(int align)
{
#ifdef FFX_TARGET_OPM
    if (align != 0 && align < 64) {
        DebugPrintf(g_SgMemAlignErrorFmt, align);
    }
#endif
    g_SgMemAlignMask = align - 1;
}

void *Sg_MemGet(s32 from_tail, s32 heap_id, s32 kind, s32 size, void *name)
{
    SgMemHeap *h;
    MemBlk *blk;
    MemBlk *new_blk;
    s32 free_sz;
    u32 aligned_sz;
    s32 rem;
    int min_rem;

    h = &g_SgMemHeaps[heap_id];
    min_rem = MEM_HEADER; /* an exact fit leaves only the new header */
    if (name == 0) {
        name = g_SgMemEmptyName;
    }
    if (h->needsRelink != 0) {
        Ch_MemRelinkBack(h);
    }
#ifdef FFX_TARGET_OPM
    if (SG_MEM_CHECK && ffx_debugmode && !SG_MEM_FAST) {
        Sg_MemCheckHeap(h, g_SgMemUsageSrcPath, 462);
    }
#endif
    aligned_sz = (size + 0xF) & 0xFFFFFFF0;
    if (from_tail != 0) {
        blk = h->last;
        for (;;) {
            while (blk->kind != MEM_KIND_FREE) {
                blk = blk->next;
                if (blk == 0) {
                    goto not_found; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
            }
            free_sz = (u8 *)blk->end - (u8 *)blk - MEM_HEADER;
            rem = free_sz - aligned_sz;
            if (rem == min_rem) {
                goto alloc_found; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            if (rem > min_rem) {
                MemBlk *end;
                new_blk = (MemBlk *)((u8 *)blk + rem);
                memset(new_blk, 0, MEM_HEADER);
                end = blk->end;
                new_blk->end = end;
                end->next = new_blk;
                new_blk->next = blk;
                blk->end = new_blk;
                blk = new_blk;
                goto alloc_found; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            blk = blk->next;
        }
    } else {
        blk = h->free_min;
        for (;;) {
            MemBlk *end;
            u32 pad;

            while (blk->kind != MEM_KIND_FREE) {
                blk = blk->end;
                if (blk == 0) {
                    goto not_found; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
            }
            end = blk->end;
            pad = 0;
            free_sz = (u8 *)end - (u8 *)blk - MEM_HEADER;
            if (g_SgMemAlignMask != 0) {
                u32 mis = ((uptr)blk + MEM_HEADER) & g_SgMemAlignMask;
                if (mis != 0) {
                    pad = g_SgMemAlignMask + 1 - mis;
                }
            }
            rem = free_sz - (aligned_sz + pad);
            if (rem >= MEM_HEADER) {
                if (pad != 0) {
                    MemBlk *b = (MemBlk *)((u8 *)blk + pad);
                    memset(b, 0, MEM_HEADER);
                    blk->end->next = b;
                    b->end = blk->end;
                    b->next = blk;
                    blk->end = b;
                    blk = b;
                }
                if (rem != min_rem) {
                    MemBlk *b = (MemBlk *)((u8 *)blk + (aligned_sz + MEM_HEADER));
                    memset(b, 0, MEM_HEADER);
                    if (blk == h->free_min) {
                        h->free_min = b;
                    }
                    blk->end->next = b;
                    b->end = blk->end;
                    b->next = blk;
                    blk->end = b;
                    b->heap_id = heap_id;
                    b->kind = MEM_KIND_FREE;
                }
                goto alloc_found; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            blk = end;
        }
    }
not_found:
    if (g_SgMemErrorIgnore != 0) {
        g_SgMemAlignMask = 0;
        g_SgMemErrorIgnore = 0;
        return 0;
    }
    if (heap_id != 0 || (Ch_MemMove_Over() == 0 && Cache_OverFlow() != 0)) {
#ifdef FFX_TARGET_OPM
        _Sg_MemDump(h);
        Cache_Dump(g_SgMemCacheDumpTitle);
        yiAssert(0, g_SgMemOverflowTitle,
#else
        DebugPrintf(
#endif
            g_SgMemNotEnoughFmt,
            (heap_id != 0) ? g_SgMemDebugPrefix : g_SgMemEmptyName,
            name,
            Sg_GetFuncName(g_SgMemRtAddr << 2),
            (g_SgMemRtAddr << 2) - Sg_SymGetAddr(),
            aligned_sz,
            aligned_sz
        );
#ifndef FFX_TARGET_OPM
        BREAK();
#endif
    }
    return Sg_MemGet(from_tail, heap_id, kind, size, name);

alloc_found:
    g_SgMemAlignMask = 0;
    blk->kind = kind;
    blk->pc = g_SgMemRtAddr;
    blk->heap_id = heap_id;
    blk->chk = 0;
#ifdef FFX_TARGET_OPM
    if (ffx_debugmode && !SG_MEM_FAST) {
        Sg_MemFill(blk, 0xDDDDDDDD);
    }
#endif
    g_SgMemErrorIgnore = 0;
    return blk + 1;
}

void *Sg_MemRealloc(s32 heap_id, s32 owner, void *payload, s32 size) {
    MemBlk *end;
    u32 aligned_sz;
    u32 cur_sz;
    MemBlk *hdr;
    void *new_ptr;

    if (payload == 0) {
        return Sg_MemGet(0, heap_id, MEM_KIND_ANY, size, 0);
    }
    hdr = (MemBlk *)payload - 1;
    size += 0xF;
    aligned_sz = size & 0xFFFFFFF0;
    _Sg_MemCheckMCBerr(hdr);
    end = hdr->end;
    cur_sz = (u8 *)end - (u8 *)hdr - MEM_HEADER;
    if (cur_sz == aligned_sz) {
        return payload;
    }
    if (aligned_sz < cur_sz) {
        Sg_MemCreateFree(hdr->heap_id, (MemBlk *)((u8 *)hdr + (aligned_sz + MEM_HEADER)), hdr, end);
        return payload;
    }
    new_ptr = Sg_MemGet(0, heap_id, hdr->kind, (s32)aligned_sz, 0);
    memcpy(new_ptr, payload, (s32)cur_sz);
    Sg_MemFree(payload, hdr->kind);
    return new_ptr;
}

void Sg_MemSetSumCheck(u8 *p, int on)
{
    MemBlk *b = (MemBlk *)p - 1;
    u32 bit = (on & 1) << 26;

    b->chk = on;
    if (on) {
        b->sum = Sg_MemGetSum(b);
    }
}

void Sg_MemSetFree(MemBlk *b)
{
    SgMemHeap *h = &g_SgMemHeaps[b->heap_id];

    b->kind = MEM_KIND_FREE;
    b->pc = 0;
    b->chk = 0;
    b->top = 0;
    b->sub_kind = 0;
    b->name_idx = 0;
    b->sum = 0;
    if ((uptr)b < (uptr)h->free_min) {
        h->free_min = b;
    }
    h->needsRelink = 1;
}

MemBlk *Sg_MemMergeFree(MemBlk *b)
{
    if (b->kind != MEM_KIND_FREE) {
        return b;
    }
    while (b->next->kind == MEM_KIND_FREE) {
        b = b->next;
    }
    SG_MEM_ASSERT(b->kind == MEM_KIND_FREE, g_SgMemFreeExpr, 687);
    while (b->kind == MEM_KIND_FREE && b->end->kind == MEM_KIND_FREE) {
        b->end = b->end->end;
    }
    b->end->next = b;
    return b;
}

void Sg_MemCreateFree(int heap_id, MemBlk *b, MemBlk *prev, MemBlk *next)
{
    SgMemHeap *h = &g_SgMemHeaps[heap_id];

    SG_MEM_ASSERT(b != prev, g_SgMemNotPrevExpr, 697);
    SG_MEM_ASSERT(b != next, g_SgMemNotNextExpr, 698);
    SG_MEM_ASSERT(prev != next, g_SgMemDistinctExpr, 699);
    SG_MEM_ASSERT((sptr)b > (sptr)prev, g_SgMemAbovePrevExpr, 700);
    SG_MEM_ASSERT((sptr)b < (sptr)next, g_SgMemBelowNextExpr, 701);
    SG_MEM_ASSERT((sptr)prev < (sptr)next, g_SgMemInOrderExpr, 702);
    memset(b, 0, MEM_HEADER);
    b->heap_id = heap_id;
    b->end = next;
    b->next = prev;
    prev->end = b;
    b->end->next = b;
    Sg_MemSetFree(b);
    Sg_MemMergeFree(b);
    h->needsRelink = 0;
}

s32 Sg_MemIsFree(void *p)
{
    MemBlk *h = (MemBlk *)p - 1;

    if (p == 0) {
        return 0;
    }
    return h->kind == MEM_KIND_FREE;
}

void Sg_MemFree(void *p, s32 kind)
{
    MemBlk *blk = (MemBlk *)p - 1;

    if (p != 0) {
        if (blk->kind == MEM_KIND_FREE) {
            Sg_MemErrMCB(blk, g_SgMemAlreadyFreeMsg, 0);
        }
        SG_MEM_ASSERT(blk->kind != MEM_KIND_FREE, g_SgMemInUseExpr, 742);
        SG_MEM_ASSERT(!Sg_MemCheckMCB(blk), g_SgMemValidExpr, 744);
        if (blk->kind != kind && blk->kind != MEM_KIND_ANY && kind != -1) {
            Sg_MemErrMCB(blk, g_SgMemOwnerDiffersMsg, 0);
        }
        Sg_MemClearStr(p);
#ifdef FFX_TARGET_OPM
        if (ffx_debugmode && !SG_MEM_FAST) {
            Sg_MemFill(blk, 0x11111111);
        }
#endif
        Sg_MemSetFree(blk);
    }
}

void Sg_MemDumpFile(s32 *p, s32 path)
{
    if (ffx_debugmode != 0) {
        Sg_PcWrite(p, (sptr)((MemBlk *)p - 1)->end - (sptr)p, path);
    }
}

void Sg_MemDumpMCB(MemBlk *h, s32 idx)
{
#ifdef FFX_TARGET_OPM
    MemBlk *blk = h;
    char *name;

    DebugPrintf(g_SgMemDumpPtrFmt, idx, h + 1);
    if (blk->kind == MEM_KIND_END) {
        DebugPrintf(g_SgMemDumpBlank);
    } else {
        DebugPrintf(g_SgMemDumpSizeFmt, (u8 *)h->end - (u8 *)h - sizeof(*h), blk->chk ? '*' : ' ');
        DebugPrintf(g_SgMemOwnerNames[blk->kind]);
    }
    switch (blk->kind) {
    case MEM_KIND_FREE:
        DebugPrintf(g_SgMemDumpFree);
        break;
    case MEM_KIND_END:
        DebugPrintf(g_SgMemDumpEnd);
        break;
    default:
        DebugPrintf(g_SgMemDumpFuncFmt, Sg_GetFuncName(blk->pc << 2), (blk->pc << 2) - Sg_SymGetAddr());
        name = Sg_MemGetStr(h + 1);
        if (name != 0) {
            DebugPrintf(g_SgMemDumpNameFmt, name);
        }
    }
    DebugPrintf(g_SgMemDumpNewline);
#else
    s32 k = h->kind;

    if (k != MEM_KIND_FREE && k != MEM_KIND_END) {
        Sg_MemGetStr(h + 1);
    }
#endif
}

void _Sg_MemDump(void *heap)
{
    SgMemHeap *h = heap;
    MemBlk *block = h->first;
    int index;

    if (h->needsRelink != 0) {
        Ch_MemRelinkBack(h);
    }
    SG_MEM_TRACE(g_SgMemDumpHeader);
    index = 0;
    if (block != 0) {
        do {
            if ((u32)((char *)block->end - (char *)block - sizeof(MemBlk)) >= 0x40U || block->kind) {
                Sg_MemDumpMCB(block, index);
            }
            block = block->end;
            index++;
        } while (block != 0);
    }
    SG_MEM_TRACE(g_SgMemDumpFooter);
}

int Sg_MemDump(int heap)
{
    switch (heap) {
    case 1:
        _Sg_MemDump(&g_SgMemHeaps[1]);
        break;
    case 2:
        _Sg_MemDump(&g_SgMemHeaps[2]);
        break;
    default:
        _Sg_MemDump(&g_SgMemHeaps[0]);
        break;
    }
    Cache_Dump(g_SgMemCacheDumpTitle);
    NO_RESULT;
}

/* Free block behind this one with room for it, searched from the end of the heap. */
void *Sg_MemCache_SerchFree(void *mem)
{
    MemBlk *blk = (MemBlk *)mem - 1;
    MemBlk *p = g_SgMemHeap0Last;

    while (p != blk) {
        if (p->kind == MEM_KIND_FREE) {
            u32 room = (u32)((u8 *)p->end - (u8 *)p) - MEM_HEADER;
            u32 size = (u32)((u8 *)blk->end - (u8 *)blk) - MEM_HEADER;

            if (size < room) {
                return p + 1;
            }
        }
        p = p->next;
    }
    return 0;
}

/* Move a block to the end of the free block that follows it. */
void *Sg_MemCache_SlideNextFree(void *mem)
{
    MemBlk *hdr = (MemBlk *)mem - 1;
    MemBlk *room = hdr->end;
    MemBlk *after;
    MemBlk *dst;
    MemBlk *prev;
    s32 n;

    if (room->kind != MEM_KIND_FREE) {
        return mem;
    }
    after = room->end;
    n = (u8 *)room - (u8 *)hdr;
    dst = (MemBlk *)((u8 *)after - (n - MEM_HEADER) - MEM_HEADER);
    memmove(dst, hdr, n);
    dst->end = after;
    dst->next = hdr;
    hdr->end = dst;
    after->next = dst;
    prev = hdr->next;
    if (prev->kind == MEM_KIND_FREE) {
        prev->end = hdr->end;
    } else {
        Sg_MemSetFree(hdr);
    }
    return dst + 1;
}

/* Move a block to the end of a free block. The rest of that block stays free. */
void *Sg_MemCache_MoveToFree(void *dst, void *payload)
{
    MemBlk *room = (MemBlk *)dst - 1;
    MemBlk *old = (MemBlk *)payload - 1;
    s32 size = (u8 *)old->end - (u8 *)old;

    /* dst goes from the payload of the free block to the header of the moved one. */
    dst = (u8 *)dst + ((u8 *)room->end - (u8 *)room - size - MEM_HEADER);
    memmove(dst, old, size);
    Sg_MemSetFree(old);
    ((MemBlk *)dst)->end = room->end;
    room->end->next = dst;
    room->end = dst;
    ((MemBlk *)dst)->next = room;
    return (MemBlk *)dst + 1;
}

void Sg_MemSetMoveHeapStartAddr(void *p)
{
    if (p != 0) {
        g_SgMemMoveCur = (MemBlk *)p - 1;
    } else {
        g_SgMemMoveCur = g_SgMemMoveHeapStart;
    }
}

/* Move into an earlier free block or grow into the preceding free space. */
s32 Sg_MemMoveWork(void **ptr, s32 *moved_bytes)
{
    void *old = *ptr;
    MemBlk *cur = g_SgMemMoveCur;
    MemBlk *blk;
    MemBlk *rest;
    MemBlk *end;
    MemBlk *prev;
    u32 data_sz;
    s32 blk_sz;
    s32 distance;

    if (old == 0) {
        return 0;
    }
    blk = (MemBlk *)old - 1;
    data_sz = (uptr)blk->end - (uptr)blk - MEM_HEADER;
    while (cur->kind != MEM_KIND_END && (sptr)cur < (sptr)blk->next) {
        MemBlk *next = cur->end;

        if (cur->kind == MEM_KIND_FREE && (u32)((u8 *)next - (u8 *)cur - MEM_HEADER) > data_sz) {
            end = next;
            prev = cur->next;
            memmove(cur, blk, data_sz + MEM_HEADER);
            *ptr = cur + 1;
            Sg_MemSetFree(blk);
            cur->next = prev;
            rest = (MemBlk *)((u8 *)cur + (data_sz + MEM_HEADER));
            cur->end = rest;
            Sg_MemCreateFree(0, rest, cur, end);
            Sg_MemMergeFree(blk);
            distance = (u8 *)*ptr - (u8 *)old;
            if (moved_bytes != 0) {
                *moved_bytes += data_sz;
            }
            return distance;
        }
        cur = next;
    }
    if (blk->next->kind != MEM_KIND_FREE) {
        return 0;
    }
    blk_sz = data_sz + MEM_HEADER;
    cur = Sg_MemMergeFree(blk->next);
    end = blk->end;
    prev = cur->next;
    memmove(cur, blk, blk_sz);
    rest = (MemBlk *)((u8 *)cur + blk_sz);
    *ptr = cur + 1;
    cur->next = prev;
    cur->end = rest;
    Sg_MemCreateFree(0, rest, cur, end);
    distance = (u8 *)*ptr - (u8 *)old;
    if (moved_bytes != 0) {
        *moved_bytes += data_sz;
    }
    SG_MEM_ASSERT(*ptr == cur + 1, g_SgMemMovedExpr, 1050);
    return distance;
}

void Sg_MemSetType(void *payload, int subKind)
{
    MemBlk *h = (MemBlk *)payload - 1;

    h->sub_kind = subKind;
}

void Sg_MemSetHeapTag(void *p, s32 owner)
{
    MemBlk *h = (MemBlk *)p - 1;

    h->kind = MEM_OWNER_KIND(owner);
}

/* Entries of the table that Sg_MemUsage fills. No code calls it. */
enum {
    MEM_USAGE_OTHER, MEM_USAGE_YANA, MEM_USAGE_EFFECT, MEM_USAGE_ISHI,
    MEM_USAGE_CHR_WORK, MEM_USAGE_CHR_FILE, MEM_USAGE_MOTION, MEM_USAGE_FREE,
    MEM_USAGE_CACHED, MEM_USAGE_COUNT
};

/* Bytes per use in the normal heap, headers included. Returns the size of the heap. */
void *Sg_MemUsage(s32 *bytes)
{
    MemBlk *b = g_SgMemHeaps[0].first;
    s32 use = MEM_USAGE_OTHER;
    s32 i;

    Sg_MemCheck(0, g_SgMemUsageSrcPath, 1071);
    for (i = MEM_USAGE_COUNT - 1; i >= 0; i--) {
        bytes[i] = 0;
    }
    while (b != 0) {
        switch (b->kind) {
        case MEM_KIND_END:
            use = -1;
            break;
        case MEM_KIND_FREE:
            use = MEM_USAGE_FREE;
            break;
        case MEM_OWNER_KIND(MEM_OWNER_ISHI):
            use = MEM_USAGE_ISHI;
            break;
        case MEM_OWNER_KIND(MEM_OWNER_YANA):
            use = MEM_USAGE_YANA;
            break;
        case MEM_OWNER_KIND(MEM_OWNER_SUGI):
            switch (b->sub_kind) {
            case MEM_SUGI_CHR_WORK:
                use = MEM_USAGE_CHR_WORK;
                break;
            case MEM_SUGI_CHR_FILE:
                use = MEM_USAGE_CHR_FILE;
                break;
            case MEM_SUGI_MOTION:
                use = MEM_USAGE_MOTION;
                break;
            case MEM_SUGI_CACHED:
                use = MEM_USAGE_CACHED;
                break;
            case MEM_SUGI_CHR_EFFECT:
                use = MEM_USAGE_EFFECT;
                break;
            case MEM_SUGI_OTHER:
                use = MEM_USAGE_OTHER;
                break;
            }
            break;
        case MEM_OWNER_KIND(MEM_OWNER_AKA):
        case MEM_OWNER_KIND(MEM_OWNER_EGA):
        case MEM_OWNER_KIND(MEM_OWNER_YONI):
        case MEM_OWNER_KIND(MEM_OWNER_HASE):
            use = MEM_USAGE_EFFECT;
            break;
        default:
            use = MEM_USAGE_OTHER;
            break;
        }
        if (use != -1) {
            bytes[use] += (u8 *)b->end - (u8 *)b;
        }
        b = b->end;
    }
    return g_SgMemHeaps[0].size + sizeof(MemBlk);
}

s32 Sg_MemGetMaxFree(s32 mode)
{
    MemBlk *h = g_SgMemMoveHeapStart;
    u32 max = 0;

    if (mode == 1) {
        Sg_MemRelinkHeap0();
    } else if (mode == 2) {
        while (Ch_MemMove_Over()) {
        }
        while (!Cache_OverFlow()) {
        }
    }

    while (h != 0) {
        if (h->kind == MEM_KIND_FREE) {
            u32 free = (uptr)h->end - (uptr)h - sizeof(*h);

            if (max < free) {
                max = free;
            }
        }
        h = h->end;
    }
    return max;
}

void func_0011D228(void) {
}

void Sg_MemSetStr(void *h, u8 *s, s32 v);

void *user_aligned_malloc(s32 size, u32 align, s32 owner, u8 *name, s32 line)
{
    s32 ra_save;
    u32 mask = align - 1;
    s32 kind;
    void *p;
    u32 rem;

    MIPS_STORE_RA_T7(&ra_save);
    Sg_MemSetRtAddr(ra_save);
    kind = MEM_OWNER_KIND(owner);
    p = Sg_MemGet(0, 0, kind, size, (char *)name);
    rem = (uptr)p & mask;
    if (rem != 0) {
        u32 pad = mask - rem - 0xF;
        void *tmp;

        printf(g_SgAlignedMallocDebugFmt, size, p, mask, rem, pad);
        Sg_MemFree(p, kind);
        tmp = Sg_MemGet(0, 0, kind, pad, 0);
        EE_PROTO(void (*)(void), Sg_MemDump)(HOST_ONLY(0)); /* no argument in the original */
        p = Sg_MemGet(0, 0, kind, size, (char *)name);
        Sg_MemFree(tmp, kind);
        printf(g_SgAlignedMallocResultFmt, p);
        printf(g_SgAlignedMallocNewlineStr);
    }
    Sg_MemSetStr(p, name, line);
    return p;
}

void *user_malloc(int size, int owner, const char *name, int line)
{
    char buf[0x400];
    s32 ra_save;
    void *p;

    MIPS_STORE_RA_T7(&ra_save);
    EE_PROTO(int (*)(s32), Sg_MemSetRtAddr)(ra_save); /* implicit-int cross-TU call in original file */
    sprintf(buf, g_SgMallocFileLineFmt, name != 0 ? (char *)name : g_SgMallocNoNameStr, line);
    p = Sg_MemGet(0, 0, MEM_OWNER_KIND(owner), size, buf);
    Sg_MemSetStr(p, (u8 *)name, line);
    return p;
}

void *user_mallocD(s32 size, s32 owner, u8 *name, s32 line)
{
    s32 ra_save;
    void *p;

    if (!ffx_debugmode) {
        return 0;
    }
    MIPS_STORE_RA_T7(&ra_save);
    Sg_MemSetRtAddr(ra_save);
    p = Sg_MemGet(0, 1, MEM_OWNER_KIND(owner), size, 0);
    Sg_MemSetStr(p, name, line);
    return p;
}

void *user_mallocTail(s32 size, s32 owner, u8 *name, s32 line)
{
    char buf[0x400];
    s32 ra_save;
    void *p;

    MIPS_STORE_RA_T7(&ra_save);
    EE_PROTO(int (*)(s32), Sg_MemSetRtAddr)(ra_save); /* implicit-int cross-TU call in original file */
    sprintf(buf, g_SgMallocFileLineFmt, name != 0 ? (char *)name : g_SgMallocNoNameStr, line);
    p = Sg_MemGet(1, 0, MEM_OWNER_KIND(owner), size, buf);
    Sg_MemSetStr(p, name, line);
    return p;
}

void *user_realloc(void *payload, s32 size, s32 owner)
{
    return Sg_MemRealloc(0, owner, payload, size);
}

void user_free(void *payload, s32 owner)
{
    Sg_MemFree(payload, MEM_OWNER_KIND(owner));
}

#ifndef FFX_PARTIAL_EE
s32 g_SgMemErrorIgnore PAL_DATA("sg_mem_ignore") = 0;

/* The OPM heap dump indexes these labels by block kind. PAL retains the
 * table even though the detailed block diagnostics were compiled out. */
extern char g_SgMemOwnerFree[], g_SgMemOwnerAka[], g_SgMemOwnerEga[], g_SgMemOwnerToni[], g_SgMemOwnerYoni[];
extern char g_SgMemOwnerKata[], g_SgMemOwnerMasa[], g_SgMemOwnerSugi[], g_SgMemOwnerNari[], g_SgMemOwnerHase[];
extern char g_SgMemOwnerThas[], g_SgMemOwnerSasa[], g_SgMemOwnerYana[], g_SgMemOwnerIshi[], g_SgMemOwnerBlank[];
char *g_SgMemOwnerNames[16] PAL_DATA("sg_mem_owners") = {
    g_SgMemOwnerFree, g_SgMemOwnerAka, g_SgMemOwnerEga, g_SgMemOwnerToni,
    g_SgMemOwnerYoni, g_SgMemOwnerKata, g_SgMemOwnerMasa, g_SgMemOwnerSugi,
    g_SgMemOwnerNari, g_SgMemOwnerHase, g_SgMemOwnerThas, g_SgMemOwnerSasa,
    g_SgMemOwnerYana, g_SgMemOwnerIshi, g_SgMemOwnerBlank, g_SgMemOwnerBlank
};
#endif
