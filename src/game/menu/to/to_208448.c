/* tu_230 0x208448-0x209460: low; ~TOInitWindowCallBack (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_track.h"
#include "ffx/menu_layout.h"

void *func_00208448(void)
{
    return D_003241C0;
}

void func_00208458(u8 *src, u8 *dst)
{
    int index;
    if (TOGetFFXLang() == 0 && func_001BD360() == 0) {
        while (*src != 0) {
            if (*src >= 0x30) {
                index = (*src - 0x30) * 2;
            } else {
                index = (*src - 0x2B) * 0x1A0 + (src[1] - 0x30) * 2;
            }
            *dst++ = D_00323960[index];
            *dst++ = D_00323960[index + 1];
            src = TOSkipCode(src);
        }
    } else {
        while (*src != 0) {
            index = (*src - 0x30) * 2;
            *dst++ = D_00323960[index];
            *dst++ = D_00323960[index + 1];
            src = TOSkipCode(src);
        }
    }
    *dst = 0;
}

/* Menu/window slide animation callbacks (MenuSlot). Module guess: meswin.c-like (string "meswin.c" exists in the ELF). */

void TOInitWindowCallBack(MenuSlot *s)
{
    s->init = D_00323710[s->style].init;
    s->opening = D_00323710[s->style].opening;
    s->onOpen = D_00323710[s->style].onOpen;
    s->closing = D_00323710[s->style].closing;
    s->onClose = D_00323710[s->style].onClose;
    s->draw = D_00323710[s->style].draw;
}

int func_002085E8(MenuSlot *window)
{
    return 0;
}

int func_002085F0(MenuSlot *w)
{
    w->progress = 0;
    w->cur[0] = w->target[0];
    w->cur[1] = w->target[1];
    w->cur[2] = w->target[0];
    w->cur[3] = w->target[3];
    return 0;
}

int func_00208618(MenuSlot *w)
{
    w->progress += 0x2AA;
    if (w->progress >= 0x1000) {
        w->progress = 0x1000;
    }
    w->cur[2] = w->target[0] + w->progress * w->width / 4096;
    if (w->cur[2] >= w->target[2]) {
        w->state = 2;
        w->update = func_002086A8;
        return 1;
    }
    return 0;
}

int func_002086A8(MenuSlot *window)
{
    return 0;
}

int func_002086B0(MenuSlot *w)
{
    w->progress -= 0x2AA;
    if (w->progress <= 0) {
        w->progress = 0;
    }
    w->cur[2] = w->target[0] + w->progress * w->width / 4096;
    if (w->cur[2] <= w->target[0]) {
        w->state = 4;
        w->update = func_00208730;
        return 1;
    }
    return 0;
}

s32 func_00208730(MenuSlot *s)
{
    s->active = 0;
    s->state = 0;
    s->update = func_002085E8;
    return 1;
}

int func_00208750(MenuSlot *w)
{
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMkpWindowPlain(w->cur[0], w->cur[1], w->cur[2] - w->cur[0], w->cur[3] - w->cur[1]);
    func_001F1D60(w->cur[0] + 12, w->cur[1] + 4, w->cur[2] - 12, w->cur[3] - 4);
    return 0;
}

int func_002087C8(MenuSlot *w)
{
    w->cur[0] = w->target[0];
    w->cur[1] = w->target[1];
    w->cur[2] = w->target[2];
    w->cur[3] = w->target[3];
    w->timer = 0;
    w->duration = 0;
    return 0;
}

int func_002087F8(MenuSlot *w)
{
    w->state = 2;
    w->update = w->onOpen;
    return 1;
}

int func_00208810(MenuSlot *window)
{
    return 0;
}

int func_00208818(MenuSlot *w)
{
    if (--w->timer <= 0) {
        w->state = 4;
        w->update = w->onClose;
        return 1;
    }
    return 0;
}

s32 func_00208850(MenuSlot *s)
{
    s->active = 0;
    s->update = func_002085E8;
    return 1;
}

int func_00208868(MenuSlot *w)
{
    UiFrame frame;


    frame.box.x0 = w->cur[0];
    frame.box.y0 = w->cur[1];
    frame.box.x1 = w->cur[2];
    frame.box.y1 = w->cur[3];
    TOMakePktScissor(frame.box.x0, frame.box.y0, frame.box.x1, frame.box.y1);
    return 0;
}

int func_002088C8(MenuSlot *w)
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

int func_00208940(MenuSlot *w)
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

int func_002089A8(MenuSlot *w)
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

int func_002089F8(MenuSlot *window)
{
    return 0;
}

int func_00208A00(MenuSlot *w)
{
    w->cur[3] -= w->stepY;
    if (--w->timer <= 0) {
        w->state = 4;
        w->update = w->onClose;
        return 1;
    }
    return 0;
}

s32 func_00208A48(MenuSlot *s)
{
    s->active = 0;
    s->update = func_002085E8;
    return 1;
}

