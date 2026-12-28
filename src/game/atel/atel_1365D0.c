/* tu_064 0x1365d0-0x137250: low; ~Sqs (config/tu_map.tsv) */
/* Atel script functions of table 12, which the script interpreter calls by opcode; some work only in the debug mode.
 * They write the save event data to a file on the host PC and read it back, load maps, field particles and sound
 * data, switch screen capture, and play foot sounds. The last one runs the start and the end code of a battle
 * directly after each other. */
#include "common.h"
#include "ffx/atel_expansion.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"

#ifdef FFX_TARGET_SEP28
#define ATEL_TRACE(args...) printf(args)
extern const char g_AtelTraceDebugString[];
extern const char g_AtelTraceStreamNotRunning[];
#else
#define ATEL_TRACE(args...) ((void)0)
#endif

char *AtelGetBuildDateStringB(void) {
    return g_AtelBuildDateStringB;
}

int Native_c008_VarAddressDropOne(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    void *ptr = AtelGetRealVarAdrs(a, AtelPopStackInteger(a, ctx));

    ATEL_TRACE(g_AtelTraceDebugString, ptr);
    return 1;
}

int Native_c000_SaveEventToHost(void) {
    if (TkIsDebug()) {
        void *rec = TkGetSaveEventAddress();
        int h = func_2058538(g_AtelSaveEventHostPath);

        if (h >= 0) {
            func_20585F0(h, rec, 0x21EC);
            func_2058698(h);
            return 1;
        }
    }
    return 0;
}

int Native_c001_SaveEventFromHost(void) {
    if (TkIsDebug()) {
        void *rec = TkGetSaveEventAddress();
        int h = func_2058460(g_AtelSaveEventHostPath);

        if (h >= 0) {
            func_20585B8(h, rec, 0x21EC);
            func_2058698(h);
            return 1;
        }
    }
    return 0;
}

int Native_c002_SetConfigHiragana(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    MsSetSaveConfigHiragana(AtelPopStackInteger(a, ctx) != 0);
    return 0;
}

int Native_c003_MapLoad(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelMapLoad(AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_c031_MapLoadBtl(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelMapLoadBtl(AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_c019_MapLoadNoCache(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelMapLoadNoCache(AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_c004_CaptureEnableKari(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    if (TkIsDebug()) {
        Sg_CaptureEnable_Kari(y, x);
    }
    return 1;
}

int Native_c005_CaptureEnableKariOn(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    if (TkIsDebug()) {
        Sg_CaptureEnable_KariOn(v);
    }
    return 1;
}

int Native_c006_CaptureEnableKariOff(void) {
    if (TkIsDebug()) {
        Sg_CaptureEnable_KariOff();
    }
    return 1;
}

int Native_c007_SetStartMapIndex(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    TkSetStartMapIndex(y, x);
    return y;
}

int Native_c009_SetEventMode(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetEventMode(v);
    return v;
}

int Native_c00c_LoadFieldParticle(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    if (TkIsDebug() != 0) {
        printf(g_AtelMsgLoadFieldParticleWarn);
        /* The loader leaves -1 in $v0. */
        EE_ONLY(return ((int (*)(int))yiLoadFieldParticleNo)(v);)
        HOST_ONLY(yiLoadFieldParticleNo(v); return -1;)
    }
    return 1;
}

int Native_c00b_LoadBtlFieldParticle(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    if (TkIsDebug() != 0) {
        printf(g_AtelMsgLoadBtlFieldParticleWarn);
        /* The loader leaves -1 in $v0. */
        EE_ONLY(return ((int (*)(int))yiLoadBattleFieldParticleNo)(v);)
        HOST_ONLY(yiLoadBattleFieldParticleNo(v); return -1;)
    }
    return 1;
}

int Native_c00d_SetConfigCreditName(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int on = AtelPopStackInteger(a, ctx) != 0;

    MsSetSaveConfigCreditName(on);
    return on;
}

int Native_c00e_SqsSePlay(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int p = AtelPopStackInteger(a, ctx);
    int q = AtelPopStackInteger(a, ctx);
    int r = AtelPopStackInteger(a, ctx);
    int s = AtelPopStackInteger(a, ctx);

    SqsSePlay(s, r, q, p);
    return s;
}

int Native_c00f_VarAddressDropZero(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);


    AtelGetRealVarAdrs(a, v);
    ATEL_TRACE(g_AtelTraceStreamNotRunning);
    return 0;
}

int Native_c010_StreamStandby(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    SndStandbyStream(AtelPopStackInteger(a, ctx));
    return 1;
}

int Native_c011_StreamStart(void) {
    SndStartStream();
    return 1;
}

int Native_c012_StreamGetState(void) {
    return SndGetStreamState() != 0;
}

int Native_c013_SaveConfigHiragana(void) {
    int v = MsGetSaveConfigHiragana();

    if (v != 1) {
        v = 0;
    }
    return v;
}

int Native_c014_GetConfigCreditName(void) {
    return MsGetSaveConfigCreditName() != 0;
}

s32 Native_c015_SepTransFromHost(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    char *path = AtelGetRealVarAdrs(a, AtelPopStackInteger(a, ctx));

    if (TkIsDebug()) {
        int handle = func_2058460(path);

        if (handle >= 0) {
            int size = func_2058630(handle);
            void *buffer = TkMalloc(size + 0x40);
            void *data = Math_RoundUp(buffer, 0x40);

            func_20585B8(handle, data, size);
            func_2058698(handle);
            SndSepTrans(data, size);
            TkFree(buffer);
        }
    }
    return 1;
}

int Native_c016_SepPlaySimple(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    SndSepPlaySimple(AtelPopStackInteger(a, ctx));
    return 1;
}

int Native_c017_SepStop(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    SndSepStop(AtelPopStackInteger(a, ctx));
    return 1;
}

int Native_c018_SqsSetProjectBase(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    const char *r = AtelGetRealVarAdrs(a, v);

    if (TkIsDebug() != 0) {
        return SqsSetProjectBase(r);
    }
    return 1;
}

int Native_c01a_SndKickFoot(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);

    SndKickFoot(1, z, y, x);
    return 1;
}

int Native_c01b_SndKickFoot(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);

    SndKickFoot(0, z, y, x);
    return 1;
}

int Native_c01c_SndKickFoot(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    SndKickFoot(5, y, x, 0);
    return 1;
}

int Native_c01d_SndKickFoot(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);

    SndKickFoot(2, z, y, x);
    return 1;
}

int Native_c01e_SndKickFoot(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);

    SndKickFoot(3, z, y, x);
    return 1;
}

int Native_c01f_SndKickFoot(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);

    SndKickFoot(4, z, y, x);
    return 1;
}

