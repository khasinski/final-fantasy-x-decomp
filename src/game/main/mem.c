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

void Sg_MemSetRtAddr(s32 a);

#define MEM_DEBUG_NAME_TABLE ((char (*)[0x20])0x05FB0000)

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
        p = (u8 *)MEM_DEBUG_NAME_TABLE[0x7FF];
        for (i = 0x7FF; i >= 0; i--) {
            *p = 0;
            p -= 0x20;
        }
    }
}

void Sg_MemClearStr(void *p) {
    R0Blk *hdr = (R0Blk *)p - 1;
    u32 w8;

    if ((ffx_debugmode != 0) && (p != 0)) {
        w8 = hdr->info;
        if (w8 & 0x07FF0000) {
            ((u8 *)MEM_DEBUG_NAME_TABLE)[(w8 >> 11) & 0xFFE0] = 0;
            hdr->info &= 0xF800FFFF;
        }
    }
}

char *Sg_MemGetStr(void *p)
{
    R0Blk *b = (R0Blk *)p - 1;
    u32 v;
    u32 off;

    if (ffx_debugmode == 0) {
        return g_SgMemEmptyName;
    }
    if (p == 0) {
        return g_SgMemEmptyName;
    }
    v = b->info;
    if ((v & 0x07FF0000) == 0) {
        return g_SgMemEmptyName;
    }
    off = (v >> 11) & 0xFFE0;
    v = 0x05FB0000;
    return (char *)(uptr)(off | v);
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
    R0Blk *hdr = (R0Blk *)p - 1;
    u8 *rname = name;
    s32 idx = 0;
    int i; /* separator behind the file name, then the slot */
    char (*table)[0x20] = MEM_DEBUG_NAME_TABLE;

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
        if ((hdr->info & 0x07FF0000) != 0) {
            memset((void *)((((u32)hdr->info >> 11) & 0xFFE0) | (uptr)table), 0, 0x20);
            strncpy(table[((MemBlk *)hdr)->name_idx], buf, 0x1F);
            table[((MemBlk *)hdr)->name_idx][0x1F] = 0;
            idx = ((u32)hdr->info >> 16) & 0x7FF;
        } else {
            i = 1;
            do {
                if (table[i][0] == 0) {
                    memset(table[i], 0, 0x20);
                    idx = i;
                    strncpy(table[i], buf, 0x1F);
                    table[i][0x1F] = 0;
                    break;
                }
                i++;
            } while (i < 0x800);
        }
    }
    ((MemBlk *)hdr)->name_idx = idx;
}

void Sg_MemSetCurrentAddr(void *a)
{
    s32 ra_save;
    MemBlk *hdr = (MemBlk *)a - 1;

    if (a != 0) {
        MIPS_STORE_RA_T7(&ra_save);
        Sg_MemSetRtAddr(ra_save);
        hdr->pc = g_SgMemRtAddr;
    }
}

/* Outside OPM both flags are only written: 0 or 1 by the program, Sg_MemSetFast also takes a value from a script. */
void Sg_MemSetCheck(u8 v)
{
    g_SgMemCheck = v;
}

void Sg_MemSetFast(int v)
{
    g_SgMemFast = v;
}

void Sg_MemInit(int id, uptr start, uptr end)
{
    R0Heap *h = &g_SgMemHeaps[id];
    MemBlk *first;
    MemBlk *last;
    s8 active = 1;

    SG_MEM_TRACE(g_SgMemHeapRangeFmt, start, end);
    start &= ~3;
    end &= ~3;
    h->p08 = (u8 *)(end - start);
    first = (MemBlk *)start;
    end -= 0x10;
    h->first = first;
    h->last = (MemBlk *)end;
    h->id = id;
    *(u_long128 *)first = 0;
    first->end = (MemBlk *)end;
    first->next = 0;
    first->kind = 0;
    first->heap_id = id;
    last = h->last;
    *(u_long128 *)last = 0;
    last->next = first;
    last->end = 0;
    last->kind = 0xF;
    last->heap_id = id;
    h->flag01 = active;
    h->b00 = 0;
    h->free_min = h->first;
}

