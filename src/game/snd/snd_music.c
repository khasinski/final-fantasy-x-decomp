/* tu_343 0x2d81e8-0x2d8780: low; ~Snd (config/tu_map.tsv) */
/* Music control of the game, on top of the music functions of the sqs driver interface: start, crossfade, fade out,
 * stop, volume, tempo and pitch. Starting a song first waits until its data is loaded and registers it as the current
 * music. More functions set volume and pan of the voice stream and the pitch of sound effects. Event scripts, menus
 * and the battle call them. */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/sif_rpc.h"
#include "ffx/snd_trace.h"

#ifdef FFX_TARGET_SEP28
extern char g_SndMusicStartFmt[], g_SndMultiStartFmt[], g_SndMusicFadeFmt[], g_SndSameMusicMsg[], g_SndCrossStartFmt[];
extern char g_SndPointKeepMsg[], g_SndPointClearMsg[], g_SndVolumeTranslateFmt[], g_SndVolumeDirectFmt[];
extern char g_SndVolumeTranslateErrFmt[], g_SndVolumeDirectErrFmt[], g_SndReverbOnMsg[], g_SndReverbOffMsg[];
#endif

int SndSyncMusicStandby(int a)
{
    return SndSyncStandby(a);
}

#define SND_MUSIC_COUNT 0x100

void SndMusicStart(u32 id)
{
    if (id < SND_MUSIC_COUNT) {
        SND_TRACE(g_SndMusicStartFmt, id);
        SndCancelMusicClear(id);
        SndSyncMusicStandby(1);
        SndRegistNowPlayMusic(id);
        iMusicStart(id);
        SndMusicVolumeDirect(id, 0x7F);
    }
}

void SndMusicPhraseStart(u32 id, int phrase)
{
    if (id < SND_MUSIC_COUNT) {
        SND_TRACE(g_SndMusicStartFmt, id);
        SndCancelMusicClear(id);
        SndSyncMusicStandby(1);
        SndRegistNowPlayMusic(id);
        iMusicPhrasePlay(id, phrase);
        SndMusicVolumeDirect(id, 0x7F);
    }
}

void SndMusicMultiStart(u32 id)
{
    if (id < SND_MUSIC_COUNT) {
        SND_TRACE(g_SndMultiStartFmt, id);
        SndCancelMusicClear(id);
        SndSyncMusicStandby(1);
        SndRegistNowPlayMusic(id);
        iMusicPlayFast(id);
        SndMusicVolumeDirect(id, 0x7F);
    }
}

/* Module: sound driver wrappers (calls into the 0x25xxxx sound library; handle = bit31 flag + 31 bit id) */

void SndMusicVolumeFadeOut(u32 id, int frames)
{
    if (id < SND_MUSIC_COUNT) {
        SND_TRACE(g_SndMusicFadeFmt, id, frames);
        iMusicVolumeFadeOut(id, frames);
        SndClearNowPlayMusic(id);
        SndCancelMusicClear(id);
    }
}

void SndSepVolumeFadeOut(int handle, int frames)
{
    SqsSeVolumeFadeOut(SndSep_IsValidHandle(handle), SndSep_HandleIndex(handle), frames);
}

