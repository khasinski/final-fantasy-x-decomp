/* tu_017 0x110cd8-0x111b50: medium; cache (config/tu_map.tsv) */
/* Cache of loaded character files, up to 100 entries: kind 1 is character data, kind 2 is a motion group. ch_data.c
 * enters a file when its read starts; entries in use are kept, and when memory runs out mem.c frees the unused entry
 * with the lowest age. Cache_SweepBG, called every frame by Sg_MainLoop, moves one block at a time to close gaps and
 * has the characters' pointers corrected. */
#include "ffx/source_lines.h"
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/chr_fx_slot.h"

extern char g_CacheSrcPath[];

#ifdef FFX_TARGET_OPM
#include "ch_func_check.h"

extern char g_CacheEntryFmt[], g_CacheDumpTitle[], g_CacheDumpEnd[], g_CacheNewline[];
extern char g_CacheEntryChr[], g_CacheEntryMot[], g_CacheEntryMap[], g_CacheEntryBgm[];
extern char g_CacheOverflowMsg[], g_CacheOverflowFmt[];
extern char g_CacheOverflowChr[], g_CacheOverflowMot[], g_CacheOverflowMap[], g_CacheOverflowBgm[];
#define g_CacheSource g_CacheSrcPath
extern char g_CacheDisposeExpr[], g_CacheDisposeError[], g_CacheDisposeAllError[];
extern char g_CacheSlideFmt[], g_CacheMoveFmt[], g_CacheAtBg[];
#endif

void Cache_DumpEntryStub(CacheEntry *h) {
#ifdef FFX_TARGET_OPM
    if (h->payload != 0) {
        DebugPrintf(g_CacheEntryFmt, h->payload, Sg_MemGetSize(h->payload), h->inUse, h->state.b.age,
                    h->state.b.wait, h->notYet, ch_create_name(h->id), h->id >> 16);
        switch (h->kind) {
        case 1:
            DebugPrintf(g_CacheEntryChr);
            break;
        case 2:
            DebugPrintf(g_CacheEntryMot);
            break;
        case 3:
            DebugPrintf(g_CacheEntryMap);
            break;
        case 4:
            DebugPrintf(g_CacheEntryBgm);
            break;
        }
        DebugPrintf(g_CacheNewline);
    }
#endif
}

void Cache_Dump(const char *title)
{
    int i;

#ifdef FFX_TARGET_OPM
    DebugPrintf(g_CacheDumpTitle, title);
#endif
    for (i = 0; i < 100; i++) {
        Cache_DumpEntryStub(g_CacheHandleList[i]);
    }
#ifdef FFX_TARGET_OPM
    DebugPrintf(g_CacheDumpEnd);
#endif
}

/* DEBT(TYPE): global type guessed from the access width only */
void func_00110D28(s32 v)
{
    D_0057F5E0 = v;
}

void Cache_FreeEntry(void *p)
{
    CacheEntry *h = p;

    h->id = -1;
    user_free(h->payload, MEM_OWNER_SUGI);
    h->payload = 0;
}

void Cache_SweepBGAll(void);

s32 Cache_OverFlow(void)
{
    s32 i;
    CacheEntry *h;
    s32 min_st = 100;
    s32 min_wC = 0xFFFFFFF;
    CacheEntry *best = 0;

    for (i = 0; i < 100; i++) {
        h = g_CacheHandleList[i];
        if (h->payload != 0) {
            if (h->notYet == 0) {
                if (h->inUse == 0) {
                    if ((h->state.w & 7) != 7) {
                        if (h->state.b.age < min_st) {
                            best = h;
                            min_st = h->state.b.age;
                        }
                        if (h->state.b.age == min_st && (s32)DISC_ADDR(h->payload) < min_wC) {
                            best = h;
                            min_wC = (s32)DISC_ADDR(h->payload);
                        }
                    }
                }
            }
        }
    }
    if (best == 0) {
        return 1;
    }
#ifdef FFX_TARGET_OPM
    DebugPrintf(g_CacheOverflowMsg);
    switch (best->kind) {
    case 1:
        DebugPrintf(g_CacheOverflowChr);
        break;
    case 2:
        DebugPrintf(g_CacheOverflowMot);
        break;
    case 3:
        DebugPrintf(g_CacheOverflowMap);
        break;
    case 4:
        DebugPrintf(g_CacheOverflowBgm);
        break;
    }
    DebugPrintf(g_CacheOverflowFmt, ch_create_name(best->id), best->id >> 16);
#endif
    Cache_FreeEntry(best);
    Cache_SweepBGAll();
    return 0;
}

