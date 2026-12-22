/* tu_230 0x208448-0x209460: low; ~TOInitWindowCallBack (config/tu_map.tsv) */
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

/* Menu/window slide animation callbacks (MenuSlot). Module guess: meswin.c-like (string "meswin.c" exists in the ELF). */

void TOInitWindowCallBack(MenuSlot *s)
{
    s->init = g_TOWindowCallbacks[s->style].init;
    s->opening = g_TOWindowCallbacks[s->style].opening;
    s->onOpen = g_TOWindowCallbacks[s->style].onOpen;
    s->closing = g_TOWindowCallbacks[s->style].closing;
    s->onClose = g_TOWindowCallbacks[s->style].onClose;
    s->draw = g_TOWindowCallbacks[s->style].draw;
}

int TOWinNoUpdate(MenuSlot *window)
{
    return 0;
}

int TOWinGrowRightInit(MenuSlot *w)
{
    w->progress = 0;
    w->cur[0] = w->target[0];
    w->cur[1] = w->target[1];
    w->cur[2] = w->target[0];
    w->cur[3] = w->target[3];
    return 0;
}

int TOWinGrowRightOpen(MenuSlot *w)
{
    w->progress += 0x2AA;
    if (w->progress >= 0x1000) {
        w->progress = 0x1000;
    }
    w->cur[2] = w->target[0] + w->progress * w->width / 4096;
    if (w->cur[2] >= w->target[2]) {
        w->state = 2;
        w->update = TOWinGrowRightIdle;
        return 1;
    }
    return 0;
}

int TOWinGrowRightIdle(MenuSlot *window)
{
    return 0;
}

int TOWinGrowRightClose(MenuSlot *w)
{
    w->progress -= 0x2AA;
    if (w->progress <= 0) {
        w->progress = 0;
    }
    w->cur[2] = w->target[0] + w->progress * w->width / 4096;
    if (w->cur[2] <= w->target[0]) {
        w->state = 4;
        w->update = TOWinGrowRightEnd;
        return 1;
    }
    return 0;
}

s32 TOWinGrowRightEnd(MenuSlot *s)
{
    s->active = 0;
    s->state = 0;
    s->update = TOWinNoUpdate;
    return 1;
}

int TOWinGrowRightDraw(MenuSlot *w)
{
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMkpWindowPlain(w->cur[0], w->cur[1], w->cur[2] - w->cur[0], w->cur[3] - w->cur[1]);
    TODrawScissorXY2(w->cur[0] + 12, w->cur[1] + 4, w->cur[2] - 12, w->cur[3] - 4);
    return 0;
}

int TOWinInstantInit(MenuSlot *w)
{
    w->cur[0] = w->target[0];
    w->cur[1] = w->target[1];
    w->cur[2] = w->target[2];
    w->cur[3] = w->target[3];
    w->timer = 0;
    w->duration = 0;
    return 0;
}

int TOWinInstantOpen(MenuSlot *w)
{
    w->state = 2;
    w->update = w->onOpen;
    return 1;
}

int TOWinInstantIdle(MenuSlot *window)
{
    return 0;
}

int TOWinInstantClose(MenuSlot *w)
{
    if (--w->timer <= 0) {
        w->state = 4;
        w->update = w->onClose;
        return 1;
    }
    return 0;
}

s32 TOWinInstantEnd(MenuSlot *s)
{
    s->active = 0;
    s->update = TOWinNoUpdate;
    return 1;
}

int TOWinInstantDraw(MenuSlot *w)
{
    UiFrame frame;


    frame.box.x0 = w->cur[0];
    frame.box.y0 = w->cur[1];
    frame.box.x1 = w->cur[2];
    frame.box.y1 = w->cur[3];
    TOMakePktScissor(frame.box.x0, frame.box.y0, frame.box.x1, frame.box.y1);
    return 0;
}