int Native_c02d_SndKickFoot(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    SndKickFoot(6, AtelPopStackInteger(a, ctx), 0, 0);
    return 1;
}

int Native_c02e_SndKickFoot(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    SndKickFoot(7, AtelPopStackInteger(a, ctx), 0, 0);
    return 1;
}

int Native_c020_Echo(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelPopStackInteger(a, ctx);
}

int Native_c021_Echo(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelPopStackInteger(a, ctx);
}

int Native_c022_EnableDrawGui(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    if (TkIsDebug() != 0) {
        return Sg_EnableDrawGui(v);
    }
    return 1;
}

int Native_c023_ChrGetPos(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelVarRef vx;
    AtelVarRef vy;
    AtelVarRef vz;
    int joint;
    int id;
    Chr *chr;
    float m[16]; /* 4x4 matrix, translation at [12..14] */

    vx.id = AtelPopStackInteger(a, ctx);
    vy.id = AtelPopStackInteger(a, ctx);
    vz.id = AtelPopStackInteger(a, ctx);
    joint = AtelPopStackInteger(a, ctx);
    id = AtelPopStackInteger(a, ctx);

    vz.real = AtelGetRealVarAdrs(a, vz.id);
    vy.real = AtelGetRealVarAdrs(a, vy.id);
    vx.real = AtelGetRealVarAdrs(a, vx.id);
    chr = AtelGetBasicWork(id)->character;
    if (chr == 0) {
        *vz.real = 0;
        *vy.real = 0;
        *vx.real = 0;
    } else {
        Ch_ElemGetMatrix(chr, joint, m);
        *vz.real = m[12];
        *vy.real = m[13];
        *vx.real = m[14];
    }
    return 1;
}

void Native_c024_BtlEnd(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v;

    AtelPopStackInteger(a, ctx);
    v = AtelPopStackInteger(a, ctx);
    AtelEventSetUpForBattle(AtelGetNowEventJumpMapNo());
    AtelEventRemoveForBattle(AtelGetNowEventJumpMapNo());
    AtelBattleEndCallback(1, v, AtelGetNowEventJumpMapNo(), 0);
}

int Native_c024_BtlEnd_Poll(void) {
    return ATEL_POLL_DONE;
}

