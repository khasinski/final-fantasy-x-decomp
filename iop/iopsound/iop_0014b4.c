#include "iopsound.h"

typedef struct Track Track;
typedef struct Tone Tone;
typedef struct Voice Voice;

struct Tone {
    u32 flags;          /* 0x00 */
    u8 pad04[0x12];     /* 0x04 */
    u8 vol;             /* 0x16 */
    u8 pan;             /* 0x17 */
    u8 pad18[0x08];     /* 0x18 */
}; /* size 0x20 = 32 */

struct Track {
    u8 pad00[0x4c];     /* 0x00 */
    s32 unk4c;          /* 0x4c */
    u8 pad50[0x34];     /* 0x50 */
    s32 (*trm_fn)(s32); /* 0x84 */
    u32 trm_step;       /* 0x88 */
    u8 pad8c[0x04];     /* 0x8c */
    s32 trm_depth;      /* 0x90 */
    u8 pad94[0x28];     /* 0x94 */
    s32 pan_out;        /* 0xbc */
};

struct Voice {
    Track *trk;         /* 0x00 */
    Tone *tone;         /* 0x04 */
    s32 *unk08;         /* 0x08 */
    u32 *unk0c;         /* 0x0c */
    u32 *unk10;         /* 0x10 */
    u8 unk14;           /* 0x14 */
    s8 unk15;           /* 0x15 */
    u8 pad16[0x12];     /* 0x16 */
    u32 trm_phase;      /* 0x28 */
    s32 trm_fade_max;   /* 0x2c */
    s32 trm_fade_cnt;   /* 0x30 */
    s16 trm_delay;      /* 0x34 */
    u8 pad36[0x06];     /* 0x36 */
    s32 unk3c;          /* 0x3c */
    s32 unk40;          /* 0x40 */
    u8 pad44[0x08];     /* 0x44 */
    u32 unk4c;          /* 0x4c */
    u8 pad50[0x08];     /* 0x50 */
    u16 voice_id;       /* 0x58 */
    u8 pad5a[0x1a];     /* 0x5a */
}; /* size 0x74 = 116 */

extern u32 D_018714;
extern s16 D_018D70[];

void func_0014B4(Voice *v, s32 mvol) {
    s32 trm;
    s32 vol;
    s32 tmp;
    s32 pan;
    Track *trk;
    u32 voll, volr;

#if IOP_SOUND_VERSION <= 0x212
    vol = mvol + 1;
#else
    vol = 0;
    if (mvol != 0) {
        vol = mvol + 1;
    }
#endif

    vol *= (*v->unk0c >> 12) + 1;
    vol >>= 9;

    if (v->unk15 != 0) {
        vol *= v->unk15 + 1;
        vol >>= 7;
    }

    trk = v->trk;
    tmp = trk->unk4c >> 12;
#if IOP_SOUND_VERSION <= 0x212
    tmp++;
#else
    if (tmp != 0) {
        tmp++;
    }
#endif
    vol *= tmp;
    vol >>= 7;

    vol *= *v->unk08 >> 12;
    vol >>= 14;

    tmp = v->tone->vol & 0x7f;
#if IOP_SOUND_VERSION <= 0x212
    tmp++;
#else
    if (tmp != 0) {
        tmp++;
    }
#endif
    vol *= tmp;
    vol >>= 7;

    if (trk->trm_fn != NULL && v->trm_delay == 0) {
        s32 depth;

        tmp = trk->trm_depth >> 12;
#if IOP_SOUND_VERSION <= 0x212
        depth = vol * tmp + 1;
#else
        if (tmp != 0) {
            tmp++;
        }
        depth = vol * tmp;
#endif
        trm = depth >> 8;
        trm *= trk->trm_fn(v->trm_phase >> 12);
        depth = trm >> 16;

        if (v->trm_fade_max != 0) {
            depth *= v->trm_fade_cnt;
            depth /= v->trm_fade_max;
            if (++v->trm_fade_cnt >= v->trm_fade_max) {
                v->trm_fade_max = 0;
            }
        }

        vol += depth;
        v->trm_phase += v->trk->trm_step;

        if (vol >= 0x4000) {
            vol = 0x3fff;
        } else if (vol < -0x4000) {
            vol = -0x4000;
        }
    }

    if (D_018714 & 4) {
        pan = 128;
    } else if (v->unk4c & 0xc0) {
        pan = (v->unk4c & 0x40) ? 64 : 191;
    } else {
        if (v->tone->pan & 0x80) {
            pan = (v->tone->pan & 0x7f) + 64;
            if (pan == 0) {
                pan = 128;
            }
        } else {
            pan = *v->unk10 >> 12;
        }

        if (v->unk40 != 0) {
            pan += (pan * v->unk40) >> 7;
        }
        pan += v->trk->pan_out;

        if (pan < 0) {
            pan = 0;
        } else if (pan >= 256) {
            pan = 255;
        } else {
            pan &= 0xff;
        }
    }

    if (v->unk3c != 0) {
        vol += (vol * v->unk3c) >> 7;
#if IOP_SOUND_VERSION <= 0x20d
    }

    voll = (vol * D_018D70[pan]) >> 8;
#else
        if (vol >= 0x4000) {
            vol = 0x3fff;
        } else if (vol < -0x4000) {
            vol = -0x4000;
        }
    }

    voll = (vol * D_018D70[pan]) >> 8;
#endif
    voll &= 0x7fff;
    volr = (vol * D_018D70[(u8)~pan]) >> 8;
    volr &= 0x7fff;
    volr = (volr >> 1) | (volr & 0x4000);
    voll = (voll >> 1) | (voll & 0x4000);
    imp_libsd_5(v->voice_id, voll);
    imp_libsd_5(v->voice_id | 0x100, volr);
}