int TOWinSlideFromTopInit(MenuSlot *w)
{
    w->target[3] += w->target[1];
    w->start[3] = 0;
    w->start[1] = 0;
    w->start[0] = w->target[0];
    w->start[2] = w->target[2];
    w->cur[0] = w->target[0];
    w->cur[1] = 0;
    w->cur[2] = w->target[2];
    w->cur[3] = 0;
    w->duration = w->timer = 6;
    w->stepY = (w->target[3] - w->target[1]) / w->duration;
    return 0;
}

int TOWinSlideFromTopFullInit(MenuSlot *w)
{
    w->target[1] = 0;
    w->target[3] = 0x19F;
    w->start[3] = 0;
    w->start[1] = 0;
    w->start[0] = w->target[0];
    w->start[2] = w->target[2];
    w->cur[0] = w->target[0];
    w->cur[1] = 0;
    w->cur[2] = w->target[2];
    w->cur[3] = 0;
    w->duration = w->timer = 6;
    w->stepY = (w->target[3] - w->target[1]) / w->duration;
    return 0;
}

int TOWinSlideFromTopOpen(MenuSlot *w)
{
    w->cur[3] += w->stepY;
    if (--w->timer <= 0) {
        w->timer = w->duration;
        w->state = 2;
        w->update = w->onOpen;
        return 1;
    }
    return 0;
}

int TOWinSlideFromTopIdle(MenuSlot *window)
{
    return 0;
}

int TOWinSlideFromTopClose(MenuSlot *w)
{
    w->cur[3] -= w->stepY;
    if (--w->timer <= 0) {
        w->state = 4;
        w->update = w->onClose;
        return 1;
    }
    return 0;
}

s32 TOWinSlideFromTopEnd(MenuSlot *s)
{
    s->active = 0;
    s->update = TOWinNoUpdate;
    return 1;
}

int TOWinSlideFromTopDraw(MenuSlot *w)
{
    UiFrame f;

    f.box.x0 = w->cur[0];
    f.box.y0 = w->cur[1];
    f.box.x1 = w->cur[2];
    f.box.y1 = w->cur[3];
    f.col = w->color;
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMkpWindowPlain(f.box.x0, f.box.y0, f.box.x1 - f.box.x0, f.box.y1 - f.box.y0);
    TODrawScissorXY2(f.box.x0 + 12, f.box.y0 + 4, f.box.x1 - 12, f.box.y1 - 4);
    return 0;
}

int TOWinSlideFromBottomInit(MenuSlot *w)
{
    w->target[1] += w->target[3] - 0x19F;
    w->start[3] = 0x19F;
    w->start[1] = 0x19F;
    w->start[0] = w->target[0];
    w->start[2] = w->target[2];
    w->cur[0] = w->target[0];
    w->cur[1] = 0x19F;
    w->cur[2] = w->target[2];
    w->cur[3] = 0x19F;
    w->duration = w->timer = 6;
    w->stepY = (w->target[3] - w->target[1]) / w->duration;
    return 0;
}

int TOWinSlideFromBottomFullInit(MenuSlot *w)
{
    w->target[3] = 0x19F;
    w->target[1] = 0;
    w->start[3] = 0x19F;
    w->start[1] = 0x19F;
    w->start[0] = w->target[0];
    w->start[2] = w->target[2];
    w->cur[0] = w->target[0];
    w->cur[1] = 0x19F;
    w->cur[2] = w->target[2];
    w->cur[3] = 0x19F;
    w->duration = w->timer = 6;
    w->stepY = (w->target[3] - w->target[1]) / w->duration;
    return 0;
}

int TOWinSlideFromBottomOpen(MenuSlot *w)
{
    w->cur[1] -= w->stepY;
    if (--w->timer <= 0) {
        w->timer = w->duration;
        w->state = 2;
        w->update = w->onOpen;
        return 1;
    }
    return 0;
}

int TOWinSlideFromBottomIdle(MenuSlot *window)
{
    return 0;
}

int TOWinSlideFromBottomClose(MenuSlot *w)
{
    w->cur[1] += w->stepY;
    if (--w->timer <= 0) {
        w->state = 4;
        w->update = w->onClose;
        return 1;
    }
    return 0;
}