s32 Cache_Dispose(s32 kind, s32 id, s32 force)
{
    int i;
    CacheEntry *h;

    for (i = 0; i < 100; i++) {
        h = g_CacheHandleList[i];
        if (h->payload != 0 && h->id == id && h->kind == kind) {
            if (h->inUse != 0 && force != 0) {
                return -1;
            }
#ifdef FFX_TARGET_OPM
            CH_ASSERT(g_Cache, !h->inUse, g_CacheDisposeExpr, 151, g_CacheDisposeError);
#endif
            Cache_FreeEntry(h);
            return 0;
        }
    }
    return 1;
}

void Cache_DisposeAll(s32 kind, s32 force)
{
    int i;
    CacheEntry *h;

    for (i = 0; i < 100; i++) {
        h = g_CacheHandleList[i];
        if (h->payload != 0 && h->kind == kind && (h->inUse == 0 || force == 0)) {
#ifdef FFX_TARGET_OPM
            CH_ASSERT(g_Cache, !h->inUse, g_CacheDisposeExpr, 171, g_CacheDisposeAllError);
#endif
            Cache_FreeEntry(h);
        }
    }
}

void Cache_Clear(void)
{
    s32 i;

    for (i = 0; i < 100; i++) {
        CacheEntry *h = g_CacheHandleList[i];

        if (h->payload && h->inUse == 0) {
            Cache_FreeEntry(h);
        }
    }
    Cache_SweepBGAll();
}

void Cache_ClearFast(void)
{
    s32 i;
    CacheEntry *h;

    for (i = 0; i < 100; i++) {
        h = g_CacheHandleList[i];
        if (h->payload != 0 && h->inUse == 0 && (h->state.w & 7) != 5 && (h->state.w & 7) != 7) {
            Cache_FreeEntry(h);
        }
    }
    Cache_SweepBGAll();
}

int Cache_ToTop(int kind, int id)
{
    s32 i, j;
    CacheEntry *h;

    for (i = 0; i < 100; i++) {
        h = g_CacheHandleList[i];
        if (h->payload != 0 && h->id == id && h->kind == kind) {
            for (j = i; j < 99; j++) {
                g_CacheHandleList[j] = g_CacheHandleList[j + 1];
            }
            g_CacheHandleList[99] = h;
            if ((h->state.w & 7) != 7) {
                h->state.w = (h->state.w & ~7) | 5;
            }
            return 0;
        }
    }
    return 1;
}

void Cache_DisposeCheck(void)
{
    s32 i;
    CacheEntry *h;

    for (i = 0; i < 100; i++) {
        h = g_CacheHandleList[i];
        if (h->payload != 0 && (h->state.w & 7) == 0) {
            Cache_FreeEntry(h);
        }
    }
}

void Cache_ClearCheck(void)
{
    s32 i;
    CacheEntry *h;

    for (i = 0; i < 100; i++) {
        h = g_CacheHandleList[i];
        if (h->state.b.age != 0 && h->state.b.age != 7) {
            h->state.b.age--;
        }
    }
}

extern char g_CacheAssertModuleName[], g_CacheNotReadyFmt[];

sptr Cache_Exist(s32 kind, s32 id)
{
    s32 i;
    CacheEntry *h;

    for (i = 0; i < 100; i++) {
        h = g_CacheHandleList[i];
        if (h->payload != 0 && h->id == id && h->kind == kind) {
            if (h->notYet != 0) {
                yiAssert(0, g_CacheAssertModuleName, g_CacheNotReadyFmt, kind, id, h->payload);
            }
            return (sptr)h->payload;
        }
    }
    return 0;
}

