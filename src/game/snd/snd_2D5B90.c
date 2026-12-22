/* tu_339 0x2d5b90-0x2d6808: low; ~Snd (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: event flag pairs (cur,pend) (see w10.h). */
#define SndSeqIopCommandSendMain _hdr_SndSeqIopCommandSendMain
#define SndClearMusicMute _hdr_SndClearMusicMute
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#undef SndClearMusicMute
#undef SndSeqIopCommandSendMain

s32 SndGetStreamDVDSectorCount(void) {
    return g_SndStreamDVDSectorCount;
}

s32 SndCalcVoiceWait(void)
{
    float v = (float)g_SndStreamDVDSectorCount;

    if (FFXGetVideoMode() == 0) {
        return 0;
    }
    if (v < 0.0f) {
        return 0;
    }
    v = v * 2048.0f;
    v = v - 32.0f;
    v = v / 48000.0f;
    v = v * 16.0f / 28.0f;
    v = v * 2016.0f / 2048.0f;
    v = v * 4.9699993f;
    return (s32)v;
}

char *SndGetStreamFileNameTimed(void) {
    if (g_SndStreamFileNameTimer > 0) {
        g_SndStreamFileNameTimer--;
    } else {
        g_SndStreamFileNameTimer = 0;
        g_SndStreamFileName[0] = 0;
    }
    return g_SndStreamFileName;
}

char *SndGetCurStreamFileName(void) {
    return g_SndCurStreamFileName;
}

void SndToUpper(char *s) {
    s32 c;

    for (; (c = *s) != 0; s++) {
        if (c >= 'a' && c <= 'z') {
            c &= 0xDF;
            *s = c;
        }
    }
}

void TkSndClearKickFlag(void) {
    g_TkSndKickFlag = 0;
}

u8 TkSndGetKickFlag(void) {
    return g_TkSndKickFlag;
}

u8 TkSndGetLastKickId(void) {
    return g_TkSndLastKickId;
}

void SndSepLock(s32 on) {
    g_SndSepLockFlag = on != 0;
}

extern s8 D_005661F4;
extern u8 g_SndHddEioHandledFlag;
int TkCdReadSync(int v);
void set_hdd_err(s8 v);
int SndIopEioErrorStatus(void);
void SndSeqIopCommandSendMain(void) {
    SqsIopCommandSend();
    if (g_SndHddEioHandledFlag == 0 && D_005661F4 != 0 && SndIopEioErrorStatus() != 0 && TkCdReadSync(1) == 0) {
        D_005661F4 = 0;
        g_SndHddEioHandledFlag = 1;
        TkRefreshHDDMode();
        set_hdd_err(1);
    }
}

void SndSqsIopFrame(void) {
    SndSeqIopCommandSendMain();
    g_SndVagStreamState.cur = g_SndVagStreamState.pend;
    g_SndShoutStreamState.cur = g_SndShoutStreamState.pend;
    g_SndStandbyState.cur = g_SndStandbyState.pend;
    g_SndVagStreamState.pend = 0;
    g_SndShoutStreamState.pend = 0;
    g_SndStandbyState.pend = 0;
}

s32 SndSqsShoutStreamingPlayState(void) {
    g_SndShoutStreamState.pend |= SqsShoutStreamingPlayState(0);
    return g_SndShoutStreamState.cur | g_SndShoutStreamState.pend;
}

s32 SndMusicPlayStatus(int v) {
    return iMusicPlayStatus(v);
}

s32 SndSqsSePlayStatus(int v) {
    return SqsSePlayStatus(v);
}

s32 SndGetDataSendingFlag(void) {
    return g_SndDataSendingFlag;
}

s32 func_002D5E98(void) {
    return D_0078BA1C;
}

s32 SndSyncStandby(s32 wait) {
    s32 v;

    for (;;) {
        g_SndStandbyState.pend |= SqsReportStandbyStatus(0);
        v = g_SndStandbyState.cur | g_SndStandbyState.pend;
        if (!(wait && v)) {
            break;
        }
        TkSyncV(0);
        SndSqsIopFrame();
    }
    return v;
}

void func_002D5F18(void) {
}

s32 SndSqsVagStreamingPlayState(void) {
    g_SndVagStreamState.pend |= iVoicePlayStatus(0);
    return g_SndVagStreamState.cur | g_SndVagStreamState.pend;
}

