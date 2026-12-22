/* tu_276 0x251178-0x254028: medium; ~Sqs (config/tu_map.tsv) */
#define SqsIopCommandSend _hdr_SqsIopCommandSend
#include "common.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/status_history.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"
#include "ffx/op_sif_ext.h"
#undef SqsIopCommandSend

int SqsIopCommandSend(void);

int Sqs_CallRpc(int cmd, int nowait)
{
    int i;

    while (sceSifCheckStatRpc(D_0069BF20) != 0) {
        for (i = 0x10000; i != -1; i--) {
        }
    }
    while (sceSifCallRpc(D_0069BF20, cmd, nowait == 0, D_00327018, 0x40, D_00327020, 0x400, 0, 0) < 0) {
        for (i = 0x10000; i != -1; i--) {
        }
    }
}

void Sqs_CallRpc2(int cmd, int nowait, SifRpcEndFunc endfunc, volatile void *efarg) /* volatile: SIF RPC async callback arg */
{
    int i;

    while (sceSifCheckStatRpc(&D_0069BF48) != 0) {
        for (i = 0x10000; i != -1; i--) {
        }
    }
    while (sceSifCallRpc(&D_0069BF48, cmd, nowait == 0, D_0032701C, 0x40, D_00327024, 0x40, endfunc, efarg) < 0) {
        for (i = 0x10000; i != -1; i--) {
        }
    }
}

extern char D_00573680[];
typedef struct {
    int w0, w4, w8, wC, w10, w14, w18, w1C;
} SqsCmdPkt;
extern SqsCmdPkt *_pkt_D_0032702C __asm__("D_0032702C");

void SqsIopCommandAppend(int cmd, int a, int b, int c, int d, int e, int f, int g)
{
    int i;
    u16 *src;
    u16 *dst;

    switch (cmd) {
    case 0x34:
        if ((int *)(_pkt_D_0032702C + 4) > &D_0069CD40) {
            if (D_00327008 & 1) {
                func_002EF240(D_00573680);
            }
            SqsIopCommandSend();
        }
        _pkt_D_0032702C->w0 = cmd;
        _pkt_D_0032702C->w4 = b;
        _pkt_D_0032702C->w8 = c;
        func_002F072C((char *)&_pkt_D_0032702C->wC, (const char *)a);
        _pkt_D_0032702C += 4;
        break;
    case 0xE:
        if ((int *)(_pkt_D_0032702C + 2) > &D_0069CD40) {
            if (D_00327008 & 1) {
                func_002EF240(D_00573680);
            }
            SqsIopCommandSend();
        }
        _pkt_D_0032702C->w0 = cmd;
        src = (u16 *)a;
        dst = (u16 *)(_pkt_D_0032702C + 1);
        for (i = 0xF; i >= 0; i--) {
            *dst++ = *src++;
        }
        _pkt_D_0032702C += 2;
        break;
    default:
        if ((int *)(_pkt_D_0032702C + 1) > &D_0069CD40) {
            if (D_00327008 & 1) {
                func_002EF240(D_00573680);
            }
            SqsIopCommandSend();
        }
        _pkt_D_0032702C->w0 = cmd;
        _pkt_D_0032702C->w4 = a;
        _pkt_D_0032702C->w8 = b;
        _pkt_D_0032702C->wC = c;
        _pkt_D_0032702C->w10 = d;
        _pkt_D_0032702C->w14 = e;
        _pkt_D_0032702C->w18 = f;
        _pkt_D_0032702C->w1C = g;
        _pkt_D_0032702C++;
        break;
    }
}

extern SqsStatusHistory _s_C910 __asm__("D_0069C910");
extern SqsStatusHistory _s_C920 __asm__("D_0069C920");
extern SqsStatusHistory _s_C930 __asm__("D_0069C930");
extern u32 D_0069C880[];
extern u8 D_0069C940[];
extern s32 D_0069BFCC;

int SqsIopCommandSend(void)
{
    int i;
    int size;

    while (sceSifCheckStatRpc(D_0069BF20) != 0) {
        for (i = 0x10000; i != -1; i--) {
        }
    }
    size = (((int)_pkt_D_0032702C - (int)D_00327028) >> 5) << 5;
    while (sceSifCallRpc(D_0069BF20, 0, 1, D_0069C940, size, D_0069C880, 0x40, 0, 0) < 0) {
        for (i = 0x10000; i != -1; i--) {
        }
    }
    _pkt_D_0032702C = (SqsCmdPkt *)D_00327028;
    D_0069C900.oldest = D_0069C900.older;
    D_0069C900.older = D_0069C900.previous;
    D_0069C900.previous = D_0069C900.current;
    _s_C910.oldest = _s_C910.older;
    _s_C910.older = _s_C910.previous;
    _s_C910.previous = _s_C910.current;
    _s_C920.oldest = _s_C920.older;
    _s_C920.older = _s_C920.previous;
    _s_C920.previous = _s_C920.current;
    _s_C930.oldest = _s_C930.older;
    _s_C930.older = _s_C930.previous;
    _s_C930.previous = _s_C930.current;
    D_0069C900.current = D_0069C880[4];
    _s_C910.current = D_0069C880[6];
    _s_C920.current = D_0069C880[12];
    _s_C930.current = D_0069C880[13];
    return D_00327010[1];
}