void Cache_SetLock(s32 kind, s32 id, s32 lock)
{
    s32 i;
    CacheEntry *h;

    for (i = 0; i < 100; i++) {
        h = g_CacheHandleList[i];
        if (h->payload != 0 && h->id == id && h->kind == kind) {
            h->locked = lock;
            return;
        }
    }
}

s32 Cache_CheckYet(s32 kind, s32 id)
{
    s32 i;
    CacheEntry *h;

    for (i = 0; i < 100; i++) {
        h = g_CacheHandleList[i];
        if (h->payload != 0 && h->id == id && h->kind == kind) {
            if (h->notYet) {
                return 1;
            }
            return 0;
        }
    }
    return 2;
}

s32 Cache_Exist2(s32 kind, s32 id)
{
    s32 r = Cache_CheckYet(kind, id);

    if (r == 2) {
        yiAssert(0, g_CacheExist2AssertName, g_CacheFileMissingFmt, ch_create_name(id));
    }
    return r;
}

void *Cache_Exist3(s32 kind, s32 id)
{
    s32 i;
    CacheEntry *h;

    for (i = 0; i < 100; i++) {
        h = g_CacheHandleList[i];
        if (h->payload != 0 && h->id == id && h->kind == kind) {
            return h->payload;
        }
    }
    return 0;
}

void Cache_Lock(s32 kind, s32 id)
{
    s32 i;
    CacheEntry *h;

    for (i = 0; i < 100; i++) {
        h = g_CacheHandleList[i];
        if (h->payload != 0 && h->id == id && h->kind == kind) {
            h->state.w |= 7;
            return;
        }
    }
}

void Cache_Use(int kind, int id)
{
    s32 i;
    CacheEntry *h;

    for (i = 0; i < 100; i++) {
        h = g_CacheHandleList[i];
        if (h->payload != 0 && h->id == id && h->kind == kind) {
            h->inUse = 1;
            Cache_ToTop(kind, id);
            if (h->kind == 1) {
                Sg_MemSetType(h->payload, MEM_SUGI_CHR_FILE);
            } else if (h->kind == 2) {
                Sg_MemSetType(h->payload, MEM_SUGI_MOTION);
            }
            return;
        }
    }
}

void Cache_Unuse(s32 kind, s32 id)
{
    s32 i;
    CacheEntry *h;

    for (i = 0; i < 100; i++) {
        h = g_CacheHandleList[i];
        if (h->payload != 0 && h->id == id && h->kind == kind) {
            h->inUse = 0;
            h->state.w = (h->state.w & ~0xF8) | 0x40;
            Sg_MemSetType(h->payload, MEM_SUGI_CACHED);
            return;
        }
    }
}


void Cache_Entry_NotYet(int kind, int id, int notYet)
{
    s32 i;
    CacheEntry *h;

    for (i = 0; i < 100; i++) {
        h = g_CacheHandleList[i];
        if (h->payload != 0 && h->id == id && h->kind == kind) {
            h->notYet = notYet;
            return;
        }
    }
    Sg_MemDump(0);
    yiAssert(0, g_CacheAssertModuleName, g_CacheNotFoundFmt, notYet, ch_create_name(id), id >> 16, kind == 1 ? g_CacheKindNameChr : (kind == 2 ? g_CacheKindNameMot : g_CacheAssertEmptyTypeName));
}

void Cache_Entry(s32 kind, s32 id, void *payload)
{
    s32 i;
    CacheEntry *h;

    for (i = 0; i < 100; i++) {
        h = g_CacheHandleList[i];
        if (h->payload == 0) {
            h->id = id;
            h->kind = kind;
            h->state.b.age = 5;
            h->state.b.wait = 0;
            h->payload = payload;
            h->inUse = 0;
            h->notYet = 0;
            h->locked = 0;
            Sg_MemSetType(payload, MEM_SUGI_CACHED);
            return;
        }
    }
    if (Cache_OverFlow() != 0) {
        return;
    }
    Cache_Entry(kind, id, payload);
}

