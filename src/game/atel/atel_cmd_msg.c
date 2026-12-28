/* tu_049 0x12a0b8-0x12af80: low; unk_12A0B8 (config/tu_map.tsv) */
/* Atel script functions of table 0, which the script interpreter calls by opcode. The first half sets the size of a
 * message window, opens and closes it, and waits for the text or for the choice of the player; the text itself is
 * drawn by the TO message windows. The rest sets frame limits for moves and turns, lengthens line triggers, tells on
 * which side of a line an actor is, and returns the map entrance and the last map jumps. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_misc_ext.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

u8 *TOGetTableKind2Data(int i);

int Native_0068_MsgSetSize(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int p = AtelPopStackInteger(a, ctx);
    int q = AtelPopStackInteger(a, ctx);
    AtelMessageWindow *e = AtelGetMesWinWork(AtelPopStackInteger(a, ctx));

    e->width = q;
    e->height = p;
    return 0;
}

int Native_0067_MsgSetSizePacked(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelPushStackInteger(a, ctx, v & 0xFFFF);
    AtelPushStackInteger(a, ctx, (u32)v >> 16);
    return Native_0068_MsgSetSize(a, op, ctx);
}

int Native_0069_MsgSetInitialCancelChoice(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int p = AtelPopStackInteger(a, ctx);
    int q = AtelPopStackInteger(a, ctx);
    int id = AtelPopStackInteger(a, ctx);
    AtelMessageWindow *e = AtelGetMesWinWork(id);

    e->initialChoice = q;
    e->cancelChoice = p;
    return id;
}

extern int AtelSetUpMesWin(AtelMessageWindow *, int);
extern void TOSetWindowRGBA(int, u8, u8, u8, u8);
extern void TOSetInputValueMessageWindow(int, int, int, int);
extern void TOSetMessageWindowPositionRect(int, int, int, int, int, int);
extern void TOSetSelectMessageWindow(int, int, int, int);

int Native_006a_MsgOpen(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int flags = AtelPopStackInteger(a, ctx);
    int id = AtelPopStackInteger(a, ctx);
    AtelMessageWindow *e = AtelGetMesWinWork(id);
    int hasInput;
    u32 w;
    int al, b, r, g;

    e->status = 1;
    flags = AtelSetUpMesWin(e, flags);
    w = e->col.w;
    e->requiredChoices = 1;
    e->flags = flags;
    b = e->col.c[2];
    g = e->col.c[1];
    r = w & 0xFF;
    al = w >> 24;
    TOInitMessageWindow(id);
    TOSetWindowRGBA(id, b, g, r, al);
#ifdef FFX_ATEL_SHORT_WINDOW
    TOSetMessageWindowType(id, e->mode, e->messageType);
#else
    TOSetMessageWindowType(id, e->mode, e->messageType | e->extraTypeFlags);
#endif
    hasInput = flags & 0x40;
    if (hasInput) {
        TOSetInputValueMessageWindow(id, e->initialDigit, e->cancelDigit, e->initialValue);
    }
    EE_PROTO(void (*)(int, u8 *, u8 *), TOSetMessageAuto)(id, e->message, e->alternateMessage);
    if (flags & 8) {
        TOSetMessageWindowPositionRect(id, e->alignment, e->x, e->y, e->width, e->height);
    } else {
        TOSetMessageWindowPosition(id, e->alignment, e->x, e->y);
    }
    TOSetMessageWindowPriority(id, id);
    TOSetMessageWindowFocus(id);
    if (!hasInput && (flags & 2)) {
        TOSetSelectMessageWindow(id, e->initialChoice, e->cancelChoice, e->requiredChoices);
    }
    TOOpenMessageWindow(id);
    return id;
}

int Native_006b_MsgClose(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int id = AtelPopStackInteger(a, ctx);

    AtelCloseMesWinWork(id);
    return id;
}

void Native_01e9_MsgCloseWait(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1 = AtelPopStackInteger(a, ctx);

    op->args.v0 = AtelPopStackInteger(a, ctx);
    op->args.v1 = v1;
    AtelCloseMesWinWork(op->args.v0);
}

int Native_01e9_MsgCloseWait_Poll(Actor *a, AtelOpState *op) {
    int kind = AtelGetMesWinWork(op->args.v0)->status;
    int ret = 0;

    if (op->args.v1 == 0) {
        ret = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
    } else {
        switch (kind) {
        case 0:
        case 4:
            ret = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
            break;
        case 3:
            ret = 0;
            break;
        }
    }
    return ret;
}

int Native_01e9_MsgCloseWait_Result(Actor *a, AtelOpState *op) {
    return op->args.v0;
}

void Native_007d_MsgSelect(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelMessageState *message = &op->message;
    int n = AtelPopStackInteger(a, ctx);
    int cnt;
    int i;

    n = (n < 0) ? 0 : (n >= 8) ? 7 : n;
    message->window = n;
    message->count = 0;
    cnt = ctx->argc;
    if (cnt != 0) {
        if (cnt >= 3) {
            cnt = 2;
        }
        for (i = 0; i < cnt; i++) {
            message->saved[i] = AtelPopStackInteger(a, ctx);
            message->count++;
        }
    }
    AtelGetMesWinWork(n)->flags |= 0x20;
}

int Native_007d_MsgSelect_Poll(Actor *a, AtelOpState *op)
{
    int h = -1;
    int r = 0;
    int id = op->message.window;
    int kind = AtelGetMesWinWork(id)->status;

    switch (kind) {
    case 2:
        if (TOGetMessageStatus(id) == 3 && TOGetTableKind(id) == kind) {
            u8 *p = TOGetTableKind2Data(id);

            if (TOGetTableKind2Byte7(id) > 0) {
                h = *p;
            }
            op->message.selection = h;
            r = ATEL_POLL_DONE;
        }
        break;
    case 0:
    case 3:
    case 4:
        op->message.selection = h;
        r = ATEL_POLL_DONE;
        break;
    }
    return r;
}

s32 Native_007d_MsgSelect_Result(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int i;
    int r;

    AtelPushStackInteger(a, ctx, op->message.window);
    Native_006b_MsgClose(a, op, ctx);
    i = op->message.count;
    r = op->message.selection;
    while (i > 0) {
        i--;
        AtelPushStackInteger(a, ctx, op->message.saved[i]);
    }
    return r;
}

void Native_0084_MsgWaitEx(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int n = AtelPopStackInteger(a, ctx);

    n = (n < 0) ? 0 : (n < 8) ? n : 7;
    op->args.v0 = n;
    op->args.v1 = x;
    AtelGetMesWinWork(n)->flags |= 0x10;
}

int Native_0084_MsgWaitEx_Poll(Actor *a, AtelOpState *op)
{
    int r = 0;
    int id = op->args.v0;

    switch (AtelGetMesWinWork(id)->status) {
    case 2:
        if (TOGetMessageStatus(id) == 3) {
            EvGameState *g = AtelGetCurCtrlWork();

            if (g->flags.w & 4) {
                AtelCloseMesWinWork(id);
                g->flags.w &= ~4;
            }
        }
        break;
    case 3:
        r = op->args.v1 == 0;
        break;
    case 0:
    case 4:
        r = ATEL_POLL_DONE;
        break;
    }
    return r;
}

int Native_0084_MsgWaitEx_Result(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    AtelPushStackInteger(a, ctx, op->args.v0); /* op was filled by Native_0084_MsgWaitEx (same opcode record) */
    Native_006b_MsgClose(a, op, ctx);
    return 0;
}

