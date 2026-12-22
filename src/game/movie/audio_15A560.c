/* tu_102 0x15a560-0x15b340: low; ~audio (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_map.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/movie_work.h"

int func_0015A560(void) {
    return 0;
}

void MovieDebug_ExpandFontChar(u8 *out, int ch)
{
    const u8 *src = g_YiAsciiFont8x16 + (ch - 0x20) * 16;
    int off = 0;
    int y;
    int x;
    u8 bits;
    u32 mask;

    for (y = 0; y < 16; y++) {
        bits = *src++;
        mask = 0x80;
        for (x = 0; x < 8; x++) {
            if (mask & bits) {
                out[off + 0] = 0xFF;
                out[off + 1] = 0xFF;
                out[off + 2] = 0xFF;
                out[off + 3] = 0x80;
                out[off + 4] = 0xFF;
                out[off + 5] = 0xFF;
                out[off + 6] = 0xFF;
                out[off + 7] = 0x80;
            } else {
                out[off + 0] = 0;
                out[off + 1] = 0;
                out[off + 2] = 0;
                out[off + 3] = 0;
                out[off + 4] = 0;
                out[off + 5] = 0;
                out[off + 6] = 0;
                out[off + 7] = 0;
            }
            off += 8;
            mask >>= 1;
        }
    }
}

void HddMenuCallEnterFunc(void) {
    g_HddMenuEnterFunc();
}

void audioInit(S58FE54 *s)
{
    g_AudioStartCount = 0;
    s->w50750 = 1;
    s->b50765 = 0;
    s->w506CC = 0;
    s->w506D0 = 0;
    s->w506D4 = -1;
    s->b5076A = 0;
    s->b5076B = 0;
    s->b50768 = 0;
    s->b50769 = 0;
    s->b50766 = 0;
    s->w50720 = 0;
    s->w50724 = -1;
    s->w50728 = -1;
    s->w5072C = -1;
    SqsSetStraightStreamAreaSize(s->w50758 * 2);
    SndSetStraightStreamVolumeDirect(0);
}

void audioStop(S58FE54 *s)
{
    if (g_AudioStartCount != 0) {
        s->w506D4 = -1;
        s->w506D0 = 0;
        s->w506CC = 0;
        s->b50765 = 0;
        s->w50750 = 2;
        SndSetStraightStreamVolumeDirect(0);
        SqsStraightStreamingStop();
        g_AudioStartCount = 0;
        SndDataSendSync(1);
    }
}

void AudioStartStream(S58FE54 *s)
{
    if (s->b50766 == 0) {
        SqsStraightStreamingStart();
        s->b50765 = 1;
        s->w506D4 = -1;
        s->w506D0 = 0;
        s->w506CC = 0;
    }
}

void SndDataSendStraightStream_sub(int a, int b, int c, int d, S58FE54 *s)
{
    FlushCache(0);
    SndDataSendStraightStream(a, b, c, d);
    if (s->w5072C + 1 != d) {
        s->b5076F++;
    }
    s->w5072C = d;
}

void alreadyStarted_inc(int a) {
    if (g_AudioStartCount < *(int *)(a + 0x50750)) { /* DEBT(CAST): raw address arithmetic, base object unknown */
        g_AudioStartCount++;
    }
}

void AudioStartOnce(S58FE54 *s)
{
    if (g_AudioStartCount == s->w50750) {
        AudioStartStream(s);
        g_AudioStartCount = s->w50750 + 1;
    }
}

typedef struct {
    u8 b[0x2300];
} AudioSubBlk;

typedef struct {
    u8 pad0[0x3CDC0];
    u8 buf3CDC0[2][0x7800];
    AudioSubBlk buf4BDC0[2];
    u8 pad503C0[0x50714 - 0x503C0];
    s32 w50714;
    u8 pad50718[8];
    s32 w50720;
    s32 w50724[2];
    u8 pad5072C[0x50758 - 0x5072C];
    s32 w50758;
    u8 pad5075C[10];
    s8 b50766;
    s8 b50767;
    s8 b50768[2];
    s8 b5076A[2];
    u8 pad5076C[4];
    u8 b50770;
} __attribute__((aligned(8))) AudioDmaCtx;

int SqsStraightStreamingDataEnableStatus(void);
void SndDataSendSync(int);