int SqsSifDmaStart(int unused, const void *source, int iopAddress, int size)
{
    int r;

    FlushCache(0);
    D_0069BF00[0].eeAddress = (int)source;
    D_0069BF00[0].iopAddress = iopAddress;
    D_0069BF00[0].size = size;
    D_0069BF00[0].attributes.word = SIF_DMA_NORMAL;
    do {
        r = sceSifSetDma(D_0069BF00, 1);
    } while (r == 0);
    D_0069C8C0 = r;
    return r;
}

int SqsSifDmaState(int a, int wait)
{
    int i;
    int r;

    FlushCache(0);
    i = 1;
    do {
        if (i != 0) { /* no delay before the first poll */
            i = 0;
        } else {
            for (i = 0x10000; i != -1; i--) {
            }
        }
        r = sceSifDmaStat(D_0069C8C0);
    } while (wait != 0 && r >= 0);
    return r;
}

void SqsReportStandbyEndFunc(volatile void *unused) /* volatile: SIF RPC async completion callback */
{
    volatile s32 *cnt = T6_REQ_CNT; /* volatile: SIF RPC pending request counter updated in IRQ callback */

    cnt[1] = *D_00327024;
    if (D_0069C8F4 != 0) {
        D_0069C8F4(D_0069C8F8);
    }
    D_0069BF74 &= ~1;
}

int SqsDataSendingCompleted(int a)
{
    int r = SqsSifDmaState(1, a);

    if (r < 0) {
        r = 0;
    } else {
        r = 1;
    }
    return r;
}

void (*func_002518B0(void (*a0)(int), int a1))(int)
{
    void (*old)(int) = D_0069C8F4;

    D_0069C8F4 = a0;
    D_0069C8F8 = a1;
    return old;
}

int SqsReportStandbyStatus(int wait)
{
    int i;

    if (wait != 0 && T6_REQ_CNT[0] != T6_REQ_CNT[1]) {
        if (D_0032702C > D_00327028) {
            SqsIopCommandSend();
        }
        if (D_0069C8F4 == 0) {
            while (T6_REQ_CNT[0] != T6_REQ_CNT[1]) {
                for (i = 0x10000; i != -1; i--) {
                }
            }
        }
    }
    return T6_REQ_CNT[0] - T6_REQ_CNT[1];
}

void SqsReportStandby(void)
{
    SqsReportStandbyStatus(1);
    D_00327010[0]++;
    D_0032701C[0] = 1;
    D_0032701C[1] = D_00327010[0];
    Sqs_CallRpc2(0, 0, SqsReportStandbyEndFunc, 0);
}

int SqsIopSoundSystemStatus(void)
{
    return D_0069BF80[0];
}

int SqsIopSoundErrorStatus(void)
{
    return D_0069BF80[1];
}

int SqsReportIopSoundStatus(int i)
{
    return D_0069BF80[i];
}

int func_00251A38(void)
{
    return D_0069BF74;
}

int func_00251A48(void)
{
    return D_0069BF78;
}

void SqsAllVoiceTerminate(void)
{
    SqsIopCommandAppend(0x0, 0, 0, 0, 0, 0, 0, 0);
}

void func_00251A80(int a)
{
    SqsIopCommandAppend(0x1, a & 1, 0, 0, 0, 0, 0, 0);
}

void func_00251AA8(int a)
{
    SqsIopCommandAppend(0x2, a, 0, 0, 0, 0, 0, 0);
}

void SqsSetPlayMode(int a)
{
    int v = (a > 2) ? 0 : a;

    D_00327004 = v;
    SqsIopCommandAppend(3, v, 0, 0, 0, 0, 0, 0);
}

void func_00251B08(int a)
{
    SqsIopCommandAppend(0x5, a, 0, 0, 0, 0, 0, 0);
}

void func_00251B30(int a)
{
    SqsIopCommandAppend(0x6, a, 0, 0, 0, 0, 0, 0);
}

void func_00251B58(int a)
{
    SqsIopCommandAppend(0x7, a, 0, 0, 0, 0, 0, 0);
}

void func_00251B80(int a)
{
    SqsIopCommandAppend(0x8, a, 0, 0, 0, 0, 0, 0);
}

void func_00251BA8(int a, int b)
{
    SqsIopCommandAppend(0x9, a, b, 0, 0, 0, 0, 0);
}

void func_00251BD0(int a, int b, int c, int d, int e)
{
    SqsReportStandby();
    if (c > 0) {
        c++;
        c <<= 8;
        c--;
    } else {
        c = c << 8;
    }
    SqsIopCommandAppend(10, a, b, c & 0xFFFF, d & 0x7F, e & 0x7F, 0, 0);
    SqsIopCommandSend();
}

void func_00251C60(int a, int b)
{
    if (b > 0) {
        /* DEBT(ORDER): separate steps keep gcc from folding this to (b << 8) | 0xFF */
        b++;
        b <<= 8;
        b--;
    } else {
        b <<= 8;
    }
    SqsIopCommandAppend(0xB, a, (u16)b, 0, 0, 0, 0, 0);
}

void SqsSetReverbPlaySwitch(int a)
{
    SqsIopCommandAppend(0xC, a, 0, 0, 0, 0, 0, 0);
}

int func_00251CC8(int a)
{
    SqsIopCommandAppend(0xD, a, 0, 0, 0, 0, 0, 0);
    return *D_00327020;
}

