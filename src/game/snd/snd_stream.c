/* tu_341 0x2d7090-0x2d7c20: low; ~Snd (config/tu_map.tsv) */
/* Voice streams and sound effects on top of the sqs driver interface. It turns a voice id into a file name or a
 * position on the disc, prepares and starts the stream, and does the same for the shout and battle streams from
 * memory. The second part plays and stops sound effects and changes their volume and pan by a handle, whose highest
 * bit is clear for separately loaded effects. */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/platform_sound_ext.h"

s32 SndSep_IsValidHandle(s32 a) {
    u32 m = a & 0x80000000;
    return m == 0;
}

u32 SndSep_HandleIndex(u32 v) {
    return v & 0x7FFFFFFF;
}

void SndPlay(s32 a, s32 b, s32 c, s32 d) {
    if (g_SndSepLockFlag == 0) {
        SqsSePlay(a, b, c, d);
    }
}

void SndSeStop(int a, int b) {
    SqsSeStop(a, b);
}

void SndPlayClick(u32 a) {
    SqsSePlay(0, a & 0x7FFFFFFF, 0x3F, 0x7F);
}

extern char g_SndStreamPcNameVeFmt[];
extern char g_SndStreamPcNameVjFmt[];
extern char g_SndStreamPcNameExt[];

#ifdef FFX_TARGET_SEP28
extern char g_SndStreamNameFmt[], g_SndStraightAlignment[], g_SndBattleAlignment[], g_SndShoutAlignment[];
#endif

void SndStreamPCName(u32 a, char *buf)
{
    int c1 = (a >> 6) & 0x1F;
    int c2 = a & 0x1F;
    u32 id = a >> 12;
#ifdef FFX_TARGET_JP
    sprintf(buf, g_SndStreamPcNameVjFmt, id);
    c1 += 0x60;
    c2 += 0x60;
#else
    int lang = FFXGetLang();

    c1 += 0x60;
    c2 += 0x60;
    switch (lang) {
#ifndef FFX_MSG_EARLY
    case 0:
        sprintf(buf, g_SndStreamPcNameVeFmt, id);
        break;
#endif
    case 1:
        sprintf(buf, g_SndStreamPcNameVeFmt, id);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        sprintf(buf, g_SndStreamPcNameVeFmt, id);
        break;
#ifdef FFX_MSG_EARLY
    case 0:
#endif
    default:
        sprintf(buf, g_SndStreamPcNameVjFmt, id);
        break;
    }
#endif
    buf[8] = c1;
    buf[9] = c2;
    buf[10] = 0;
    strcat(buf, g_SndStreamPcNameExt);
}

extern u16 *g_SndStreamDVDPosTable;

u32 SndStreamDVDPos(u32 a0)
{
    u32 x = a0 >> 12;
    u32 mid = (x / 100) % 100;
    u32 lo = x % 100;
    u32 hi = (x / 10000) % 100;
    u16 *base;
    u16 *p;
    u32 res;
#ifndef FFX_TARGET_JP
    u32 next;
    int i;

    g_SndStreamDVDSectorCount = 0;
#endif
    base = g_SndStreamDVDPosTable;
    if (base != 0) {
        p = base;
        if (hi >= p[0]) {
            return 0xFFFFFFFF;
        }
        p = (u16 *)((u8 *)p + p[hi + 1]);
        if (mid >= p[0]) {
            return 0xFFFFFFFF;
        }
        p = (u16 *)((u8 *)base + p[mid + 1]);
        if (lo >= p[0]) {
            return 0xFFFFFFFF;
        }
        res = p[lo + 1];
        if (res == 0xFFFF) {
            return 0xFFFFFFFF;
        }
        res &= 0xFFFF;
        res |= (hi << 16);
#ifndef FFX_TARGET_JP
        i = 1;
        next = p[lo + 2];
        while (next == 0xFFFF) {
            i++;
            next = ((u16 *)((u8 *)p + (lo * 2)))[1 + i];
        }
        if (next > (res & 0xFFFF)) {
            next -= (res & 0xFFFF);
        } else {
            next = 0;
        }
        g_SndStreamDVDSectorCount = next;
#endif
        return res;
    }
    return 0xFFFFFFFF;
}

/* Module: sound driver wrappers (calls into the 0x25xxxx sound library; handle = bit31 flag + 31 bit id) */

