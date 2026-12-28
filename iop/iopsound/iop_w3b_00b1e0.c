#include "iopsound.h"

#if IOP_SOUND_VERSION == 0x212 || IOP_SOUND_VERSION == 0x20d
extern char battleStartFormat[];
extern char battleDma0Format[];
extern char battleDma1Format[];
extern char battleOkFormat[];
extern char battleFailureFormat[];
#define WAVE_PRINT imp_stdio_4
#else
#define WAVE_PRINT imp_sysmem_14
#endif

typedef struct {
    s16 f0;
    s16 f2;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} WaveHdr;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    WaveHdr *fC;
    s32 f10;
    s32 f14;
} WaveSlot;

extern char D_016168[];
extern char D_016184[];
extern char D_016200[];
extern char D_0162D4[];
extern char D_016314[];
extern s32 D_018718;
extern s32 *D_018FB4;
extern WaveSlot *D_019308;
extern volatile s32 D_019350;
extern s32 D_05A050;

extern s32 func_009BB0(s32);
extern void func_009B74(WaveSlot *);
extern void func_00EFBC(s32, s32);
extern s32 func_00A7A0(s32, WaveHdr *, s32);
extern s32 func_00B160(s32 ch);
extern void func_00FDF4(s32, void *, s32);
extern s32 func_00FC2C(s32, s32, u8 *, s32, s32);
extern void func_014004(s32);

s32 func_00B1E0(void *arg) {
    WaveHdr *hdr = (WaveHdr *)arg;
    u8 *buf = (u8 *)arg;
    s32 res;
    s32 off;
    s32 half1;
    s32 half2;
#if IOP_SOUND_VERSION == 0x212
    s32 transferred;
#endif

    off = func_009BB0(hdr->f2);
    if (off >= 0) {
        func_009B74(&D_019308[off]);
        res = D_019308[off].fC->f10;
        D_018718++;
    } else {
        while (D_019350 != 0) {
            imp_thbase_33(500);
        }
        D_019350 |= 2;
        if (*(s16 *)hdr != 0x4457) {
            WAVE_PRINT(D_016314, D_016168, D_016200, hdr->f2, *D_018FB4, D_016184);
            func_00F0D4(5);
            func_00EFBC(13, *D_018FB4);
        }
#if IOP_SOUND_VERSION == 0x212 || IOP_SOUND_VERSION == 0x20d
        imp_stdio_4(battleStartFormat);
#endif
#if IOP_SOUND_VERSION > 0x20b
        hdr->f4 = (hdr->f4 + 63) & ~63;
#endif
        res = func_00A7A0(-1, hdr, hdr->f2);
        if (res != 0) {
            s32 f8_sz = ((hdr->f8 + 3) & ~3) << 2;
            s32 fC_sz = (hdr->fC << 5) + 32;
#if IOP_SOUND_VERSION == 0x136
            D_05A050 = 3;
#endif
            off = f8_sz + fC_sz;
            if (off + hdr->f4 > 0x31000) {
                func_00F0D4(6);
            }
#if IOP_SOUND_VERSION == 0x20d
            D_05A050 = 1;
            func_00FDF4(0, (void *)func_00B160, 0);
            while (func_00FC2C(0, 0, buf + off, res, hdr->f4) < 0) {
                func_00F0D4(14);
                imp_thbase_33(1000);
            }
#else
#if IOP_SOUND_VERSION == 0x20b
            D_05A050 = 2;
#elif IOP_SOUND_VERSION != 0x136
            D_05A050 = 3;
#endif
            half2 = (hdr->f4 >> 1) & ~63;
            half1 = hdr->f4 - half2;
#if IOP_SOUND_VERSION <= 0x20b
            func_00FDF4(0, (void *)func_00B160, 0);
            func_00FC2C(0, 0, buf + off, res, half1);
            res += half1;
            off += half1;
            func_00FDF4(1, (void *)func_00B160, 0);
            func_00FC2C(1, 0, buf + off, res, half2);
#else
            if ((half1 | half2) == 0) {
                WAVE_PRINT(D_0162D4, half1, half2);
            }
            while (1) {
                func_00FDF4(0, (void *)func_00B160, 0);
#if IOP_SOUND_VERSION == 0x212
                transferred = func_00FC2C(0, 0, buf + off, res, half1);
                imp_sysmem_14(battleDma0Format, transferred, half1);
                if (transferred > 0) {
#else
                if (func_00FC2C(0, 0, buf + off, res, half1) > 0) {
#endif
                    break;
                }
                imp_thbase_33(1000);
            }
            res += half1;
            off += half1;
            while (1) {
                func_00FDF4(1, (void *)func_00B160, 0);
#if IOP_SOUND_VERSION == 0x212
                transferred = func_00FC2C(1, 0, buf + off, res, half2);
                imp_sysmem_14(battleDma1Format, transferred, half2);
                if (transferred > 0) {
#else
                if (func_00FC2C(1, 0, buf + off, res, half2) > 0) {
#endif
                    break;
                }
                imp_thbase_33(1000);
            }
#endif
#endif
#if IOP_SOUND_VERSION == 0x212 || IOP_SOUND_VERSION == 0x20d
            imp_stdio_4(battleOkFormat);
#endif
        } else {
#if IOP_SOUND_VERSION == 0x212 || IOP_SOUND_VERSION == 0x20d
            imp_stdio_4(battleFailureFormat);
#endif
            D_018718++;
        }
        D_019350 &= ~2;
    }

    func_014004(hdr->f2);
    return res;
}
