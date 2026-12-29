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
#include "ffx/menu_queue.h"

u8 *TOGetTableKind2Data(int i);

int Native_0068_MsgSetSize(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int height = AtelPopStackInteger(a, ctx);
    int width = AtelPopStackInteger(a, ctx);
    int windowId = AtelPopStackInteger(a, ctx);
    AtelMessageWindow *window = AtelGetMesWinWork(windowId);

    window->width = width;
    window->height = height;
    return 0;
}

int Native_0067_MsgSetSizePacked(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int packedSize = AtelPopStackInteger(a, ctx);

    AtelPushStackInteger(a, ctx, packedSize & 0xFFFF);
    AtelPushStackInteger(a, ctx, (u32)packedSize >> 16);
    return Native_0068_MsgSetSize(a, op, ctx);
}

int Native_0069_MsgSetInitialCancelChoice(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int cancelChoice = AtelPopStackInteger(a, ctx);
    int initialChoice = AtelPopStackInteger(a, ctx);
    int id = AtelPopStackInteger(a, ctx);
    AtelMessageWindow *window = AtelGetMesWinWork(id);

    window->initialChoice = initialChoice;
    window->cancelChoice = cancelChoice;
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
    AtelMessageWindow *window = AtelGetMesWinWork(id);
    int hasInput;
    u32 color;
    int alpha, red, blue, green;

    window->status = TO_MSG_OPENING;
    flags = AtelSetUpMesWin(window, flags);
    color = window->col.w;
    window->requiredChoices = 1;
    window->flags = flags;
    /* ATEL keeps blue in the low byte. TO takes red first. */
    red = window->col.c[2];
    green = window->col.c[1];
    blue = color & 0xFF;
    alpha = color >> 24;
    TOInitMessageWindow(id);
    TOSetWindowRGBA(id, red, green, blue, alpha);
#ifdef FFX_ATEL_SHORT_WINDOW
    TOSetMessageWindowType(id, window->mode, window->messageType);
#else
    TOSetMessageWindowType(id, window->mode, window->messageType | window->extraTypeFlags);
#endif
    hasInput = flags & ATEL_MSG_INPUT;
    if (hasInput) {
        TOSetInputValueMessageWindow(id, window->initialDigit, window->cancelDigit, window->initialValue);
    }
    /* A visible return value moves the rectangle test from v0 to v1 on EE. */
    EE_PROTO(void (*)(int, u8 *, u8 *), TOSetMessageAuto)(id, window->message, window->alternateMessage);
    if (flags & ATEL_MSG_RECT) {
        TOSetMessageWindowPositionRect(id, window->alignment, window->x, window->y, window->width, window->height);
    } else {
        TOSetMessageWindowPosition(id, window->alignment, window->x, window->y);
    }
    TOSetMessageWindowPriority(id, id);
    TOSetMessageWindowFocus(id);
    if (!hasInput && (flags & ATEL_MSG_CHOICE)) {
        TOSetSelectMessageWindow(id, window->initialChoice, window->cancelChoice, window->requiredChoices);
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
    int waitForClose = AtelPopStackInteger(a, ctx);

    op->close.window = AtelPopStackInteger(a, ctx);
    op->close.waitForClose = waitForClose;
    AtelCloseMesWinWork(op->close.window);
}

int Native_01e9_MsgCloseWait_Poll(Actor *a, AtelOpState *op) {
    int status = AtelGetMesWinWork(op->close.window)->status;
    int poll = 0;

    if (op->close.waitForClose == 0) {
        poll = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
    } else {
        switch (status) {
        case TO_MSG_IDLE:
        case TO_MSG_CLEAR:
            poll = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
            break;
        case TO_MSG_CLOSING:
            poll = 0;
            break;
        }
    }
    return poll;
}

int Native_01e9_MsgCloseWait_Result(Actor *a, AtelOpState *op) {
    return op->close.window;
}

/* Save up to two pending stack values and restore their order after the choice. */
void Native_007d_MsgSelect(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelMessageState *message = &op->message;
    int window = AtelPopStackInteger(a, ctx);
    int pending;
    int i;

    window = (window < 0) ? 0 : (window >= TO_MESSAGE_SLOTS) ? TO_MESSAGE_SLOTS - 1 : window;
    message->window = window;
    message->count = 0;
    pending = ctx->argc;
    if (pending != 0) {
        if (pending > 2) {
            pending = 2;
        }
        for (i = 0; i < pending; i++) {
            message->saved[i] = AtelPopStackInteger(a, ctx);
            message->count++;
        }
    }
    AtelGetMesWinWork(window)->flags |= ATEL_MSG_WAIT_CHOICE;
}

int Native_007d_MsgSelect_Poll(Actor *a, AtelOpState *op)
{
    int selection = -1;
    int poll = 0;
    int id = op->message.window;
    int status = AtelGetMesWinWork(id)->status;

    switch (status) {
    case TO_MSG_OPEN:
        if (TOGetMessageStatus(id) == TO_MSG_DONE && TOGetTableKind(id) == TO_INPUT_DONE) {
            u8 *choices = TOGetTableKind2Data(id);

            if (TOGetTableKind2Byte7(id) > 0) {
                selection = choices[0];
            }
            op->message.selection = selection;
            poll = ATEL_POLL_DONE;
        }
        break;
    case TO_MSG_IDLE:
    case TO_MSG_CLOSING:
    case TO_MSG_CLEAR:
        op->message.selection = selection;
        poll = ATEL_POLL_DONE;
        break;
    }
    return poll;
}

s32 Native_007d_MsgSelect_Result(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int pending;
    int selection;

    AtelPushStackInteger(a, ctx, op->message.window);
    Native_006b_MsgClose(a, op, ctx);
    pending = op->message.count;
    selection = op->message.selection;
    while (pending > 0) {
        pending--;
        AtelPushStackInteger(a, ctx, op->message.saved[pending]);
    }
    return selection;
}

void Native_0084_MsgWaitEx(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int waitForClose = AtelPopStackInteger(a, ctx);
    int window = AtelPopStackInteger(a, ctx);

    window = (window < 0) ? 0 : (window < TO_MESSAGE_SLOTS) ? window : TO_MESSAGE_SLOTS - 1;
    op->close.window = window;
    op->close.waitForClose = waitForClose;
    AtelGetMesWinWork(window)->flags |= ATEL_MSG_WAIT;
}

int Native_0084_MsgWaitEx_Poll(Actor *a, AtelOpState *op)
{
    int poll = 0;
    int id = op->close.window;

    switch (AtelGetMesWinWork(id)->status) {
    case TO_MSG_OPEN:
        if (TOGetMessageStatus(id) == TO_MSG_DONE) {
            EvGameState *game = AtelGetCurCtrlWork();

            if (game->flags.w & ATEL_CTRL_CLOSE_MESSAGE) {
                AtelCloseMesWinWork(id);
                game->flags.w &= ~ATEL_CTRL_CLOSE_MESSAGE;
            }
        }
        break;
    case TO_MSG_CLOSING:
        poll = op->close.waitForClose == 0;
        break;
    case TO_MSG_IDLE:
    case TO_MSG_CLEAR:
        poll = ATEL_POLL_DONE;
        break;
    }
    return poll;
}

int Native_0084_MsgWaitEx_Result(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    AtelPushStackInteger(a, ctx, op->close.window);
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
    int frames = AtelPopStackInteger(a, ctx);

    AtelSetMoveFrameLimit(a, a->slotIdx, frames);
    return frames;
}

int Native_0073_TurnSetFrameLimit(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int frames = AtelPopStackInteger(a, ctx);

    AtelSetTurnFrameLimit(a, a->slotIdx, frames);
    return frames;
}

int Native_0074_MoveSetFrameLimitAll(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int frames = AtelPopStackInteger(a, ctx);

    AtelSetMoveFrameLimitAll(a, frames);
    return frames;
}

int Native_0075_TurnSetFrameLimitAll(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int frames = AtelPopStackInteger(a, ctx);

    AtelSetTurnFrameLimitAll(a, frames);
    return frames;
}

int Native_0079_Echo(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelPopStackInteger(a, ctx);
}

int Native_007a_LineExtend(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *pos = AtelGetPosWorkAdrs(a);
    float extendEnd = AtelPopStackFloat(a, ctx);
    float extendStart = AtelPopStackFloat(a, ctx);
    int type = a->hdr->type;

    if (type == ATEL_ACTOR_LINE || type == ATEL_ACTOR_COMPACT_LINE) {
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
            float startScale = extendStart / len;
            float endScale = extendEnd / len;
            x0 -= startScale * dx;
            y0 -= startScale * dy;
            z0 -= startScale * dz;
            x1 += endScale * dx;
            y1 += endScale * dy;
            z1 += endScale * dz;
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
    int mode = AtelPopStackInteger(a, ctx);
    int type = a->hdr->type;

    if (type == ATEL_ACTOR_LINE || type == ATEL_ACTOR_BOX ||
        type == ATEL_ACTOR_COMPACT_LINE || type == ATEL_ACTOR_COMPACT_BOX) {
        a->flags34.b.triggerMode = mode;
        return 1;
    }
    return 0;
}

float Native_0080_GetEntranceX(Actor *a) {
    return AtelGetActorCamInfo(a)->x;
}

float Native_0081_GetEntranceY(Actor *a) {
    return AtelGetActorCamInfo(a)->y;
}

float Native_0082_GetEntranceZ(Actor *a) {
    return AtelGetActorCamInfo(a)->z;
}

float Native_0083_GetEntranceYaw(Actor *a) {
    return AtelGetActorCamInfo(a)->yaw;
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
    int side = Script_LineActorSide(a, -1);
    int crossingSide;

    if (side >= 0) {
        return side;
    }
    crossingSide = a->flags34.b.crossingSide;
    return crossingSide != ATEL_CROSSING_UNSET ? crossingSide : -1;
}

int Native_00f1_LineGetActorSide(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int actorId = AtelPopStackInteger(a, ctx);
    int side = Script_LineActorSide(a, actorId);

    if (side < 0) {
        ActorState *position = AtelGetPosWorkAdrs(a);

        if (actorId == position->targetActor || position->targetActor == ATEL_NO_ACTOR) {
            int crossingSide = a->flags34.b.crossingSide;

            side = crossingSide;
            if (crossingSide == ATEL_CROSSING_UNSET) {
                side = -1;
            }
        }
    }
    return side;
}

int Native_008c_CtrlGetRemoveClears(void) {
    return AtelGetCurCtrlWork()->activeFrames;
}

float Native_008e_SetHalfHeight(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);

    return st->halfHeight = AtelPopStackFloat(a, ctx);
}
