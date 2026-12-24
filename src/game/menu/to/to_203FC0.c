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