s32 Atel_StreamSeek(s32 *sector, s32 *count, s32 *mode, s32 id, u32 pos) {
    char name[0x10];
    char name2[0x10];
    s32 base;
    s32 ret;
    s32 n;
    SysVt *cd;

    n = 1;
    if (count != 0) {
        n = *count;
    }
    if (pos == 0xFFFFFFFF) {
        n = 1;
        SndStreamPCName(id, name);
#ifdef FFX_TARGET_SEP28
        printf(g_SndStreamNameFmt, name);
#endif
        g_SndStreamFileNameTimer = 0x78;
        strcpy(g_SndStreamFileName, name);
        strcpy(g_SndCurStreamFileName, name);
        SndToUpper(g_SndStreamFileName);
        pos = SndStreamDVDPos(0x504);
        *mode = 0x19;
    } else {
        SndStreamPCName(id, name2);
        strcpy(g_SndCurStreamFileName, name2);
    }
    cd = GetCD();
    cd->selectGroup(*mode);
    base = (pos >> 16) + n;
    cd->fileSector(0);
    ret = cd->fileSector(base) + (pos & 0xFFFF);
    if (sector != 0) {
        *sector = base;
    }
    if (count != 0) {
        *count = n;
    }
    return ret;
}

void Atel_GetVoiceStreamParams(u32 a, int *b, int *c)
{
    u32 v = a >> 12;

    if (v / 10000 % 100 < 21) {
        *b = 25;
        *c = 1;
    } else {
        *b = 27;
        *c = 0;
    }
}

typedef struct {
    u8 pad0[0x11];
    u8 b11[0x10];
} Cfg2D7480;

extern s8 g_HddMode;
extern char g_SndStreamEmptyFileName[];
extern char *get_hdd_name(int a);
extern int hdd_module_file_sector_rel(int a, int b);

void SndStandbyStreamMain(u32 id, int a1, int a2) {
    char buf[0x10];
    s32 sp10;
    Cfg2D7480 *cfg = (Cfg2D7480 *)TkGetFFXCofingAdrs();

    if (g_FFXPcFlag != 0 && g_HddMode == 0) {
        if (SndStreamDVDPos(id) == 0xFFFFFFFF) {
            SndStreamPCName(id, buf);
#ifdef FFX_TARGET_SEP28
            printf(g_SndStreamNameFmt, buf);
#endif
            g_SndStreamFileNameTimer = 0x78;
            strcpy(g_SndStreamFileName, buf);
            id = 0x504;
            strcpy(g_SndCurStreamFileName, buf);
            SndToUpper(g_SndStreamFileName);
            a1 = 0x19;
            a2 = 1;
        }
        SndStreamPCName(id, buf);
        strcpy(g_SndCurStreamFileName, buf);
        iVoiceStandby(buf, 0, 0);
    } else {
        u32 v = SndStreamDVDPos(id);
        int r = Atel_StreamSeek(&sp10, &a2, &a1, id, v);
        int bit = cfg->b11[a1 / 8] & (1 << (a1 % 8));
        int flag;
        char *name = g_SndStreamEmptyFileName;
        int off = 0;
        if (bit != 0) {
            flag = 0;
        } else {
            flag = 1;
        }
        if (g_HddMode != 0 && flag != 0) {
            name = get_hdd_name(a1);
            off = hdd_module_file_sector_rel(a1, sp10) + (v & 0xFFFF);
        }
        iVoiceStandby(name, r, off);
    }
    SndSqsIopFrame();
    g_SndStandbyState.pend |= 1;
    g_SndStandbyBusy |= g_SndStandbyState.pend;
}

void SndStandbyStream(s32 v)
{
    int first;
    s32 second;

    Atel_GetVoiceStreamParams((u32) v, &first, &second);
    SndStandbyStreamMain((u32) v, first, second);
    g_SndStandbyVoiceFlag = 1;
}

void SndStartStraightStream(void)
{
    SqsStraightStreamingStart();
}

void SndStopStraightStream(void)
{
    SqsStraightStreamingStop();
}

void SndDataSendStraightStream(void *a, void *b, void *c, int d)
{
#ifdef FFX_TARGET_SEP28
    if (((uptr)a & 15) || ((uptr)b & 15) || ((uptr)c & 15)) {
        printf(g_SndStraightAlignment);
    }
#endif
    SqsStraightStreamingDataSend((sptr)a, (sptr)b, (sptr)c, d);
}

int SndStraightStreamNextHalf(void)
{
    return SqsStraightStreamingNextHalf();
}

void SndSetStraightStreamVolumeDirect(int a)
{
    SqsStraightStreamingVolumeDirect(a);
}

void SndSetStraightStreamVolumeTranslate(int a, int b)
{
    SqsStraightStreamingVolumeTranslate(a, b);
}

