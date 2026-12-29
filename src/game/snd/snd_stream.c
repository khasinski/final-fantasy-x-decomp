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

/* A handle of a sound effect: an index, and a flag for the common effects. The driver takes them apart. */
#define SND_HANDLE_COMMON 0x80000000
#define SND_VOLUME_MAX 0x7F
#define SND_PAN_CENTER 0x3F

/* Returns whether the effect was loaded separately, the first argument of the driver calls. */
s32 SndSep_IsValidHandle(s32 handle) {
    u32 shared = handle & SND_HANDLE_COMMON;
    return shared == 0;
}

u32 SndSep_HandleIndex(u32 handle) {
    return handle & ~SND_HANDLE_COMMON;
}

void SndPlay(s32 separate, s32 index, s32 pan, s32 volume) {
    if (g_SndSepLockFlag == 0) {
        SqsSePlay(separate, index, pan, volume);
    }
}

void SndSeStop(int separate, int index) {
    SqsSeStop(separate, index);
}

void SndPlayClick(u32 handle) {
    SqsSePlay(0, handle & ~SND_HANDLE_COMMON, SND_PAN_CENTER, SND_VOLUME_MAX);
}

extern char g_SndStreamPcNameVeFmt[];
extern char g_SndStreamPcNameVjFmt[];
extern char g_SndStreamPcNameExt[];

#ifdef FFX_TARGET_SEP28
extern char g_SndStreamNameFmt[], g_SndStraightAlignment[], g_SndBattleAlignment[], g_SndShoutAlignment[];
#endif

/* A voice id: the number of the line (chapter, scene and line, two digits each) and two letters, 1 for a. */
#define SND_VOICE_NUMBER(voice) ((voice) >> 12)
#define SND_VOICE_LETTER1(voice) (((voice) >> 6) & 0x1F)
#define SND_VOICE_LETTER2(voice) ((voice) & 0x1F)
#define SND_LETTER_BASE ('a' - 1)
#define SND_NO_POSITION 0xFFFFFFFF
/* The voice that is played if the file of a voice is missing, and its place on the disc. */
#define SND_MISSING_VOICE 0x504
enum { SND_VOICE_GROUP_EARLY = 25, SND_VOICE_GROUP_LATE = 27, SND_VOICE_LATE_CHAPTER = 21 };
#define SND_NAME_FRAMES 120             /* how long the debug display shows the name */

void SndStreamPCName(u32 voice, char *buf)
{
    int letter1 = SND_VOICE_LETTER1(voice);
    int letter2 = SND_VOICE_LETTER2(voice);
    u32 number = SND_VOICE_NUMBER(voice);
#ifdef FFX_TARGET_JP
    sprintf(buf, g_SndStreamPcNameVjFmt, number);
    letter1 += SND_LETTER_BASE;
    letter2 += SND_LETTER_BASE;
#else
    int lang = FFXGetLang();

    letter1 += SND_LETTER_BASE;
    letter2 += SND_LETTER_BASE;
    switch (lang) {
#ifndef FFX_MSG_EARLY
    case 0:
        sprintf(buf, g_SndStreamPcNameVeFmt, number);
        break;
#endif
    case 1:
        sprintf(buf, g_SndStreamPcNameVeFmt, number);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        sprintf(buf, g_SndStreamPcNameVeFmt, number);
        break;
#ifdef FFX_MSG_EARLY
    case 0:
#endif
    default:
        sprintf(buf, g_SndStreamPcNameVjFmt, number);
        break;
    }
#endif
    buf[8] = letter1;
    buf[9] = letter2;
    buf[10] = 0;
    strcat(buf, g_SndStreamPcNameExt);
}

extern u16 *g_SndStreamDVDPosTable;

/* Looks a voice up in the table of the disc. The table has three levels: each begins with its number of entries, and an
 * entry is an offset in bytes, in the last level a sector relative to the file of the chapter (0xFFFF: no such line).
 * Returns the chapter in the high half and the sector in the low half. */
u32 SndStreamDVDPos(u32 voice)
{
    u32 number = SND_VOICE_NUMBER(voice);
    u32 scene = (number / 100) % 100;
    u32 line = number % 100;
    u32 chapter = (number / 10000) % 100;
    u16 *base;
    u16 *offsets;
    u32 pos;
#ifndef FFX_TARGET_JP
    u32 next;
    int i;

    g_SndStreamDVDSectorCount = 0;
#endif
    base = g_SndStreamDVDPosTable;
    if (base != 0) {
        offsets = base;
        if (chapter >= offsets[0]) {
            return SND_NO_POSITION;
        }
        offsets = (u16 *)((u8 *)offsets + offsets[chapter + 1]);
        if (scene >= offsets[0]) {
            return SND_NO_POSITION;
        }
        offsets = (u16 *)((u8 *)base + offsets[scene + 1]);
        if (line >= offsets[0]) {
            return SND_NO_POSITION;
        }
        pos = offsets[line + 1];
        if (pos == 0xFFFF) {
            return SND_NO_POSITION;
        }
        pos &= 0xFFFF;
        pos |= (chapter << 16);
#ifndef FFX_TARGET_JP
        i = 1;
        next = offsets[line + 2];
        while (next == 0xFFFF) {
            i++;
            next = ((u16 *)((u8 *)offsets + (line * 2)))[1 + i];
        }
        if (next > (pos & 0xFFFF)) {
            next -= (pos & 0xFFFF);
        } else {
            next = 0;
        }
        g_SndStreamDVDSectorCount = next;
#endif
        return pos;
    }
    return SND_NO_POSITION;
}

