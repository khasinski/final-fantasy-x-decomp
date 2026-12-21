/* tu_343 0x2d81e8-0x2d8780: low; ~Snd (config/tu_map.tsv) */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/sif_rpc.h"

int SndSyncMusicStandby(int a)
{
    return func_002D5EA8(a);
}

void SndMusicStart(u32 id)
{
    if (id < 0x100) {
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
        SndCancelMusicClear(id);
        SndSyncMusicStandby(1);
        SndRegistNowPlayMusic(id);
        func_00252210(id, a);
        SndMusicVolumeDirect(id, 0x7F);
    }
}

void SndMusicMultiStart(u32 id)
{
    if (id < 0x100) {
        SndCancelMusicClear(id);
        SndSyncMusicStandby(1);
        SndRegistNowPlayMusic(id);
        func_00252258(id);
        SndMusicVolumeDirect(id, 0x7F);
    }
}

/* Module: sound driver wrappers (calls into the 0x25xxxx sound library; handle = bit31 flag + 31 bit id) */

void SndMusicVolumeFadeOut(u32 id, int b)
{
    if (id < 0x100) {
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
    if (id != (u32)SndGetNowPlayMusic()) {
        if (id >= 0x100) {
            SndMusicVolumeFadeOut(SndGetNowPlayMusic(), *(u32 *)&a);
        } else {
            if (SndGetNowPlayMusic() >= 0) {
                SndGetNowPlayMusic();
            }
            SndCancelMusicClear(id);
            SndSyncMusicStandby(1);
            SndRegistNowPlayMusic(id);
            func_002522A0(id, a);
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
    iVoiceVolumeDirect(func_0014AC20() ? a : 0);
}

void SndVagStreamVolumeTranslate(int a, int b)
{
    iVoiceVolumeTranslate(a, func_0014AC20() ? b : 0);
}

void SndVagStreamPanDirect(int a)
{
    func_00252CB0(a);
}

void SndVagStreamPanTranslate(int a, int b)
{
    func_00252CD8(a, b);
}

void SndMusicStop(u32 id)
{
    if (id < 0x100) {
        iMusicStop(id);
        SndClearNowPlayMusic(id);
    }
}

void SndMusicClear(u32 id)
{
    if (id < 0x100) {
        iMusicClear(id);
        SndClearNowPlayMusic(id);
    }
}

void SndDataSendSync(int a)
{
    D_0078BA18 = SqsDataSendingCompleted(a);
}

void func_002D85D0(void)
{
    iMusicReplayPointSet();
}

void SndMusicReplayPointClear(u32 id)
{
    iMusicReplayPointClear(id);
}

void func_002D85E0(int a)
{
    func_002522E8(a);
}

void func_002D85E8(int a, int b)
{
    func_00252310(a, b);
}

void SndMusicVolumeTranslate(u32 id, int b, int c)
{
    if (D_0078BB9C != 0) {
        c = 0;
    }
    if (id < 0x100) {
        iMusicVolumeTranslate(id, b, c);
    }
}

void SndMusicVolumeDirect(u32 id, int a)
{
    if (D_0078BB9C != 0) {
        a = 0;
    }
    if (id < 0x100) {
        iMusicVolumeDirect(id, a);
    }
}

int SndIsSepPlay(int handle)
{
    int id;

    id = SndSep_HandleIndex(handle);
    if (SndSep_IsValidHandle(handle) == 0) {
        return func_002527F8(id);
    }
    return func_00252830(id);
}

void SndSePitchDirect(int handle, s8 a, int b)
{
    func_00252A88(SndSep_IsValidHandle(handle), SndSep_HandleIndex(handle), (u8)a, b);
}

void SndSePitchTranslate(int handle, int a, s8 b, int c)
{
    func_00252AB8(SndSep_IsValidHandle(handle), SndSep_HandleIndex(handle), a, (u8)b, c);
}

void func_002D8778(int a)
{
    SqsSetReverbPlaySwitch(a);
}