void SndSetStraightStreamDigitalMode(int a) {
    SqsStraightStreamingDigitalModeSet(a);
    g_SndStandbyState.pend |= 1;
    D_0078BA1C |= g_SndStandbyState.pend;
}

void SndSetSoundMode(s32 mode) {
    mode = (mode < 0) ? 0 : (mode < 3 ? mode : 2);
    SqsSetPlayMode(mode);
    g_SndSoundMode = mode;
}

u8 SndGetSoundMode(void) {
    return g_SndSoundMode;
}

void SndSetSoundType(s32 mode) {
    mode = (mode < 0) ? 0 : (mode < 2 ? mode : 1);
    g_SndSoundType = mode;
}

u8 SndGetSoundType(void) {
    return g_SndSoundType;
}

void SndClearMusicMute() {
    g_SndMusicMute = 0;
}

void SndClearMusicClearQue(void) {
    s32 i;

    g_SndClearQueueCount = 0;
    for (i = 0; i < 17; i++) {
        g_SndClearQueue[i].val = 0;
        g_SndClearQueue[i].id = 0;
    }
}

void SndPushMusicClearQue(s32 id, s32 val) {
    W10Cmd *e = &g_SndClearQueue[g_SndClearQueueCount];

    g_SndClearQueueCount++;
    e->id = id;
    e->val = val + 2;
}

void SndPushSepClearQue(int arg, int value)
{
    int index = g_SndClearQueueCount;
    W10Cmd *entry = &g_SndClearQueue[index];

    value += 2;
    /* DEBT(ORDER): independent command writes retain original scheduling. */
    g_SndClearQueue[index].arg = arg;
    entry->id = -1;
    entry->val = value;
    g_SndClearQueueCount = index + 1;
}

void SndExecMusicClearQue(s32 a, s32 b) {
    W10Cmd *e;
    s32 i;
    s32 n;
    s32 j;
    W10Cmd *p;
    W10Cmd *q;

    e = g_SndClearQueue;
    for (i = 0; i < g_SndClearQueueCount; i++, e++) {
        if (a == 0) {
            if (e->id == b) {
                e->val = 0;
            }
        }
        if (a == -1) {
            if (e->arg == b) {
                e->val = 0;
            }
        }
        if (e->val > 0) {
            if (--e->val <= 0) {
                if (e->id < 0) {
                    SndSepStop(e->arg);
                } else {
                    SndMusicClear(e->id);
                }
            }
        }
    }
    n = g_SndClearQueueCount;
    e = g_SndClearQueue;
    for (i = 0; i < n; i++) {
        if (e->val <= 0) {
            p = e;
            q = e + 1;
            for (j = i + 1; j < n; j++, p++, q++) {
                *p = *q;
            }
            g_SndClearQueueCount--;
        } else {
            e++;
        }
    }
}

void SndCancelMusicClear(s32 a) {
    SndExecMusicClearQue(0, a);
}

void SndCancelSepClear(s32 a) {
    SndExecMusicClearQue(-1, a);
}

void SndInitNowPlayMusic(void) {
    s32 i;

    for (i = 0; i < 1; i++) {
        g_SndNowPlayMusic[i] = -1;
    }
}

void SndClearNowPlayMusic(s32 a) {
    s32 i;

    for (i = 0; i < 1; i++) {
        if (g_SndNowPlayMusic[i] == a) {
            g_SndNowPlayMusic[i] = -1;
        }
    }
}

s32 SndGetNowPlayMusic(void) {
    return g_SndNowPlayMusic[0];
}

void SndRegistNowPlayMusic(s32 a) {
    s32 slot = -1;
    s32 i;

    for (i = 0; i < 1; i++) {
        if (g_SndNowPlayMusic[i] < 0) {
            slot = i;
        }
        if (a == g_SndNowPlayMusic[i]) {
            return;
        }
    }
    if (slot < 0) {
        slot = 0;
    }
    g_SndNowPlayMusic[slot] = a;
}

void SndEventClearPcToActorFoot(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        g_SndPcToActorFoot[i] = -1;
    }
}

void SndEventSetPcToActorFoot(s32 i, s32 v) {
    if (i < 16) {
        g_SndPcToActorFoot[i] = v;
    }
}

s32 SsSetProjectBase(const char *a) {
    return SqsSetProjectBase(a);
}

void SndSetCycleMode(int a) {
    SqsSetCycleMode(a);
}

