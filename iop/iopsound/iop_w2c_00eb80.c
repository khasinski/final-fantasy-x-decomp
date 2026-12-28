#include "iopsound.h"
#include "sound_log.h"
#include "sound_transfer.h"

#if IOP_SOUND_VERSION == 0x136
extern volatile s32 D_018F80;
#else
extern s32 D_018F80;
#endif
extern s32 D_018F90;
extern s32 D_018F94;
extern s32 D_019300[2];
extern s32 D_01934C;
extern volatile s32 D_019350;
extern s32 D_06D2A0;
extern u8 D_06D3F0[];

extern char D_016538[];
extern char D_016444[];
extern char D_016458[];
extern char D_016460[];

extern void func_00FDF4(s32, void *, s32);
extern s32 func_00E930(void);
extern void func_00E858(void);

s32 func_00EB80(s32 mode) {
    s32 buf;
    s32 start;
    s32 retry;
    s32 ret;

    if (D_019350 & 3) {
#if IOP_SOUND_VERSION <= 0x20d
        IOP_LOG(D_016538, D_016444, D_016458, D_016460);
#else
        imp_sysmem_14(D_016538, D_016444, D_016458, D_016460);
#endif
        return -1;
    }

    D_019350 |= 12;
#if IOP_SOUND_VERSION == 0x136
    D_018F80 = 0;
#endif
#if IOP_SOUND_VERSION <= 0x20d
    imp_libsd_18(0, 2, NULL, 0, NULL);
    imp_libsd_18(1, 2, NULL, 0, NULL);
    imp_libsd_26(0, IOP_EMPTY_HANDLER, 0);
    imp_libsd_26(1, IOP_EMPTY_HANDLER, 0);
#else
    func_00FD60(0, 2, NULL, 0, NULL);
    func_00FD60(1, 2, NULL, 0, NULL);
    func_00FDF4(0, NULL, 0);
    func_00FDF4(1, NULL, 0);
#endif
    D_018F94 = mode;

    if (mode & 2) {
#if IOP_SOUND_VERSION <= 0x20d
        imp_libsd_26(0, (void *)func_00E930, 0);
#else
        func_00FDF4(0, (void *)func_00E930, 0);
#endif
#if IOP_SOUND_VERSION != 0x136
        {
            s32 val = D_019300[0];
            D_018F80 = val >> 24;
            D_019300[0] = val & 0x00ffffff;
            buf = (s32)(D_06D3F0 + D_01934C);
            start = D_019300[0];
        }
        if (start == 0) {
            start = buf;
        }
#else
        buf = (s32)(D_06D3F0 + 0xc800);
#endif
        retry = 4;
#if IOP_SOUND_VERSION <= 0x20d
        do {
            imp_libsd_18(0, 2, NULL, 0, NULL);
#if IOP_SOUND_VERSION == 0x136
            imp_libsd_18(0, 16, (void *)buf, 0x19000, NULL);
#else
            imp_libsd_18(0, 16, (void *)buf, D_01934C * 3, (void *)start);
#endif
#if IOP_SOUND_VERSION != 0x136
            retry--;
#endif
            ret = imp_libsd_20(0, 0) & 0x00ffffff;
#if IOP_SOUND_VERSION == 0x136
            retry--;
#endif
        } while (ret == 0 && retry != 0);
        if (ret == 0) {
#else
        do {
            ret = func_00FD60(0, 16, (void *)buf, D_01934C * 2, (void *)start);
            if (ret < 0) {
                imp_thbase_33(1000);
            }
            retry--;
        } while (ret < 0 && retry != 0);
        if (ret < 0) {
#endif
            func_00F0D4(25);
        }
    }

    if (mode & 1) {
        if ((mode & 2) == 0) {
#if IOP_SOUND_VERSION <= 0x20d
            imp_libsd_26(1, (void *)func_00E930, 0);
#else
            func_00FDF4(1, (void *)func_00E930, 0);
#endif
#if IOP_SOUND_VERSION != 0x136
            D_018F80 = ((s8 *)&D_019300[1])[3];
#endif
        }
#if IOP_SOUND_VERSION != 0x136
        D_019300[1] &= 0x00ffffff;
        buf = (s32)D_06D3F0;
        start = D_019300[1];
        if (start == 0) {
            start = buf;
        }
#endif
        retry = 4;
#if IOP_SOUND_VERSION <= 0x20d
        do {
            imp_libsd_18(1, 2, NULL, 0, NULL);
#if IOP_SOUND_VERSION == 0x136
            imp_libsd_18(1, 16, D_06D3F0, 0xc800, NULL);
#else
            imp_libsd_18(1, 19, (void *)buf, D_01934C, (void *)start);
#endif
#if IOP_SOUND_VERSION != 0x136
            retry--;
#endif
            ret = imp_libsd_20(1, 0) & 0x00ffffff;
#if IOP_SOUND_VERSION == 0x136
            retry--;
#endif
        } while (ret == 0 && retry != 0);
        if (ret == 0) {
#else
        do {
            ret = func_00FD60(1, 19, (void *)buf, D_01934C, (void *)start);
            if (ret < 0) {
                imp_thbase_33(1000);
            }
            retry--;
        } while (ret < 0 && retry != 0);
        if (ret < 0) {
#endif
            func_00F0D4(25);
        } else {
            buf = D_06D2A0 >> 12;
            imp_libsd_5(0x0f81, (u16)buf);
            imp_libsd_5(0x1081, (u16)buf);
        }
    }

    D_018F90 |= 1;
    func_00E858();
    func_00F038(23);
    return 0;
}
