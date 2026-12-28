/* tu_234 0x20dfc8-0x20e248: low; ~TOSeqGetRect (config/tu_map.tsv) */
/* Reads layout values by name from the scene data of the menu and battle windows: a rectangle, a point, a color or a
 * single number. Later releases return zeros for missing names. The TO code fills its layout variables with them at boot and
 * after a language change, and the TK menus read positions with them while they draw. */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_track.h"
#include "ffx/menu_popup.h"

void TOSeqGetRect(int bank, const char *name, s16 *x, s16 *y, s16 *w, s16 *h)
{
    int handle = TkMenuGetParamHandle(bank, name);

#ifndef FFX_MSG_LEGACY
    if (handle == 0) {
        *x = 0;
        *y = 0;
        *w = 0;
        *h = 0;
        return;
    }
#endif
    *x = TkMenuGetParamOffset(bank, handle, 0);
    *y = TkMenuGetParamOffset(bank, handle, 1);
    *w = TkMenuGetParamOffset(bank, handle, 2);
    *h = TkMenuGetParamOffset(bank, handle, 3);
}

void TOSeqGetColorRGBA(int bank, const char *name, u8 *outR, u8 *outG, u8 *outB, u8 *outA)
{
    int handle = TkMenuGetParamHandle(bank, name);
    u32 rgba;

#ifndef FFX_MSG_LEGACY
    if (handle == 0) {
        *outR = 0;
        *outG = 0;
        *outB = 0;
        *outA = 0;
        return;
    }
#endif
    rgba = TkMenuGetParamOffset(bank, handle, 0);
    *outR = rgba;
    *outG = rgba >> 8;
    *outB = rgba >> 16;
    *outA = rgba >> 24;
}

void TOSeqGetColor(int bank, const char *name, int *out)
{
    int handle = TkMenuGetParamHandle(bank, name);

#ifndef FFX_MSG_LEGACY
    if (handle == 0) {
        *out = 0;
    } else
#endif
    {
        *out = TkMenuGetParamOffset(bank, handle, 0);
    }
}

void TOSeqGetPoint(int bank, const char *name, s16 *x, s16 *y)
{
    int handle = TkMenuGetParamHandle(bank, name);

#ifndef FFX_MSG_LEGACY
    if (handle == 0) {
        *x = 0;
        *y = 0;
    } else
#endif
    {
        *x = TkMenuGetParamOffset(bank, handle, 0);
        *y = TkMenuGetParamOffset(bank, handle, 1);
    }
}

void TOSeqGetNum(int bank, const char *name, s16 *out)
{
    int handle = TkMenuGetParamHandle(bank, name);

#ifndef FFX_MSG_LEGACY
    if (handle == 0) {
        *out = 0;
    } else
#endif
    {
        *out = TkMenuGetParamOffset(bank, handle, 0);
    }
}
