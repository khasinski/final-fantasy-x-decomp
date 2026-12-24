/* tu_230 0x208448-0x209460: low; ~TOInitWindowCallBack (config/tu_map.tsv) */
/* Open, idle, close and draw callbacks of the message window frames. The window style picks one row of the callback
 * table: grow to the right, appear at once, slide in from one of the four screen edges, or the fixed strip with the
 * help plate. The callbacks move the current rectangle of the window and clip the text to it; TOSetWindowKind in
 * to_209460.c installs them. An unrelated helper converts message text to Shift-JIS for the save title. */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_track.h"
#include "ffx/menu_layout.h"

void *TOGetChangeMacroTablePtr(void)
{
    return g_TOChangeMacroTablePtr;
}

void TOMesToSjis(u8 *src, u8 *dst)
{
    int index;
    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
        while (*src != 0) {
            if (*src >= 0x30) {
                index = (*src - 0x30) * 2;
            } else {
                index = (*src - 0x2B) * 0x1A0 + (src[1] - 0x30) * 2;
            }
            *dst++ = g_TOSjisConvTable[index];
            *dst++ = g_TOSjisConvTable[index + 1];
            src = TOSkipCode(src);
        }
    } else {
        while (*src != 0) {
            index = (*src - 0x30) * 2;
            *dst++ = g_TOSjisConvTable[index];
            *dst++ = g_TOSjisConvTable[index + 1];
            src = TOSkipCode(src);
        }
    }
    *dst = 0;
}


void TOInitWindowCallBack(MenuSlot *window)
{
    window->init = g_TOWindowCallbacks[window->style].init;
    window->opening = g_TOWindowCallbacks[window->style].opening;
    window->onOpen = g_TOWindowCallbacks[window->style].onOpen;
    window->closing = g_TOWindowCallbacks[window->style].closing;
    window->onClose = g_TOWindowCallbacks[window->style].onClose;
    window->draw = g_TOWindowCallbacks[window->style].draw;
}

int TOWinNoUpdate(MenuSlot *window)
{
    return 0;
}

int TOWinGrowRightInit(MenuSlot *window)
{
    window->progress = 0;
    window->cur[0] = window->target[0];
    window->cur[1] = window->target[1];
    window->cur[2] = window->target[0];
    window->cur[3] = window->target[3];
    return 0;
}

int TOWinGrowRightOpen(MenuSlot *window)
{
    window->progress += 0x2AA;
    if (window->progress >= 0x1000) {
        window->progress = 0x1000;
    }
    window->cur[2] = window->target[0] + window->progress * window->width / 4096;
    if (window->cur[2] >= window->target[2]) {
        window->state = 2;
        window->update = TOWinGrowRightIdle;
        return 1;
    }
    return 0;
}

int TOWinGrowRightIdle(MenuSlot *window)
{
    return 0;
}

int TOWinGrowRightClose(MenuSlot *window)
{
    window->progress -= 0x2AA;
    if (window->progress <= 0) {
        window->progress = 0;
    }
    window->cur[2] = window->target[0] + window->progress * window->width / 4096;
    if (window->cur[2] <= window->target[0]) {
        window->state = 4;
        window->update = TOWinGrowRightEnd;
        return 1;
    }
    return 0;
}

s32 TOWinGrowRightEnd(MenuSlot *window)
{
    window->active = 0;
    window->state = 0;
    window->update = TOWinNoUpdate;
    return 1;
}

int TOWinGrowRightDraw(MenuSlot *window)
{
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMkpWindowPlain(window->cur[0], window->cur[1], window->cur[2] - window->cur[0], window->cur[3] - window->cur[1]);
    TODrawScissorXY2(window->cur[0] + 12, window->cur[1] + 4, window->cur[2] - 12, window->cur[3] - 4);
    return 0;
}

int TOWinInstantInit(MenuSlot *window)
{
    window->cur[0] = window->target[0];
    window->cur[1] = window->target[1];
    window->cur[2] = window->target[2];
    window->cur[3] = window->target[3];
    window->timer = 0;
    window->duration = 0;
    return 0;
}

int TOWinInstantOpen(MenuSlot *window)
{
    window->state = 2;
    window->update = window->onOpen;
    return 1;
}

int TOWinInstantIdle(MenuSlot *window)
{
    return 0;
}