void Native_007c_MsgWait(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, 0);
    Native_0084_MsgWaitEx(a, op, ctx);
}

int Native_007c_MsgWait_Poll(Actor *a, AtelOpState *op) {
    return Native_0084_MsgWaitEx_Poll(a, op);
}

int Native_007c_MsgWait_Result(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Native_0084_MsgWaitEx_Result(a, op, ctx);
}

int Native_0072_MoveSetFrameLimit(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetMoveFrameLimit(a, a->slotIdx, v);
    return v;
}

int Native_0073_TurnSetFrameLimit(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetTurnFrameLimit(a, a->slotIdx, v);
    return v;
}

int Native_0074_MoveSetFrameLimitAll(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetMoveFrameLimitAll(a, v);
    return v;
}

int Native_0075_TurnSetFrameLimitAll(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetTurnFrameLimitAll(a, v);
    return v;
}

int Native_0079_Echo(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelPopStackInteger(a, ctx);
}

int Native_007a_LineExtend(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *pos = AtelGetPosWorkAdrs(a);
    float f30 = AtelPopStackFloat(a, ctx);
    float f29 = AtelPopStackFloat(a, ctx);
    int type = a->hdr->type;

    if (type == 2 || type == 5) {
        float x0 = pos->x;
        float y0 = pos->y;
        float z0 = pos->z;
        float x1 = pos->pose.lineEnd.x;
        float y1 = pos->pose.lineEnd.y;
        float z1 = pos->pose.lineEnd.z;
        float dx = x1 - x0;
        float dy = y1 - y0;
        float dz = z1 - z0;
        float len = TkMtSquareRoot(TkMtSquareAdd(dx, dy, dz));

        if (len > 0.0f) {
            float s1 = f29 / len;
            float s0 = f30 / len;
            x0 -= s1 * dx;
            y0 -= s1 * dy;
            z0 -= s1 * dz;
            x1 += s0 * dx;
            y1 += s0 * dy;
            z1 += s0 * dz;
            pos->x = x0;
            pos->y = y0;
            pos->z = z0;
            pos->pose.lineEnd.x = x1;
            pos->pose.lineEnd.y = y1;
            pos->pose.lineEnd.z = z1;
        }
        a->flags34.w |= ATEL_TRIGGER_DIRTY;
        return 1;
    }
    return 0;
}

