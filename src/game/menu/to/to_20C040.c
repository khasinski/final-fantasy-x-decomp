/* Switches the open message windows to the other language after the English setting was changed in the menu. For each
 * of the eight windows it picks the native or the international text, measures it again and corrects the window
 * position and size. Called by TOMenuOpen when the menu closes. */
/* Switches the open message windows between the native text and the English one. */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_layout.h"

#ifndef FFX_MSG_LEGACY
static inline void set_message_text(TOMsgWindow *message, u8 *start, u8 *page, u8 *end)
{
    message->messageStart = start;
    message->pageStart = page;
    message->text = end;
}

void TOSwapInternationalMessageWindow(void)
{
    int i;
    R4Ptrs **window = g_TOMessageWindows;

    for (i = 0; i < 8; i++, window++) {
        TOMsgWindow *message = (*window)->message;

        if ((unsigned)((u16)message->state - 1) < 3 && message->pageStart != 0) {
            if (MsGetSaveConfigEnglish() == 0) {
                set_message_text((*window)->message, (*window)->message->primaryText, (*window)->message->primaryPage, (*window)->message->primaryEnd);
            } else {
                set_message_text((*window)->message, (*window)->message->alternateText, (*window)->message->alternatePage, (*window)->message->alternateEnd);
            }
            TOSwapRenewMessage((*window)->message);
            TOSetMessageWindowPosition(i, (*window)->align, (*window)->x, (*window)->y);
            TOSnapWindowRect((*window)->window);
            {
                TOMsgWindow *layout = (*window)->message;

                TOSetRectDirect(&layout->box.x0, (s16)(layout->x + (layout->w - layout->textW) / 2), (s16)(layout->y + (layout->h - layout->textH) / 2), layout->textW, layout->textH);
            }
        }
    }
}
#endif