s32 TOWinSlideFromBottomEnd(MenuSlot *s)
{
    s->active = 0;
    s->update = TOWinNoUpdate;
    return 1;
}

int TOWinSlideFromBottomDraw(MenuSlot *w)
{
    UiFrame f;

    f.box.x0 = w->cur[0];
    f.box.y0 = w->cur[1];
    f.box.x1 = w->cur[2];
    f.box.y1 = w->cur[3];
    f.col = w->color;
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMkpWindowPlain(f.box.x0, f.box.y0, f.box.x1 - f.box.x0, f.box.y1 - f.box.y0);
    TODrawScissorXY2(f.box.x0 + 12, f.box.y0 + 4, f.box.x1 - 12, f.box.y1 - 4);
    return 0;
}

int TOWinSlideFromLeftInit(MenuSlot *w)
{
    w->target[2] += w->target[0];
    w->start[2] = 0;
    w->start[0] = 0;
    w->start[1] = w->target[1];
    w->start[3] = w->target[3];
    w->cur[0] = 0;
    w->cur[1] = w->target[1];
    w->cur[2] = 0;
    w->cur[3] = w->target[3];
    w->duration = w->timer = 6;
    w->stepX = (w->target[2] - w->target[0]) / w->duration;
    return 0;
}

int TOWinSlideFromLeftFullInit(MenuSlot *w)
{
    w->target[0] = 0;
    w->target[2] = 0x1FF;
    w->start[2] = 0;
    w->start[0] = 0;
    w->start[1] = w->target[1];
    w->start[3] = w->target[3];
    w->cur[0] = 0;
    w->cur[1] = w->target[1];
    w->cur[2] = 0;
    w->cur[3] = w->target[3];
    w->duration = w->timer = 6;
    w->stepX = (w->target[2] - w->target[0]) / w->duration;
    return 0;
}

int TOWinSlideFromLeftOpen(MenuSlot *w)
{
    w->cur[2] += w->stepX;
    if (--w->timer <= 0) {
        w->timer = w->duration;
        w->state = 2;
        w->update = w->onOpen;
        return 1;
    }
    return 0;
}

int TOWinSlideFromLeftIdle(MenuSlot *window)
{
    return 0;
}

int TOWinSlideFromLeftClose(MenuSlot *w)
{
    w->cur[2] -= w->stepX;
    if (--w->timer <= 0) {
        w->state = 4;
        w->update = w->onClose;
        return 1;
    }
    return 0;
}

s32 TOWinSlideFromLeftEnd(MenuSlot *s)
{
    s->active = 0;
    s->update = TOWinNoUpdate;
    return 1;
}

int TOWinSlideFromLeftDraw(MenuSlot *w)
{
    UiFrame f;

    f.box.x0 = w->cur[0];
    f.box.y0 = w->cur[1];
    f.box.x1 = w->cur[2];
    f.box.y1 = w->cur[3];
    f.col = w->color;
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMkpWindowPlain(f.box.x0, f.box.y0, f.box.x1 - f.box.x0, f.box.y1 - f.box.y0);
    TODrawScissorXY2(f.box.x0 + 12, f.box.y0 + 4, f.box.x1 - 12, f.box.y1 - 4);
    return 0;
}

int TOWinSlideFromRightInit(MenuSlot *w)
{
    w->target[0] += w->target[2] - 0x1FF;
    w->start[2] = 0x1FF;
    w->start[0] = 0x1FF;
    w->start[1] = w->target[1];
    w->start[3] = w->target[3];
    w->cur[0] = 0x1FF;
    w->cur[1] = w->target[1];
    w->cur[2] = 0x1FF;
    w->cur[3] = w->target[3];
    w->duration = w->timer = 6;
    w->stepX = (w->target[2] - w->target[0]) / w->duration;
    return 0;
}