int func_00251D10(int a)
{
    SqsIopCommandAppend(0xE, a, 0, 0, 0, 0, 0, 0);
    return *D_00327020;
}

int func_00251D58(int a, int b)
{
    SqsReportStandby();
    SqsIopCommandAppend(0xF, a, b, 0, 0, 0, 0, 0);
    SqsIopCommandSend();
    SqsReportStandbyStatus(1);
    return *D_00327020;
}

void func_00251DC8(void)
{
    SqsReportStandby();
    SqsIopCommandAppend(0x10, 0, 0, 0, 0, 0, 0, 0);
    SqsIopCommandSend();
}

extern char D_005736A8[];
extern char D_005736F0[];
extern char D_005736F8[];
extern int D_0069BFC4;

void SqsBattleWaveDataSend(SqsBankHdr *p, int unusedSize)
{
    int w8;
    int bf;
    int w4;
    int v0;
    int size;

    SqsReportStandby();
    w8 = (p->wordCount + 3) & 0xFFFFFFFC;
    bf = D_0069BF74;
    w4 = p->dataBytes + (p->recordCount << 5);
    v0 = w8 * 4 + 0x20;
    size = w4 + v0;
    D_0069BF74 = bf | 1;
    if (size > 0x31000) {
        func_002EF240(D_005736A8, D_005736D8, D_005736F0, size, D_005736F8);
        size = 0x31000;
    }
    SqsSifDmaStart(1, p, D_0069BFC4, size);
    SqsIopCommandAppend(0x11, 0, 0, 0, 0, 0, 0, 0);
    SqsIopCommandSend();
}

void SqsInitWaveInfo(void *src, int unused, int v)
{
    if (D_00327000 == 0) {
        if (src != 0) {
            SqsSifDmaStart(1, src, D_0069CD40, 0x5000);
            SqsSifDmaState(1, 1);
        }
        *D_00327018 = v;
        Sqs_CallRpc(4, 0);
    }
}

void SqsInitMusicInfo(void *a, int b, int c) {
    if (D_00327000 == 0) {
        if (a != 0) {
            SqsSifDmaStart(1, a, D_0069CD44, 0x800);
            SqsSifDmaState(1, 1);
        }
        D_00327018[0] = c;
        Sqs_CallRpc(5, 0);
    }
}

extern char *_sqs_arg_str __asm__("D_00327018");

void SqsInitWaveInfoHdd(const char *a)
{
    func_002F072C(_sqs_arg_str, a);
    Sqs_CallRpc(6, 0);
}

void SqsInitMusicInfoHdd(const char *a)
{
    func_002F072C(_sqs_arg_str, a);
    Sqs_CallRpc(7, 0);
}

void iMusicClear(int a)
{
    SqsIopCommandAppend(0x13, a, 0, 0, 0, 0, 0, 0);
}

int SqsMusicDataSend(SqsMusicHeader *m)
{
    u32 magic = m->magic;
    int size = m->size;

    if (magic != 0x204D4742) {
        if (D_00327008 & 1) {
            /* DEBT(CAST): the original error path dereferences the invalid magic as an address. */
            u8 *head = (u8 *)magic;
            func_002EF240(D_00573700, head[0], head[1], head[2], head[3]);
        }
        size = -1;
    } else if (size > 0 && size <= 0x10000) {
        SqsReportStandby();
        SqsSifDmaStart(1, m, D_0069BFC0, size);
        SqsIopCommandAppend(0x14, 0, 0, 0, 0, 0, 0, 0);
        SqsIopCommandSend();
    } else if (D_00327008 & 1) {
        func_002EF240(D_00573740, size);
    }
    return size;
}

void SqsMusicDataRead(int a)
{
    SqsReportStandby();
    SqsIopCommandAppend(0x15, a, 0, 0, 0, 0, 0, 0);
    SqsIopCommandSend();
}

void iMusicStop(int a)
{
    SqsIopCommandAppend(0x12, a, 0, 0, 0, 0, 0, 0);
}

void iMusicStart(int a)
{
    SqsIopCommandAppend(0x16, a, 0, 0, 0, 0, 0, 0);
    D_0069C90C = 1;
}

void iMusicPhrasePlay(int a, int b)
{
    SqsIopCommandAppend(0x17, a, b, 0, 0, 0, 0, 0);
    D_0069C90C = 1;
}

void iMusicPlayFast(int a)
{
    SqsIopCommandAppend(0x18, a, 0, 0, 0, 0, 0, 0);
    D_0069C90C = 1;
}

void iMusicCrossPlay(int a, int b)
{
    SqsIopCommandAppend(0x19, a, b, 0, 0, 0, 0, 0);
    D_0069C90C = 1;
}

void iMusicMultiPlay(int a)
{
    SqsIopCommandAppend(0x23, a, 0, 0, 0, 0, 0, 0);
}

void iMusicMuteSet(int a, int b)
{
    SqsIopCommandAppend(0x22, a, b, 0, 0, 0, 0, 0);
}

void iMusicVolumeDirect(int a, int b)
{
    SqsIopCommandAppend(0x1C, a, b & 0x7F, 0, 0, 0, 0, 0);
}

void iMusicVolumeTranslate(int a, int b, int c)
{
    SqsIopCommandAppend(0x1D, a, b, c & 0x7F, 0, 0, 0, 0);
}

