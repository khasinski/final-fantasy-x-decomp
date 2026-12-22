/* tu_035 0x11ee40-0x11f8d0: low; ~Sg (config/tu_map.tsv) */
#include "common.h"
#include "ffx/gs_image.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/chr_motion_names.h"
#include "ffx/globals.h"

extern GsStoreImage D_00580A90;
extern GsStoreImage D_005809B0[2];

void Sg_PcReadSetErrIgnore(s32 v)
{
    D_00307FA0 = v;
}

s32 Sg_PcReadGetLen(void)
{
    return D_00580B00;
}

extern char D_00569D78[];
extern char D_00569D88[];
extern char D_00569D98[];
extern char D_00569DC0[];
extern char D_00569DD0[];
int sceLseek(int fd, int offset, int whence);
int sceRead(int fd, void *buf, int len);
void *func_0011D4B8(s32 size, s32 heap, const char *file, s32 line);

void *Sg_PcReadL(char *filename, void *buf, int offset, int len)
{
    char path[0x80];
    int fd = 0;

    if (ffx_debugmode == 0 || (func_002F0008(path, D_00569D78, filename), (fd = sceOpen(path, 1)) < 0)) {
        if (D_00307FA0 != 0) {
            D_00307FA0 = 1;
            return 0;
        }
        yiAssert(0, D_00569D88, D_00569D98, filename, offset, len);
    }
    sceLseek(fd, offset, 0);
    sceRead(fd, buf, len);
    sceClose(fd);
    D_00307FA0 = 1;
    return buf;
}

void *_Sg_PcRead(const char *filename, s32 mode)
{
    char path[0x80];
    int fd;
    void *buf;

    func_002F0008(path, D_00569D78, filename);
    fd = sceOpen(path, 1);
    if (fd < 0) {
        if (D_00307FA0 != 0) {
            D_00307FA0 = 1;
            return 0;
        }
        yiAssert(0, D_00569DC0, D_00569DD0, filename);
    }
    D_00580B00 = sceLseek(fd, 0, 2);
    buf = 0;
    sceLseek(fd, 0, 0);
    switch (mode) {
    case 2:
        buf = func_0011D4B8(D_00580B00, 6, D_00569DE8, 0x93);
        break;
    case 1:
        buf = func_0011D420(D_00580B00, 6, D_00569DE8, 0x94);
        break;
    case 0:
        buf = user_malloc(D_00580B00, 6, D_00569DE8, 0x95);
        break;
    }
    sceRead(fd, buf, D_00580B00);
    sceClose(fd);
    D_00307FA0 = 1;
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
        func_002F0008(path, D_00569DF0, D_00569DF8, index);
        fd = sceOpen(path, 0x602);
        if (fd < 0) {
            yiAssert(0, D_00569E00, D_00569E10, index);
            return;
        }
        sceWrite(fd, data, bytes);
        sceClose(fd);
    }
}

void Sg_CaptureSetMode(s8 v)
{
    D_00307FDE = v;
}

void Sg_CaptureSetSelect(s8 v)
{
    D_00580B04 = v;
}

s8 Sg_CaptureGetSelect(void)
{
    return D_00580B04;
}

void Sg_CaptureSetGui(s8 v)
{
    D_00580B05 = v;
}

s8 Sg_CaptureGetGui(void)
{
    return D_00580B05;
}

void Sg_CaptureSetFilter(s8 v)
{
    D_00307FDF = v;
}

s8 Sg_CaptureGetFilter(void)
{
    return D_00307FDF;
}

extern char D_00569E30[];
extern u8 D_00307FA8[];
void FlushCache(int);
void func_202CF08(char *, ...);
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

    if (D_00307F2C & 1) {
        tbp1 = 0;
        tbp2 = 0xD00;
    } else {
        tbp2 = 0;
        tbp1 = 0xD00;
    }
    func_002F0008(path, D_00569DF0, D_00569DF8, name);
    fd = sceOpen(path, 0x602);
    buf1 = (u8 *)func_0011D420(0xD0000, 6, D_00569DE8, 0x103);
    buf2 = (u8 *)func_0011D420(0xD0000, 6, D_00569DE8, 0x104);
    out = (u8 *)func_0011D420(0x138000, 6, D_00569DE8, 0x105);
    sceGsSetDefStoreImage(&D_005809B0[0], tbp1, 8, 0, 0, 0, 0x200, 0x1A0);
    sceGsSetDefStoreImage(&D_005809B0[1], tbp2, 8, 0, 0, 0, 0x200, 0x1A0);
    FlushCache(0);
    sceGsExecStoreImage(&D_005809B0[0], buf1);
    sceGsExecStoreImage(&D_005809B0[1], buf2);
    func_002DA610(0, 0);
    {
        s8 *hdr = (s8 *)D_00307FA8;

        hdr[0x16] = -0x60;
        hdr[0x17] = 1;
        sceWrite(fd, hdr, 0x36);
    }
    bytes = 0;
    dst = out;
    if (D_00307FDE != 0) {
        if (D_00307FDF != 0) {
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
    func_002F0008(path, D_00569E30, name);
    func_202CF08(path, out);
    user_free(buf2, 6);
    user_free(buf1, 6);
    user_free(out, 6);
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
    int x;

    func_002F0008(path, D_00569DF0, D_00569DF8, name);
    fd = sceOpen(path, 0x602);
    buf1 = (u8 *)user_malloc(0xD0000, 6, D_00569DE8, 0x19D);
    buf2 = (u8 *)user_malloc(0xD0000, 6, D_00569DE8, 0x19E);
    line = (u8 *)user_malloc(0xC00, 6, D_00569DE8, 0x19F);
    sceGsSetDefStoreImage(&D_00580A90, 0x1A00, 8, 0x30, 0, 0, 0x200, 0x1A0);
    FlushCache(0);
    sceGsExecStoreImage(&D_00580A90, buf1);
    func_002DA610(0, 0);
    sceGsSetDefStoreImage(&D_00580A90, 0x1A00, 8, 0x30, 0, 0, 0x200, 0x1A0);
    FlushCache(0);
    sceGsExecStoreImage(&D_00580A90, buf2);
    func_002DA610(0, 0);
    sceWrite(fd, D_00307FA8, 0x36);
    for (y = 0x1A0; y >= 0; y--) {
        dst = line;
        {
            u8 *s1 = buf1 + (y << 11) + 1;
            for (x = 0; x < 0x200; x++) {
                /* DEBT(FAKE): register pin aligns z temporary to $a0. */
                register int t __asm__("$4") = s1[-1];
                int z = (t | (s1[0] << 8) | (s1[1] << 16)) >> 10;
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
                /* DEBT(FAKE): register pin aligns z temporary to $a0. */
                register int t __asm__("$4") = s2[-1];
                int z = (t | (s2[0] << 8) | (s2[1] << 16)) >> 10;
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
    func_002F0008(path, D_00569E30, name);
    func_202CF08(path, line);
    user_free(line, 6);
    user_free(buf2, 6);
    user_free(buf1, 6);
}