int TOWinInstantClose(MenuSlot *window)
{
    if (--window->timer <= 0) {
        window->state = 4;
        window->update = window->onClose;
        return 1;
    }
    return 0;
}

s32 TOWinInstantEnd(MenuSlot *window)
{
    window->active = 0;
    window->update = TOWinNoUpdate;
    return 1;
}

int TOWinInstantDraw(MenuSlot *window)
{
    TextItem frame;


    frame.box.x0 = window->cur[0];
    frame.box.y0 = window->cur[1];
    frame.box.x1 = window->cur[2];
    frame.box.y1 = window->cur[3];
    TOMakePktScissor(frame.box.x0, frame.box.y0, frame.box.x1, frame.box.y1);
    return 0;
}

int TOWinSlideFromTopInit(MenuSlot *window)
{
    window->target[3] += window->target[1];
    window->start[3] = 0;
    window->start[1] = 0;
    window->start[0] = window->target[0];
    window->start[2] = window->target[2];
    window->cur[0] = window->target[0];
    window->cur[1] = 0;
    window->cur[2] = window->target[2];
    window->cur[3] = 0;
    window->duration = window->timer = 6;
    window->stepY = (window->target[3] - window->target[1]) / window->duration;
    return 0;
}

int TOWinSlideFromTopFullInit(MenuSlot *window)
{
    window->target[1] = 0;
    window->target[3] = 0x19F;
    window->start[3] = 0;
    window->start[1] = 0;
    window->start[0] = window->target[0];
    window->start[2] = window->target[2];
    window->cur[0] = window->target[0];
    window->cur[1] = 0;
    window->cur[2] = window->target[2];
    window->cur[3] = 0;
    window->duration = window->timer = 6;
    window->stepY = (window->target[3] - window->target[1]) / window->duration;
    return 0;
}

int TOWinSlideFromTopOpen(MenuSlot *window)
{
    window->cur[3] += window->stepY;
    if (--window->timer <= 0) {
        window->timer = window->duration;
        window->state = 2;
        window->update = window->onOpen;
        return 1;
    }
    return 0;
}

int TOWinSlideFromTopIdle(MenuSlot *window)
{
    return 0;
}

int TOWinSlideFromTopClose(MenuSlot *window)
{
    window->cur[3] -= window->stepY;
    if (--window->timer <= 0) {
        window->state = 4;
        window->update = window->onClose;
        return 1;
    }
    return 0;
}

s32 TOWinSlideFromTopEnd(MenuSlot *window)
{
    window->active = 0;
    window->update = TOWinNoUpdate;
    return 1;
}

int TOWinSlideFromTopDraw(MenuSlot *window)
{
    TextItem frame;

    frame.box.x0 = window->cur[0];
    frame.box.y0 = window->cur[1];
    frame.box.x1 = window->cur[2];
    frame.box.y1 = window->cur[3];
    frame.col = window->color;
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMkpWindowPlain(frame.box.x0, frame.box.y0, frame.box.x1 - frame.box.x0, frame.box.y1 - frame.box.y0);
    TODrawScissorXY2(frame.box.x0 + 12, frame.box.y0 + 4, frame.box.x1 - 12, frame.box.y1 - 4);
    return 0;
}

int TOWinSlideFromBottomInit(MenuSlot *window)
{
    window->target[1] += window->target[3] - 0x19F;
    window->start[3] = 0x19F;
    window->start[1] = 0x19F;
    window->start[0] = window->target[0];
    window->start[2] = window->target[2];
    window->cur[0] = window->target[0];
    window->cur[1] = 0x19F;
    window->cur[2] = window->target[2];
    window->cur[3] = 0x19F;
    window->duration = window->timer = 6;
    window->stepY = (window->target[3] - window->target[1]) / window->duration;
    return 0;
}

int TOWinSlideFromBottomFullInit(MenuSlot *window)
{
    window->target[3] = 0x19F;
    window->target[1] = 0;
    window->start[3] = 0x19F;
    window->start[1] = 0x19F;
    window->start[0] = window->target[0];
    window->start[2] = window->target[2];
    window->cur[0] = window->target[0];
    window->cur[1] = 0x19F;
    window->cur[2] = window->target[2];
    window->cur[3] = 0x19F;
    window->duration = window->timer = 6;
    window->stepY = (window->target[3] - window->target[1]) / window->duration;
    return 0;
}