void iMusicVolumeFadeOut(int a, int b)
{
    SqsIopCommandAppend(0x24, a, b, 0, 0, 0, 0, 0);
}

void iMusicTempoDirect(u8 a)
{
    SqsIopCommandAppend(0x1E, a, 0, 0, 0, 0, 0, 0);
}

void iMusicTempoTranslate(int a, u8 b)
{
    SqsIopCommandAppend(0x1F, a, b, 0, 0, 0, 0, 0);
}

void iMusicPitchDirect(int a, int b)
{
    SqsIopCommandAppend(0x20, ((a << 8) | b) & 0xFFFF, 0, 0, 0, 0, 0, 0);
}

void iMusicPitchTranslate(int a, int b, int c)
{
    SqsIopCommandAppend(0x21, a, ((b << 8) | c) & 0xFFFF, 0, 0, 0, 0, 0);
}

void iMusicReplayPointSet(void)
{
    SqsIopCommandAppend(0x1B, 0, 0, 0, 0, 0, 0, 0);
}

void iMusicReplayPointClear(int a)
{
    SqsIopCommandAppend(0x1A, a > 0xFF ? -1 : a, 0, 0, 0, 0, 0, 0);
}

int func_002524B8(int shift)
{
    if (shift != 0) {
        D_0069C900.oldest = D_0069C900.older;
        D_0069C900.older = D_0069C900.previous;
        D_0069C900.previous = D_0069C900.current;
        Sqs_CallRpc(8, 1);
        D_0069C900.current = *D_00327020;
    }
    return D_0069C900.oldest | D_0069C900.older | D_0069C900.previous | D_0069C900.current;
}

void SqsSeSeparateClear(int a0)
{
    *D_00327018 = a0;
    Sqs_CallRpc(9, 0);
}

void SqsSeSeparateMaskClear(int a, int b, int c, int d, int e, int f, int g, int h)
{
    D_00327018[0] = a;
    D_00327018[1] = b;
    D_00327018[2] = c;
    D_00327018[3] = d;
    D_00327018[4] = e;
    D_00327018[5] = f;
    D_00327018[6] = g;
    D_00327018[7] = h;
    Sqs_CallRpc(0xA, 0);
}

void SqsSeBlockDataSend(SqsSeBlockHeader *data)
{
    if (data->size > 0 && data->size <= 0x10000) {
        SqsReportStandby();
        SqsSifDmaStart(1, data, D_0069BFC0, data->size);
        SqsIopCommandAppend(0x26, 0, 0, 0, 0, 0, 0, 0);
        SqsIopCommandSend();
    } else if (D_00327008 & 1) {
        func_002EF240(D_00573770, D_005736D8, data->size);
    }
}

int func_00252650(int a)
{
    *D_00327018 = a;
    Sqs_CallRpc(0xB, 1);
    return *D_00327020;
}

extern char D_005737A0[];

void SqsSeSeparateDataSend(void *a, int b, int c)
{
    if (b > 0 && b <= 0x10000) {
        SqsReportStandby();
        SqsSifDmaStart(1, a, D_0069BFC0, b);
        SqsIopCommandAppend(0x27, b, c, 0, 0, 0, 0, 0);
        SqsIopCommandSend();
    } else if (D_00327008 & 1) {
        func_002EF240(D_005737A0, D_005736D8, b);
    }
}

void func_00252768(int a, int b)
{
    if (b == 1) {
        SqsReportStandby();
    }
    SqsIopCommandAppend(0x28, a, b, 0, 0, 0, 0, 0);
    SqsIopCommandSend();
    if (b == 1) {
        SqsReportStandbyStatus(1);
    }
}

int SqsSeSeparatePlaying(int a)
{
    *D_00327018 = a;
    Sqs_CallRpc(0xC, 1);
    return *D_00327020;
}

int SqsSeBlockPlaying(u32 a)
{
    int r = 0;

    if ((a | 0x80000000) != 0xFFFFFFFF) {
        *D_00327018 = a;
        Sqs_CallRpc(0xD, 1);
        r = *D_00327020;
    }
    return r;
}

int SqsSePlay(s32 a, s32 b, s32 c, s32 d)
{
    D_0069BF7C++;
    if (D_0069BF7C == 0) {
        D_0069BF7C = 1;
    }
    SqsIopCommandAppend(0x29, a, D_0069BF7C, b, c & 0x7F, d & 0x7F, 0, 0);
    _s_C910.current |= 1;
    return D_0069BF7C;
}

int SqsSeTimePlay(int a, int b, int c, int d, int e) {
    D_0069BF7C++;
    if (D_0069BF7C == 0) {
        D_0069BF7C = 1;
    }
    SqsIopCommandAppend(0x2A, a, D_0069BF7C, b, c & 0x7F, d & 0x7F, e, 0);
    _s_C910.current |= 1;
    return D_0069BF7C;
}

void SqsSeStop(int a, int b)
{
    SqsIopCommandAppend(0x25, a, b, 0, 0, 0, 0, 0);
}

void SqsSeVolumeDirect(int a, int b, int c)
{
    SqsIopCommandAppend(0x2B, a, b, c & 0x7F, 0, 0, 0, 0);
}

void SqsSeVolumeTranslate(int a, int b, int c, int d)
{
    SqsIopCommandAppend(0x2C, a, b, c, d & 0x7F, 0, 0, 0);
}

