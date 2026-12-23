#include "common.h"
#include "ffx/types.h"
#include "ffx/funcs.h"
#include "ffx/menu_caption.h"

extern float TkGetMessageSpeed(int speed);

void TOTextScrollTick(TOMsgWindow *m)
{
    if (m->wait == 0) {
        m->revealTime = (int)((float)m->revealTime + (float)m->speed * TkGetMessageSpeed(MsGetSaveConfigEnglish()));
        if (TOGetFFXVideoMode() == 0) {
            if (m->revealTime >= 30) {
                m->shownWords += m->revealTime / 30;
                m->revealTime %= 30;
            }
        } else {
            if (m->revealTime >= 25) {
                m->shownWords += m->revealTime / 25;
                m->revealTime %= 25;
            }
        }
    } else {
        m->wait--;
    }
}