int Native_007e_GetCtrlTopId(void) {
    return AtelGetNowCtrlTopId();
}

int Native_007f_SetTriggerMode(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    int type = a->hdr->type;

    if (type == 2 || type == 3 || type == 5 || type == 6) {
        a->flags34.b.triggerMode = v;
        return 1;
    }
    return 0;
}

float Native_0080_GetEntranceX(Actor *a) {
    return AtelGetActorCamInfo(a)->f0C;
}

float Native_0081_GetEntranceY(Actor *a) {
    return AtelGetActorCamInfo(a)->f10;
}

float Native_0082_GetEntranceZ(Actor *a) {
    return AtelGetActorCamInfo(a)->f14;
}

float Native_0083_GetEntranceYaw(Actor *a) {
    return AtelGetActorCamInfo(a)->f08;
}

int Native_0086_GetEventJumpMap(void) {
    return AtelGetNowEventJumpMapNo();
}

int Native_0087_GetNowEventJumpId(void) {
    return AtelGetNowEventJumpId();
}

int Native_0088_GetLastEventJumpMapNo(void) {
    return AtelGetLastEventJumpMapNo();
}

int Native_0089_GetLastEventJumpId(void) {
    return AtelGetLastEventJumpId();
}

int Native_008a_GetMapCameraId(void) {
    return AtelGetEventMapCameraId();
}

int Native_008b_LineGetCrossSide(Actor *a)
{
    int v = Script_LineActorSide(a, -1);
    int r;

    if (v >= 0) {
        return v;
    }
    r = a->flags34.b.crossingSide;
    return r != ATEL_CROSSING_UNSET ? r : -1;
}

int Native_00f1_LineGetActorSide(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int id = AtelPopStackInteger(a, ctx);
    int r = Script_LineActorSide(a, id);

    if (r < 0) {
        ActorState *st = AtelGetPosWorkAdrs(a);

        if (id == st->targetActor || st->targetActor == 0xFFFF) {
            int f = a->flags34.b.crossingSide;

            r = f;
            if (f == ATEL_CROSSING_UNSET) {
                r = -1;
            }
        }
    }
    return r;
}

int Native_008c_CtrlGetRemoveClears(void) {
    return AtelGetCurCtrlWork()->activeFrames;
}

float Native_008e_SetHalfHeight(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);

    return st->halfHeight = AtelPopStackFloat(a, ctx);
}