/* Module: sound driver wrappers (calls into the 0x25xxxx sound library; handle = bit31 flag + 31 bit id) */

s32 Atel_StreamSeek(s32 *sector, s32 *count, s32 *group, s32 voice, u32 pos) {
    char name[0x10];
    char name2[0x10];
    s32 file;
    s32 start;
    s32 first;
    SysVt *cd;

    first = 1;
    if (count != 0) {
        first = *count;
    }
    if (pos == SND_NO_POSITION) {
        first = 1;
        SndStreamPCName(voice, name);
#ifdef FFX_TARGET_SEP28
        printf(g_SndStreamNameFmt, name);
#endif
        g_SndStreamFileNameTimer = SND_NAME_FRAMES;
        strcpy(g_SndStreamFileName, name);
        strcpy(g_SndCurStreamFileName, name);
        SndToUpper(g_SndStreamFileName);
        pos = SndStreamDVDPos(SND_MISSING_VOICE);
        *group = SND_VOICE_GROUP_EARLY;
    } else {
        SndStreamPCName(voice, name2);
        strcpy(g_SndCurStreamFileName, name2);
    }
    cd = GetCD();
    cd->selectGroup(*group);
    file = (pos >> 16) + first;
    cd->fileSector(0);
    start = cd->fileSector(file) + (pos & 0xFFFF);
    if (sector != 0) {
        *sector = file;
    }
    if (count != 0) {
        *count = first;
    }
    return start;
}

void Atel_GetVoiceStreamParams(u32 voice, int *group, int *firstFile)
{
    u32 number = SND_VOICE_NUMBER(voice);

    if (number / 10000 % 100 < SND_VOICE_LATE_CHAPTER) {
        *group = SND_VOICE_GROUP_EARLY;
        *firstFile = 1;
    } else {
        *group = SND_VOICE_GROUP_LATE;
        *firstFile = 0;
    }
}

extern s8 g_HddMode;
extern char g_SndStreamEmptyFileName[];
extern char *get_hdd_name(int a);
extern int hdd_module_file_sector_rel(int a, int b);

void SndStandbyStreamMain(u32 voice, int group, int firstFile) {
    char buf[0x10];
    s32 file;
    FfxConfig *cfg = (FfxConfig *)TkGetFFXCofingAdrs();

    if (g_FFXPcFlag != 0 && g_HddMode == 0) {
        if (SndStreamDVDPos(voice) == SND_NO_POSITION) {
            SndStreamPCName(voice, buf);
#ifdef FFX_TARGET_SEP28
            printf(g_SndStreamNameFmt, buf);
#endif
            g_SndStreamFileNameTimer = SND_NAME_FRAMES;
            strcpy(g_SndStreamFileName, buf);
            voice = SND_MISSING_VOICE;
            strcpy(g_SndCurStreamFileName, buf);
            SndToUpper(g_SndStreamFileName);
            group = SND_VOICE_GROUP_EARLY;
            firstFile = 1;
        }
        SndStreamPCName(voice, buf);
        strcpy(g_SndCurStreamFileName, buf);
        iVoiceStandby(buf, 0, 0);
    } else {
        u32 pos = SndStreamDVDPos(voice);
        int sector = Atel_StreamSeek(&file, &firstFile, &group, voice, pos);
        int discOnly = cfg->discOnlyGroups[group / 8] & (1 << (group % 8));
        int onHdd;
        char *name = g_SndStreamEmptyFileName;
        int hddSector = 0;
        if (discOnly != 0) {
            onHdd = 0;
        } else {
            onHdd = 1;
        }
        if (g_HddMode != 0 && onHdd != 0) {
            name = get_hdd_name(group);
            hddSector = hdd_module_file_sector_rel(group, file) + (pos & 0xFFFF);
        }
        iVoiceStandby(name, sector, hddSector);
    }
    SndSqsIopFrame();
    g_SndStandbyState.pend |= 1;
    g_SndStandbyBusy |= g_SndStandbyState.pend;
}