int TOWinSlideFromBottomOpen(MenuSlot *window)
{
    window->cur[1] -= window->stepY;
    if (--window->timer <= 0) {
        window->timer = window->duration;
        window->state = 2;
        window->update = window->onOpen;
        return 1;
    }
    return 0;
}

int TOWinSlideFromBottomIdle(MenuSlot *window)
{
    return 0;
}

int TOWinSlideFromBottomClose(MenuSlot *window)
{
    window->cur[1] += window->stepY;
    if (--window->timer <= 0) {
        window->state = 4;
        window->update = window->onClose;
        return 1;
    }
    return 0;
}

s32 TOWinSlideFromBottomEnd(MenuSlot *window)
{
    window->active = 0;
    window->update = TOWinNoUpdate;
    return 1;
}

int TOWinSlideFromBottomDraw(MenuSlot *window)
{
    TextItem frame;

    frame.box.x0 = window->cur[0];
    frame.box.y0 = window->cur[1];
    frame.box.x1 = window->cur[2];
    frame.box.y1 = window->cur[3];
    frame.col = window->color;
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMkpWindowPlain(frame.box.x0, frame.box.y0, frame.box.x1 - frame.box.x0, frame.box.y1 - frame.box.y0);
    TODrawScissorXY2(frame.box.x0 + 12, frame.box.y0 + 4, frame.box.x1 - 12, frame.box.y1 - 4);
    return 0;
}

int TOWinSlideFromLeftInit(MenuSlot *window)
{
    window->target[2] += window->target[0];
    window->start[2] = 0;
    window->start[0] = 0;
    window->start[1] = window->target[1];
    window->start[3] = window->target[3];
    window->cur[0] = 0;
    window->cur[1] = window->target[1];
    window->cur[2] = 0;
    window->cur[3] = window->target[3];
    window->duration = window->timer = 6;
    window->stepX = (window->target[2] - window->target[0]) / window->duration;
    return 0;
}

int TOWinSlideFromLeftFullInit(MenuSlot *window)
{
    window->target[0] = 0;
    window->target[2] = 0x1FF;
    window->start[2] = 0;
    window->start[0] = 0;
    window->start[1] = window->target[1];
    window->start[3] = window->target[3];
    window->cur[0] = 0;
    window->cur[1] = window->target[1];
    window->cur[2] = 0;
    window->cur[3] = window->target[3];
    window->duration = window->timer = 6;
    window->stepX = (window->target[2] - window->target[0]) / window->duration;
    return 0;
}

int TOWinSlideFromLeftOpen(MenuSlot *window)
{
    window->cur[2] += window->stepX;
    if (--window->timer <= 0) {
        window->timer = window->duration;
        window->state = 2;
        window->update = window->onOpen;
        return 1;
    }
    return 0;
}

int TOWinSlideFromLeftIdle(MenuSlot *window)
{
    return 0;
}

int TOWinSlideFromLeftClose(MenuSlot *window)
{
    window->cur[2] -= window->stepX;
    if (--window->timer <= 0) {
        window->state = 4;
        window->update = window->onClose;
        return 1;
    }
    return 0;
}

s32 TOWinSlideFromLeftEnd(MenuSlot *window)
{
    window->active = 0;
    window->update = TOWinNoUpdate;
    return 1;
}

int TOWinSlideFromLeftDraw(MenuSlot *window)
{
    TextItem frame;

    frame.box.x0 = window->cur[0];
    frame.box.y0 = window->cur[1];
    frame.box.x1 = window->cur[2];
    frame.box.y1 = window->cur[3];
    frame.col = window->color;
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMkpWindowPlain(frame.box.x0, frame.box.y0, frame.box.x1 - frame.box.x0, frame.box.y1 - frame.box.y0);
    TODrawScissorXY2(frame.box.x0 + 12, frame.box.y0 + 4, frame.box.x1 - 12, frame.box.y1 - 4);
    return 0;
}

