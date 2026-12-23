#include "common.h"
#include "ffx/types.h"
#include "ffx/funcs.h"
#include "ffx/menu_caption.h"

extern float TkGetMessageSpeed(int speed);

void TOTextScrollTick(TOMsgWindow *m)
{
    if (m->xA4 == 0) {
        m->xA0 = (int)((float)m->xA0 + (float)m->x9C * TkGetMessageSpeed(MsGetSaveConfigEnglish()));
        if (TOGetFFXVideoMode() == 0) {
            if (m->xA0 >= 30) {
                m->x90 += m->xA0 / 30;
                m->xA0 %= 30;
            }
        } else {
            if (m->xA0 >= 25) {
                m->x90 += m->xA0 / 25;
                m->xA0 %= 25;
            }
        }
    } else {
        m->xA4--;
    }
}
