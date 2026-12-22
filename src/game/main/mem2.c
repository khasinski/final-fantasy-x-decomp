/* tu_031 0x11d598-0x11d750: medium; mem2 (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/atel_actor_table.h"
#include "ffx/menu_to_ext.h"
#include "ffx/chr_gs_packet.h"

void *func_0011D598(s32 a)
{
    return user_malloc(a, 6, g_SgMemSrcPath, 0x6D);
}

char *func_0011D5C0(s32 size)
{
    return func_0011D420(size, 6, g_SgMemSrcPath, 0x71);
}

void func_0011D5E8(void *h)
{
    user_free(h, 6);
}

s32 SgReallocD(s32 a, s32 b)
{
    return func_0011C6E0(1, 6, a, b);
}

s32 SgRealloc(s32 a, s32 b)
{
    return func_0011C6E0(0, 6, a, b);
}

char *func_0011D640(const char *s)
{
    return func_002F072C(func_0011D5C0(func_002F0840(s) + 1), s);
}

void Sg_MemSetRtAddr(s32 a);

void *func_0011D678(s32 size)
{
    __asm__ volatile("move $15, %0\n\tsw $31, 0($15)" : : "r"(&g_SgMemGetTmpRtAddr) : "$15", "memory");
    Sg_MemSetRtAddr(g_SgMemGetTmpRtAddr);
    return Sg_MemGet(0, 0, 0xE, size, 0);
}

void func_0011D6C8(void *a)
{
    func_0011CA28(a, 0xE);
}

char *func_0011D6D0(const char *s)
{
    return func_002F072C(user_malloc(func_002F0840(s) + 1, 0xD, g_SgMemSrcPath, 0x99), s);
}

s32 func_0011D718(s32 a, s32 b)
{
    return func_0011C6E0(0, 0xD, a, b);
}

GsDmaPkt *func_0011D740(void)
{
    return g_SgGsPacket;
}