void SqsSeVolumeFadeOut(int a, int b, int c)
{
    SqsIopCommandAppend(0x31, a, b, c, 0, 0, 0, 0);
}

void SqsSePanDirect(int a, int b, int c)
{
    SqsIopCommandAppend(0x2D, a, b, c & 0x7F, 0, 0, 0, 0);
}

void SqsSePanTranslate(int a, int b, int c, int d)
{
    SqsIopCommandAppend(0x2E, a, b, c, d & 0x7F, 0, 0, 0);
}

void SqsSePitchDirect(int a, int b, int c, int d)
{
    SqsIopCommandAppend(0x2F, a, b, ((c << 8) | d) & 0xFFFF, 0, 0, 0, 0);
}

void SqsSePitchTranslate(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 v0 = arg3 << 8;
    s32 a3 = arg2;
    __asm__("" :  : "r"(a3)); /* DEBT(ORDER): prepare the command arguments before combining the packed bytes. */
    SqsIopCommandAppend(0x30, arg0, arg1, a3, (v0 | arg4) & 0xFFFF, 0, 0, 0);
}

int func_00252AE8(int shift)
{
    if (shift != 0) {
        _s_C910.oldest = _s_C910.older;
        _s_C910.older = _s_C910.previous;
        _s_C910.previous = _s_C910.current;
        Sqs_CallRpc(0xE, 1);
        _s_C910.current = *D_00327020;
    }
    return _s_C910.oldest | _s_C910.older | _s_C910.previous | _s_C910.current;
}

void iVoiceStop(void)
{
    SqsIopCommandAppend(0x32, 0, 0, 0, 0, 0, 0, 0);
}

int iVoicePlayStatus(int a)
{
    return D_0069BF98;
}

void func_00252BB0(int a, int b, int c)
{
    SqsReportStandby();
    SqsIopCommandAppend(0x34, a, b, c, 0, 0, 0, 0);
    SqsIopCommandSend();
}

void iVoiceStart(int a, int b)
{
    SqsIopCommandAppend(0x35, a & 0x7F, b & 0x7F, 0, 0, 0, 0, 0);
    D_0069C92C = 1;
    D_0069BF98 = 1;
}

void iVoiceVolumeDirect(int a)
{
    SqsIopCommandAppend(0x3A, a & 0x7F, 0, 0, 0, 0, 0, 0);
}

void iVoiceVolumeTranslate(int a, int b)
{
    SqsIopCommandAppend(0x3B, a, b & 0x7F, 0, 0, 0, 0, 0);
}

void iVoicePanDirect(int a)
{
    SqsIopCommandAppend(0x3C, a & 0x7F, 0, 0, 0, 0, 0, 0);
}

void iVoicePanTranslate(int a, int b)
{
    SqsIopCommandAppend(0x3D, a, b & 0x7F, 0, 0, 0, 0, 0);
}

typedef struct {
    s32 c0;
    s32 c1;
} SqsAdpcmCoeff;

extern SqsAdpcmCoeff D_00327030[];
extern s32 D_006A3180[];
extern s32 D_006A3188[];

void SqsAdpcmArrange(u8 *src, s16 *dst)
{
    s16 *start = dst;
    s16 *blk;
    s32 *st;
    SqsAdpcmCoeff *k;
    int c;
    int shift;
    int i;
    int v;
    int x;

    do {
        st = D_006A3180;
        blk = dst + 0x100;
        do {
            c = *src++;
            shift = c & 0xF;
            c >>= 4;
            k = &D_00327030[c];
            i = 8;
            do {
                x = ((*src << 28) >> 16) >> shift;
                v = x + ((st[0] * k->c0 + st[1] * k->c1) >> 6);
                st[1] = st[0];
                st[0] = v;
                *dst++ = v;
                v = (((*src & 0xF0) << 24) >> 16) >> shift;
                x = st[0];
                v += (x * k->c0 + st[1] * k->c1) >> 6;
                src++;
                st[1] = st[0];
                st[0] = v;
                *dst++ = v;
            } while (--i != 0);
        } while (dst < blk);
        st = D_006A3188;
        blk = dst + 0x100;
        do {
            c = *src++;
            shift = c & 0xF;
            c >>= 4;
            k = &D_00327030[c];
            i = 8;
            do {
                x = ((*src << 28) >> 16) >> shift;
                v = x + ((st[0] * k->c0 + st[1] * k->c1) >> 6);
                st[1] = st[0];
                st[0] = v;
                *dst++ = v;
                v = (((*src & 0xF0) << 24) >> 16) >> shift;
                x = st[0];
                v += (x * k->c0 + st[1] * k->c1) >> 6;
                src++;
                st[1] = st[0];
                st[0] = v;
                *dst++ = v;
            } while (--i != 0);
        } while (dst < blk);
    } while (dst < start + 0x3200);
}

void func_00252EF0(int a, int b) {
    D_00327018[0] = a;
    D_00327018[1] = b;
    Sqs_CallRpc(0x11, 0);
}

void func_00252F10(int a, int b) {
    D_00327018[0] = a;
    D_00327018[1] = b;
    Sqs_CallRpc(0x13, 0);
}

void SqsStraightStreamingStop(void)
{
    SqsIopCommandAppend(0x33, 0, 0, 0, 0, 0, 0, 0);
    D_0069C8EC = 3;
    D_0069C8CC = 0;
}