void Sg_MemSetup(void)
{
    g_SgMemAlignMask = 0;
    g_SgMemHeaps->flag01 = 0;
    g_SgMemHeaps[1].flag01 = 0;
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
    Sg_MemSetMoveHeapStartAddr(g_SgMemHeaps->first);
}

int Sg_MemGetSize(u8 *p)
{
    if (p == 0) {
        return 0;
    }
    return (u8 *)((R0Blk *)p - 1)->end - p;
}

void Sg_MemFill(R0Blk *b, u32 v)
{
    int n = ((uptr)b->end - (uptr)b - sizeof(R0Blk)) >> 4;
    u32 *q = (u32 *)(b + 1);

    while (n-- != 0) {
        q[3] = v;
        q[2] = v;
        q[1] = v;
        q[0] = v;
        q += 4;
    }
}

void Sg_MemSetErrorIgnore(s32 v)
{
    g_SgMemErrorIgnore = v;
}

void Ch_MemRelinkBack(R0Heap *h)
{
    R0Blk *b = (R0Blk *)h->first;

    while ((b->flags & 0xF) != 0xF) {
        while ((b->flags & 0xF) == 0 && (b->end->flags & 0xF) == 0) {
            b->end = b->end->end;
        }
        b->end->next = b;
        b = b->end;
    }
    h->b00 = 0;
}

void Sg_MemRelinkHeap0(void)
{
    Ch_MemRelinkBack(&g_SgMemHeaps[0]);
}

void Sg_MemSetRtAddr(s32 a)
{
    g_SgMemRtAddr = ((a - 8) >> 2) & 0x7FFFFF;
}

