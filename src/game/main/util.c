/* tu_035 0x11ee40-0x11f8d0: low; ~Sg (config/tu_map.tsv) */
/* Files on the host PC and screen captures, both for development. The read functions load a whole file into new
 * memory or a part of it into a buffer; the character debug code, the map loader of sg_idmap.c and the symbol loader
 * in sg_symbols.c use them. The capture reads the frame buffer back from the GS and writes it as a BMP of 512x416; a
 * second version, without a caller, writes the Z buffer. */
#include "common.h"
#include "ffx/gs_psm.h"
#include "ffx/gs_image.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/chr_motion_names.h"
#include "ffx/globals.h"

extern GsStoreImage g_SgCaptureStoreImageZ;
extern GsStoreImage g_SgCaptureStoreImages[2];

void Sg_PcReadSetErrIgnore(s32 v)
{
    g_SgPcReadErrIgnore = v;
}

s32 Sg_PcReadGetLen(void)
{
    return g_SgPcReadSize;
}

extern char g_SgHostPathFmt[];
extern char g_SgPcReadLAssertName[];
extern char g_SgPcReadLOpenErrorFmt[];
extern char g_SgPcReadAssertName[];
extern char g_SgPcReadOpenErrorFmt[];
int sceLseek(int fd, int offset, int whence);
void *user_mallocTail(s32 size, s32 owner, const char *file, s32 line);

#ifdef FFX_TARGET_OPM
extern char g_SgPcReadLFmt[], g_SgPcReadOpenFailed[], g_SgPcReadIgnore[], g_SgDumpNewline[];
extern char g_SgPcReadDone[], g_SgPcReadFmt[], g_SgPcReadD[], g_SgPcReadH[], g_SgAssertEmptyStr[];
extern char g_SgPcReadSizeFmt[];
void DebugPrintf(char *fmt, ...);
#endif

void *Sg_PcReadL(char *filename, void *buf, int offset, int len)
{
    char path[0x80];
    int fd = 0;

#ifdef FFX_TARGET_OPM
    DebugPrintf(g_SgPcReadLFmt, filename, offset, len);
#endif
    if (ffx_debugmode == 0 || (sprintf(path, g_SgHostPathFmt, filename), (fd = sceOpen(path, 1)) < 0)) {
#ifdef FFX_TARGET_OPM
        DebugPrintf(g_SgPcReadOpenFailed);
#endif
        if (g_SgPcReadErrIgnore != 0) {
#ifdef FFX_TARGET_OPM
            DebugPrintf(g_SgPcReadIgnore);
#endif
            g_SgPcReadErrIgnore = 1;
            return 0;
        }
#ifdef FFX_TARGET_OPM
        DebugPrintf(g_SgDumpNewline);
#endif
        yiAssert(0, g_SgPcReadLAssertName, g_SgPcReadLOpenErrorFmt, filename, offset, len);
    }
    sceLseek(fd, offset, 0);
    sceRead(fd, buf, len);
    sceClose(fd);
    g_SgPcReadErrIgnore = 1;
#ifdef FFX_TARGET_OPM
    DebugPrintf(g_SgPcReadDone);
#endif
    return buf;
}

void *_Sg_PcRead(const char *filename, s32 mode)
{
    char path[0x80];
    int fd;
    void *buf;

#ifdef FFX_TARGET_OPM
    DebugPrintf(g_SgPcReadFmt, mode == 0 ? g_SgAssertEmptyStr : mode == 1 ? g_SgPcReadD : g_SgPcReadH, filename);
#endif
    sprintf(path, g_SgHostPathFmt, filename);
    fd = sceOpen(path, 1);
    if (fd < 0) {
#ifdef FFX_TARGET_OPM
        DebugPrintf(g_SgPcReadOpenFailed);
#endif
        if (g_SgPcReadErrIgnore != 0) {
#ifdef FFX_TARGET_OPM
            DebugPrintf(g_SgPcReadIgnore);
#endif
            g_SgPcReadErrIgnore = 1;
            return 0;
        }
        yiAssert(0, g_SgPcReadAssertName, g_SgPcReadOpenErrorFmt, filename);
    }
    g_SgPcReadSize = sceLseek(fd, 0, 2);
    buf = 0;
    sceLseek(fd, 0, 0);
    switch (mode) {
    case 2:
        buf = user_mallocTail(g_SgPcReadSize, MEM_OWNER_SUGI, g_SgEmptyStr, 0x93);
        break;
    case 1:
        buf = user_mallocD(g_SgPcReadSize, MEM_OWNER_SUGI, g_SgEmptyStr, 0x94);
        break;
    case 0:
        buf = user_malloc(g_SgPcReadSize, MEM_OWNER_SUGI, g_SgEmptyStr, 0x95);
        break;
    }
#ifdef FFX_TARGET_OPM
    DebugPrintf(g_SgPcReadSizeFmt, g_SgPcReadSize, buf);
#endif
    sceRead(fd, buf, g_SgPcReadSize);
    sceClose(fd);
#ifdef FFX_TARGET_OPM
    DebugPrintf(g_SgPcReadDone);
#endif
    g_SgPcReadErrIgnore = 1;
    return buf;
}

