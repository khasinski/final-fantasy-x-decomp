/* tu_002 0x1041c8-0x104528: low; ~Sg (config/tu_map.tsv) */
/* Small settings store of the debug tools: 20 values in a 1 KB block that is kept in video memory. Sg_InitAll reads
 * the block back at start and creates an empty one if its two mark bytes are wrong. After a change, Sg_RegUpdate
 * waits 30 calls and then writes the block again. sg_idmap.c keeps the map names chosen in debug mode here. */
#include "common.h"
#include "ffx/gs_psm.h"
#include "ffx/gs_image.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

s32 Sg_RegSetValue(int i, int v)
{
    RegEntry *e = &g_SgRegTable[i];

    switch (e->size) {
    case 1:
        g_SgRegBytes[e->off] = v;
        break;
    case 2:
        g_SgRegBytes[e->off] = v;
        g_SgRegBytes[e->off + 1] = v >> 8;
        break;
    }
    return g_SgRegDirty = 1;
}

void Sg_RegSetString(int idx, char *str)
{
    if ((u32)strlen(str) < g_SgRegTable[idx].size) {
        strcpy((char *)g_SgRegBytes + g_SgRegTable[idx].off, str);
        g_SgRegDirty = 1;
    }
}

u8 *Sg_RegGetPtr(s32 idx)
{
    return g_SgRegBytes + g_SgRegTable[idx].off;
}

int Sg_RegGetValue(int i, int def)
{
    RegEntry *e = &g_SgRegTable[i];

    switch (e->size) {
    case 1:
        return g_SgRegBytes[g_SgRegTable[i].off];
    case 2:
        return (g_SgRegBytes[e->off + 1] << 8) | g_SgRegBytes[e->off];
    default:
        return def;
    }
}

#ifdef FFX_TARGET_OPM
extern char g_SgResClearFmt[], g_SgResInvalid[], g_SgResOk[];
void DebugPrintf(char *fmt, ...);
#endif

void Sg_RegUploadVram(void) {
    GsLoadImage sp;
    if ((g_SgRegBytes[0] != 0x29) || (g_SgRegBytes[1] != 0xFF)) {
#ifdef FFX_TARGET_OPM
        DebugPrintf(g_SgResClearFmt, g_SgRegBytes[0], g_SgRegBytes[1]);
#endif
        CALL_bzero_INT(g_SgRegBytes, 0x400);
        g_SgRegBytes[0] = 0x29;
        g_SgRegBytes[1] = 0xFFU;
    }
    sceGsSetDefLoadImage(&sp, 0x2EFC, 1, SCE_GS_PSMCT32, 0, 0, 0x10, 0x10);
    FlushCache(0);
    sceGsExecLoadImage(&sp, g_SgRegBytes);
    sceGsSyncPath(0, 0);
}

void Sg_LoadVramResource(void)
{
    GsStoreImage ctx;
    u32 i;
    s32 off = 2;

    for (i = 0; i < 20; i++) {
        g_SgRegTable[i].off = off;
        off += g_SgRegTable[i].size;
    }
    sceGsSetDefStoreImage(&ctx, 0x2EFC, 1, SCE_GS_PSMCT32, 0, 0, 0x10, 0x10);
    FlushCache(0);
    sceGsExecStoreImage(&ctx, g_SgRegBytes);
    sceGsSyncPath(0, 0);
    FlushCache(0);
    if (g_SgRegBytes[0] != 0x29 || g_SgRegBytes[1] != 0xFF) {
        Sg_RegUploadVram();
#ifdef FFX_TARGET_OPM
        DebugPrintf(g_SgResInvalid);
    } else {
        DebugPrintf(g_SgResOk);
#endif
    }
}

void Sg_RegUpdate(void)
{
    if (g_SgRegDirty != 0) {
        g_SgRegFlushTimer = 30;
    }
    g_SgRegDirty = 0;
    if (g_SgRegFlushTimer != 0) {
        g_SgRegFlushTimer--;
        if (g_SgRegFlushTimer == 0) {
            Sg_RegUploadVram();
        }
    }
}

void Sg_RegStoreResource9(int a)
{
    Sg_RegSetValue(SG_REG_RESOURCE9_OFF, 1 - a);
}

#ifndef FFX_PARTIAL_EE
/* Sg_LoadVramResource computes the byte offsets from the sizes at startup. */
RegEntry g_SgRegTable[20] PAL_DATA("sg_registers") = {
    { 0, 1 }, { 1, 1 }, { 2, 1 }, { 3, 12 }, { 4, 2 },
    { 5, 9 }, { 6, 12 }, { 7, 9 }, { 8, 12 }, { 9, 1 },
    { 10, 15 }, { 11, 15 }, { 12, 9 }, { 13, 12 }, { 14, 1 },
    { 15, 13 }, { 16, 1 }, { 17, 1 }, { 18, 1 }, { 0 }
};
#endif
