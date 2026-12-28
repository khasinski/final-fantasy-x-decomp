#include "iopsound.h"

typedef struct {
    void *f00;          /* 0x00 */
    u8 pad04[0x12];
    u8 f16;             /* 0x16 */
    u8 pad17[0x35];
    u32 f4c;            /* 0x4c */
    u8 pad50[0x10];
    u32 f60;            /* 0x60 */
    u8 pad64[0x10];
} Voice; /* size 0x74 = 116 */

typedef struct {
    u8 pad00[0x04];
    u32 f04;            /* 0x04 */
    u8 pad08[0x04];
    s32 f0c;            /* 0x0c */
    u16 f10;            /* 0x10 */
    u8 pad12[0x02];
    u32 f14;            /* 0x14 */
} StreamArg;

typedef struct {
    void *f00;          /* 0x00 */
    void *f04;          /* 0x04 */
    u8 pad08[0x08];
    s32 f10;            /* 0x10 */
    s32 f14;            /* 0x14 */
    u32 f18;            /* 0x18 */
    volatile u32 f1c;   /* 0x1c */
    u8 pad20[0x04];
    s32 f24;            /* 0x24 */
    s32 f28;            /* 0x28 */
    s32 f2c;            /* 0x2c */
    u8 pad30[0x14];
    u32 f44;            /* 0x44 */
    u8 pad48[0x20];
    u32 f68;            /* 0x68 */
    u8 pad6c[0x04];
} StreamCtrl; /* size 0x70 = 112 */

typedef struct {
    u8 pad00[0x10];
    s32 f10;
    s32 f14;
} DmaSlot;

extern StreamCtrl *D_018754;
extern void *D_019324;
extern Voice *D_0192F0;
extern s32 D_01932C;
extern u8 D_06D2B0[];
extern s32 D_018F88[];

extern s32 func_00CBB4(StreamCtrl *, s32);
#if IOP_SOUND_VERSION == 0x136
extern s32 func_00E9A0(void);
extern s32 func_00DAC4(s32, s32 *);
#else
extern s32 func_00E9A0(s32);
#endif
extern void func_00FDF4(s32, void *, s32);
extern s32 func_00FC2C(s32, s32, void *, s32, s32);
extern u32 func_00CFB4(StreamCtrl *, u32 *);
extern s32 func_00D6B4(s32 ch);
extern s32 func_00D5EC(s32 ch);

void func_00D014(s32 arg0, void *arg1) {
    StreamCtrl *s = D_018754;
    s32 core = (arg0 < 2);
    StreamArg *sa = (StreamArg *)arg1;
    s32 voice;
    s32 v2;
    u32 reg1, reg2;
    u32 mask;
    s32 tmp;

    if (core != 0) {
        s++;
    }

    func_00F084(20);
    func_00F038(core == 0 ? 21 : 22);

    if (core != 0) {
        voice = func_00CBB4(s, 2);
        if (voice == -1) {
            return;
        }
    } else {
        s->f00 = D_019324;
        D_0192F0[22].f00 = NULL;
        D_0192F0[22].f16 = 2;
        {
            Voice *v = &D_0192F0[22];
            v->f4c &= ~0xd;
            v->f60 = (v->f60 & ~0x1f0000) | 4;
        }
        D_0192F0[23].f00 = NULL;
        D_0192F0[23].f16 = 2;
        {
            Voice *v = &D_0192F0[23];
            v->f4c &= ~0xd;
        }
        {
            Voice *v = &D_0192F0[22];
            v->f60 = (v->f60 & ~0x1f0000) | 4;
        }
        voice = 22;
    }

    reg1 = (core | (voice << 1) | 0x400) & 0xffff;
    tmp = imp_libsd_6(reg1) & 0xffe0;
    imp_libsd_5(reg1, tmp | 4);
    v2 = voice + 1;
    reg2 = (core | (v2 << 1) | 0x400) & 0xffff;
    tmp = imp_libsd_6(reg2) & 0xffe0;
    imp_libsd_5(reg2, tmp | 4);

    mask = (1 << voice) | (1 << v2);
    imp_libsd_7(core | 0x1600, mask);
#if IOP_SOUND_VERSION <= 0x20d
    tmp = imp_libsd_20((s16)core, 0);
    if (tmp & 0xffffff) {
#else
    if (imp_libsd_20(core, 0) & 0xffffff) {
#endif
        func_00F0D4(24);
    }
#if IOP_SOUND_VERSION == 0x136
    func_00E9A0();
#else
    func_00E9A0(0);
#endif
#if IOP_SOUND_VERSION <= 0x20d
    imp_libsd_18((s16)core, 2, 0, 0, 0);
#else
    func_00FD60(core, 2, 0, 0, 0);
#endif
#if IOP_SOUND_VERSION == 0x136
    imp_libsd_11(core | 4, 0);
#endif
    func_00FDF4(core, NULL, 0);
#if IOP_SOUND_VERSION == 0x136
    imp_libsd_9(core | 0x1f00, 0x400000);
    imp_libsd_27(func_00DAC4, D_018F88);
#endif

    {
        u8 *p = D_06D2B0;
        DmaSlot *ds = (DmaSlot *)(p + core * 20);
        ds->f14 = 0;
        ds->f10 = 0;
    }

    s->f10 = arg0;
    s->f18 = sa->f04;
    if (D_01932C != 0) {
        s->f18 |= 0x100;
    }
    s->f04 = arg1;
    {
        s32 f0c = sa->f0c;
        u32 vol;
        u32 v = 0x80;
        s->f24 = voice;
        s->f28 = f0c;
        s->f2c = f0c;
        vol = sa->f14 & 0x7f;
        if (vol != 0) {
            v = vol + 1;
            s->f14 = v;
            s->f1c = mask;
        } else {
            s->f14 = v;
            s->f1c = mask;
        }
    }
    s->f44 = 0;
    imp_libsd_7(core | 0x1600, s->f1c);

    tmp = core * 0x1af00;
    s->f68 = sa->f10;

    if (s->f18 & 1) {
        D_018F88[core] = 1;
        func_00FDF4(core, func_00D6B4, 0);
#if IOP_SOUND_VERSION <= 0x20d
        func_00FC2C(core, 0, s->f04, tmp + 0x5100, 0x1000);
#else
        while (func_00FC2C(core, 0, s->f04, tmp + 0x5100, 0x1000) <= 0) {
            imp_thbase_33(1000);
        }
#endif
        func_00CFB4(s, &s->f44);
    } else {
        D_018F88[core] = 17;
        func_00FDF4(core, func_00D5EC, 0);
#if IOP_SOUND_VERSION <= 0x20d
        func_00FC2C(core, 0, s->f04, tmp + 0x5100, 0x800);
#else
        while (func_00FC2C(core, 0, s->f04, tmp + 0x5100, 0x800) <= 0) {
            imp_thbase_33(1000);
        }
#endif
        func_00CFB4(s, &s->f44);
    }
}
