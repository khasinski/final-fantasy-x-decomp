#include "reverb.h"
#include "sound_log.h"

typedef struct {
    s32 unk00;
    s32 unk04;
    s16 unk08;
    s16 unk0A;
    s32 unk0C;
    s32 unk10;
} S008824_Eff;

extern char D_0160A8[];
extern char D_0160C4[];
extern char D_016120[];
extern char D_016148[];
extern u8 D_017700[];
extern S008824_Eff *D_018728;
extern s32 D_018734[];
extern s32 D_01877C;
extern volatile s32 D_019350;

void func_008824(s8 *a0, s32 a1, s32 a2, s32 a3) {
    s32 size;
    s32 chunk;

    func_00F120(12);
    imp_libsd_24(0, D_018728);
    if (D_018728->unk04 != a0[9]) {
        if (D_019350 != 0) {
            IOP_LOG(D_016120, D_0160A8, D_016148, D_0160C4);
            func_00F0D4(12);
        }
    }
    if (D_019350 == 0 && D_018728->unk04 != a0[9]) {
        D_019350 |= 1;
        func_00F038(16);
        size = D_01877C;
        imp_libsd_11(2, 0);
        imp_libsd_11(3, 0);
        D_018728->unk04 = a0[9];
        D_018728->unk0A = 0;
        D_018728->unk08 = 0;
        D_018728->unk0C = 0;
        D_018728->unk10 = 0;
        imp_libsd_23(0, D_018728);
        imp_libsd_23(1, D_018728);
        chunk = 0x1000;
        if (size <= 0x1000) {
            chunk = size;
        }
        {
            ReverbDmaState *st = &D_06D270;
            st->rem0 = size - chunk;
            st->rem1 = size - chunk;
            st->callback = func_008214;
            st->args.clearReverb = 1;
            st->args.header = a0;
            st->args.waveAddress = a1;
            st->args.sequenceId = a2;
            st->args.startOffset = a3;
            st->ptr0 = D_018734[0] + chunk;
            st->ptr1 = D_018734[1] + chunk;
            if (size > 0x1000) {
                func_00FDF4(0, func_0086F8, 0);
                func_00FDF4(1, func_0086F8, 0);
            } else {
                func_00FDF4(0, 0, 0);
                func_00FDF4(1, st->callback, &st->args);
            }
        }
        func_00FC2C(0, 0, D_017700, D_018734[0], chunk);
        func_00FC2C(1, 0, D_017700, D_018734[1], chunk);
    } else {
        ReverbDmaState *st = &D_06D270;
        st->args.clearReverb = 0;
        st->args.header = a0;
        st->args.waveAddress = a1;
        st->args.sequenceId = a2;
        st->args.startOffset = a3;
        func_008214(1, &st->args);
    }
}
