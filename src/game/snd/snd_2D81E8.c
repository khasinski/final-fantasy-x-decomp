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

void SndMusicStart(u32 id)
{
    if (id < 0x100) {
        SND_TRACE(g_SndMusicStartFmt, id);
        SndCancelMusicClear(id);
        SndSyncMusicStandby(1);
        SndRegistNowPlayMusic(id);
        iMusicStart(id);
        SndMusicVolumeDirect(id, 0x7F);
    }
}

void SndMusicPhraseStart(u32 id, int a)
{
    if (id < 0x100) {
        SND_TRACE(g_SndMusicStartFmt, id);
        SndCancelMusicClear(id);
        SndSyncMusicStandby(1);
        SndRegistNowPlayMusic(id);
        iMusicPhrasePlay(id, a);
        SndMusicVolumeDirect(id, 0x7F);
    }
}

void SndMusicMultiStart(u32 id)
{
    if (id < 0x100) {
        SND_TRACE(g_SndMultiStartFmt, id);
        SndCancelMusicClear(id);
        SndSyncMusicStandby(1);
        SndRegistNowPlayMusic(id);
        iMusicPlayFast(id);
        SndMusicVolumeDirect(id, 0x7F);
    }
}

/* Module: sound driver wrappers (calls into the 0x25xxxx sound library; handle = bit31 flag + 31 bit id) */

void SndMusicVolumeFadeOut(u32 id, int b)
{
    if (id < 0x100) {
        SND_TRACE(g_SndMusicFadeFmt, id, b);
        iMusicVolumeFadeOut(id, b);
        SndClearNowPlayMusic(id);
        SndCancelMusicClear(id);
    }
}

void SndSepVolumeFadeOut(int handle, int a)
{
    SqsSeVolumeFadeOut(SndSep_IsValidHandle(handle), SndSep_HandleIndex(handle), a);
}

void SndMusicCrossStart(u32 id, int a)
{
#ifdef FFX_TARGET_SEP28
    if (id == (u32)SndGetNowPlayMusic()) {
        printf(g_SndSameMusicMsg);
    } else {
#else
    if (id != (u32)SndGetNowPlayMusic()) {
#endif
        if (id >= 0x100) {
#ifdef FFX_TARGET_SEP28
            EE_PROTO(void (*)(int, int), SndMusicVolumeFadeOut)(SndGetNowPlayMusic(), a);
#else
            SndMusicVolumeFadeOut(SndGetNowPlayMusic(), *(u32 *)&a);
#endif
        } else {
            SND_TRACE(g_SndCrossStartFmt, id, a);
            if (SndGetNowPlayMusic() >= 0) {
                SndGetNowPlayMusic();
            }
            SndCancelMusicClear(id);
            SndSyncMusicStandby(1);
            SndRegistNowPlayMusic(id);
#ifdef FFX_TARGET_SEP28
            EE_PROTO(int (*)(int, int), iMusicCrossPlay)(id, a);
#else
            iMusicCrossPlay(id, a);
#endif
        }
    }
}

void SndMusicTempoDirect(int a)
{
    iMusicTempoDirect(a);
}

void SndMusicTempoTranslate(int a, int b)
{
    iMusicTempoTranslate(a, b);
}

void SndMusicPitchDirect(int aArg, int b)
{
    u8 a = aArg;
    iMusicPitchDirect(a, b);
}

void SndMusicPitchTranslate(int a, int bArg, int c)
{
    u8 b = bArg;
    iMusicPitchTranslate(a, b, c);
}

void SndVagStreamVolumeDirect(int a)
{
    iVoiceVolumeDirect(TkCheckPlayVoice() ? a : 0);
}

void SndVagStreamVolumeTranslate(int a, int b)
{
    iVoiceVolumeTranslate(a, TkCheckPlayVoice() ? b : 0);
}

void SndVagStreamPanDirect(int a)
{
    iVoicePanDirect(a);
}

void SndVagStreamPanTranslate(int a, int b)
{
    iVoicePanTranslate(a, b);
}

void SndMusicStop(int id)
{
    if ((u32)id < 0x100) {
        iMusicStop(id);
        SndClearNowPlayMusic(id);
    }
}

void SndMusicClear(int id)
{
    if ((u32)id < 0x100) {
        iMusicClear(id);
        SndClearNowPlayMusic(id);
    }
}

int SndDataSendSync(int a)
{
    return g_SndDataSendingFlag = SqsDataSendingCompleted(a);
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

void SndMusicPlayFast(int a)
{
    iMusicMultiPlay(a);
}

void SndMusicMuteSet(int a, int b)
{
    iMusicMuteSet(a, b);
}

void SndMusicVolumeTranslate(u32 id, int b, int c)
{
    if (g_SndMusicMute != 0) {
        c = 0;
    }
    if (id < 0x100) {
        SND_TRACE(g_SndVolumeTranslateFmt, id, c);
        iMusicVolumeTranslate(id, b, c);
#ifdef FFX_TARGET_SEP28
    } else {
        printf(g_SndVolumeTranslateErrFmt, id, c);
#endif
    }
}

void SndMusicVolumeDirect(u32 id, int a)
{
    if (g_SndMusicMute != 0) {
        a = 0;
    }
    if (id < 0x100) {
        SND_TRACE(g_SndVolumeDirectFmt, id, a);
        iMusicVolumeDirect(id, a);
#ifdef FFX_TARGET_SEP28
    } else {
        printf(g_SndVolumeDirectErrFmt, id, a);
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

void SndSePitchDirect(int handle, int pitch, int b)
{
    s8 value = pitch;

    SqsSePitchDirect(SndSep_IsValidHandle(handle), SndSep_HandleIndex(handle), (u8)value, b);
}

void SndSePitchTranslate(int handle, int a, int pitch, int c)
{
    s8 value = pitch;

    SqsSePitchTranslate(SndSep_IsValidHandle(handle), SndSep_HandleIndex(handle), a, (u8)value, c);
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