void audioDma(s16 *buf, int sub, S58FE54 *s0)
{
    AudioDmaCtx *s = (AudioDmaCtx *)s0;
    int idx;
    void *sub_ptr;

    if (s->b50766 != 0) {
        return;
    }
    alreadyStarted_inc((int)s);
    if (SqsStraightStreamingDataEnableStatus() == 0) {
        if (s->b5076A[0] != 0 && s->b5076A[1] != 0) {
            s->b50770++;
        }
        idx = (s->w50724[0] > s->w50724[1]);
        s->b5076A[idx] = 1;
        func_002EEF1C((u8 *)s + idx * 0x7800 + 0x3CDC0, buf, s->w50758);
        if (s->w50714 != 0 && sub != 0) {
            s->buf4BDC0[idx] = *(AudioSubBlk *)sub;
            s->b50768[idx] = 1;
        }
        s->w50724[idx] = s->w50720;
        return;
    }
    sub_ptr = 0;
    if (s->b5076A[0] != 0 || s->b5076A[1] != 0) {
        idx = 0;
        if (s->w50724[0] == -1) {
            idx = 1;
        } else if (s->w50724[1] < s->w50724[0] && s->w50724[1] >= 0) {
            idx = 1;
        }
        if (s->w50714 != 0 && sub != 0) {
            sub_ptr = &s->buf4BDC0[idx];
        }
        SndDataSendStraightStream_sub((int)s->buf3CDC0[idx], (int)sub_ptr, 0, s->w50724[idx], s0);
        func_002EEF1C((void *)((idx * 0x7800 + (u32)s) + 0x3CDC0), buf, s->w50758);
        if (s->w50714 != 0 && sub != 0) {
            s->buf4BDC0[idx] = *(AudioSubBlk *)sub;
            s->b50768[idx] = 1;
        }
        s->w50724[idx] = s->w50720;
    } else {
        if (s->w50714 != 0) {
            sub_ptr = (void *)sub;
        }
        SndDataSendStraightStream_sub((int)buf, (int)sub_ptr, 0, s->w50720, s0);
    }
    SndDataSendSync(1);
}

typedef struct {
    u8 pad0[0x505B0];
    s32 w505B0[2][2]; /* two decoder state words per channel, taken from the block header */
} AudioDecCtx; /* DEBT(NAME): guess */

void MovieViewer_AdpcmDecode(u8 *src, u8 *dst, s32 *state); /* DEBT(TYPE): still asm; types as passed here */

void AudioDecodeBlocks(u8 *a, u8 *b, u8 *c, S58FE54 *s0)
{
    AudioDecCtx *s = (AudioDecCtx *)s0;
    s32 *hdr = (s32 *)a;
    u8 *out = b;
    int i;

    s->w505B0[0][0] = hdr[0];
    s->w505B0[0][1] = hdr[1];
    s->w505B0[1][0] = hdr[2];
    s->w505B0[1][1] = hdr[3];
    a += 0x10;
    for (i = 0; i < 25; i++) {
        MovieViewer_AdpcmDecode(a, b, s->w505B0[0]);
        a += 0x90;
        b += 0x200;
        MovieViewer_AdpcmDecode(a, b, s->w505B0[1]);
        a += 0x90;
        b += 0x200;
    }
    audioDma((s16 *)out, (int)c, s0);
}

extern s32 g_AdpcmFilterTable[][2];

void MovieViewer_AdpcmDecode(u8 *src, u8 *dst, s32 *state)
{
    s16 *out = (s16 *)dst;
    s32 s1 = state[0];
    s32 s2 = state[1];
    int i;
    int mask;
    int j;

    mask = 0xFFFF0000;
    for (i = 0; i < 16; i++) {
        u8 hdr = *src++;
        int shift = hdr & 0xF;
        int filter = (s8)hdr >> 4;
        s32 f0 = g_AdpcmFilterTable[filter][0];
        s32 f1 = g_AdpcmFilterTable[filter][1];

        s16 *p = out + 1;

        for (j = 7; j >= 0; j--) {
            s8 b = *src++;
            s32 d;
            s32 sample;

            d = (b & 0xF) << 12;
            if (d & 0x8000) {
                d |= mask;
            }
            sample = (d >> shift) + (s1 * f0 + s2 * f1) / 64;
            s2 = s1;
            s1 = sample;
            p[-1] = sample;

            d = (b & 0xF0) << 8;
            if (d & 0x8000) {
                d |= mask;
            }
            sample = (d >> shift) + (s1 * f0 + s2 * f1) / 64;
            s2 = s1;
            s1 = sample;
            p[0] = sample;
            p += 2;
            out += 2;
        }
    }
    state[0] = s1;
    state[1] = s2;
}

