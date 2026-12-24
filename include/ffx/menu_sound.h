#ifndef FFX_MENU_SOUND_H
#define FFX_MENU_SOUND_H

/* DEBT(TYPE): These menu callers expect an int result in v0. The implementation
 * returns void, but using its prototype changes register allocation after playback. */
/* Sounds of the menu for SndSepPlaySimple, named after the places that play them. */
#define MENU_SE_CURSOR 0x80000001 /* also the choice of an entry */
#define MENU_SE_ERROR 0x80000003 /* cannot be chosen */
#define MENU_SE_CANCEL 0x80000004 /* also a change of the page or character */
#define MENU_SE_GIL 0x8000000E /* bought or sold */
#define MENU_SE_EQUIP 0x80000038
#define MENU_SE_HEAL 0x80000062 /* an item or command gives HP or MP back */
#define MENU_SE_OVERDRIVE_MODE 0x80000064 /* another mode is set */

#define PLAY_SE(h) EE_PROTO(int (*)(int), SndSepPlaySimple)(h)

#endif
