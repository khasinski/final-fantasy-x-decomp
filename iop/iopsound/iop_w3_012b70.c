#include "iopsound.h"

typedef struct {
    s32 f00;
    u8 pad04[0x138];
} TrackEntry; /* size 0x13c = 316 */

typedef struct {
    TrackEntry *tracks; /* 0x000 */
    u8 pad004[0x008];
    u8 f00c[0x10];      /* 0x00c */
    u8 pad01c[0x33c];
    s32 f358;           /* 0x358 */
    u8 pad35c[0x20];
    u16 f37c;           /* 0x37c */
    u8 pad37e[0x02];
    s32 f380;           /* 0x380 */
    s32 f384;           /* 0x384 */
    u8 pad388[0x02];
    s16 f38a;           /* 0x38a */
    u8 pad38c[0x01];
    u8 f38d;            /* 0x38d */
    s8 f38e;            /* 0x38e */
    u8 pad38f[0x715];
    s32 faa4;           /* 0xaa4 */
} MusicCtrl;

typedef struct {
    u8 pad00[0x1c];
    s32 f1c;            /* 0x1c */
    u8 pad20[0x08];
    s32 f28;            /* 0x28 */
    u8 pad2c[0x04];
    s32 f30;            /* 0x30 */
    u8 pad34[0x58];
    s32 f8c;            /* 0x8c */
    u8 pad90[0x08];
    s32 f98;            /* 0x98 */
    u8 pad9c[0x04];
    s32 fa0;            /* 0xa0 */
} StreamInfo;

typedef struct {
    u8 pad00[0x04];
    u16 f04;            /* 0x04 */
} ReverbAttr;

typedef struct {
    u8 pad00[0x26];
    s8 f26;             /* 0x26 */
    u8 pad27[0xc1];
    u32 fe8;            /* 0xe8 */
    u8 padec[IOP_TRACK_TAIL(0x49)];
    s8 f135;            /* 0x135 */
    s8 f136;            /* 0x136 */
    u8 f137;            /* 0x137 */
} VoiceTrack;

typedef struct {
    u8 pad00[0x10];
    s32 f10;            /* 0x10 */
} ToneInfo;

typedef struct {
    VoiceTrack *trk;    /* 0x00 */
    ToneInfo *tone;     /* 0x04 */
    u8 pad08[0x0c];
    s8 f14;             /* 0x14 */
    u8 pad15[0x43];
    u16 voice_id;       /* 0x58 */
    u8 pad5a[0x1a];
} Voice; /* size 0x74 = 116 */

typedef struct {
    s32 f00;            /* 0x00 (0x40) */
    s16 f04;            /* 0x04 (0x44) */
    u16 f06;            /* 0x06 (0x46) */
    u16 f08;            /* 0x08 (0x48) */
    s16 f0a;            /* 0x0a (0x4a) */
    s16 f0c;            /* 0x0c (0x4c) */
    s16 f0e;            /* 0x0e (0x4e) */
    s16 f10;            /* 0x10 (0x50) */
    s16 f12;            /* 0x12 (0x52) */
    u16 f14;            /* 0x14 (0x54) */
    u16 f16;            /* 0x16 (0x56) */
} VoiceStat; /* size 0x18 = 24 */

typedef struct {
    u32 f00;            /* 0x00 */
    u32 f04;            /* 0x04 */
    s32 f08;            /* 0x08 */
    s32 f0c;            /* 0x0c */
    s32 f10;            /* 0x10 */
    s32 f14;            /* 0x14 */
    s32 f18;            /* 0x18 */
    s32 f1c;            /* 0x1c */
    s32 f20;            /* 0x20 */
    s16 f24;            /* 0x24 */
    u16 f26;            /* 0x26 */
    u16 f28;            /* 0x28 */
    u16 f2a;            /* 0x2a */
    u16 f2c;            /* 0x2c */
    u16 f2e;            /* 0x2e */
    u8 f30[0x10];       /* 0x30 */
    VoiceStat voices[48]; /* 0x40 */
} StatusBuf; /* size 0x4c0 = 1216 */

extern StatusBuf *D_018FB4;
extern MusicCtrl *D_01936C;
extern ReverbAttr *D_018728;
extern StreamInfo *D_018754;
extern Voice *D_0192F0;


void func_012B70(s32 *arg) {
    StatusBuf *st = D_018FB4;
    Voice *v;
    VoiceStat *vs;

    st->f04 = 0;
    st->f00 = 0;

    if (D_01936C->f38a != 0) {
        u32 n = 32;
        MusicCtrl *mc = D_01936C;
        TrackEntry *t = mc->tracks;
        s32 i = 0;

        if (mc->f38d < 32) {
            n = mc->f38d;
        }
        do {
            if (t->f00 != 0) {
                st->f00 |= 1 << i;
            }
            t++;
            i++;
        } while (t < mc->tracks + n);

        if (t < mc->tracks + mc->f38d) {
            i = 0;
            do {
                if (t->f00 != 0) {
                    st->f04 |= 1 << i;
                }
                t++;
                i++;
            } while (t < mc->tracks + mc->f38d);
        }
    }

    st->f10 = D_01936C->f358 >> 12;
    st->f24 = D_01936C->f38e;
    st->f26 = D_01936C->f37c;
    st->f20 = D_01936C->f380;

    imp_libsd_24(0, D_018728);
    st->f28 = D_018728->f04;
    st->f2c = imp_libsd_6(0xb80);

    imp_libsd_24(1, D_018728);
    st->f2a = D_018728->f04;
    st->f2e = imp_libsd_6(0xb81);

    func_009360(D_01936C->f00c, st->f30, 16);

    {
        StreamInfo *si = D_018754;
        if (si->f1c != 0 && si->f8c == 0) {
            st->f14 = si->f1c;
            st->f18 = si->f30;
            st->f1c = si->f28;
        } else {
            st->f14 = si->f8c;
            st->f18 = si->fa0;
            st->f1c = si->f98;
        }
    }

    vs = st->voices;
    st->f08 = D_01936C->f384;
    st->f0c = D_01936C->faa4;

    v = D_0192F0;
    do {
        vs->f04 = imp_libsd_6(v->voice_id | 0x500);
        vs->f06 = imp_libsd_6(v->voice_id);
        vs->f08 = imp_libsd_6(v->voice_id | 0x100);
        vs->f06 |= (vs->f06 & 0x4000) << 1;
        vs->f08 |= (vs->f08 & 0x4000) << 1;
        vs->f0a = imp_libsd_6(v->voice_id | 0x200);

        if (v->trk != NULL) {
            if ((vs->f14 & 1) || !(v->trk->fe8 & 0x20)) {
                vs->f00 = v->tone->f10;
                vs->f0c = v->trk->f137;
                vs->f10 = v->f14;
                vs->f0e = v->trk->f135;
                vs->f12 = v->trk->f136;
                vs->f14 = v->trk->f26;
            } else {
                vs->f00 = -1;
                vs->f0c = -1;
                vs->f10 = -1;
                vs->f0e = -1;
                vs->f12 = -1;
                vs->f14 = 0;
            }
        } else {
            vs->f00 = -1;
            vs->f0c = -1;
            vs->f10 = -1;
            vs->f0e = -1;
            vs->f12 = -1;
            vs->f14 = 0;
        }
        vs++;
        v++;
    } while (v < D_0192F0 + 48);

    func_010028(D_018FB4, (void *)*arg, 0x4c0, 0);
}