void SndStandbyBattleStream(sptr a, sptr b)
{
#ifdef FFX_TARGET_SEP28
    if ((a & 15) || (b & 15)) {
        printf(g_SndBattleAlignment);
    }
#endif
    SqsBattleStreamingDataSend(a, b);
}

void SndStartBattleStream(int a, int b, int c)
{
    SqsBattleStreamingStart(a, b, c);
    g_SndStandbyState.pend |= 1;
    g_SndStandbyBusy |= g_SndStandbyState.pend;
}

void SndStandbyShoutStream(void *buffer, int size)
{
#ifdef FFX_TARGET_SEP28
    if ((uptr)buffer & 15) {
        printf(g_SndShoutAlignment);
    }
#endif
    SqsShoutStreamingDataSend((sptr)buffer, size);
}

void SndStartShoutStream(s32 arg0, s32 arg1, s32 arg2) {
    u32 temp_2;

    SqsShoutStreamingStart(arg0, arg1, (TkCheckPlayVoice() != 0) ? arg2 : 0);
    temp_2 = g_SndShoutStreamState.pend | 1;
    g_SndShoutStreamState.pend = temp_2;
    g_SndShoutStreamBusy |= temp_2;
}

void SndStartStream(void) {
    u32 temp_3;
    u32 temp_5;

    g_SndStreamBusyFlags |= 1;
    g_SndVagStreamBusy |= 1;
    g_SndStandbyVoiceFlag = 0;
    iVoiceStart(0x3F, (TkCheckPlayVoice() == 0) ? 0 : 0x7F);
    temp_3 = g_SndStandbyState.pend | 1;
    temp_5 = g_SndVagStreamState.pend | 1;
    g_SndVagStreamState.pend = temp_5;
    g_SndStandbyBusy |= temp_3;
    g_SndVagStreamBusy |= temp_5;
    g_SndStandbyState.pend = temp_3;
}

void SndStartStream2(s32 a, s32 b) {
    u32 temp_3;
    u32 temp_5;

    g_SndVagStreamBusy |= 1;
    g_SndStreamBusyFlags = 1;
    g_SndStandbyVoiceFlag = 0;
    iVoiceStart(a, (TkCheckPlayVoice() != 0) ? b : 0);
    temp_3 = g_SndStandbyState.pend | 1;
    temp_5 = g_SndVagStreamState.pend | 1;
    g_SndVagStreamState.pend = temp_5;
    g_SndStandbyBusy |= temp_3;
    g_SndVagStreamBusy |= temp_5;
    g_SndStandbyState.pend = temp_3;
}

void SndStopStream(void)
{
    TkSndSetStandbyVoice(0);
    iVoiceStop();
}

void SndStopBattleStream(void)
{
    TkSndSetStandbyVoice(0);
    iVoiceStop();
}

int SndGetStreamState(void)
{
    int a = g_SndShoutStreamBusy;
    int b = g_SndStreamBusyFlags;
    int c = b | a;

    g_SndStreamBusyFlags = c;
    return (c | b) | a;
}

u32 SndGetStandbyBusyFlag(void)
{
    return g_SndStandbyBusy;
}

void SndSepPlaySimple(int handle)
{
    SndPlay(SndSep_IsValidHandle(handle), SndSep_HandleIndex(handle), 0x3F, 0x7F);
}

void SndSepPlay(int handle, int a, int b)
{
    SndPlay(SndSep_IsValidHandle(handle), SndSep_HandleIndex(handle), a, b);
}

void SndSepVolumeDirect(int handle, int a)
{
    SqsSeVolumeDirect(SndSep_IsValidHandle(handle), SndSep_HandleIndex(handle), a);
}

void SndSepPanDirect(int handle, int a)
{
    SqsSePanDirect(SndSep_IsValidHandle(handle), SndSep_HandleIndex(handle), a);
}

void SndSepVolumeTranslate(int handle, int a, int b)
{
    SqsSeVolumeTranslate(SndSep_IsValidHandle(handle), SndSep_HandleIndex(handle), a, b);
}

void SndSepVolumeFadeOut2(int handle, int a)
{
    SqsSeVolumeTranslate(SndSep_IsValidHandle(handle), SndSep_HandleIndex(handle), a, 0);
}

void SndSepPanTranslate(int handle, int a, int b)
{
    SqsSePanTranslate(SndSep_IsValidHandle(handle), SndSep_HandleIndex(handle), a, b);
}

void SndSepStop(int handle)
{
    SndSeStop(SndSep_IsValidHandle(handle), SndSep_HandleIndex(handle));
}
