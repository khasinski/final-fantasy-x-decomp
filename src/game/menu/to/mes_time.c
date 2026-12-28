/* Advances the reveal of a message window by one frame: it adds the text speed times the message speed that the
 * scripts set per language, and shows one more character for every 30 units (25 in the 25 frames per second video
 * mode). Earlier releases reveal twice as many characters outside Japanese mode.
 * While the window has a wait count, it only counts that down. The scroll handlers in to_2021E8.c call it. */
#include "common.h"
#include "ffx/types.h"
#include "ffx/funcs.h"
#include "ffx/menu_caption.h"

extern float TkGetMessageSpeed(int speed);

#ifdef FFX_TARGET_JP_INTL
/* Each language selects a speed table and a frame rate. */
#define REVEAL_TEXT(language, rate) \
    window->revealTime = (int)((float)window->revealTime + (float)window->speed * TkGetMessageSpeed(language)); \
    if (window->revealTime >= (rate)) { \
        window->shownWords += window->revealTime / (rate); \
        window->revealTime %= (rate); \
    }
#endif

void TOTextScrollTick(TOMsgWindow *window)
{
    if (window->wait == 0) {
#ifdef FFX_TARGET_JP_INTL
        switch (FFXGetLang()) {
        case 0:
            if (MsGetSaveConfigEnglish() == 0) {
                REVEAL_TEXT(0, 30)
            } else {
                REVEAL_TEXT(1, 30)
            }
            break;
        case 1:
            REVEAL_TEXT(0, 30)
            break;
        case 2:
        case 3:
        case 4:
        case 5:
            if (MsGetSaveConfigEnglish() == 0) {
                REVEAL_TEXT(0, 25)
            } else {
                REVEAL_TEXT(1, 25)
            }
            break;
        case 6:
            REVEAL_TEXT(0, 25)
            break;
        }
#else
#ifdef FFX_MSG_LEGACY
        window->revealTime += window->speed;
#ifdef FFX_MSG_US
        if (FFXGetLang() == 0 && MsGetSaveConfigEnglish() == 0) {
#else
        if (TO_USE_JAPANESE_FONT()) {
#endif
#else
        window->revealTime = (int)((float)window->revealTime + (float)window->speed * TkGetMessageSpeed(MsGetSaveConfigEnglish()));
        if (TOGetFFXVideoMode() == 0) {
#endif
            if (window->revealTime >= 30) {
                window->shownWords += window->revealTime / 30;
                window->revealTime %= 30;
            }
        } else {
#ifndef FFX_MSG_LEGACY
            if (window->revealTime >= 25) {
                window->shownWords += window->revealTime / 25;
                window->revealTime %= 25;
            }
#else
            if (window->revealTime >= 30) {
                window->shownWords += (window->revealTime / 30) * 2;
                window->revealTime %= 30;
            }
#endif
        }
#endif
    } else {
        window->wait--;
    }
}