int Sg_MemCheckMCB(R0Blk *b)
{
    u32 flags = b->flags;
    R0Heap *h = &g_SgMemHeaps[(flags >> 27) & 3];

    if ((sptr)b < (sptr)h->first) {
        SG_MEM_TRACE(g_SgMemBlockLowFmt, b, h->first);
        return -1;
    }
    if ((sptr)h->last < (sptr)b) {
        SG_MEM_TRACE(g_SgMemBlockHighFmt, b, h->last, (flags >> 27) & 3);
        return -2;
    }
    if ((sptr)b->end < (sptr)h->first && (flags & 0xF) != 0xF) {
        SG_MEM_TRACE(g_SgMemNextLowFmt, b->end, h->first);
        return -3;
    }
    if ((sptr)h->last < (sptr)b->end) {
        SG_MEM_TRACE(g_SgMemNextHighFmt, b->end, h->last);
        return -4;
    }
    if ((sptr)b->next < (sptr)h->first && b->next != 0) {
        SG_MEM_TRACE(g_SgMemPrevLowFmt, ((MemBlk *)b)->kind, ((MemBlk *)b)->heap_id, b, b->next, h->first);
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
    R0Heap *h = &g_SgMemHeaps[0];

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
    return Sg_MemCheckMCB((R0Blk *)p - 1);
}

void _Sg_MemCheckMCBerr(R0Blk *b)
{
    int v = Sg_MemCheckMCB(b);

    if (v) {
        yiAssert(0, g_SgMemCheckMcbAssertName, g_SgMemMcbBrokenFmt, v);
    }
}

void Sg_MemErrMCB(R0Blk *blk, char *msg, int line)
{
    SG_MEM_TRACE(g_SgMemSeparator);
    SG_MEM_TRACE(g_SgMemErrorFmt, msg, line);
    Sg_MemDumpMCB(blk, 0);
    SG_MEM_TRACE(g_SgMemSeparator);
    _Sg_MemDump(&g_SgMemHeaps[(blk->flags >> 27) & 3]);
}

u16 Sg_MemGetSum(R0Blk *b)
{
    int n = ((uptr)b->end - (uptr)b - sizeof(R0Blk)) >> 1;
    u16 *q = (u16 *)(b + 1);
    u16 sum = 0;

    while (n--) {
        sum += *q++;
    }
    return sum;
}

void Sg_MemCheckHeap(struct R0Heap *h, void *file, s32 line)
{
    R0Heap *heap = h;
    MemBlk *blk = heap->first;

    if (heap->flag01 != 0 && blk != 0) {
        do {
            if (blk->chk) {
                if (blk->sum != Sg_MemGetSum((R0Blk *)blk)) {
                    SG_MEM_TRACE(g_SgMemManagerErrorFmt, file, line);
                    SG_MEM_TRACE(g_SgMemChecksumMsg);
                    Sg_MemDumpMCB((R0Blk *)blk, 0);
                    SG_MEM_TRACE(g_SgMemErrorEnd);
                    Ch_FunctionHistoryDump();
                    _Sg_MemDump(&g_SgMemHeaps[blk->heap_id]);
                    SG_MEM_TRACE(g_SgMemManagerError2Fmt, file, line);
                    SG_MEM_TRACE(g_SgMemChecksumMsg2);
                    Sg_MemDumpMCB((R0Blk *)blk, 0);
                    SG_MEM_TRACE(g_SgMemErrorEnd2);
                    yiAssert(0, g_SgMemCheckHeapAssertName, g_SgMemChecksumErrorMsg);
                }
            }
            if (blk->end != 0) {
                int error = Sg_MemCheckMCB((R0Blk *)blk->end);

                if (error != 0) {
                    SG_MEM_TRACE(g_SgMemManagerNextFmt, file, line);
                    SG_MEM_TRACE(g_SgMemNextBrokenFmt, error);
                    Sg_MemDumpMCB((R0Blk *)blk, 0);
                    SG_MEM_TRACE(g_SgMemErrorEnd);
                    Ch_FunctionHistoryDump();
                    _Sg_MemDump(&g_SgMemHeaps[blk->heap_id]);
                    SG_MEM_TRACE(g_SgMemManagerErrorFmt, file, line);
                    SG_MEM_TRACE(g_SgMemNextBrokenFmt, error);
                    Sg_MemDumpMCB((R0Blk *)blk, 0);
                    SG_MEM_TRACE(g_SgMemErrorEnd);
                    yiAssert(0, g_SgMemCheckHeapAssertName, g_SgMemBrokenMsg);
                }
            }
            blk = blk->end;
        } while (blk != 0);
    }
}

void Sg_MemCheck(s32 a, void *b, s32 c)
{
    Sg_MemCheckHeap(&g_SgMemHeaps[a], b, c);
}

#ifdef FFX_TARGET_OPM
void Sg_MemPrintBlock(R0Blk *blk, char *label)
{
    if (blk != 0) {
        DebugPrintf(g_SgMemBlockFmt, label ? label : g_SgMemEmptyName, blk, blk->next, blk->end,
                    (u8 *)blk->end - (u8 *)blk - sizeof(*blk), blk->flags & 0xF);
    } else {
        DebugPrintf(g_SgMemNullBlockFmt, label);
    }
}
#else
void func_0011C340(void) {
}
#endif

void Sg_MemSetAlign(int a)
{
#ifdef FFX_TARGET_OPM
    if (a != 0 && a < 64) {
        DebugPrintf(g_SgMemAlignErrorFmt, a);
    }
#endif
    g_SgMemAlignMask = a - 1;
}

void *Sg_MemGet(s32 from_tail, s32 heap_id, s32 kind, s32 size, void *name)
{
    R0Heap *h;
    MemBlk *blk;
    MemBlk *new_blk;
    s32 free_sz;
    u32 aligned_sz;
    s32 rem;
    int min_rem;

    h = &g_SgMemHeaps[heap_id];
    min_rem = 0x10;
    if (name == 0) {
        name = g_SgMemEmptyName;
    }
    if (h->b00 != 0) {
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
            while (blk->kind != 0) {
                blk = blk->next;
                if (blk == 0) {
                    goto not_found; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
            }
            free_sz = (u8 *)blk->end - (u8 *)blk - 0x10;
            rem = free_sz - aligned_sz;
            if (rem == min_rem) {
                goto alloc_found; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            if (rem > min_rem) {
                MemBlk *end;
                new_blk = (MemBlk *)((u8 *)blk + rem);
                memset(new_blk, 0, 0x10);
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

            while (blk->kind != 0) {
                blk = blk->end;
                if (blk == 0) {
                    goto not_found; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
            }
            end = blk->end;
            pad = 0;
            free_sz = (u8 *)end - (u8 *)blk - 0x10;
            if (g_SgMemAlignMask != 0) {
                u32 mis = ((uptr)blk + 0x10) & g_SgMemAlignMask;
                if (mis != 0) {
                    pad = g_SgMemAlignMask + 1 - mis;
                }
            }
            rem = free_sz - (aligned_sz + pad);
            if (rem >= 0x10) {
                if (pad != 0) {
                    MemBlk *b = (MemBlk *)((u8 *)blk + pad);
                    memset(b, 0, 0x10);
                    blk->end->next = b;
                    b->end = blk->end;
                    b->next = blk;
                    blk->end = b;
                    blk = b;
                }
                if (rem != min_rem) {
                    MemBlk *b = (MemBlk *)((u8 *)blk + (aligned_sz + 0x10));
                    memset(b, 0, 0x10);
                    if (blk == h->free_min) {
                        h->free_min = b;
                    }
                    blk->end->next = b;
                    b->end = blk->end;
                    b->next = blk;
                    blk->end = b;
                    b->heap_id = heap_id;
                    b->kind = 0;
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
        Sg_MemFill((R0Blk *)blk, 0xDDDDDDDD);
    }
#endif
    g_SgMemErrorIgnore = 0;
    return blk + 1;
}

void *Sg_MemRealloc(s32 a, s32 b, void *c, s32 d) {
    R0Blk *end;
    u32 aligned_sz;
    u32 cur_sz;
    R0Blk *hdr;
    void *new_ptr;

    if (c == 0) {
        return Sg_MemGet(0, a, 0xE, d, 0);
    }
    hdr = (R0Blk *)c - 1;
    d += 0xF;
    aligned_sz = d & 0xFFFFFFF0;
    _Sg_MemCheckMCBerr(hdr);
    end = hdr->end;
    cur_sz = ((u8 *)end - (u8 *)hdr) - 0x10;
    if (cur_sz == aligned_sz) {
        return c;
    }
    if (aligned_sz < cur_sz) {
        Sg_MemCreateFree((hdr->flags >> 27) & 3, (R0Blk *)((u8 *)hdr + (aligned_sz + 0x10)), hdr, end);
        return c;
    }
    new_ptr = Sg_MemGet(0, a, hdr->flags & 0xF, (s32)aligned_sz, 0);
    memcpy(new_ptr, c, (s32)cur_sz);
    Sg_MemFree(c, hdr->flags & 0xF);
    return new_ptr;
}

void Sg_MemSetSumCheck(u8 *p, int f)
{
    R0Blk *b = (R0Blk *)p - 1;
    u32 bit = (f & 1) << 26;

    b->flags = (b->flags & ~0x4000000) | bit;
    if (f) {
        ((MemBlk *)b)->sum = Sg_MemGetSum(b);
    }
}

void Sg_MemSetFree(R0Blk *arg0)
{
    MemBlk *b = (MemBlk *)arg0;
    R0Heap *h = &g_SgMemHeaps[b->heap_id];

    b->kind = 0;
    b->pc = 0;
    b->chk = 0;
    b->top = 0;
    b->sub_kind = 0;
    b->name_idx = 0;
    b->sum = 0;
    if ((uptr)b < (uptr)h->free_min) {
        h->free_min = b;
    }
    h->b00 = 1;
}

R0Blk *Sg_MemMergeFree(R0Blk *b)
{
    if ((b->flags & 0xF) != 0) {
        return b;
    }
    while ((b->next->flags & 0xF) == 0) {
        b = b->next;
    }
    SG_MEM_ASSERT((b->flags & 0xF) == 0, g_SgMemFreeExpr, 687);
    while ((b->flags & 0xF) == 0 && (b->end->flags & 0xF) == 0) {
        b->end = b->end->end;
    }
    b->end->next = b;
    return b;
}

void Sg_MemCreateFree(int idx, R0Blk *arg1, R0Blk *arg2, R0Blk *arg3)
{
    MemBlk *b = (MemBlk *)arg1;
    MemBlk *prev = (MemBlk *)arg2;
    MemBlk *next = (MemBlk *)arg3;
    R0Heap *h = &g_SgMemHeaps[idx];

    SG_MEM_ASSERT(b != prev, g_SgMemNotPrevExpr, 697);
    SG_MEM_ASSERT(b != next, g_SgMemNotNextExpr, 698);
    SG_MEM_ASSERT(prev != next, g_SgMemDistinctExpr, 699);
    SG_MEM_ASSERT((sptr)b > (sptr)prev, g_SgMemAbovePrevExpr, 700);
    SG_MEM_ASSERT((sptr)b < (sptr)next, g_SgMemBelowNextExpr, 701);
    SG_MEM_ASSERT((sptr)prev < (sptr)next, g_SgMemInOrderExpr, 702);
    memset(b, 0, 0x10);
    b->heap_id = idx;
    b->end = next;
    b->next = prev;
    prev->end = b;
    b->end->next = b;
    Sg_MemSetFree(arg1);
    Sg_MemMergeFree(arg1);
    h->b00 = 0;
}

s32 Sg_MemIsFree(void *p)
{
    R0Blk *h = (R0Blk *)p - 1;

    if (p == 0) {
        return 0;
    }
    return (h->flags & 0xF) == 0;
}

void Sg_MemFree(void *a, s32 kind)
{
    R0Blk *blk = (R0Blk *)a - 1;

    if (a != 0) {
        if ((blk->flags & 0xF) == 0) {
            Sg_MemErrMCB(blk, g_SgMemAlreadyFreeMsg, 0);
        }
        SG_MEM_ASSERT((blk->flags & 0xF) != 0, g_SgMemInUseExpr, 742);
        SG_MEM_ASSERT(!Sg_MemCheckMCB(blk), g_SgMemValidExpr, 744);
        if ((blk->flags & 0xF) != kind && (blk->flags & 0xF) != 0xE && kind != -1) {
            Sg_MemErrMCB(blk, g_SgMemOwnerDiffersMsg, 0);
        }
        Sg_MemClearStr(a);
#ifdef FFX_TARGET_OPM
        if (ffx_debugmode && !SG_MEM_FAST) {
            Sg_MemFill(blk, 0x11111111);
        }
#endif
        Sg_MemSetFree(blk);
    }
}

void Sg_MemDumpFile(s32 *p, s32 a)
{
    if (ffx_debugmode != 0) {
        Sg_PcWrite(p, (sptr)((R0Blk *)p - 1)->end - (sptr)p, a);
    }
}

void Sg_MemDumpMCB(R0Blk *h, s32 idx)
{
#ifdef FFX_TARGET_OPM
    MemBlk *blk = (MemBlk *)h;
    char *name;

    DebugPrintf(g_SgMemDumpPtrFmt, idx, h + 1);
    if (blk->kind == 0xF) {
        DebugPrintf(g_SgMemDumpBlank);
    } else {
        DebugPrintf(g_SgMemDumpSizeFmt, (u8 *)h->end - (u8 *)h - sizeof(*h), blk->chk ? '*' : ' ');
        DebugPrintf(g_SgMemOwnerNames[blk->kind]);
    }
    switch (blk->kind) {
    case 0:
        DebugPrintf(g_SgMemDumpFree);
        break;
    case 0xF:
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
    s32 k = h->flags & 0xF;

    if (k != 0 && k != 0xF) {
        Sg_MemGetStr(h + 1);
    }
#endif
}

void _Sg_MemDump(void *heap)
{
    R0Heap *h = heap;
    R0Blk *block = (R0Blk *)h->first;
    int index;

    if (h->b00 != 0) {
        Ch_MemRelinkBack(h);
    }
    SG_MEM_TRACE(g_SgMemDumpHeader);
    index = 0;
    if (block != 0) {
        do {
            if ((u32)((char *)block->end - (char *)block - sizeof(R0Blk)) >= 0x40U || (block->flags & 0xF)) {
                Sg_MemDumpMCB(block, index);
            }
            block = block->end;
            index++;
        } while (block != 0);
    }
    SG_MEM_TRACE(g_SgMemDumpFooter);
}

int Sg_MemDump(int a)
{
    switch (a) {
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

void *Sg_MemCache_SerchFree(void *mem)
{
    R0Blk *blk = (R0Blk *)mem - 1;
    R0Blk *p = g_SgMemHeap0Last;

    while (p != blk) {
        if ((p->flags & 0xF) == 0) {
            u32 ps = (u32)((u8 *)p->end - (u8 *)p) - 16;
            u32 bs = (u32)((u8 *)blk->end - (u8 *)blk) - 16;

            if (bs < ps) {
                return p + 1;
            }
        }
        p = p->next;
    }
    return 0;
}

void *Sg_MemCache_SlideNextFree(void *mem)
{
    R0Blk *hdr = ((R0Blk *)mem) - 1;
    R0Blk *nxt = hdr->end;
    R0Blk *after;
    R0Blk *dst;
    R0Blk *prev;
    s32 n;

    if ((nxt->flags & 0xF) != 0) {
        return mem;
    }
    after = nxt->end;
    n = (u8 *)nxt - (u8 *)hdr;
    dst = (R0Blk *)(((u8 *)after - (n - 0x10)) - 0x10);
    memmove(dst, hdr, n);
    dst->end = after;
    dst->next = hdr;
    hdr->end = dst;
    after->next = dst;
    prev = hdr->next;
    if ((prev->flags & 0xF) == 0) {
        prev->end = hdr->end;
    } else {
        Sg_MemSetFree(hdr);
    }
    return dst + 1;
}

void *Sg_MemCache_MoveToFree(void *a, void *b)
{
    R0Blk *ha = (R0Blk *)a - 1;
    R0Blk *hb = (R0Blk *)b - 1;
    s32 nb = (u8 *)hb->end - (u8 *)hb;

    a = (u8 *)a + (((u8 *)ha->end - (u8 *)ha) - nb - 0x10);
    memmove(a, hb, nb);
    Sg_MemSetFree(hb);
    ((R0Blk *)a)->end = ha->end;
    ha->end->next = (R0Blk *)a;
    ha->end = (R0Blk *)a;
    ((R0Blk *)a)->next = ha;
    return (R0Blk *)a + 1;
}

void Sg_MemSetMoveHeapStartAddr(void *p)
{
    if (p != 0) {
        g_SgMemMoveCur = (R0Blk *)p - 1;
    } else {
        g_SgMemMoveCur = g_SgMemMoveHeapStart;
    }
}

/* Move into an earlier free block or grow into the preceding free space. */
s32 Sg_MemMoveWork(void **ptr, s32 *moved_bytes)
{
    R0Blk *ne;
    void *orig = *ptr;
    R0Blk *cur = g_SgMemMoveCur;
    R0Blk *blk;
    R0Blk *end_blk;
    R0Blk *prev_blk;
    u32 data_sz;
    s32 blk_sz;
    s32 ret;

    if (orig == 0) {
        return 0;
    }
    blk = (R0Blk *)orig - 1;
    {
        R0Blk *end = blk->end;
        u32 sz = (uptr)end - (uptr)blk;
        data_sz = sz - 0x10;
        while ((cur->flags & 0xF) != 0xF && (sptr)cur < (sptr)blk->next) {
            R0Blk *next = cur->end;
            if ((cur->flags & 0xF) == 0 && (u32)((u8 *)next - (u8 *)cur - 0x10) > data_sz) {
                R0Blk *new_end;
                end_blk = next;
                prev_blk = cur->next;
                memmove(cur, blk, data_sz + 0x10);
                {
                    R0Blk *p1 = cur + 1;
                    *ptr = p1;
                }
                Sg_MemSetFree(blk);
                cur->next = prev_blk;
                {
                    ne = (R0Blk *)((u8 *)cur + (data_sz + 0x10));
                    new_end = ne;
                }
                cur->end = new_end;
                Sg_MemCreateFree(0, new_end, cur, end_blk);
                Sg_MemMergeFree(blk);
                ret = (u8 *)*ptr - (u8 *)orig;
                if (moved_bytes != 0) {
                    *moved_bytes += data_sz;
                }
                return ret;
            }
            cur = next;
        }
    }
    if ((blk->next->flags & 0xF) != 0) {
        return 0;
    }
    blk_sz = data_sz + 0x10;
    cur = Sg_MemMergeFree(blk->next);
    end_blk = blk->end;
    prev_blk = cur->next;
    memmove(cur, blk, blk_sz);
    {
        ne = (R0Blk *)((u8 *)cur + blk_sz);
        *ptr = cur + 1;
        cur->next = prev_blk;
        cur->end = ne;
        Sg_MemCreateFree(0, ne, cur, end_blk);
    }
    ret = (u8 *)*ptr - (u8 *)orig;
    if (moved_bytes != 0) {
        *moved_bytes += data_sz;
    }
    SG_MEM_ASSERT(*ptr == cur + 1, g_SgMemMovedExpr, 1050);
    return ret;
}


void Sg_MemSetType(void *payload, int subKind)
{
    R0Blk *h = (R0Blk *)payload - 1;

    h->info = (h->info & 0x7FFFFFF) | ((u32)subKind << 27);
}

void Sg_MemSetHeapTag(void *p, s32 v)
{
    R0Blk *h = (R0Blk *)p - 1;

    h->flags = ((s32)h->flags & ~0xF) | ((v + 1) & 0xF);
}

void *Sg_MemUsage(s32 *tab)
{
    R0Blk *b = (R0Blk *)g_SgMemHeaps[0].first;
    s32 kind = 0;
    s32 i;

    Sg_MemCheck(0, g_SgMemUsageSrcPath, 0x42F);
    for (i = 8; i >= 0; i--) {
        tab[i] = 0;
    }
    while (b != 0) {
        switch (b->flags & 0xF) {
        case 15:
            kind = -1;
            break;
        case 0:
            kind = 7;
            break;
        case 13:
            kind = 3;
            break;
        case 12:
            kind = 1;
            break;
        case 7:
            switch (b->info >> 27) {
            case 1:
                kind = 4;
                break;
            case 2:
                kind = 5;
                break;
            case 3:
                kind = 6;
                break;
            case 4:
                kind = 8;
                break;
            case 5:
                kind = 2;
                break;
            case 0:
                kind = 0;
                break;
            }
            break;
        case 1:
        case 2:
        case 4:
        case 9:
            kind = 2;
            break;
        default:
            kind = 0;
            break;
        }
        if (kind != -1) {
            tab[kind] += (u8 *)b->end - (u8 *)b;
        }
        b = b->end;
    }
    return g_SgMemHeaps[0].p08 + 0x10;
}

s32 Sg_MemGetMaxFree(s32 mode)
{
    R0Blk *h = g_SgMemMoveHeapStart;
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
        if ((h->flags & 0xF) == 0) {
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

void *user_aligned_malloc(s32 size, u32 align, s32 heap, u8 *name, s32 line)
{
    s32 ra_save;
    u32 mask = align - 1;
    s32 heap1;
    void *p;
    u32 rem;

    MIPS_STORE_RA_T7(&ra_save);
    Sg_MemSetRtAddr(ra_save);
    heap1 = heap + 1;
    p = Sg_MemGet(0, 0, heap1, size, (char *)name);
    rem = (uptr)p & mask;
    if (rem != 0) {
        u32 pad = mask - rem - 0xF;
        void *tmp;

        printf(g_SgAlignedMallocDebugFmt, size, p, mask, rem, pad);
        Sg_MemFree(p, heap1);
        tmp = Sg_MemGet(0, 0, heap1, pad, 0);
        EE_PROTO(void (*)(void), Sg_MemDump)(HOST_ONLY(0)); /* no argument in the original */
        p = Sg_MemGet(0, 0, heap1, size, (char *)name);
        Sg_MemFree(tmp, heap1);
        printf(g_SgAlignedMallocResultFmt, p);
        printf(g_SgAlignedMallocNewlineStr);
    }
    Sg_MemSetStr(p, name, line);
    return p;
}

void *user_malloc(int size, int heap, const char *name, int line)
{
    char buf[0x400];
    s32 ra_save;
    void *p;

    MIPS_STORE_RA_T7(&ra_save);
    EE_PROTO(int (*)(s32), Sg_MemSetRtAddr)(ra_save); /* implicit-int cross-TU call in original file */
    sprintf(buf, g_SgMallocFileLineFmt, name != 0 ? (char *)name : g_SgMallocNoNameStr, line);
    p = Sg_MemGet(0, 0, heap + 1, size, buf);
    Sg_MemSetStr(p, (u8 *)name, line);
    return p;
}

void *user_mallocD(s32 size, s32 align, u8 *name, s32 line)
{
    s32 ra_save;
    void *p;

    if (!ffx_debugmode) {
        return 0;
    }
    MIPS_STORE_RA_T7(&ra_save);
    Sg_MemSetRtAddr(ra_save);
    p = Sg_MemGet(0, 1, align + 1, size, 0);
    Sg_MemSetStr(p, name, line);
    return p;
}

void *user_mallocTail(s32 size, s32 heap, u8 *name, s32 line)
{
    char buf[0x400];
    s32 ra_save;
    void *p;

    MIPS_STORE_RA_T7(&ra_save);
    EE_PROTO(int (*)(s32), Sg_MemSetRtAddr)(ra_save); /* implicit-int cross-TU call in original file */
    sprintf(buf, g_SgMallocFileLineFmt, name != 0 ? (char *)name : g_SgMallocNoNameStr, line);
    p = Sg_MemGet(1, 0, heap + 1, size, buf);
    Sg_MemSetStr(p, name, line);
    return p;
}

void *user_realloc(void *a, s32 b, s32 c)
{
    return Sg_MemRealloc(0, c, a, b);
}

void user_free(void *payload, s32 heap)
{
    Sg_MemFree(payload, heap + 1);
}

#ifndef FFX_PARTIAL_EE
s32 g_SgMemErrorIgnore PAL_DATA("sg_mem_ignore") = 0;

/* The OPM heap dump indexes these labels by block kind. PAL retains the
 * table even though the detailed block diagnostics were compiled out. */
extern char D_00569B50[], D_00569B48[], D_00569B40[], D_00569B38[], D_00569B30[];
extern char D_00569B28[], D_00569B20[], D_00569B18[], D_00569B10[], D_00569B08[];
extern char D_00569B00[], D_00569AF8[], D_00569AF0[], D_00569AE8[], D_00569AE0[];
char *g_SgMemOwnerNames[16] PAL_DATA("sg_mem_owners") = {
    D_00569B50, D_00569B48, D_00569B40, D_00569B38,
    D_00569B30, D_00569B28, D_00569B20, D_00569B18,
    D_00569B10, D_00569B08, D_00569B00, D_00569AF8,
    D_00569AF0, D_00569AE8, D_00569AE0, D_00569AE0
};
#endif
