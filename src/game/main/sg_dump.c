/* tu_034 0x11eda0-0x11ee40: low; unk_11EDA0 (config/tu_map.tsv) */
/* The magazine demo prints a matrix or a hex dump. In PAL one function is empty, three only count down the size, and one
 * calls another of them. One is still called in ch_draw_tex.c with the address and size of the VU1 data memory, just
 * before a break into the debugger. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

#ifdef FFX_TARGET_OPM
extern char g_SgDumpMatrixFmt[], g_SgDumpWordsFmt[], g_SgDumpBytesFmt[], g_SgDumpFourFmt[];
extern char g_SgDumpAddressFmt[], g_SgDumpWordFmt[], g_SgDumpByteFmt[], g_SgDumpNewline[];
void DebugPrintf(char *fmt, ...);

void Sg_DumpMatrix(float *m, char *label)
{
    if (label != 0) {
        DebugPrintf(label);
    }
    DebugPrintf(g_SgDumpMatrixFmt, m[0], m[1], m[2], m[3], m[4], m[5], m[6], m[7],
                m[8], m[9], m[10], m[11], m[12], m[13], m[14], m[15]);
}

/* The three dump formats differ in element size, column count and labels. */
#define SG_DUMP_ROWS(p, n, label, header, mask, fmt) { \
    int i; \
    if (label != 0) { \
        DebugPrintf(header, label); \
    } \
    for (i = 0; i < n; i++) { \
        if ((i & mask) == 0) { \
            DebugPrintf(g_SgDumpAddressFmt, p); \
        } \
        DebugPrintf(fmt, *p++); \
    } \
    DebugPrintf(g_SgDumpNewline); \
}

void func_0011EDA8(u32 *p, s32 n, void *label)
{
    SG_DUMP_ROWS(p, n, label, g_SgDumpWordsFmt, 7, g_SgDumpWordFmt);
}

void Sg_DumpBytes(u8 *p, s32 n, char *label)
{
    SG_DUMP_ROWS(p, n, label, g_SgDumpBytesFmt, 15, g_SgDumpByteFmt);
}

void func_0011EE08(u8 *p, s32 n, char *label)
{
    Sg_DumpBytes(p, n, label);
}

void func_0011EE10(u32 *p, s32 n, char *label)
{
    SG_DUMP_ROWS(p, n, label, g_SgDumpFourFmt, 3, g_SgDumpWordFmt);
}
#else
void func_0011EDA0(void) {
}

void func_0011EDA8(u32 *unused0, s32 arg1, void *unused)
{
    s32 remaining;

    remaining = arg1;
    if (remaining > 0)
    {
        do
        {
            remaining -= 1;
        } while (remaining != 0);
    }
}

void func_0011EDD8(s32 a, s32 n)
{
    s32 remaining;

    remaining = n;
    if (remaining > 0)
    {
        do
        {
            remaining -= 1;
        } while (remaining != 0);
    }
}

void func_0011EE08(s32 a, s32 n)
{
    func_0011EDD8(a, n);
}

void func_0011EE10(int unused0, s32 arg1)
{
    s32 remaining;

    remaining = arg1;
    if (remaining > 0)
    {
        do
        {
            remaining -= 1;
        } while (remaining != 0);
    }
}
#endif