void func_00252F80(void)
{
    SqsIopCommandAppend(0x33, 1, 0, 0, 0, 0, 0, 0);
}

int SqsStraightStreamingNextHalf(void)
{
    int b;

    D_0069C8C4 = D_0069BF80[4];
    if (D_00327008 & 2) {
        func_002EF240(D_005737C8, D_005736D8, D_0069C8C4);
    }
    D_0069C8D0.playbackIndex = D_0069C8C4;
    if (D_0069C8CC != 0) {
        b = D_0069C8C4 & 1;
        if (!((D_0069C8EC >> b) & 1)) {
            D_0069C8EC |= 1 << b;
        }
    }
    return D_0069BF80[4];
}

int SqsStraightStreamingDigitalModeSet(int a)
{
    SqsIopCommandSend();
    SqsReportStandby();
    SqsIopCommandAppend(0x39, a, 0, 0, 0, 0, 0, 0);
    SqsIopCommandSend();
    return 0;
}

extern int D_0069C8F0;

int SqsStraightStreamingDataEnableStatus(void)
{
    int r;

    D_0069C8D0.missedHalf = 0;
    D_0069C8C4 = D_0069BF90;
    if (D_00327008 & 2) {
        func_002EF240(D_005737C8, D_005736D8, D_0069C8C4);
    }
    D_0069C8D0.playbackIndex = D_0069C8C4;
    if (D_0069C8CC != 0) {
        if (D_0069C8F0 != D_0069C8C4) {
            if ((D_0069C8EC >> (D_0069C8C4 & 1)) & 1) {
                D_0069C8D0.missedHalf = 1;
            }
        }
        D_0069C8F0 = D_0069C8C4;
        D_0069C8EC |= 1 << (D_0069C8C4 & 1);
    }
    r = D_0069C8EC;
    if (D_0069C8CC != 0) {
        r &= ~(1 << (D_0069C8C4 & 1));
    }
    return r;
}

SqsStreamStatus *SqsStraightStreamingRecord(void)
{
    SqsStreamStatus *stream = &D_0069C8D0;

    stream->iopStatus = D_0069BFA0;
    return stream;
}

extern int D_0069C8C8;
extern s16 D_0069CD80[];
extern char D_005737D0[];

void SqsStraightStreamingDataSend(int a0, int a1, int a2, int a3)
{
    int dst = D_0069BFC4;
    int buf_addr = D_0069BFC0 + 0x8000;
    register int half __asm__("$22") = 0; /* DEBT(REG): preserve the write half in s6 across DMA submission. */
    register int mode __asm__("$23"); /* DEBT(REG): keep the stream mode in s7 until the IOP command. */
    int n;
    SifDmaTransfer *transfer;
    int d04 = D_00327004;

    if (d04 != 0) {
        a1 = 0;
    }
    if (D_0069C8CC == 0 && D_0069C8EC == 3) {
        int *p3180 = D_006A3180;
        __asm__("" : "+r"(p3180)); /* DEBT(ORDER): keep the reset cursor separate from the direct global store. */
        *(volatile int *)(p3180 + 1) = 0;
        D_006A3180[0] = 0;
        D_0069C8C8 = 0;
        *(volatile int *)(p3180 + 3) = 0;
        *(volatile int *)(p3180 + 2) = 0;
        D_0069BF70 = 0;
        __asm__("" : "+r"(half)); /* DEBT(ORDER): copy the initial half to mode after resetting stream flags. */
        mode = half;
        D_0069C8C4 = 0;
        if (a0 != 0) {
            D_0069BF70 = 1;
        }
        if (d04 == 0 && a1 != 0) {
            D_0069BF70 |= 2;
        }
        if (a2 != 0) {
            D_0069BF70 |= 1;
        }
        D_0069BF90 = 0;
    } else {
        register int c4 __asm__("$3"); /* DEBT(REG): test the playback index in v1 before toggling halves. */
        mode = 1;
        c4 = D_0069C8C4;
        half = (c4 & 1) ^ 1;
        dst += half * (D_0069BFC8 / 2);
    }
    D_0069C8EC &= ~(1 << half);
    FlushCache(0);
    if (a2 != 0) {
        s16 *out = D_0069CD80;
        SqsAdpcmArrange((u8 *)a2, out);
        a0 = (int)out;
        if (mode == 0) {
            *(int *)a2 = a0;
        }
    }
    if (a0 != 0 && D_00327004 == 2) {
        s16 *p = (s16 *)a0;
        s16 *end;
        n = D_0069BFC8 / 2;
        end = (s16 *)(a0 + n);

        do {
            s16 *next = p + 0x200;
            s16 *blk_end = p + 0x100;

            do {
                int avg = (u32)(p[0] + p[0x100]) >> 1;
                *(volatile s16 *)&p[0] = avg;
                *(volatile s16 *)&p[0x100] = avg;
                p++;
            } while (p < blk_end);
            p = next;
        } while (p < end);
    }
    n = 0;
    transfer = D_0069BF00;
    if (a1 != 0) {
        D_0069BF00[0].eeAddress = a1;
        transfer->iopAddress = buf_addr;
        n = 1;
        if (D_0069BFC8 % 0x3000 != 0) {
            transfer->size = (a3 % 6 == 0) ? 0x2300 : 0x1C00;
        } else {
            transfer->size = (D_0069BFC8 / 0x3000) * 0x700;
        }
        transfer->attributes.word = SIF_DMA_NORMAL;
        transfer++;
    }
    if (a0 != 0) {
        transfer->eeAddress = a0;
        transfer->iopAddress = dst;
        n++;
        transfer->size = D_0069BFC8 / 2;
        transfer->attributes.word = SIF_DMA_NORMAL;
    } else if (a2 != 0) {
        transfer->eeAddress = a2;
        transfer->iopAddress = D_0069BFC0;
        n++;
        transfer->size = 0x5000;
        transfer->attributes.word = SIF_DMA_NORMAL;
    }
    if (n != 0) {
        int r;
        do {
            r = sceSifSetDma(D_0069BF00, n);
        } while (r == 0);
        D_0069C8C0 = r;
    }
    SqsSifDmaState(0, 1);
    if (a1 != 0) {
        func_00252EF0(mode, a3);
    }
    if (a0 != 0) {
        if (D_00327008 & 2) {
            func_002EF240(D_005737D0, D_005736D8, half, D_0069C8C8, D_0069C8C4, *(int *)a0);
        }
        D_0069C8D0.writeHalf = half;
        D_0069C8D0.blockIndex = a3;
        D_0069C8D0.playbackAtWrite = D_0069C8C4;
        D_0069C8D0.firstWord = *(int *)a0;
    }
    D_0069C8C8++;
}