int TOWinSlideFromRightFullInit(MenuSlot *w)
{
    w->target[2] = 0x1FF;
    w->target[0] = 0;
    w->start[2] = 0x1FF;
    w->start[0] = 0x1FF;
    w->start[1] = w->target[1];
    w->start[3] = w->target[3];
    w->cur[0] = 0x1FF;
    w->cur[1] = w->target[1];
    w->cur[2] = 0x1FF;
    w->cur[3] = w->target[3];
    w->duration = w->timer = 6;
    w->stepX = (w->target[2] - w->target[0]) / w->duration;
    return 0;
}

int TOWinSlideFromRightOpen(MenuSlot *w)
{
    w->cur[0] -= w->stepX;
    if (--w->timer <= 0) {
        w->timer = w->duration;
        w->state = 2;
        w->update = w->onOpen;
        return 1;
    }
    return 0;
}

int TOWinSlideFromRightIdle(MenuSlot *window)
{
    return 0;
}

int TOWinSlideFromRightClose(MenuSlot *w)
{
    w->cur[0] += w->stepX;
    if (--w->timer <= 0) {
        w->state = 4;
        w->update = w->onClose;
        return 1;
    }
    return 0;
}

s32 TOWinSlideFromRightEnd(MenuSlot *s)
{
    s->active = 0;
    s->update = TOWinNoUpdate;
    return 1;
}

int TOWinSlideFromRightDraw(MenuSlot *w)
{
    UiFrame f;

    f.box.x0 = w->cur[0];
    f.box.y0 = w->cur[1];
    f.box.x1 = w->cur[2];
    f.box.y1 = w->cur[3];
    f.col = w->color;
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMkpWindowPlain(f.box.x0, f.box.y0, f.box.x1 - f.box.x0, f.box.y1 - f.box.y0);
    TODrawScissorXY2(f.box.x0 + 12, f.box.y0 + 4, f.box.x1 - 12, f.box.y1 - 4);
    return 0;
}

int TOWinStripInit(MenuSlot *w)
{
    w->cur[1] = 8;
    w->cur[2] = 0x1FF;
    w->cur[3] = 0x1C;
    w->cur[0] = 0;
    w->color.r = 0x80;
    w->color.g = 0x80;
    w->color.b = 0x80;
    w->color.a = 0x80;
    return 0;
}

s32 TOWinStripOpen(MenuSlot *s)
{
    s->state = 2;
    s->update = TOWinGrowRightIdle;
    return 1;
}

int TOWinStripIdle(MenuSlot *window)
{
    return 0;
}

s32 TOWinStripClose(MenuSlot *s)
{
    s->state = 4;
    s->update = TOWinGrowRightEnd;
    return 1;
}

s32 TOWinStripEnd(MenuSlot *s)
{
    s->active = 0;
    s->state = 0;
    s->update = TOWinNoUpdate;
    return 1;
}

int _TODrawWindowHelp(MenuSlot *w)
{
    UiFrame f;

    f.box.x0 = w->cur[0];
    f.box.y0 = w->cur[1];
    f.box.x1 = w->cur[2];
    f.box.y1 = w->cur[3];
    f.col = w->color;
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    ((int (*)(int, int, s16, s16, s16, int, int))TODrawMenuPlateXYWC2_Rfix)(0x10D, 0x10E, g_TOHelpWinX, g_TOHelpWinY, g_TOHelpWinW, g_TOHelpWinColor0, g_TOHelpWinColor1);
    ((int (*)(int, int, s16, s16, s16, int, int))TODrawMenuPlateXYWC2_Rfix)(0xCE, 0xCF, g_TOHelpPlateX, g_TOHelpPlateY, g_TOHelpPlateW, 0x40000000, 0x40000000);
    TOMkpShapeXY(0x106, g_TOHelpWinX + 0x50, g_TOHelpWinY);
    TOMakePktScissor(0, 8, 0x1FF, 0x1C);
    return 0;
}

void *TOWinGetBuildDateString(void)
{
    return &g_TOWinBuildDateString;
}
