/* tu_102 0x15a560-0x15b340: low; ~audio (config/tu_map.tsv) */
/* Sound of the movie player. movie_str.c passes the audio blocks of the movie file here; it is decoded from ADPCM or
 * delta-coded data, or taken as plain samples, and sent to the straight stream of the sound driver, together with AC3
 * data when Dolby sound is on. If the driver is not ready, up to two blocks wait in the work area. One unrelated
 * function expands a character of the 8x16 debug font to pixels. */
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

void audioInit(MovieStrWork *s)
{
    g_AudioStartCount = 0;
    s->blocksBeforeStart = 1;
    s->soundStarted = 0;
    s->fadeStep = 0;
    s->volume = 0;
    s->sentVolume = -1;
    s->pendingPcm[0] = 0;
    s->pendingPcm[1] = 0;
    s->pendingAc3[0] = 0;
    s->pendingAc3[1] = 0;
    s->soundOff = 0;
    s->soundBlock = 0;
    s->pendingBlock[0] = -1;
    s->pendingBlock[1] = -1;
    s->lastSentBlock = -1;
#ifndef FFX_TARGET_JP
    SqsSetStraightStreamAreaSize(s->pcmBytes * 2);
#endif
    SndSetStraightStreamVolumeDirect(0);
}

void audioStop(MovieStrWork *s)
{
    if (g_AudioStartCount != 0) {
        s->sentVolume = -1;
        s->volume = 0;
        s->fadeStep = 0;
        s->soundStarted = 0;
        s->blocksBeforeStart = 2;
        SndSetStraightStreamVolumeDirect(0);
        SqsStraightStreamingStop();
        g_AudioStartCount = 0;
        SndDataSendSync(1);
    }
}

void AudioStartStream(MovieStrWork *s)
{
    if (s->soundOff == 0) {
        SqsStraightStreamingStart();
        s->soundStarted = 1;
        s->sentVolume = -1;
        s->volume = 0;
        s->fadeStep = 0;
    }
}

void SndDataSendStraightStream_sub(void *pcm, void *ac3, void *unused, int block, MovieStrWork *s)
{
    FlushCache(0);
    SndDataSendStraightStream(pcm, ac3, unused, block);
    if (s->lastSentBlock + 1 != block) {
        s->orderErrors++;
    }
    s->lastSentBlock = block;
}

void alreadyStarted_inc(MovieStrWork *s) {
    if (g_AudioStartCount < s->blocksBeforeStart) {
        g_AudioStartCount++;
    }
}

void AudioStartOnce(MovieStrWork *s)
{
    if (g_AudioStartCount == s->blocksBeforeStart) {
        AudioStartStream(s);
        g_AudioStartCount = s->blocksBeforeStart + 1;
    }
}

int SqsStraightStreamingDataEnableStatus(void);

void audioDma(s16 *pcm, void *ac3, MovieStrWork *s)
{
    int half;
    void *waiting;

    if (s->soundOff != 0) {
        return;
    }
    alreadyStarted_inc(s);
    if (SqsStraightStreamingDataEnableStatus() == 0) {
        if (s->pendingPcm[0] != 0 && s->pendingPcm[1] != 0) {
            s->overflowErrors++;
        }
        half = (s->pendingBlock[0] > s->pendingBlock[1]);
        s->pendingPcm[half] = 1;
        memcpy(s->waitingPcm[half], pcm, MOVIE_PCM_BYTES(s));
        if (s->dolby != 0 && ac3 != 0) {
            s->waitingAc3[half] = *(MovieAc3Block *)ac3;
            s->pendingAc3[half] = 1;
        }
        s->pendingBlock[half] = s->soundBlock;
        return;
    }
    waiting = 0;
    if (s->pendingPcm[0] != 0 || s->pendingPcm[1] != 0) {
        half = 0;
        if (s->pendingBlock[0] == -1) {
            half = 1;
        } else if (s->pendingBlock[1] < s->pendingBlock[0] && s->pendingBlock[1] >= 0) {
            half = 1;
        }
        if (s->dolby != 0 && ac3 != 0) {
            waiting = &s->waitingAc3[half];
        }
        SndDataSendStraightStream_sub(s->waitingPcm[half], waiting, 0, s->pendingBlock[half], s);
        memcpy(s->waitingPcm[half], pcm, MOVIE_PCM_BYTES(s));
        if (s->dolby != 0 && ac3 != 0) {
            s->waitingAc3[half] = *(MovieAc3Block *)ac3;
            s->pendingAc3[half] = 1;
        }
        s->pendingBlock[half] = s->soundBlock;
    } else {
        if (s->dolby != 0) {
            waiting = ac3;
        }
        SndDataSendStraightStream_sub(pcm, waiting, 0, s->soundBlock, s);
    }
    SndDataSendSync(1);
}

void MovieViewer_AdpcmDecode(const u8 *src, s16 *out, s32 *state);