void SqsStraightStreamingStart(void)
{
    SqsIopCommandAppend(0x38, D_0069BF70, 0, 0, 0, 0, 0, 0);
    D_0069BF90 = 0;
    D_0069C8CC = 1;
    D_0069C8D0.missedHalf = 0;
}

void SqsStraightStreamingVolumeDirect(int a)
{
    SqsIopCommandAppend(0x3E, a & 0x7F, 0, 0, 0, 0, 0, 0);
}

void SqsStraightStreamingVolumeTranslate(int a, int b)
{
    SqsIopCommandAppend(0x3F, a, b & 0x7F, 0, 0, 0, 0, 0);
}


void func_00253628(int a, int b)
{
    SifDmaTransfer *p;
    int n;
    int r;

    if (a != 0 || b != 0) {
        if (D_0069BF74 & 1) {
            D_0069BF78 |= 1;
            return;
        }
        FlushCache(0);
        n = 0;
        p = D_0069BF00;
        if (a != 0) {
            D_0069BF00[0].eeAddress = a;
            p->iopAddress = D_0069BFC4;
            n = 1;
            p->size = ((int *)a)[3] << 11;
            p->attributes.word = SIF_DMA_NORMAL;
        }
        if (b != 0) {
            if (n != 0) {
                p++;
            }
            p->eeAddress = b;
            p->iopAddress = D_0069BFC4 + 0x10000;
            n++;
            p->size = ((int *)b)[3] << 11;
            p->attributes.word = SIF_DMA_NORMAL;
        }
        do {
            r = sceSifSetDma(D_0069BF00, n);
        } while (r == 0);
        D_0069C8C0 = r;
    }
}

void SqsBattleStreamingStart(int a, int b, int c)
{
    SqsIopCommandAppend(0x36, a & 1, b & 0x7F, c & 0x7F, 0, 0, 0, 0);
    D_0069C92C = 1;
    D_0069BF98 = 1;
}

void SqsShoutStreamingDataSend(int a, int b) {
    SifDmaTransfer *p;
    s32 n;
    s32 r;

    if (a != 0) {
        FlushCache(0);
        p = D_0069BF00;
        if (b > 0xA0000) {
            D_0069BF00[0].eeAddress = a;
            D_0069BF00[0].size = 0x80000;
            D_0069BF00[0].iopAddress = D_0069BFCC;
            D_0069BF00[0].attributes.word = SIF_DMA_NORMAL;
            p++;
            n = 2;
            p->eeAddress = a + 0x80000;
            p->iopAddress = D_0069BFCC + 0x80000;
            p->size = b - 0x80000;
        } else {
            D_0069BF00[0].eeAddress = a;
            n = 1;
            D_0069BF00[0].size = b;
            D_0069BF00[0].iopAddress = D_0069BFCC;
        }
        p->attributes.word = SIF_DMA_NORMAL;
        do {
            r = sceSifSetDma(D_0069BF00, n);
        } while (r == 0);
        D_0069C8C0 = r;
    }
}

void SqsShoutStreamingStart(int a)
{
    SqsIopCommandAppend(0x37, a, 0x40, 0x7F, 0, 0, 0, 0);
    D_0069C93C = 1;
    D_0069BF94 = 1;
}

int SqsShoutStreamingPlayState(int a)
{
    return D_0069BF94;
}

int SqsSetProjectBase(const char *a)
{
    func_002F072C(_sqs_arg_str, a);
    Sqs_CallRpc(2, 1);
    return *D_00327020;
}

int *func_00253900(void)
{
    Sqs_CallRpc(3, 1);
    return D_00327020;
}

void func_00253928(char *buf) {
    func_002F0008(buf, D_005737F0, D_005737F8);
}

void func_00253940(int bit, int set)
{
    if (set) {
        D_00327008 |= 1 << bit;
    } else {
        D_00327008 &= ~(1 << bit);
    }
}