#ifndef FFX_PARTIAL_EE
#include "native_table.h"

extern AtelIntHandler Native_c025_SetChrName, Native_c026_MusicStandby;
extern int Native_c027_DebugCollectBits(void), Native_c028_ImportantSetAll(void);
extern AtelIntHandler Native_c029_TurnSelectAngle, Native_c02a_OutputEncountStart;
extern int Native_c02b_NoOp(void);
extern AtelIntHandler Native_c02c_Echo, Native_c02f_SetCameraWaterLevel;
extern int Native_c030_CtrlGetRemoveClearsDebug(void), Native_c033_EnableGetTexture(void);
extern AtelIntHandler Native_c032_AlwaysTrue, Native_c034_EnableSetTexture, Native_c036_FpSetDisp;
extern sptr Native_c035_GetBindPcChr(Actor *, AtelOpState *, ScriptCtx *);
extern sptr Native_c037_ChangeMacroText(Actor *, AtelOpState *, ScriptCtx *);
extern AtelIntHandler Native_c038_CdCallPair, Native_c039_CdCall8, Native_c03a_ShoutStreamStart;
extern int Native_c03b_FullItem(void), Native_c03c_FullCommand(void);
extern AtelIntHandler Native_c03d_SetEffectFlag, Native_c03e_SepIsPlaying, Native_c03f_SetSoundMode;
extern int Native_c040_GetSoundMode(void), Native_c042_GetSoundType(void), Native_c043_SepClearAll(void);
extern AtelIntHandler Native_c041_SetSoundType, Native_c044_RestartSyncH, Native_c045_GetSyncH, Native_c046_DropArg;
extern AtelFloatHandler Native_c047_SaveEventGetFloat, Native_c048_SaveEventSetFloat;
extern AtelIntHandler Native_c049_SaveEventGetU32, Native_c04a_SaveEventSetU32, Native_c04b_SaveEventGetI16;
extern AtelIntHandler Native_c04c_SaveEventSetU16, Native_c04d_SaveEventGetI8, Native_c04e_SaveEventSetU8;
extern int Native_c04f_AlwaysTrue(void), Native_c050_MovieStop(void), Native_c052_GetTGS(void);
extern AtelIntHandler Native_c051_SetTgs, Native_c053_DropFour;
extern sptr Native_c054_MemAlloc(Actor *, AtelOpState *, ScriptCtx *);
extern AtelIntHandler Native_c055_MemFree, Native_c056_CdRead, Native_c057_CopyToSaveRam;
extern sptr Native_c058_GetVarAddress(Actor *, AtelOpState *, ScriptCtx *);
extern AtelIntHandler Native_c059_SetCmdMenuPanel, Native_c05a_SndKickEvent;
extern AtelIntHandler Native_c05b_DebugPs2String, Native_c05c_DebugPs2String, Native_c05d_SetLang;