void SndMusicCrossStart(u32 id, int frames)
{
#ifdef FFX_TARGET_SEP28
    if (id == (u32)SndGetNowPlayMusic()) {
        printf(g_SndSameMusicMsg);
    } else {
#else
    if (id != (u32)SndGetNowPlayMusic()) {
#endif
        if (id >= SND_MUSIC_COUNT) {
#ifdef FFX_TARGET_SEP28
            EE_PROTO(void (*)(int, int), SndMusicVolumeFadeOut)(SndGetNowPlayMusic(), frames);
#else
            SndMusicVolumeFadeOut(SndGetNowPlayMusic(), *(u32 *)&frames);
#endif
        } else {
            SND_TRACE(g_SndCrossStartFmt, id, frames);
            if (SndGetNowPlayMusic() >= 0) {
                SndGetNowPlayMusic();
            }
            SndCancelMusicClear(id);
            SndSyncMusicStandby(1);
            SndRegistNowPlayMusic(id);
#ifdef FFX_TARGET_SEP28
            EE_PROTO(int (*)(int, int), iMusicCrossPlay)(id, frames);
#else
            iMusicCrossPlay(id, frames);
#endif
        }
    }
}

void SndMusicTempoDirect(int tempo)
{
    iMusicTempoDirect(tempo);
}

void SndMusicTempoTranslate(int frames, int tempo)
{
    iMusicTempoTranslate(frames, tempo);
}

void SndMusicPitchDirect(int pitchArg, int fraction)
{
    u8 pitch = pitchArg;
    iMusicPitchDirect(pitch, fraction);
}

void SndMusicPitchTranslate(int frames, int pitchArg, int fraction)
{
    u8 pitch = pitchArg;
    iMusicPitchTranslate(frames, pitch, fraction);
}

void SndVagStreamVolumeDirect(int volume)
{
    iVoiceVolumeDirect(TkCheckPlayVoice() ? volume : 0);
}

void SndVagStreamVolumeTranslate(int frames, int volume)
{
    iVoiceVolumeTranslate(frames, TkCheckPlayVoice() ? volume : 0);
}

void SndVagStreamPanDirect(int pan)
{
    iVoicePanDirect(pan);
}

void SndVagStreamPanTranslate(int frames, int pan)
{
    iVoicePanTranslate(frames, pan);
}

void SndMusicStop(int id)
{
    if ((u32)id < SND_MUSIC_COUNT) {
        iMusicStop(id);
        SndClearNowPlayMusic(id);
    }
}

void SndMusicClear(int id)
{
    if ((u32)id < SND_MUSIC_COUNT) {
        iMusicClear(id);
        SndClearNowPlayMusic(id);
    }
}

int SndDataSendSync(int wait)
{
    return g_SndDataSendingFlag = SqsDataSendingCompleted(wait);
}

void SndMusicReplayPointSet(void)
{
    SND_TRACE(g_SndPointKeepMsg);
    iMusicReplayPointSet();
}

void SndMusicReplayPointClear(u32 id)
{
    SND_TRACE(g_SndPointClearMsg);
    iMusicReplayPointClear(id);
}

void SndMusicPlayFast(int music)
{
    iMusicMultiPlay(music);
}

void SndMusicMuteSet(int a, int b)
{
    iMusicMuteSet(a, b);
}

void SndMusicVolumeTranslate(u32 id, int frames, int volume)
{
    if (g_SndMusicMute != 0) {
        volume = 0;
    }
    if (id < SND_MUSIC_COUNT) {
        SND_TRACE(g_SndVolumeTranslateFmt, id, volume);
        iMusicVolumeTranslate(id, frames, volume);
#ifdef FFX_TARGET_SEP28
    } else {
        printf(g_SndVolumeTranslateErrFmt, id, volume);
#endif
    }
}

void SndMusicVolumeDirect(u32 id, int volume)
{
    if (g_SndMusicMute != 0) {
        volume = 0;
    }
    if (id < SND_MUSIC_COUNT) {
        SND_TRACE(g_SndVolumeDirectFmt, id, volume);
        iMusicVolumeDirect(id, volume);
#ifdef FFX_TARGET_SEP28
    } else {
        printf(g_SndVolumeDirectErrFmt, id, volume);
#endif
    }
}

int SndIsSepPlay(int handle)
{
    int id;

    id = SndSep_HandleIndex(handle);
    if (SndSep_IsValidHandle(handle) == 0) {
        return SqsSeSeparatePlaying(id);
    }
    return SqsSeBlockPlaying(id);
}

void SndSePitchDirect(int handle, int pitch, int fraction)
{
    s8 value = pitch;

    SqsSePitchDirect(SndSep_IsValidHandle(handle), SndSep_HandleIndex(handle), (u8)value, fraction);
}

void SndSePitchTranslate(int handle, int frames, int pitch, int fraction)
{
    s8 value = pitch;

    SqsSePitchTranslate(SndSep_IsValidHandle(handle), SndSep_HandleIndex(handle), frames, (u8)value, fraction);
}

void SndSetReverbPlaySwitch(int a)
{
#ifdef FFX_TARGET_SEP28
    if (a) {
        printf(g_SndReverbOnMsg);
    } else {
        printf(g_SndReverbOffMsg);
    }
#endif
    SqsSetReverbPlaySwitch(a);
}
