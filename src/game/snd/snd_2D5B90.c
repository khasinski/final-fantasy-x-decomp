/* tu_339 0x2d5b90-0x2d6808: low; ~Snd (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: event flag pairs (cur,pend) (see w10.h). */
#define SndSeqIopCommandSendMain _hdr_SndSeqIopCommandSendMain
#define SndSetMusicMute _hdr_SndSetMusicMute
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#undef SndSetMusicMute
#undef SndSeqIopCommandSendMain

s32 func_002D5B90(void) {
    return D_0078BA20;
}

s32 SndCalcVoiceWait(void)
{
    float v = (float)D_0078BA20;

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

char *func_002D5C70(void) {
    if (D_0078BBA4 > 0) {
        D_0078BBA4--;
    } else {
        D_0078BBA4 = 0;
        D_0078BBB0[0] = 0;
    }
    return D_0078BBB0;
}

char *func_002D5CA0(void) {
    return D_0078BBD0;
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
    D_0078BBA0 = 0;
}

u8 TkSndGetKickFlag(void) {
    return D_0078BBA0;
}

u8 TkSndGetLastKickId(void) {
    return D_0078BBA1;
}

void SndSepLock(s32 on) {
    D_0078BB9D = on != 0;
}

extern s8 D_005661F4;
extern u8 D_0078BBA3;
int TkCdReadSync(int v);
void set_hdd_err(s8 v);
int SndIopEioErrorStatus(void);
void SndSeqIopCommandSendMain(void) {
    SqsIopCommandSend();
    if (D_0078BBA3 == 0 && D_005661F4 != 0 && SndIopEioErrorStatus() != 0 && TkCdReadSync(1) == 0) {
        D_005661F4 = 0;
        D_0078BBA3 = 1;
        TkRefreshHDDMode();
        set_hdd_err(1);
    }
}

void SndSqsIopFrame(void) {
    SndSeqIopCommandSendMain();
    D_0078BB90.cur = D_0078BB90.pend;
    D_0078BB80.cur = D_0078BB80.pend;
    D_0078BB70.cur = D_0078BB70.pend;
    D_0078BB90.pend = 0;
    D_0078BB80.pend = 0;
    D_0078BB70.pend = 0;
}

s32 SndSqsShoutStreamingPlayState(void) {
    D_0078BB80.pend |= SqsShoutStreamingPlayState(0);
    return D_0078BB80.cur | D_0078BB80.pend;
}

s32 func_002D5E48(int v) {
    return func_002524B8(v);
}

s32 func_002D5E68(int v) {
    return func_00252AE8(v);
}

s32 func_002D5E88(void) {
    return D_0078BA18;
}

s32 func_002D5E98(void) {
    return D_0078BA1C;
}

s32 func_002D5EA8(s32 wait) {
    s32 v;

    for (;;) {
        D_0078BB70.pend |= SqsReportStandbyStatus(0);
        v = D_0078BB70.cur | D_0078BB70.pend;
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
    D_0078BB90.pend |= iVoicePlayStatus(0);
    return D_0078BB90.cur | D_0078BB90.pend;
}

void func_002D5F58(int a) {
    SqsStraightStreamingDigitalModeSet(a);
    D_0078BB70.pend |= 1;
    D_0078BA1C |= D_0078BB70.pend;
}

void SndSetSoundMode(s32 mode) {
    mode = (mode < 0) ? 0 : (mode < 3 ? mode : 2);
    SqsSetPlayMode(mode);
    D_0078BB9E = mode;
}

u8 SndGetSoundMode(void) {
    return D_0078BB9E;
}

void SndSetSoundType(s32 mode) {
    mode = (mode < 0) ? 0 : (mode < 2 ? mode : 1);
    D_0078BB9F = mode;
}

u8 SndGetSoundType(void) {
    return D_0078BB9F;
}

void SndSetMusicMute() {
    D_0078BB9C = 0;
}

void SndClearMusicClearQue(void) {
    s32 i;

    D_0078BB68 = 0;
    for (i = 0; i < 17; i++) {
        D_0078BAE0[i].val = 0;
        D_0078BAE0[i].id = 0;
    }
}

void SndPushMusicClearQue(s32 id, s32 val) {
    W10Cmd *e = &D_0078BAE0[D_0078BB68];

    D_0078BB68++;
    e->id = id;
    e->val = val + 2;
}

void SndPushSepClearQue(int arg, int value)
{
    int index = D_0078BB68;
    W10Cmd *entry = &D_0078BAE0[index];

    value += 2;
    /* DEBT(ORDER): independent command writes retain original scheduling. */
    D_0078BAE0[index].arg = arg;
    entry->id = -1;
    entry->val = value;
    D_0078BB68 = index + 1;
}

void SndExecMusicClearQue(s32 a, s32 b) {
    W10Cmd *e;
    s32 i;
    s32 n;
    s32 j;
    W10Cmd *p;
    W10Cmd *q;

    e = D_0078BAE0;
    for (i = 0; i < D_0078BB68; i++, e++) {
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
    n = D_0078BB68;
    e = D_0078BAE0;
    for (i = 0; i < n; i++) {
        if (e->val <= 0) {
            p = e;
            q = e + 1;
            for (j = i + 1; j < n; j++, p++, q++) {
                *p = *q;
            }
            D_0078BB68--;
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
        D_0078BAD8[i] = -1;
    }
}

void SndClearNowPlayMusic(s32 a) {
    s32 i;

    for (i = 0; i < 1; i++) {
        if (D_0078BAD8[i] == a) {
            D_0078BAD8[i] = -1;
        }
    }
}

s32 SndGetNowPlayMusic(void) {
    return D_0078BAD8[0];
}

void SndRegistNowPlayMusic(s32 a) {
    s32 slot = -1;
    s32 i;

    for (i = 0; i < 1; i++) {
        if (D_0078BAD8[i] < 0) {
            slot = i;
        }
        if (a == D_0078BAD8[i]) {
            return;
        }
    }
    if (slot < 0) {
        slot = 0;
    }
    D_0078BAD8[slot] = a;
}

void SndEventClearPcToActorFoot(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        D_0078BA98[i] = -1;
    }
}

void SndEventSetPcToActorFoot(s32 i, s32 v) {
    if (i < 16) {
        D_0078BA98[i] = v;
    }
}

s32 SsSetProjectBase(const char *a) {
    return SqsSetProjectBase(a);
}

void SndSetCycleMode(int a) {
    SqsSetCycleMode(a);
}

extern char D_00576050[];
extern int D_0078BA54;

s32 SsInitIopSound(int unused)
{
    s32 r = SqsInitIop(D_00576479);
    s32 i;

    SndSetMusicMute(0);
    SndSetSoundMode(0);
    SndSetSoundType(1);
    D_0078BA20 = 0;
    SsSetProjectBase(D_00576050);
    SqsSetCycleMode(0);
    D_0078BBA3 = 0;
    D_0078BBB0[0] = 0;
    D_0078BBD0[0] = 0;
    D_0078BA54 = 0;
    for (i = 15; i >= 0; i--) {
        D_0078BA58[i] = 0;
    }
    SndSepLock(0);
    return r;
}

void SndEventSetFoot3dCtrlp(AtelSoundRecord *v) {
    D_0078BA4C = v;
}

void SndEventSetSoundEvent(u32 *v) {
    D_0078BA50 = v;
}

s32 SndIsReadVagVoiceStatus(void) {
    return D_0078BA10;
}

s32 SndIsReadShoutVoiceStatus(void) {
    return D_0078BA0C;
}

s32 func_002D64E0(int unused) {
    s32 v = ((int (*)(void))SqsReportStandbyStatus)(); /* DEBT(TYPE): called without the wait argument */

    D_0078BA1C |= v;
    D_0078BB70.pend |= v;
    return v;
}

void SndStatusUpdate(void)
{
    s32 s2 = SndSqsVagStreamingPlayState();
    s32 s0 = SndSqsShoutStreamingPlayState();

    D_0078BA1C |= func_002D5EA8(0);
    D_0078BA0C |= s0;
    D_0078BA10 |= s2;
    D_0078BA08 |= D_0078BA10 | D_0078BA0C;
    D_0078BA18 |= SqsDataSendingCompleted(0);
}

void TkSndUpdateMain(void) {
    if (TkGetSoundSyncVFlag()) {
        SndSqsIopFrame();
        D_0078BA1C = 0;
        D_0078BA0C = 0;
        D_0078BA10 = 0;
        D_0078BA08 = 0;
        D_0078BA18 = 0;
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

s32 func_002D6688(s32 a) {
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
    s32 x = D_0078BA1C | D_0078BA18;
    s32 y = D_0078BA14 | D_0078BA08;
    s32 r = (x | y) != 0;

    TkSndUpdateMain();
    return r;
}

int SndIsReadStatus(void)
{
    return ((D_0078BA1C | D_0078BA18) | (D_0078BA14 | D_0078BA08)) != 0;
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
    return D_0078BA08 != 0;
}

s32 TkSndIsReadShoutVoice(void) {
    return D_0078BA0C != 0;
}

s32 TkSndIsReadVagVoice(void) {
    return D_0078BA10 != 0;
}

s32 TkSndIsStandbyVoice(void) {
    return D_0078BA14 != 0;
}

void TkSndSetStandbyVoice(s32 v) {
    D_0078BA14 = v;
}