AtelOperation g_AtelNativeTableId12[94] PAL_DATA("atel12") = {
    ATEL_INT(Native_c000_SaveEventToHost),
    ATEL_INT(Native_c001_SaveEventFromHost),
    ATEL_INT(Native_c002_SetConfigHiragana),
    ATEL_INT(Native_c003_MapLoad),
    ATEL_INT(Native_c004_CaptureEnableKari),
    ATEL_INT(Native_c005_CaptureEnableKariOn),
    ATEL_INT(Native_c006_CaptureEnableKariOff),
    ATEL_INT(Native_c007_SetStartMapIndex),
    ATEL_INT(Native_c008_VarAddressDropOne),
    ATEL_INT(Native_c009_SetEventMode),
    { 0 }, /* c00a */
    ATEL_INT(Native_c00b_LoadBtlFieldParticle),
    ATEL_INT(Native_c00c_LoadFieldParticle),
    ATEL_INT(Native_c00d_SetConfigCreditName),
    ATEL_INT(Native_c00e_SqsSePlay),
    ATEL_INT(Native_c00f_VarAddressDropZero),
    ATEL_INT(Native_c010_StreamStandby),
    ATEL_INT(Native_c011_StreamStart),
    ATEL_INT(Native_c012_StreamGetState),
    ATEL_INT(Native_c013_SaveConfigHiragana),
    ATEL_INT(Native_c014_GetConfigCreditName),
    ATEL_INT(Native_c015_SepTransFromHost),
    ATEL_INT(Native_c016_SepPlaySimple),
    ATEL_INT(Native_c017_SepStop),
    ATEL_INT(Native_c018_SqsSetProjectBase),
    ATEL_INT(Native_c019_MapLoadNoCache),
    ATEL_INT(Native_c01a_SndKickFoot),
    ATEL_INT(Native_c01b_SndKickFoot),
    ATEL_INT(Native_c01c_SndKickFoot),
    ATEL_INT(Native_c01d_SndKickFoot),
    ATEL_INT(Native_c01e_SndKickFoot),
    ATEL_INT(Native_c01f_SndKickFoot),
    ATEL_INT(Native_c020_Echo),
    ATEL_INT(Native_c021_Echo),
    ATEL_INT(Native_c022_EnableDrawGui),
    ATEL_INT(Native_c023_ChrGetPos),
    ATEL_WAIT(Native_c024_BtlEnd),
    ATEL_INT(Native_c025_SetChrName),
    ATEL_INT(Native_c026_MusicStandby),
    ATEL_INT(Native_c027_DebugCollectBits),
    ATEL_INT(Native_c028_ImportantSetAll),
    ATEL_INT(Native_c029_TurnSelectAngle),
    ATEL_INT(Native_c02a_OutputEncountStart),
    ATEL_INT(Native_c02b_NoOp),
    ATEL_INT(Native_c02c_Echo),
    ATEL_INT(Native_c02d_SndKickFoot),
    ATEL_INT(Native_c02e_SndKickFoot),
    ATEL_INT(Native_c02f_SetCameraWaterLevel),
    ATEL_INT(Native_c030_CtrlGetRemoveClearsDebug),
    ATEL_INT(Native_c031_MapLoadBtl),
    ATEL_INT(Native_c032_AlwaysTrue),
    ATEL_INT(Native_c033_EnableGetTexture),
    ATEL_INT(Native_c034_EnableSetTexture),
    ATEL_INT(Native_c035_GetBindPcChr),
    ATEL_INT(Native_c036_FpSetDisp),
    ATEL_INT(Native_c037_ChangeMacroText),
    ATEL_INT(Native_c038_CdCallPair),
    ATEL_INT(Native_c039_CdCall8),
    ATEL_INT(Native_c03a_ShoutStreamStart),
    ATEL_INT(Native_c03b_FullItem),
    ATEL_INT(Native_c03c_FullCommand),
    ATEL_INT(Native_c03d_SetEffectFlag),
    ATEL_INT(Native_c03e_SepIsPlaying),
    ATEL_INT(Native_c03f_SetSoundMode),
    ATEL_INT(Native_c040_GetSoundMode),
    ATEL_INT(Native_c041_SetSoundType),
    ATEL_INT(Native_c042_GetSoundType),
    ATEL_INT(Native_c043_SepClearAll),
    ATEL_INT(Native_c044_RestartSyncH),
    ATEL_INT(Native_c045_GetSyncH),
    ATEL_INT(Native_c046_DropArg),
    ATEL_FLOAT(Native_c047_SaveEventGetFloat),
    ATEL_FLOAT(Native_c048_SaveEventSetFloat),
    ATEL_INT(Native_c049_SaveEventGetU32),
    ATEL_INT(Native_c04a_SaveEventSetU32),
    ATEL_INT(Native_c04b_SaveEventGetI16),
    ATEL_INT(Native_c04c_SaveEventSetU16),
    ATEL_INT(Native_c04d_SaveEventGetI8),
    ATEL_INT(Native_c04e_SaveEventSetU8),
    ATEL_INT(Native_c04f_AlwaysTrue),
    ATEL_INT(Native_c050_MovieStop),
    ATEL_INT(Native_c051_SetTgs),
    ATEL_INT(Native_c052_GetTGS),
    ATEL_INT(Native_c053_DropFour),
    ATEL_INT(Native_c054_MemAlloc),
    ATEL_INT(Native_c055_MemFree),
    ATEL_INT(Native_c056_CdRead),
    ATEL_INT(Native_c057_CopyToSaveRam),
    ATEL_INT(Native_c058_GetVarAddress),
    ATEL_INT(Native_c059_SetCmdMenuPanel),
    ATEL_INT(Native_c05a_SndKickEvent),
    ATEL_INT(Native_c05b_DebugPs2String),
    ATEL_INT(Native_c05c_DebugPs2String),
    ATEL_INT(Native_c05d_SetLang),
};
#endif

#ifndef FFX_PARTIAL_EE
/* Shared by the debug host save and load commands. */
char g_AtelSaveEventHostPath[] PAL_DATA("atel_save_path") = "atelsaveram000520.dat";
#endif