void SndStandbyStream(s32 voice)
{
    int group;
    s32 firstFile;

    Atel_GetVoiceStreamParams((u32) voice, &group, &firstFile);
    SndStandbyStreamMain((u32) voice, group, firstFile);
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

void SndDataSendStraightStream(void *pcm, void *ac3, void *unused, int block)
{
#ifdef FFX_TARGET_SEP28
    if (((uptr)pcm & 15) || ((uptr)ac3 & 15) || ((uptr)unused & 15)) {
        printf(g_SndStraightAlignment);
    }
#endif
    SqsStraightStreamingDataSend((sptr)pcm, (sptr)ac3, (sptr)unused, block);
}

int SndStraightStreamNextHalf(void)
{
    return SqsStraightStreamingNextHalf();
}

void SndSetStraightStreamVolumeDirect(int volume)
{
    SqsStraightStreamingVolumeDirect(volume);
}

void SndSetStraightStreamVolumeTranslate(int frames, int volume)
{
    SqsStraightStreamingVolumeTranslate(frames, volume);
}

void SndStandbyBattleStream(sptr buffer, sptr size)
{
#ifdef FFX_TARGET_SEP28
    if ((buffer & 15) || (size & 15)) {
        printf(g_SndBattleAlignment);
    }
#endif
    SqsBattleStreamingDataSend(buffer, size);
}

void SndStartBattleStream(int voice, int pan, int volume)
{
    SqsBattleStreamingStart(voice, pan, volume);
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

void SndStartShoutStream(s32 voice, s32 pan, s32 volume) {
    u32 pending;

    SqsShoutStreamingStart(voice, pan, (TkCheckPlayVoice() != 0) ? volume : 0);
    pending = g_SndShoutStreamState.pend | 1;
    g_SndShoutStreamState.pend = pending;
    g_SndShoutStreamBusy |= pending;
}

void SndStartStream(void) {
    u32 standby;
    u32 stream;

    g_SndStreamBusyFlags |= 1;
    g_SndVagStreamBusy |= 1;
    g_SndStandbyVoiceFlag = 0;
    iVoiceStart(SND_PAN_CENTER, (TkCheckPlayVoice() == 0) ? 0 : SND_VOLUME_MAX);
    standby = g_SndStandbyState.pend | 1;
    stream = g_SndVagStreamState.pend | 1;
    g_SndVagStreamState.pend = stream;
    g_SndStandbyBusy |= standby;
    g_SndVagStreamBusy |= stream;
    g_SndStandbyState.pend = standby;
}

void SndStartStream2(s32 pan, s32 volume) {
    u32 standby;
    u32 stream;

    g_SndVagStreamBusy |= 1;
    g_SndStreamBusyFlags = 1;
    g_SndStandbyVoiceFlag = 0;
    iVoiceStart(pan, (TkCheckPlayVoice() != 0) ? volume : 0);
    standby = g_SndStandbyState.pend | 1;
    stream = g_SndVagStreamState.pend | 1;
    g_SndVagStreamState.pend = stream;
    g_SndStandbyBusy |= standby;
    g_SndVagStreamBusy |= stream;
    g_SndStandbyState.pend = standby;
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
    int shout = g_SndShoutStreamBusy;
    int stream = g_SndStreamBusyFlags;
    int busy = stream | shout;

    g_SndStreamBusyFlags = busy;
    return (busy | stream) | shout;
}

u32 SndGetStandbyBusyFlag(void)
{
    return g_SndStandbyBusy;
}

void SndSepPlaySimple(int handle)
{
    SndPlay(SndSep_IsValidHandle(handle), SndSep_HandleIndex(handle), SND_PAN_CENTER, SND_VOLUME_MAX);
}

void SndSepPlay(int handle, int pan, int volume)
{
    SndPlay(SndSep_IsValidHandle(handle), SndSep_HandleIndex(handle), pan, volume);
}

void SndSepVolumeDirect(int handle, int volume)
{
    SqsSeVolumeDirect(SndSep_IsValidHandle(handle), SndSep_HandleIndex(handle), volume);
}

void SndSepPanDirect(int handle, int pan)
{
    SqsSePanDirect(SndSep_IsValidHandle(handle), SndSep_HandleIndex(handle), pan);
}

void SndSepVolumeTranslate(int handle, int frames, int volume)
{
    SqsSeVolumeTranslate(SndSep_IsValidHandle(handle), SndSep_HandleIndex(handle), frames, volume);
}

void SndSepVolumeFadeOut2(int handle, int frames)
{
    SqsSeVolumeTranslate(SndSep_IsValidHandle(handle), SndSep_HandleIndex(handle), frames, 0);
}

void SndSepPanTranslate(int handle, int frames, int pan)
{
    SqsSePanTranslate(SndSep_IsValidHandle(handle), SndSep_HandleIndex(handle), frames, pan);
}

void SndSepStop(int handle)
{
    SndSeStop(SndSep_IsValidHandle(handle), SndSep_HandleIndex(handle));
}