int TOWinSlideFromRightInit(MenuSlot *window)
{
    window->target[0] += window->target[2] - 0x1FF;
    window->start[2] = 0x1FF;
    window->start[0] = 0x1FF;
    window->start[1] = window->target[1];
    window->start[3] = window->target[3];
    window->cur[0] = 0x1FF;
    window->cur[1] = window->target[1];
    window->cur[2] = 0x1FF;
    window->cur[3] = window->target[3];
    window->duration = window->timer = 6;
    window->stepX = (window->target[2] - window->target[0]) / window->duration;
    return 0;
}

int TOWinSlideFromRightFullInit(MenuSlot *window)
{
    window->target[2] = 0x1FF;
    window->target[0] = 0;
    window->start[2] = 0x1FF;
    window->start[0] = 0x1FF;
    window->start[1] = window->target[1];
    window->start[3] = window->target[3];
    window->cur[0] = 0x1FF;
    window->cur[1] = window->target[1];
    window->cur[2] = 0x1FF;
    window->cur[3] = window->target[3];
    window->duration = window->timer = 6;
    window->stepX = (window->target[2] - window->target[0]) / window->duration;
    return 0;
}

int TOWinSlideFromRightOpen(MenuSlot *window)
{
    window->cur[0] -= window->stepX;
    if (--window->timer <= 0) {
        window->timer = window->duration;
        window->state = 2;
        window->update = window->onOpen;
        return 1;
    }
    return 0;
}

int TOWinSlideFromRightIdle(MenuSlot *window)
{
    return 0;
}

int TOWinSlideFromRightClose(MenuSlot *window)
{
    window->cur[0] += window->stepX;
    if (--window->timer <= 0) {
        window->state = 4;
        window->update = window->onClose;
        return 1;
    }
    return 0;
}

s32 TOWinSlideFromRightEnd(MenuSlot *window)
{
    window->active = 0;
    window->update = TOWinNoUpdate;
    return 1;
}

int TOWinSlideFromRightDraw(MenuSlot *window)
{
    TextItem frame;

    frame.box.x0 = window->cur[0];
    frame.box.y0 = window->cur[1];
    frame.box.x1 = window->cur[2];
    frame.box.y1 = window->cur[3];
    frame.col = window->color;
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMkpWindowPlain(frame.box.x0, frame.box.y0, frame.box.x1 - frame.box.x0, frame.box.y1 - frame.box.y0);
    TODrawScissorXY2(frame.box.x0 + 12, frame.box.y0 + 4, frame.box.x1 - 12, frame.box.y1 - 4);
    return 0;
}

int TOWinStripInit(MenuSlot *window)
{
    window->cur[1] = 8;
    window->cur[2] = 0x1FF;
    window->cur[3] = 0x1C;
    window->cur[0] = 0;
    window->color.c[0] = 0x80;
    window->color.c[1] = 0x80;
    window->color.c[2] = 0x80;
    window->color.c[3] = 0x80;
    return 0;
}

s32 TOWinStripOpen(MenuSlot *window)
{
    window->state = 2;
    window->update = TOWinGrowRightIdle;
    return 1;
}

int TOWinStripIdle(MenuSlot *window)
{
    return 0;
}

s32 TOWinStripClose(MenuSlot *window)
{
    window->state = 4;
    window->update = TOWinGrowRightEnd;
    return 1;
}

s32 TOWinStripEnd(MenuSlot *window)
{
    window->active = 0;
    window->state = 0;
    window->update = TOWinNoUpdate;
    return 1;
}

int _TODrawWindowHelp(MenuSlot *window)
{
    TextItem frame;

    frame.box.x0 = window->cur[0];
    frame.box.y0 = window->cur[1];
    frame.box.x1 = window->cur[2];
    frame.box.y1 = window->cur[3];
    frame.col = window->color;
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TODrawMenuPlateXYWC2_Rfix(0x10D, 0x10E, g_TOHelpWinX, g_TOHelpWinY, g_TOHelpWinW, g_TOHelpWinColor0, g_TOHelpWinColor1);
    TODrawMenuPlateXYWC2_Rfix(0xCE, 0xCF, g_TOHelpPlateX, g_TOHelpPlateY, g_TOHelpPlateW, 0x40000000, 0x40000000);
    TOMkpShapeXY(0x106, g_TOHelpWinX + 0x50, g_TOHelpWinY);
    TOMakePktScissor(0, 8, 0x1FF, 0x1C);
    return 0;
}

void *TOWinGetBuildDateString(void)
{
    return &g_TOWinBuildDateString;
}