void *Sg_PcRead(const char *filename)
{
    void *r = _Sg_PcRead(filename, 0);

    Sg_MemSetCurrentAddr(r);
    return r;
}

void *Sg_PcReadD(const char *filename)
{
    void *r = _Sg_PcRead(filename, 1);

    Sg_MemSetCurrentAddr(r);
    return r;
}

void *Sg_PcReadH(const char *filename)
{
    void *r = _Sg_PcRead(filename, 2);

    Sg_MemSetCurrentAddr(r);
    return r;
}

void Sg_PcWrite(int *data, int bytes, int index)
{
    char path[0x100];
    int fd;
    if (ffx_debugmode != 0) {
        sprintf(path, g_SgPathConcatFmt, g_SgHostPrefix, index);
        fd = sceOpen(path, 0x602);
        if (fd < 0) {
            yiAssert(0, g_SgPcWriteAssertName, g_SgPcWriteOpenErrorFmt, index);
            return;
        }
        sceWrite(fd, data, bytes);
        sceClose(fd);
    }
}

void Sg_CaptureSetMode(s8 v)
{
    g_SgCaptureMode = v;
}

void Sg_CaptureSetSelect(s8 v)
{
    g_SgCaptureSelect = v;
}

s8 Sg_CaptureGetSelect(void)
{
    return g_SgCaptureSelect;
}

void Sg_CaptureSetGui(s8 v)
{
    g_SgCaptureGui = v;
}

s8 Sg_CaptureGetGui(void)
{
    return g_SgCaptureGui;
}

void Sg_CaptureSetFilter(s8 v)
{
    g_SgCaptureFilter = v;
}

s8 Sg_CaptureGetFilter(void)
{
    return g_SgCaptureFilter;
}

extern char g_SgChmodCmdFmt[];
extern u8 g_SgCaptureBmpHeader[];
void FlushCache(int);
void *user_malloc(int, int, const char *, int);

void Sg_CaptureToFile(char *name)
{
    char path[0x100];
    int fd;
    u8 *buf1;
    u8 *buf2;
    u8 *out;
    u8 *dst;
    u8 *src;
    int tbp1;
    int tbp2;
    int bytes;
    int y;
    int x;

    if (g_SgFrameCount & 1) {
        tbp1 = 0;
        tbp2 = 0xD00;
    } else {
        tbp2 = 0;
        tbp1 = 0xD00;
    }
    sprintf(path, g_SgPathConcatFmt, g_SgHostPrefix, name);
    fd = sceOpen(path, 0x602);
    buf1 = (u8 *)user_mallocD(0xD0000, MEM_OWNER_SUGI, g_SgEmptyStr, 0x103);
    buf2 = (u8 *)user_mallocD(0xD0000, MEM_OWNER_SUGI, g_SgEmptyStr, 0x104);
    out = (u8 *)user_mallocD(0x138000, MEM_OWNER_SUGI, g_SgEmptyStr, 0x105);
    sceGsSetDefStoreImage(&g_SgCaptureStoreImages[0], tbp1, 8, SCE_GS_PSMCT32, 0, 0, 0x200, 0x1A0);
    sceGsSetDefStoreImage(&g_SgCaptureStoreImages[1], tbp2, 8, SCE_GS_PSMCT32, 0, 0, 0x200, 0x1A0);
    FlushCache(0);
    sceGsExecStoreImage(&g_SgCaptureStoreImages[0], buf1);
    sceGsExecStoreImage(&g_SgCaptureStoreImages[1], buf2);
    sceGsSyncPath(0, 0);
    {
        s8 *hdr = (s8 *)g_SgCaptureBmpHeader;

        hdr[0x16] = -0x60;
        hdr[0x17] = 1;
        sceWrite(fd, hdr, 0x36);
    }
    bytes = 0;
    dst = out;
    if (g_SgCaptureMode != 0) {
        if (g_SgCaptureFilter != 0) {
            for (y = 0x19F; y >= 0; y--) {
                src = buf1 + (y << 11);
                if (y != 0) {
                    for (x = 0x1FF; x >= 0; x--) {
                        dst[2] = (src[0] + src[0x800]) >> 1;
                        dst[1] = (src[1] + src[0x801]) >> 1;
                        dst[0] = (src[2] + src[0x802]) >> 1;
                        src += 4;
                        dst += 3;
                    }
                    bytes += 0x600;
                } else {
                    for (x = 0; x < 0x200; x++) {
                        dst[2] = src[0];
                        dst[1] = src[1];
                        dst[0] = src[2];
                        src += 4;
                        dst += 3;
                    }
                    bytes += 0x600;
                }
            }
        } else {
            for (y = 0x19F; y >= 0; y--) {
                src = buf1 + (y << 11);
                src++;
                for (x = 0x1FF; x >= 0; x--) {
                    dst[2] = src[-1];
                    dst[1] = src[0];
                    dst[0] = src[1];
                    src += 4;
                    dst += 3;
                }
                bytes += 0x600;
            }
        }
    } else {
        for (y = 0x19E; y >= 0; y -= 2) {
            src = buf1 + (y << 11);
            src++;
            for (x = 0x1FF; x >= 0; x--) {
                u8 c;

                c = src[-1];
                dst[2] = c;
                dst[0x602] = c;
                c = src[0];
                dst[1] = c;
                dst[0x601] = c;
                c = src[1];
                dst[0] = c;
                dst[0x600] = c;
                src += 4;
                dst += 3;
            }
            dst += 0x600;
            bytes += 0xC00;
        }
    }
    sceWrite(fd, out, bytes);
    sceClose(fd);
    sprintf(path, g_SgChmodCmdFmt, name);
    Sg_HostShell(path, out);
    user_free(buf2, MEM_OWNER_SUGI);
    user_free(buf1, MEM_OWNER_SUGI);
    user_free(out, MEM_OWNER_SUGI);
}