void AudioDecodeBlocks(u8 *src, u8 *dst, u8 *ac3, MovieStrWork *s)
{
    s32 *state = (s32 *)src;
    s16 *out = (s16 *)dst;
    int i;

    s->adpcmState[0][0] = state[0];
    s->adpcmState[0][1] = state[1];
    s->adpcmState[1][0] = state[2];
    s->adpcmState[1][1] = state[3];
    src += 0x10;
    for (i = 0; i < 25; i++) {
        MovieViewer_AdpcmDecode(src, (s16 *)dst, s->adpcmState[0]);
        src += 0x90;
        dst += 0x200;
        MovieViewer_AdpcmDecode(src, (s16 *)dst, s->adpcmState[1]);
        src += 0x90;
        dst += 0x200;
    }
    audioDma(out, ac3, s);
}

extern s32 g_AdpcmFilterTable[][2];

void MovieViewer_AdpcmDecode(const u8 *src, s16 *out, s32 *state)
{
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

void AudioMixHalves(s16 *pcm, void *ac3, MovieStrWork *s)
{
    int blockIndex;
    int sample;
    s16 *block;
    int mixed;

    if (s->mono != 0) {
        block = pcm;
        for (blockIndex = 0; blockIndex < 25; blockIndex++) {
            for (sample = 0; sample < 256; sample++) {
                mixed = (block[sample] + block[sample + 256]) / 2;
                block[sample] = mixed;
                block[sample + 256] = mixed;
            }
            block += 512;
        }
    }
    audioDma(pcm, ac3, s);
}

/* Bit 7 of a byte: it holds a 7-bit difference; otherwise two bytes hold a 15-bit one. The shift and the division extend the sign. */
void AudioDeltaDecode(u8 *src, s16 *out, int size, void *ac3, MovieStrWork *s)
{
    int prev;
    s16 sample;
    int in;
    int count;
    int code;
    int delta;

    in = 0;
    count = 0;
    prev = 0;
    while (in < size) {
        code = src[in];
        if (code & 0x80) {
            delta = (s8)(code << 1) / 2;
            in += 1;
        } else {
            delta = (s8)(code << 1) / 2;
            delta = src[in + 1] | (delta << 8);
            in += 2;
        }
        sample = delta + prev;
        out[count++] = sample;
        prev = sample;
    }
    AudioMixHalves(out, ac3, s);
}

void AudioSaDecode(u8 *in, s16 *out, int size, void *ac3, MovieStrWork *s)
{
    u8 *codes = s->decodedPcm + MOVIE_PCM_CAPACITY;
    int prev;
    s16 sample;
    int pos;
    int count;
    int code;
    int delta;

    sa_decode(codes, in);
    pos = 0;
    count = 0;
    prev = 0;
    while (pos < size) {
        code = codes[pos];
        if (code & 0x80) {
            delta = (s8)(code << 1) / 2;
            pos += 1;
        } else {
            delta = (s8)(code << 1) / 2;
            delta = codes[pos + 1] | (delta << 8);
            pos += 2;
        }
        sample = delta + prev;
        out[count++] = sample;
        prev = sample;
    }
    AudioMixHalves(out, ac3, s);
}

typedef struct {
    u8 b[0x700];
} Ac3NullBlk;

/* DEBT(FAKE): plain s16 samples. The union only makes the store in null_ac3_data_ten alias everything, so that the length is read again after it. */
typedef union PcmSample {
    s16 value;
    u8 byte[2];
} PcmSample;

extern Ac3NullBlk g_Ac3NullBlock;
void movie_wait(void);

void null_ac3_data_ten(int frames, MovieStrWork *s)
{
    PcmSample *pcm = (PcmSample *)s->decodedPcm;
    Ac3NullBlk *ac3;
    int i;

    for (i = 0; i < MOVIE_PCM_BYTES(s) / 2; i++) {
        pcm[i].value = -(i & 1);
    }
    ac3 = (Ac3NullBlk *)s->waitingAc3;
    for (i = 0; i < 5; i++) {
        ac3[i] = g_Ac3NullBlock;
    }
    s->soundBlock = 0;
    s->lastSentBlock = -1;
    frames /= 4;
    frames = ((frames + 5) / 6) * 6;
    i = 0;
    while (i < frames) {
        if (SqsStraightStreamingDataEnableStatus() != 0) {
            SndDataSendStraightStream_sub(pcm, ac3, 0, s->soundBlock, s);
            i++;
            SndDataSendSync(1);
            s->soundBlock++;
        }
        alreadyStarted_inc(s);
        AudioStartOnce(s);
        movie_wait();
    }
}

#ifndef FFX_PARTIAL_EE
/* Predictor coefficients for the two previous samples in MovieViewer_AdpcmDecode. */
s32 g_AdpcmFilterTable[][2] PAL_DATA("adpcm_filters") = {
    { 0, 0 }, { 60, 0 }, { 115, -52 }, { 98, -55 }, { 122, -60 }
};
#endif
