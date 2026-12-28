/* tu_061 0x135510-0x135b90: low; unk_135510 (config/tu_map.tsv) */
/* The last Atel script functions of table 0, which the script interpreter calls by opcode; most change settings of
 * the game. They allow or forbid pause and soft reset, read the hard disk state, set the kind of sphere grid in the
 * save options and build the grid new, set the message speed, and switch the texts to English or back. One other
 * resets the save data to the start of a new game and reads the battle data. */
#include "common.h"
#include "ffx/atel_expansion.h"
#include "ffx/atel_chr_cmd.h"

#ifdef FFX_TARGET_SEP28
#define ATEL_TRACE(args...) printf(args)
extern const char g_AtelTraceShapeEnable[];
extern const char g_AtelTraceWeaponInvisible[];
extern const char g_AtelTraceEdgeOn[];
extern const char g_AtelTraceEdgeOff[];
extern const char g_AtelTraceRippleOn[];
extern const char g_AtelTraceRippleOff[];
extern const char g_AtelTraceBubbleOn[];
extern const char g_AtelTraceBubbleOff[];
extern const char g_AtelTraceHddMode[];
extern const char g_AtelTraceHideEvent[];
extern const char g_AtelTraceForceHideOff[];
extern const char g_AtelTraceInitAbilityMap[];
extern const char g_AtelTraceInitAbilityMapDone[];
#else
#define ATEL_TRACE(args...) ((void)0)
#endif

int Native_023a_SetDolby(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelSetDolby(AtelPopStackInteger(a, ctx));
    return 1;
}

int Native_023d_SetStartGame(void) {
    MsSetSaveStartGame();
#ifndef FFX_MSG_EARLY
    MsBattleReadData();
    TkCdReadSync(0);
#endif
    return 1;
}

int Native_023e_SepLock(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    SndSepLock(v);
    return v;
}

int Native_023f_SetShapeEnable(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    ATEL_TRACE(g_AtelTraceShapeEnable, v);
    AtelSetShapeEnable(v);
    return v;
}

int Native_0240_SetWeaponInvisible(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    if (x != 0) {
        x = 1;
    }
    MsChangeWeaponInvisible(y, x);
    ATEL_TRACE(g_AtelTraceWeaponInvisible, y, x);
    return x;
}

int Native_0241_SetPauseEnable(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int on = AtelPopStackInteger(a, ctx) != 0;
    EvGameState *g = AtelGetCurCtrlWork();

    g->f210.w = (g->f210.w & ~8) | (on << 3);
    return on;
}

int Native_024d_SetSoftResetEnable(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int on = AtelPopStackInteger(a, ctx) != 0;
    EvGameState *g = AtelGetCurCtrlWork();

    g->f210.w = (g->f210.w & ~0x40) | (on << 6);
    return on;
}

int Native_0242_GetHddStatus(void) {
    return get_hdd_inst_info();
}

int Native_0243_GetHddInstallError(void) {
    return hdd_install_error_get();
}

int Native_0244_ChrFieldModeUpdate(void) {
    ATEL_TRACE(g_AtelTraceEdgeOn);
    op_et_chr_field_mode_update();
    return 1;
}

int Native_0245_EtBindDefaultSetBit11(void) {
    ATEL_TRACE(g_AtelTraceEdgeOff);
    EtBindDefault_setBit11();
    return 1;
}

int Native_0246_EtBindDefaultClearBit13(void) {
    ATEL_TRACE(g_AtelTraceRippleOn);
    EtBindDefault_clearBit13();
    return 1;
}

int Native_0247_EtBindDefaultSetBit13(void) {
    ATEL_TRACE(g_AtelTraceRippleOff);
    EtBindDefault_setBit13();
    return 1;
}

int Native_0248_EtBindDefaultClearBit12(void) {
    ATEL_TRACE(g_AtelTraceBubbleOn);
    EtBindDefault_clearBit12();
    return 1;
}

int Native_0249_EtBindDefaultSetBit12(void) {
    ATEL_TRACE(g_AtelTraceBubbleOff);
    EtBindDefault_setBit12();
    return 1;
}

int Native_024a_SetHddConfig(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    u32 *flags = &MsGetSaveMenu()->options.mask;
    int on = AtelPopStackInteger(a, ctx) != 0;

    ATEL_TRACE(g_AtelTraceHddMode, on);
    *flags = (*flags & ~0x2000) | (on << 13);
    TkRefreshHDD();
    return on;
}

int Native_024b_ChrSetHideEvent(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int i = AtelPopStackInteger(a, ctx);

    if (x != 0) {
        x = 1;
    }
    if ((a->attachmentMask >> i) & 1) {
        if (a->attachments.modelIds[i] != 0xFF) {
            if (a->attachments.bindings.parts.characters[i] != 0) {
                ATEL_TRACE(g_AtelTraceHideEvent, i, a->id, a->attachments.bindings.parts.characters[i], x);
                Ch_SetHideEvent(a->attachments.bindings.parts.characters[i], x);
            }
        }
    }
    return x;
}

int Native_024c_ForceDisableHide(Actor *a) {
    ATEL_TRACE(g_AtelTraceForceHideOff, a->id);
    a->flags38.raw |= 0x1000;
    return 1;
}

#ifndef FFX_TARGET_JP
int Native_0253_GetLang(void) {
    return FFXGetLang();
}

int Native_0255_SaveMenuGetBits1415(void) {
    SaveMenu *menu = MsGetSaveMenu();

    return (menu->options.flags >> 14) & 3;
}

int Native_0254_SaveMenuSetBits1415(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    u32 *flags = &MsGetSaveMenu()->options.mask;
    int v = AtelPopStackInteger(a, ctx);

    *flags = (*flags & ~0xC000) | ((v & 3) << 14);
    ATEL_TRACE(g_AtelTraceInitAbilityMap, v);
    AbmapBuildInitialSave(g_SaveAbilityMap);
    ATEL_TRACE(g_AtelTraceInitAbilityMapDone);
    return v;
}
#endif

#ifndef FFX_ATEL_SHORT_WINDOW
int Native_0256_MsgWinSetFlag28(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelGetMesWinWork(v)->extraTypeFlags = 0x8000;
    return v;
}

int Native_0257_MsgWinClearField28(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelGetMesWinWork(v)->extraTypeFlags = 0;
    return v;
}
#endif

#ifndef FFX_MSG_EARLY
void Native_0258_SetEnglishMode(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int on = AtelPopStackInteger(a, ctx) != 0;

    if (on != TkGetSaveConfigEnglish()) {
        op->args.v0 = 0;
        MsSetSaveConfigEnglish(on);
        TOSwapInternationalEnvInit(TkGetSaveConfigEnglish());
    } else {
        op->args.v0 = -1;
    }
}

int Native_0258_SetEnglishMode_Poll(Actor *a, AtelOpState *op) {
    int r = 0;

    if (op->args.v0 == 0) {
        if (TOSwapInternationalEnvExec()) {
            r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
            op->args.v0 = -1;
        }
    } else {
        r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
    }
    return r;
}
#endif

#ifndef FFX_MSG_LEGACY
float Native_0259_SetScale(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float f = AtelPopStackFloat(a, ctx);

    TkSetMessageSpeed(AtelPopStackInteger(a, ctx), f);
    return f;
}

int Native_025a_GetAsiaMode(void) {
    return TkGetAsiaMode();
}
#endif
