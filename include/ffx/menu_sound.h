#ifndef FFX_MENU_SOUND_H
#define FFX_MENU_SOUND_H

/* DEBT(TYPE): These menu callers expect an int result in v0. The implementation
 * returns void, but using its prototype changes register allocation after playback. */
#define PLAY_SE(h) EE_PROTO(int (*)(int), SndSepPlaySimple)(h)

#endif