extern char g_SndProjectBasePath[];
extern int g_SndIopErrorMask;

s32 SsInitIopSound(int unused)
{
    s32 r = SqsInitIop(g_FFXPcFlag);
    s32 i;

    SndClearMusicMute(0);
    SndSetSoundMode(0);
    SndSetSoundType(1);
    g_SndStreamDVDSectorCount = 0;
    SsSetProjectBase(g_SndProjectBasePath);
    SqsSetCycleMode(0);
    g_SndHddEioHandledFlag = 0;
    g_SndStreamFileName[0] = 0;
    g_SndCurStreamFileName[0] = 0;
    g_SndIopErrorMask = 0;
    for (i = 15; i >= 0; i--) {
        g_SndIopSoundStatus[i] = 0;
    }
    SndSepLock(0);
    return r;
}

void SndEventSetFoot3dCtrlp(AtelSoundRecord *v) {
    g_SndFoot3dCtrl = v;
}

void SndEventSetSoundEvent(u32 *v) {
    g_SndEventSoundTable = v;
}

s32 SndIsReadVagVoiceStatus(void) {
    return g_SndVagStreamBusy;
}

s32 SndIsReadShoutVoiceStatus(void) {
    return g_SndShoutStreamBusy;
}

s32 SndReportStandbyStatus(int unused) {
    s32 v = ((int (*)(void))SqsReportStandbyStatus)(); /* DEBT(TYPE): called without the wait argument */

    D_0078BA1C |= v;
    g_SndStandbyState.pend |= v;
    return v;
}

void SndStatusUpdate(void)
{
    s32 s2 = SndSqsVagStreamingPlayState();
    s32 s0 = SndSqsShoutStreamingPlayState();

    D_0078BA1C |= SndSyncStandby(0);
    g_SndShoutStreamBusy |= s0;
    g_SndVagStreamBusy |= s2;
    g_SndStreamBusyFlags |= g_SndVagStreamBusy | g_SndShoutStreamBusy;
    g_SndDataSendingFlag |= SqsDataSendingCompleted(0);
}

void TkSndUpdateMain(void) {
    if (TkGetSoundSyncVFlag()) {
        SndSqsIopFrame();
        D_0078BA1C = 0;
        g_SndShoutStreamBusy = 0;
        g_SndVagStreamBusy = 0;
        g_SndStreamBusyFlags = 0;
        g_SndDataSendingFlag = 0;
        SndStatusUpdate();
        TkClearSoundSyncVFlag();
    }
}

void TkSndUpdate(void) {
    SndExecMusicClearQue(1, 0);
    TkSndUpdateMain();
}

void TkSndUpdate2(void) {
    if (TkGetSoundSyncVFlag()) {
        SndExecMusicClearQue(1, 0);
        TkSndUpdate();
    }
}

s32 TkSndUpdateIfSyncVChanged(s32 a) {
    s32 cur = TkGetSyncVCounter();

    if (a == 0) {
        return cur;
    }
    if (a == cur) {
        return cur;
    }
    TkSetSoundSyncVFlag();
    TkSndUpdateMain();
    return cur;
}

s32 TkSndIsRead(void) {
    s32 x = D_0078BA1C | g_SndDataSendingFlag;
    s32 y = g_SndStandbyVoiceFlag | g_SndStreamBusyFlags;
    s32 r = (x | y) != 0;

    TkSndUpdateMain();
    return r;
}

int SndIsReadStatus(void)
{
    return ((D_0078BA1C | g_SndDataSendingFlag) | (g_SndStandbyVoiceFlag | g_SndStreamBusyFlags)) != 0;
}

s32 SndIsReadStatus_thunk(void) {
    return SndIsReadStatus();
}

s32 TkSndIsRead_thunk(void) {
    return TkSndIsRead();
}

s32 TkSndReportStatus(void) {
    return D_0078BA1C != 0;
}

s32 TkSndIsReadVoice(void) {
    return g_SndStreamBusyFlags != 0;
}

s32 TkSndIsReadShoutVoice(void) {
    return g_SndShoutStreamBusy != 0;
}

s32 TkSndIsReadVagVoice(void) {
    return g_SndVagStreamBusy != 0;
}

s32 TkSndIsStandbyVoice(void) {
    return g_SndStandbyVoiceFlag != 0;
}

void TkSndSetStandbyVoice(s32 v) {
    g_SndStandbyVoiceFlag = v;
}
