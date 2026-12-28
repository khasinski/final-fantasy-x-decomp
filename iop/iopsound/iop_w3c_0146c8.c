#include "iopsound.h"
#include "sound_transfer.h"

#if IOP_SOUND_VERSION <= 0x212
extern char receiveStartFormat[];
extern char receiveEndFormat[];
extern char D_0165F0[];
#endif

extern s32 D_019398;
extern u8 D_06D3F0[];
#if IOP_SOUND_VERSION == 0x136
extern s32 func_00E9A0(void);
#else
extern s32 func_00E9A0(s32);
#endif
extern s32 func_00B1E0(void *);

void func_0146C8(void) {
    u32 status;

    while (1) {
        imp_thsemap_8(D_019398);
#if IOP_SOUND_VERSION <= 0x212
        imp_sysmem_14(receiveStartFormat, D_0165F0);
#endif
        func_00F038(0);
        status = imp_libsd_20(0, 0) | imp_libsd_20(1, 0);
#if IOP_SOUND_VERSION <= 0x20d
        if ((status & 0x00ffffff) != 0) {
            func_00F0D4(24);
        }
#if IOP_SOUND_VERSION == 0x136
        func_00E9A0();
#else
        func_00E9A0(0);
#endif
        imp_libsd_18(0, 2, NULL, 0, 0);
        imp_libsd_18(1, 2, NULL, 0, 0);
#if IOP_SOUND_VERSION == 0x20d
        imp_libsd_26(0, func_00FBC8, 0);
        imp_libsd_26(1, func_00FBC8, 0);
#endif
#else
        func_00E9A0(0);
        if ((status & 0x00FFFFFF) != 0) {
            func_00F0D4(24);
            do {
                imp_thbase_33(1000);
                status = imp_libsd_20(0, 0) | imp_libsd_20(1, 0);
            } while ((status & 0x00FFFFFF) != 0);
        }
#endif
        func_00B1E0(D_06D3F0);
#if IOP_SOUND_VERSION <= 0x212
        imp_sysmem_14(receiveEndFormat, D_0165F0);
#endif
        func_00F084(0);
    }
}
