/* tu_065 0x137250-0x137a00: low; unk_137250 (config/tu_map.tsv) */
/* Atel script functions of table 12, which the script interpreter calls by opcode; some work only in the debug mode.
 * They clear or give all 26 Al Bhed primers, give all items and commands, and copy a message text into the name of
 * the first character. Others read a file from CD, set the water height for the camera, start a shout voice and set
 * the sound mode. */
#include "common.h"
#include "ffx/atel_expansion.h"
#include "ffx/atel_chr_cmd.h"

#ifdef FFX_TARGET_SEP28
#define ATEL_TRACE(args...) printf(args)
extern const char g_AtelTraceDebugFrame[];
extern const char g_AtelTraceBindPcHandle[];
#else
#define ATEL_TRACE(args...) ((void)0)
#endif

int Native_c025_SetChrName(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int ok = 0;
    const char *s = Msg_Text(AtelPopStackInteger(a, ctx));
    int room = MsGetSaveChrNameSize(0);

    if ((u32)strlen(s) < (u32)room) {
        char *r = MsGetSaveChrName(0);

        if (r != 0) {
            strcpy(r, s);
            ok = 1;
        }
    }
    return ok;
}

int Native_c026_MusicStandby(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    SndMusicStandby(AtelGetRealVarAdrs(a, y), x);
    return 1;
}

int Native_c027_DebugCollectBits(void) {
    int i;

    if (TkIsDebug() != 0) {
        TOSetAlbhedFlg(-1);
        for (i = 0; i < 0x1A; i++) {
            TkMsImportantClear(i + 0xA004);
        }
    }
    return 0;
}

int Native_c028_ImportantSetAll(void) {
    int i;

    if (TkIsDebug() != 0) {
        for (i = 0; i < 0x1A; i++) {
            TkMsImportantSet(i + 0xA004);
        }
    }
    return 1;
}

int Native_c029_TurnSelectAngle(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);
    ActorRotation *s = &a->rotations[a->slotIdx];
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int flags = AtelPopStackInteger(a, ctx);

    Math_WrapAngle(s->target.yaw - st->pose.rotation.yaw);
    if (flags & 2) {
        return x;
    }
    return y;
}

int Native_c02a_OutputEncountStart(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    if (TkIsDebug() != 0) {
        TkSetOutputEncount(v);
        if (TkIsDebug() != 0) {
            if (v != 0) {
                func_2059B48();
            }
        }
    }
    return v;
}

int Native_c02b_NoOp(void) {
#ifdef FFX_TARGET_SEP28
    return AtelGetBattleStatusDummyEnc();
#else
    return 0;
#endif
}

int Native_c02c_Echo(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
#ifdef FFX_TARGET_SEP28
    AtelSetBattleStatusDummyEnc(v);
#endif
    return v;
}

int Native_c02f_SetCameraWaterLevel(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    EvGameState *g = AtelGetCurCtrlWork();
    float f = AtelPopStackFloat(a, ctx);
    int on = AtelPopStackInteger(a, ctx) != 0;

    g->cameraWaterLevel = f;
    g->flags.init.cameraWater = on;
    return on;
}

int Native_c030_CtrlGetRemoveClearsDebug(void) {
    EvGameState *g = AtelGetCurCtrlWork();

    if (TkIsDebug()) {
        ATEL_TRACE(g_AtelTraceDebugFrame, g->activeFrames);
    }
    return g->activeFrames;
}

int Native_c032_AlwaysTrue(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelGetSlotBind(a, a->slotIdx);
    return 1;
}

int Native_c033_EnableGetTexture(void) {
    return Ch_EnableGetTexture();
}

int Native_c034_EnableSetTexture(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPopStackInteger(a, ctx);
    if (TkIsDebug() != 0) {
        Ch_EnableSetTexture(1);
    }
    return 1;
}

sptr Native_c035_GetBindPcChr(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int pc = AtelPopStackInteger(a, ctx);
    sptr chr = (sptr)AtelGetCharHandleFromBindPC(pc);

    ATEL_TRACE(g_AtelTraceBindPcHandle, pc, chr);
    return chr;
}

int Native_c036_FpSetDisp(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int on = AtelPopStackInteger(a, ctx) != 0;

    pppFpSetDisp(on);
    return on;
}

sptr Native_c037_ChangeMacroText(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    u16 *t = TOGetChangeMacroTablePtr();
    int i = v * 2;

    if (AtelGetSaveConfigHiragana() != 0) {
        i++;
    }
    return (sptr)t + t[i];
}

int Native_c038_CdCallPair(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    sptr x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);
    SysVt *vt;

    x = (sptr)AtelGetRealVarAdrs(a, x);
    vt = GetCD();
    vt->f10(z);
    vt->readFile(y, (void *)x, 0, 0);
    return 1;
}

int Native_c039_CdCall8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    SysVt *vt = GetCD();

    return vt->f8(AtelPopStackInteger(a, ctx));
}

int Native_c03a_ShoutStreamStart(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);

    SndStartShoutStream(z, y, x);
    return 1;
}

int Native_c03b_FullItem(void) {
    MsDebugFullItem();
    return 1;
}

int Native_c03c_FullCommand(void) {
    MsDebugFullCommand();
    return 1;
}

int Native_c03d_SetEffectFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int flag = AtelPopStackInteger(a, ctx);
    int v = AtelPopStackInteger(a, ctx);

    if (flag != 0) {
        AtelSetEffectFlag(v);
    } else {
        AtelClearEffectFlag(v);
    }
    return flag;
}

int Native_c03e_SepIsPlaying(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return SndIsSepPlay(AtelPopStackInteger(a, ctx));
}

int Native_c03f_SetSoundMode(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int m = AtelPopStackInteger(a, ctx);

    SndSetSoundMode(m);
    return m;
}

int Native_c040_GetSoundMode(void) {
    return SndGetSoundMode();
}

int Native_c041_SetSoundType(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int m = AtelPopStackInteger(a, ctx);

    SndSetSoundType(m);
    return m;
}