void AudioMixHalves(s16 *buf, int n, S58FE54 *s)
{
    int i;
    int j;
    s16 *p;
    int v;

    if (s->b50767 != 0) {
        p = buf;
        for (i = 0; i < 25; i++) {
            for (j = 0; j < 256; j++) {
                v = (p[j] + p[j + 256]) / 2;
                p[j] = v;
                p[j + 256] = v;
            }
            p += 512;
        }
    }
    audioDma(buf, n, s);
}

int func_002EF240(char *fmt, ...); /* newlib printf, as declared in ffx/t2.h */

/* Sign-extends the 7-bit value of a delta byte.
   DEBT(ORDER): the do/while (0) is needed. Its loop notes keep the index increment behind the shifts in the
   scheduler; written as a plain statement the two change places. */
#define DELTA7(d, v) do { (d) = ((v) << 25) >> 25; } while (0) /* DEBT(NAME): guess */

void AudioDeltaDecode(u8 *src, s16 *buf, int len, int n, S58FE54 *s)
{
    int prev;
    s16 cur;
    int i;
    int j;
    int v;
    int d;

    i = 0;
    j = 0;
    prev = 0;
    while (i < len) {
        v = src[i];
        if (v & 0x80) {
            DELTA7(d, v);
            i += 1;
        } else {
            DELTA7(d, v);
            d = src[i + 1] | (d << 8);
            i += 2;
        }
        cur = d + prev;
        buf[j++] = cur;
        prev = cur;
    }
    if (0) {
        /* DEBT(PADDING): the original keeps 16 unused bytes of outgoing-argument space and still ends in a
           tail call. A call with a ninth argument that is compiled and then dropped as unreachable leaves
           exactly that (a local would cost the tail call). Which call it was is not known. */
        func_002EF240(0, 0, 0, 0, 0, 0, 0, 0, 0);
    }
    AudioMixHalves(buf, n, s);
}

void AudioSaDecode(u8 *in, s16 *out, int n, int sub, S58FE54 *s)
{
    u8 *buf = s->buf2DDC0 + 0x7800;
    int prev;
    s16 cur;
    int i;
    int j;
    int v;
    int d;

    sa_decode((int)buf, in); /* DEBT(CAST): sa_decode takes the output address as int */
    i = 0;
    j = 0;
    prev = 0;
    while (i < n) {
        v = buf[i];
        if (v & 0x80) {
            DELTA7(d, v);
            i += 1;
        } else {
            DELTA7(d, v);
            d = buf[i + 1] | (d << 8);
            i += 2;
        }
        cur = d + prev;
        out[j++] = cur;
        prev = cur;
    }
    if (0) {
        /* DEBT(PADDING): 16 unused bytes of outgoing-argument space, as in AudioDeltaDecode. */
        func_002EF240(0, 0, 0, 0, 0, 0, 0, 0, 0);
    }
    AudioMixHalves(out, sub, s);
}

typedef struct {
    u8 b[0x700];
} Ac3NullBlk;

extern Ac3NullBlk g_Ac3NullBlock;
void movie_wait(void);

void null_ac3_data_ten(int frames, S58FE54 *s0)
{
    AudioDmaCtx *s = (AudioDmaCtx *)s0;
    s16 *pcm = (s16 *)((u8 *)s + 0x2DDC0);
    Ac3NullBlk *ac3;
    int i;

    i = 0;
    if (s->w50758 / 2 > 0) {
        do {
            ((volatile s16 *)pcm)[i] = -(i & 1); /* DEBT(FAKE): plain PCM buffer; keeps the stores in the loop */
            i++;
        } while (i < ((volatile AudioDmaCtx *)s)->w50758 / 2); /* DEBT(FAKE): forces the per-iteration reload */
    }
    ac3 = (Ac3NullBlk *)((u8 *)s + 0x4BDC0);
    for (i = 0; i < 5; i++) {
        __builtin_memcpy(&ac3[i], &g_Ac3NullBlock, 0x700);
    }
    s->w50720 = 0;
    ((S58FE54 *)s)->w5072C = -1;
    frames /= 4;
    frames = ((frames + 5) / 6) * 6;
    i = 0;
    while (i < frames) {
        if (SqsStraightStreamingDataEnableStatus() != 0) {
            SndDataSendStraightStream_sub((int)pcm, (int)ac3, 0, s->w50720, s0);
            i++;
            ((int (*)(int))SndDataSendSync)(1);
            s->w50720++;
        }
        alreadyStarted_inc((int)s);
        AudioStartOnce(s0);
        movie_wait();
    }
}