int func_00253988(int *out)
{
    int i;

    while (sceSifCheckStatRpc(D_0069BF20) != 0) {
        for (i = 0x10000; i != -1; i--) {
        }
    }
    while (sceSifCallRpc(D_0069BF20, 0x18, 0, D_00327018, 0, out, 0x840, 0, 0) < 0) {
        for (i = 0x10000; i != -1; i--) {
        }
    }
    return *out;
}

int func_00253A60(int a)
{
    *D_00327018 = a;
    Sqs_CallRpc(0x19, 1);
    return *D_00327020;
}

int func_00253A98(int a, int b, int c, int d, int e, int f, int g, int h, int i)
{
    D_00327018[0] = a;
    D_00327018[1] = b;
    D_00327018[2] = c;
    D_00327018[3] = d;
    D_00327018[4] = e;
    D_00327018[5] = f;
    D_00327018[6] = g;
    D_00327018[7] = h;
    D_00327018[8] = i;
    Sqs_CallRpc(0x1A, 1);
    return *D_00327020;
}

int func_00253AF8(int a, int b, int c, int d, int e, int f, int g, int h, int i)
{
    D_00327018[0] = a;
    D_00327018[1] = b;
    D_00327018[2] = c;
    D_00327018[3] = d;
    D_00327018[4] = e;
    D_00327018[5] = f;
    D_00327018[6] = g;
    D_00327018[7] = h;
    D_00327018[8] = i;
    Sqs_CallRpc(0x1B, 1);
    return *D_00327020;
}

int func_00253B58(void)
{
    Sqs_CallRpc(0x1C, 1);
    return *D_00327020;
}

int func_00253B88(int a, int b)
{
    D_00327018[0] = a;
    D_00327018[1] = b;
    Sqs_CallRpc(0x1D, 1);
    return *D_00327020;
}

int *func_00253BC8(int a)
{
    *D_00327018 = a;
    Sqs_CallRpc(0x1F, 1);
    return D_00327020;
}

int func_00253C00(void)
{
    Sqs_CallRpc(0x20, 1);
    return *D_00327020;
}

int func_00253C30(void)
{
    Sqs_CallRpc(0x21, 1);
    return *D_00327020;
}

int func_00253C60(int a)
{
    *D_00327018 = a;
    Sqs_CallRpc(0x22, 1);
    return *D_00327020;
}

int func_00253C98(void)
{
    int result = 0;
    int total;
    long prod;
    register long a __asm__("$2"); /* DEBT(REG): load the dividend into v0 and reuse it for the remainder. */
    register int *p __asm__("$3"); /* DEBT(REG): keep the IOP reply pointer in v1 across both word loads. */
    Sqs_CallRpc(30, 1);
    p = D_00327020;
    total = p[0];
    if (total != 0) {
        a = (long)p[1];
        prod = a * 100;
        result = (int)func_002E9C38(prod, total);
        a = prod - result * total;
        result *= 1000;
        result |= (int)func_002E9C38(a * 1000, total);
    }
    return result;
}

int func_00253D58(int a)
{
    if (SqsSifDmaState(1, 0) < 0) {
        *D_00327018 = a;
        Sqs_CallRpc(0x15, 0);
    }
    return *D_00327020;
}

int *func_00253DB0(void)
{
    Sqs_CallRpc(0x16, 1);
    return D_00327020;
}

int *func_00253DD8(void)
{
    Sqs_CallRpc(0x17, 1);
    return D_00327020;
}

void func_00253E00(void)
{
    Sqs_CallRpc(0x23, 0);
}

void func_00253E10(void)
{
    Sqs_CallRpc(0x24, 0);
}

void func_00253E20(void)
{
    Sqs_CallRpc(0x25, 0);
}

void func_00253E30(void)
{
    Sqs_CallRpc(0x26, 0);
}

void SqsSetCycleMode(int a)
{
    SqsIopCommandAppend(0x4, a, 0, 0, 0, 0, 0, 0);
}

void SqsSetStraightStreamAreaSize(int a)
{
    D_0069BFC8 = a;
    SqsIopCommandAppend(0x40, a, 0, 0, 0, 0, 0, 0);
}

int SqsInitIop(int a)
{
    int i;
    int *p;
    SifClientData *cd = D_0069BF20;

retry:
    if (sceSifBindRpc(cd, 0x1000, 0) < 0) {
        return 0;
    }
    if (sceSifBindRpc(cd + 1, 0x1001, 0) < 0) {
        return 0;
    }
    if (!(cd[0].serve != 0 && cd[1].serve != 0)) {
        for (i = 0x10000; i != -1; i--) {
        }
        goto retry; /* DEBT(GOTO): structured if/loop likely original */
    }
    FlushCache(0);
    D_0069BF74 = D_0069BF78 = 0;
    D_0069C8CC = 0;
    D_0069C8EC = 3;
    D_00327000 = a;
    D_00327018[0] = a;
    D_0069C8F4 = 0;
    D_00327018[1] = (int)D_0069BF80;
    Sqs_CallRpc(1, 1);
    D_0069BFC0 = D_00327020[0];
    D_0069CD40 = D_00327020[1];
    D_0069CD44 = D_00327020[2];
    D_0069BFC4 = D_00327020[3];
    D_0069BFCC = D_00327020[4];
    D_0069BFC8 = 0xC800;
    D_00327008 = 1;
    p = &D_0069BF80[15];
    for (i = 16; i != 0; i--) {
        *p-- = 0;
    }
    return D_0069BFC0;
}