void Sg_CaptureToFileZ(char *name)
{
    char path[0x100];
    int fd;
    u8 *buf1;
    u8 *buf2;
    u8 *line;
    u8 *dst;
    u8 *src;
    int y;
    int z;
    int x;

    sprintf(path, g_SgPathConcatFmt, g_SgHostPrefix, name);
    fd = sceOpen(path, 0x602);
    buf1 = (u8 *)user_malloc(0xD0000, MEM_OWNER_SUGI, g_SgEmptyStr, 0x19D);
    buf2 = (u8 *)user_malloc(0xD0000, MEM_OWNER_SUGI, g_SgEmptyStr, 0x19E);
    line = (u8 *)user_malloc(0xC00, MEM_OWNER_SUGI, g_SgEmptyStr, 0x19F);
    sceGsSetDefStoreImage(&g_SgCaptureStoreImageZ, 0x1A00, 8, 0x30, 0, 0, 0x200, 0x1A0);
    FlushCache(0);
    sceGsExecStoreImage(&g_SgCaptureStoreImageZ, buf1);
    sceGsSyncPath(0, 0);
    sceGsSetDefStoreImage(&g_SgCaptureStoreImageZ, 0x1A00, 8, 0x30, 0, 0, 0x200, 0x1A0);
    FlushCache(0);
    sceGsExecStoreImage(&g_SgCaptureStoreImageZ, buf2);
    sceGsSyncPath(0, 0);
    sceWrite(fd, g_SgCaptureBmpHeader, 0x36);
    for (y = 0x1A0; y >= 0; y--) {
        dst = line;
        {
            u8 *s1 = buf1 + (y << 11) + 1;
            for (x = 0; x < 0x200; x++) {
                z = s1[-1] | (s1[0] << 8) | (s1[1] << 16);
                z >>= 10;
                s1 += 4;
                dst[0] = z;
                dst[1] = z;
                dst[2] = z;
                dst += 3;
            }
        }
        {
            u8 *s2 = buf2 + (y << 11) + 1;
            for (x = 0; x < 0x200; x++) {
                z = s2[-1] | (s2[0] << 8) | (s2[1] << 16);
                z >>= 10;
                s2 += 4;
                dst[0] = z;
                dst[1] = z;
                dst[2] = z;
                dst += 3;
            }
        }
        sceWrite(fd, line, 0xC00);
    }
    sceClose(fd);
    sprintf(path, g_SgChmodCmdFmt, name);
    Sg_HostShell(path, line);
    user_free(line, MEM_OWNER_SUGI);
    user_free(buf2, MEM_OWNER_SUGI);
    user_free(buf1, MEM_OWNER_SUGI);
}

#ifndef FFX_PARTIAL_EE
s32 g_SgPcReadErrIgnore PAL_DATA("sg_pc_ignore") = 1;

/* Sg_CaptureToFile writes a 24-bit BMP header and patches its height for PAL. */
#define BMP_LE16(n) ((n) & 255), (((n) >> 8) & 255)
#define BMP_LE32(n) BMP_LE16(n), BMP_LE16((n) >> 16)
u8 g_SgCaptureBmpHeader[54] PAL_DATA("sg_capture_bmp") = {
    'B', 'M', BMP_LE32(54 + 512 * 448 * 3), BMP_LE32(0), BMP_LE32(54),
    BMP_LE32(40), BMP_LE32(512), BMP_LE32(448), BMP_LE16(1), BMP_LE16(24),
    BMP_LE32(0), BMP_LE32(512 * 448 * 3)
};
#undef BMP_LE32
#undef BMP_LE16
s8 g_SgCaptureMode PAL_DATA("sg_capture_mode") = 2;
s8 g_SgCaptureFilter PAL_DATA("sg_capture_filter") = 1;
#endif
