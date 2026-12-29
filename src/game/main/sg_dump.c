/* tu_034 0x11eda0-0x11ee40: low; unk_11EDA0 (config/tu_map.tsv) */
/* Dumps for the developers. The magazine demo prints a matrix or a hex dump. In the other releases the printing was
 * compiled out and only the loops over the size remain. ch_draw_tex.c still dumps the VU1 data memory just before a
 * break into the debugger. */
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

void Sg_DumpWords(u32 *p, s32 n, void *label)
{
    SG_DUMP_ROWS(p, n, label, g_SgDumpWordsFmt, 7, g_SgDumpWordFmt);
}

void Sg_DumpBytes(u8 *p, s32 n, char *label)
{
    SG_DUMP_ROWS(p, n, label, g_SgDumpBytesFmt, 15, g_SgDumpByteFmt);
}

void Sg_DumpBytesByLabel(u8 *p, s32 n, char *label)
{
    Sg_DumpBytes(p, n, label);
}

void Sg_DumpQuads(u32 *p, s32 n, char *label)
{
    SG_DUMP_ROWS(p, n, label, g_SgDumpFourFmt, 3, g_SgDumpWordFmt);
}
#else
/* Without the output only the counter of SG_DUMP_ROWS is left. */
#define SG_DUMP_COUNT(n) { \
    int i; \
    for (i = 0; i < n; i++) { \
    } \
}

void Sg_DumpMatrix(void)
{
}

void Sg_DumpWords(u32 *p, s32 n, void *label)
{
    SG_DUMP_COUNT(n);
}

void Sg_DumpBytes(s32 p, s32 n)
{
    SG_DUMP_COUNT(n);
}

void Sg_DumpBytesByLabel(s32 p, s32 n)
{
    Sg_DumpBytes(p, n);
}

void Sg_DumpQuads(int p, s32 n)
{
    SG_DUMP_COUNT(n);
}
#endif
