/* Advances the reveal of a message window by one frame: it adds the text speed times the message speed that the
 * scripts set per language, and shows one more character for every 30 units (25 in the 25 frames per second video
 * mode). While the window has a wait count, it only counts that down. The scroll handlers in to_2021E8.c call it. */
#include "common.h"
#include "ffx/types.h"
#include "ffx/funcs.h"
#include "ffx/menu_caption.h"

extern float TkGetMessageSpeed(int speed);

void TOTextScrollTick(TOMsgWindow *window)
{
    if (window->wait == 0) {
        window->revealTime = (int)((float)window->revealTime + (float)window->speed * TkGetMessageSpeed(MsGetSaveConfigEnglish()));
        if (TOGetFFXVideoMode() == 0) {
            if (window->revealTime >= 30) {
                window->shownWords += window->revealTime / 30;
                window->revealTime %= 30;
            }
        } else {
            if (window->revealTime >= 25) {
                window->shownWords += window->revealTime / 25;
                window->revealTime %= 25;
            }
        }
    } else {
        window->wait--;
    }
}
