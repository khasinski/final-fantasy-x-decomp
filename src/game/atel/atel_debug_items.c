/* tu_065 0x137250-0x137a00: low; unk_137250 (config/tu_map.tsv) */
/* Atel script functions of table 12, which the script interpreter calls by opcode; some work only in the debug mode.
 * They clear or give all 26 Al Bhed primers, give all items and commands, and copy a message text into the name of
 * the first character. Others read a file from CD, set the water height for the camera, start a shout voice and set
 * the sound mode. */
#include "common.h"
#include "ffx/atel_expansion.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/battle_ids.h"

#ifdef FFX_TARGET_SEP28
#define ATEL_TRACE(args...) printf(args)
extern const char g_AtelTraceDebugFrame[];
extern const char g_AtelTraceBindPcHandle[];
#else
#define ATEL_TRACE(args...) ((void)0)
#endif

int Native_c025_SetChrName(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int copied = 0;
    int messageId = AtelPopStackInteger(a, ctx);
    const char *name = Msg_Text(messageId);
    int capacity = MsGetSaveChrNameSize(BTL_TIDUS);

    if (strlen(name) < (u32)capacity) {
        char *savedName = MsGetSaveChrName(BTL_TIDUS);

        if (savedName != 0) {
            strcpy(savedName, name);
            copied = 1;
        }
    }
    return copied;
}

int Native_c026_MusicStandby(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int size = AtelPopStackInteger(a, ctx);
    int musicVar = AtelPopStackInteger(a, ctx);

    SndMusicStandby(AtelGetRealVarAdrs(a, musicVar), size);
    return 1;
}

/* Clear the translation mask and remove all Al Bhed primers from key items. */
int Native_c027_DebugCollectBits(void) {
    int i;

    if (TkIsDebug() != 0) {
        TOSetAlbhedFlg(-1);
        for (i = 0; i < ITEM_PRIMER_COUNT; i++) {
            TkMsImportantClear(i + ITEM_PRIMER_FIRST);
        }
    }
    return 0;
}

int Native_c028_ImportantSetAll(void) {
    int i;

    if (TkIsDebug() != 0) {
        for (i = 0; i < ITEM_PRIMER_COUNT; i++) {
            TkMsImportantSet(i + ITEM_PRIMER_FIRST);
        }
    }
    return 1;
}

/* The wrapped angle is discarded. The script supplies the turn kind. */
int Native_c029_TurnSelectAngle(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *position = AtelGetPosWorkAdrs(a);
    ActorRotation *turn = &a->rotations[a->slotIdx];
    int halfAngle = AtelPopStackInteger(a, ctx);
    int quarterAngle = AtelPopStackInteger(a, ctx);
    int kind = AtelPopStackInteger(a, ctx);

    Math_WrapAngle(turn->target.yaw - position->pose.rotation.yaw);
    if (kind & ATEL_TURN_HALF) {
        return halfAngle;
    }
    return quarterAngle;
}

int Native_c02a_OutputEncountStart(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int enable = AtelPopStackInteger(a, ctx);

    if (TkIsDebug() != 0) {
        TkSetOutputEncount(enable);
        if (TkIsDebug() != 0 && enable != 0) {
            func_2059B48();
        }
    }
    return enable;
}

/* These two commands only access the dummy encounter setting in September. */
int Native_c02b_NoOp(void) {
#ifdef FFX_TARGET_SEP28
    return AtelGetBattleStatusDummyEnc();
#else
    return 0;
#endif
}

int Native_c02c_Echo(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int dummyEncounter = AtelPopStackInteger(a, ctx);
#ifdef FFX_TARGET_SEP28
    AtelSetBattleStatusDummyEnc(dummyEncounter);
#endif
    return dummyEncounter;
}

int Native_c02f_SetCameraWaterLevel(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    EvGameState *g = AtelGetCurCtrlWork();
    float waterLevel = AtelPopStackFloat(a, ctx);
    int on = AtelPopStackInteger(a, ctx) != 0;

    g->cameraWaterLevel = waterLevel;
    g->flags.init.cameraWater = on;
    return on;
}

int Native_c030_GetActiveFramesDebug(void) {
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

/* Consume the switch argument even though the debug path always enables it. */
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
    int macroId = AtelPopStackInteger(a, ctx);
    u16 *offsets = TOGetChangeMacroTablePtr();
    int index = macroId * 2;

    if (AtelGetSaveConfigHiragana() != 0) {
        index++;
    }
    /* Each macro has two byte offsets, with hiragana second. */
    return (sptr)offsets + offsets[index];
}

int Native_c038_CdCallPair(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    /* Reuse the ID's register for its address. Separate locals or
     * AtelVarRef put the buffer in s1 and swap the file and ID registers. */
    sptr buffer = AtelPopStackInteger(a, ctx);
    int file = AtelPopStackInteger(a, ctx);
    int module = AtelPopStackInteger(a, ctx);
    SysVt *cd;

    buffer = (sptr)AtelGetRealVarAdrs(a, buffer);
    cd = GetCD();
    cd->selectGroup(module);
    cd->readFile(file, (void *)buffer, 0, 0);
    return 1;
}

int Native_c039_CdCall8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    SysVt *cd = GetCD();
    int syncMode = AtelPopStackInteger(a, ctx);
    return cd->sync(syncMode);
}

int Native_c03a_ShoutStreamStart(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int volume = AtelPopStackInteger(a, ctx);
    int pan = AtelPopStackInteger(a, ctx);
    int streamId = AtelPopStackInteger(a, ctx);

    /* SqsShoutStreamingStart supplies fixed pan and volume to the IOP. */
    SndStartShoutStream(streamId, pan, volume);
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
    int enable = AtelPopStackInteger(a, ctx);
    int effect = AtelPopStackInteger(a, ctx);

    if (enable != 0) {
        AtelSetEffectFlag(effect);
    } else {
        AtelClearEffectFlag(effect);
    }
    return enable;
}

int Native_c03e_SepIsPlaying(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int sepId = AtelPopStackInteger(a, ctx);
    return SndIsSepPlay(sepId);
}

int Native_c03f_SetSoundMode(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int mode = AtelPopStackInteger(a, ctx);

    SndSetSoundMode(mode);
    return mode;
}

int Native_c040_GetSoundMode(void) {
    return SndGetSoundMode();
}

int Native_c041_SetSoundType(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int type = AtelPopStackInteger(a, ctx);

    SndSetSoundType(type);
    return type;
}
