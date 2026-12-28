#include "iopsound.h"

extern s32 func_00C938(s32, s32);
extern s32 func_00D818(s32, void *);

extern u8 *D_018754;
extern s32 D_018F88[];
extern s32 D_06D2B0[];

typedef struct {
    u8 *f0;
    u8 *f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[112 - 40];
} StreamCh;

#include "types/DmaSlot.h"

#if IOP_SOUND_VERSION == 0x136
s32 func_00DAC4(s32 mask, s32 *halves) {
    s32 pitch0 = 0;
    s32 pitch1 = 0;
    s32 irq;
    s32 position;
    /* DEBT(REG): JP stages the initial SPU core offset in a2. Keeping it
       separate from the loop variable preserves the slot pointer in t0. */
    register s32 base __asm__("$6");
#else
s32 func_00DAC4(void) {
    s32 mask = 0;
#endif
    s32 cur;
    s32 loop;
    StreamCh *s;
    DmaSlot *slot;
    s32 *half;
    s32 *st;

#if IOP_SOUND_VERSION == 0x136
    /* The original IRQ callback pauses the other active core while
       checking its playback address and moving the interrupt forward. */
    if (((StreamCh *)D_018754)[0].f1C != 0 && !(mask & 1)) {
        pitch0 = (u16)imp_libsd_6(0x22c);
        imp_libsd_5(0x22c, 0);
        imp_libsd_5(0x22e, 0);
        irq = imp_libsd_10(0x1f00);
        position = imp_libsd_10(0x226c);
        if (irq != 0x5030) {
            if (position >= imp_libsd_10(0x216c) && position < irq + 32) {
                irq += 512;
                imp_libsd_11(4, 0);
                imp_libsd_9(0x1f00, irq);
                imp_libsd_11(4, 1);
            }
        } else if (position >= irq && position < irq + 0x40) {
            mask |= 1;
        }
    }

    s = (StreamCh *)D_018754;
    if (s[1].f1C != 0 && !(mask & 2)) {
        pitch1 = (u16)imp_libsd_6((u16)(((u16)s[1].f24 << 1) | 0x201));
        s = (StreamCh *)D_018754;
        imp_libsd_5((u16)(((u16)s[1].f24 << 1) | 0x201), 0);
        imp_libsd_5((u16)((((u16)((StreamCh *)D_018754)[1].f24 + 1) << 1) | 0x201), 0);
        irq = imp_libsd_10(0x1f01);
        s = (StreamCh *)D_018754;
        position = imp_libsd_10((u16)(((u16)s[1].f24 << 1) | 0x2241));
        if (irq != 0x5030) {
            if (position >= imp_libsd_10((u16)(((u16)((StreamCh *)D_018754)[1].f24 << 1) | 0x2141)) && position < irq + 32) {
                irq += 512;
                imp_libsd_11(5, 0);
                imp_libsd_9(0x1f01, irq);
                imp_libsd_11(5, 1);
            }
        } else if (position >= irq && position < irq + 0x40) {
            mask |= 2;
        }
    }
    half = halves;
#else
    if (((StreamCh *)D_018754)[0].f1C != 0) {
        cur = imp_libsd_10(0x226c);
        loop = imp_libsd_10(0x216c);
        if (loop != 0x5030) {
            if (cur >= loop && (u32)cur < (u32)(loop + 0x7e0)) {
                mask = 1;
            }
        } else if (cur >= loop && cur < loop + 0x20) {
            mask = 1;
        }
    }

    s = (StreamCh *)D_018754;
    if (s[1].f1C != 0) {
        cur = imp_libsd_10((u16)(((u16)s[1].f24 << 1) | 0x2241));
        s = (StreamCh *)D_018754;
        loop = imp_libsd_10((u16)(((u16)s[1].f24 << 1) | 0x2141));
        if (loop != 0x5030) {
            if (cur >= loop && (u32)cur < (u32)(loop + 0x7e0)) {
                mask |= 2;
            }
        } else if (cur >= loop && cur < loop + 0x20) {
            mask |= 2;
        }
    }

    half = D_018F88;
#endif
    D_06D2B0[0] = mask;
    slot = (DmaSlot *)(D_06D2B0 + 1);
#if IOP_SOUND_VERSION == 0x136
    base = 0;
    if (!(mask & 1)) {
        base = 0x1af00;
        slot++;
        mask >>= 1;
        half++;
    }
    loop = base;
#else
    loop = 0;
#endif
    do {
        if ((mask & 1) && slot->cb == (void *)func_00DAC4) {
            switch (*half) {
            case 0:
                slot->spu_l = loop + 0x5100;
                slot->spu_r = loop + 0x5900;
                slot->size = 0x1000;
                break;
            case 1:
                slot->spu_l = loop + 0x6100;
                slot->spu_r = loop + 0x6900;
                slot->size = 0x1000;
                break;
            case 16:
                slot->spu_l = loop + 0x5100;
                slot->spu_r = loop + 0x5100;
                slot->size = 0x800;
                break;
            case 17:
                slot->spu_l = loop + 0x6100;
                slot->spu_r = loop + 0x6100;
                slot->size = 0x800;
                break;
            }
            *half ^= 1;
        }
        half++;
        slot++;
        loop += 0x1af00;
        mask >>= 1;
    } while (mask != 0);

    st = D_06D2B0;
    if (st[0] & 1) {
        void *cb = ((DmaSlot *)(st + 1))->cb;
        if (cb == (void *)func_00C938) {
            func_00C938(1, 0);
        } else if (cb == (void *)func_00DAC4) {
            func_00D818(0, (DmaSlot *)(st + 1));
        }
        st = D_06D2B0;
    }
    if (st[0] & 2) {
        void *cb = ((DmaSlot *)(st + 1))[1].cb;
        if (cb == (void *)func_00C938) {
            func_00C938(2, 0);
        } else if (cb == (void *)func_00DAC4) {
            func_00D818(1, &((DmaSlot *)(st + 1))[1]);
        }
    }
#if IOP_SOUND_VERSION == 0x136
    mask = D_06D2B0[0];
    if (((StreamCh *)D_018754)[0].f1C != 0 && !(mask & 1)) {
        imp_libsd_5(0x22c, (u16)pitch0);
        imp_libsd_5(0x22e, (u16)pitch0);
    }
    s = (StreamCh *)D_018754;
    if (s[1].f1C != 0 && !(mask & 2)) {
        imp_libsd_5((u16)(((u16)s[1].f24 << 1) | 0x201), (u16)pitch1);
        imp_libsd_5((u16)((((u16)((StreamCh *)D_018754)[1].f24 + 1) << 1) | 0x201), (u16)pitch1);
    }
#endif
    return mask;
}