void Cache_Init(void)
{
    s32 i;
    CacheEntry *h;

    for (i = 0; i < 100; i++) {
        h = &g_CacheHandles[i];
        g_CacheHandleList[i] = h;
        h->payload = 0;
    }
    D_0057F5E0 = 0;
}

void Cache_SortSweepList(int count, int descending)
{
    s32 i, j, k;
    CacheEntry *t;

    for (i = 0; i < count; i++) {
        k = i;
        for (j = i; j < count; j++) {
            if (descending) {
                if ((uptr)g_CacheSweepList[k]->payload < (uptr)g_CacheSweepList[j]->payload) {
                    k = j;
                }
            } else {
                if ((uptr)g_CacheSweepList[j]->payload < (uptr)g_CacheSweepList[k]->payload) {
                    k = j;
                }
            }
        }
        t = g_CacheSweepList[i];
        g_CacheSweepList[i] = g_CacheSweepList[k];
        g_CacheSweepList[k] = t;
    }
}

void *Sg_MemCache_SerchFree(void *mem);

s32 Cache_SweepBG(s32 flag)
{
    s32 count = 0;
    s32 i;
    CacheEntry *h;
    void *old;
    void *free_ptr;

    for (i = 0; i < 100; i++) {
        h = g_CacheHandleList[i];
        if (h->payload == 0) {
            continue;
        }
        if (h->locked != 0) {
            continue;
        }
        if (h->notYet != 0) {
            continue;
        }
        if (flag != 0 && h->state.b.wait != 0) {
            h->state.b.wait--;
        } else {
            g_CacheSweepList[count++] = h;
        }
    }
    if (count == 0) {
        return 0;
    }
    Ch_Check(g_CacheSrcPath, 0x1F9 + CACHE_SWEEP_LINE);
    Sg_MemRelinkHeap0();
    Cache_SortSweepList(count, 1);
    for (i = 0; i < count; i++) {
        h = g_CacheSweepList[i];
        old = h->payload;
        h->payload = Sg_MemCache_SlideNextFree(old);
        if (old != h->payload) {
#ifdef FFX_TARGET_OPM
            DebugPrintf(g_CacheSlideFmt, g_SgFrameCount, flag ? g_CacheAtBg : g_CacheAssertEmptyTypeName);
#endif
            Cache_DumpEntryStub(h);
            if (h->kind == 1) {
                Ch_MoveChrBlk(h->payload, old);
            } else if (h->kind == 2) {
                Ch_MgrpMove((sptr)h->payload, (sptr)old);
            }
            return 1;
        }
    }
    Ch_Check(g_CacheSrcPath, 0x20B + CACHE_SWEEP_LINE);
    for (i = count - 1; i != 0; i--) {
        h = g_CacheSweepList[i];
        free_ptr = Sg_MemCache_SerchFree(h->payload);
        if (free_ptr != 0) {
            old = h->payload;
#ifdef FFX_TARGET_OPM
            DebugPrintf(g_CacheMoveFmt, g_SgFrameCount, flag ? g_CacheAtBg : g_CacheAssertEmptyTypeName);
#endif
            Cache_DumpEntryStub(h);
            h->payload = Sg_MemCache_MoveToFree(free_ptr, h->payload);
            if (h->kind == 1) {
                Ch_MoveChrBlk(h->payload, old);
            } else if (h->kind == 2) {
                Ch_MgrpMove((sptr)h->payload, (sptr)old);
            }
            return 1;
        }
    }
    Ch_Check(g_CacheSrcPath, 0x21B + CACHE_SWEEP_LINE);
    return 0;
}

void Cache_SweepBGAll(void)
{
    while (Cache_SweepBG(0) != 0) {
    }
}

void Sg_CacheClear(void)
{
    Cache_Clear();
}

void Sg_CacheClearFast(void)
{
    Cache_ClearFast();
}

int Sg_CacheDisposeChr(int id)
{
    Cache_Dispose(2, id, 1);
    Cache_Dispose(2, id | 0x10000, 1);
    Cache_Dispose(2, id | 0x20000, 1);
    Cache_Dispose(2, id | 0x30000, 1);
    return Cache_Dispose(1, id, 1);
}