int func_00208A60(MenuSlot *w)
{
    UiFrame f;

    f.box.x0 = w->cur[0];
    f.box.y0 = w->cur[1];
    f.box.x1 = w->cur[2];
    f.box.y1 = w->cur[3];
    f.col = w->color;
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMkpWindowPlain(f.box.x0, f.box.y0, f.box.x1 - f.box.x0, f.box.y1 - f.box.y0);
    func_001F1D60(f.box.x0 + 12, f.box.y0 + 4, f.box.x1 - 12, f.box.y1 - 4);
    return 0;
}

int func_00208B40(MenuSlot *w)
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

int func_00208BC0(MenuSlot *w)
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

int func_00208C28(MenuSlot *w)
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

int func_00208C78(MenuSlot *window)
{
    return 0;
}

int func_00208C80(MenuSlot *w)
{
    w->cur[1] += w->stepY;
    if (--w->timer <= 0) {
        w->state = 4;
        w->update = w->onClose;
        return 1;
    }
    return 0;
}

s32 func_00208CC8(MenuSlot *s)
{
    s->active = 0;
    s->update = func_002085E8;
    return 1;
}

int func_00208CE0(MenuSlot *w)
{
    UiFrame f;

    f.box.x0 = w->cur[0];
    f.box.y0 = w->cur[1];
    f.box.x1 = w->cur[2];
    f.box.y1 = w->cur[3];
    f.col = w->color;
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMkpWindowPlain(f.box.x0, f.box.y0, f.box.x1 - f.box.x0, f.box.y1 - f.box.y0);
    func_001F1D60(f.box.x0 + 12, f.box.y0 + 4, f.box.x1 - 12, f.box.y1 - 4);
    return 0;
}

int func_00208DC0(MenuSlot *w)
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

int func_00208E38(MenuSlot *w)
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

int func_00208EA0(MenuSlot *w)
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

int func_00208EF0(MenuSlot *window)
{
    return 0;
}

int func_00208EF8(MenuSlot *w)
{
    w->cur[2] -= w->stepX;
    if (--w->timer <= 0) {
        w->state = 4;
        w->update = w->onClose;
        return 1;
    }
    return 0;
}

s32 func_00208F40(MenuSlot *s)
{
    s->active = 0;
    s->update = func_002085E8;
    return 1;
}

int func_00208F58(MenuSlot *w)
{
    UiFrame f;

    f.box.x0 = w->cur[0];
    f.box.y0 = w->cur[1];
    f.box.x1 = w->cur[2];
    f.box.y1 = w->cur[3];
    f.col = w->color;
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMkpWindowPlain(f.box.x0, f.box.y0, f.box.x1 - f.box.x0, f.box.y1 - f.box.y0);
    func_001F1D60(f.box.x0 + 12, f.box.y0 + 4, f.box.x1 - 12, f.box.y1 - 4);
    return 0;
}

int func_00209038(MenuSlot *w)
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

int func_002090B8(MenuSlot *w)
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

int func_00209120(MenuSlot *w)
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

int func_00209170(MenuSlot *window)
{
    return 0;
}

int func_00209178(MenuSlot *w)
{
    w->cur[0] += w->stepX;
    if (--w->timer <= 0) {
        w->state = 4;
        w->update = w->onClose;
        return 1;
    }
    return 0;
}

s32 func_002091C0(MenuSlot *s)
{
    s->active = 0;
    s->update = func_002085E8;
    return 1;
}

int func_002091D8(MenuSlot *w)
{
    UiFrame f;

    f.box.x0 = w->cur[0];
    f.box.y0 = w->cur[1];
    f.box.x1 = w->cur[2];
    f.box.y1 = w->cur[3];
    f.col = w->color;
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMkpWindowPlain(f.box.x0, f.box.y0, f.box.x1 - f.box.x0, f.box.y1 - f.box.y0);
    func_001F1D60(f.box.x0 + 12, f.box.y0 + 4, f.box.x1 - 12, f.box.y1 - 4);
    return 0;
}

int func_002092B8(MenuSlot *w)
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

s32 func_002092F0(MenuSlot *s)
{
    s->state = 2;
    s->update = func_002086A8;
    return 1;
}

int func_00209310(MenuSlot *window)
{
    return 0;
}

s32 func_00209318(MenuSlot *s)
{
    s->state = 4;
    s->update = func_00208730;
    return 1;
}

s32 func_00209338(MenuSlot *s)
{
    s->active = 0;
    s->state = 0;
    s->update = func_002085E8;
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
    ((int (*)(int, int, s16, s16, s16, int, int))TODrawMenuPlateXYWC2_Rfix)(0x10D, 0x10E, D_00324248, D_0032424A, D_0032424C, D_00324250, D_00324254);
    ((int (*)(int, int, s16, s16, s16, int, int))TODrawMenuPlateXYWC2_Rfix)(0xCE, 0xCF, D_0032425C, D_0032425E, D_00324260, 0x40000000, 0x40000000);
    TOMkpShapeXY(0x106, D_00324248 + 0x50, D_0032424A);
    TOMakePktScissor(0, 8, 0x1FF, 0x1C);
    return 0;
}

void *func_00209450(void)
{
    return &D_00570358;
}
