/* tu_031 0x11d598-0x11d750: medium; mem2 (config/tu_map.tsv) */
/* Short wrappers around the memory manager in mem.c that fill in a fixed owner number: general blocks, blocks in the
 * debug heap, temporary blocks, and copies of strings. Sg_GsGetPacket at the end has nothing to do with memory
 * blocks: it returns the current GS packet pointer. */
#include "common.h"
#include "vu0.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/atel_actor_table.h"
#include "ffx/menu_to_ext.h"
#include "ffx/chr_gs_packet.h"

void *SgMalloc(s32 a)
{
    return user_malloc(a, MEM_OWNER_SUGI, g_SgMemSrcPath, 0x6D);
}

char *SgMallocD(s32 size)
{
    return user_mallocD(size, MEM_OWNER_SUGI, g_SgMemSrcPath, 0x71);
}

void SgFree(void *h)
{
    user_free(h, MEM_OWNER_SUGI);
}

void *SgReallocD(void *a, s32 b)
{
    return Sg_MemRealloc(1, 6, a, b);
}

void *SgRealloc(void *a, s32 b)
{
    return Sg_MemRealloc(0, 6, a, b);
}

char *Sg_StrDupD(const char *s)
{
    return strcpy(SgMallocD(strlen(s) + 1), s);
}

void Sg_MemSetRtAddr(s32 a);

void *Sg_MemGetTmp(s32 size)
{
    MIPS_STORE_RA_T7(&g_SgMemGetTmpRtAddr);
    Sg_MemSetRtAddr(g_SgMemGetTmpRtAddr);
    return Sg_MemGet(0, 0, 0xE, size, 0);
}

void Sg_MemFreeTmp(void *a)
{
    Sg_MemFree(a, 0xE);
}

char *Sg_StrDup(const char *s)
{
    return strcpy(user_malloc(strlen(s) + 1, MEM_OWNER_ANY, g_SgMemSrcPath, 0x99), s);
}

sptr Sg_MemReallocTmp(sptr a, s32 b)
{
    return (sptr)Sg_MemRealloc(0, 0xD, (void *)a, b);
}

GsDmaPkt *Sg_GsGetPacket(void)
{
    return g_SgGsPacket;
}
