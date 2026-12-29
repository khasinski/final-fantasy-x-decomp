#ifndef FFX_MENU_SOUND_H
#define FFX_MENU_SOUND_H

/* DEBT(TYPE): These menu callers expect an int result in v0. The implementation
 * returns void, but using its prototype changes register allocation after playback. */
/* Sounds of the menu for SndSepPlaySimple, named after the places that play them. */
#define MENU_SE_CURSOR 0x80000001 /* also the choice of an entry */
#define MENU_SE_ERROR 0x80000003 /* cannot be chosen */
#define MENU_SE_CANCEL 0x80000004 /* also a change of the page or character */
#define MENU_SE_GIL 0x8000000E /* bought or sold */
#define MENU_SE_SAVE_LIST 0x80000010 /* card scan completed, show the file list */
#define MENU_SE_SPHERE_LEVEL 0x80000017 /* an AP row flashes */
#define MENU_SE_REWARD_COUNT 0x80000018 /* loops while tallying AP or gil */
#define MENU_SE_SAVE_COMPLETE 0x8000002B
#define MENU_SE_EQUIP 0x80000038
#define MENU_SE_OVERDRIVE_TIMER 0x8000004E /* runs while accepting timed Overdrive input */
#define MENU_SE_GRID_ACTIVATE 0x80000050
#define MENU_SE_GRID_CHOOSE_MOVE 0x80000051
#define MENU_SE_GRID_CONFIRM_MOVE 0x80000052
#define MENU_SE_HEAL 0x80000062 /* an item or command gives HP or MP back */
#define MENU_SE_CUSTOMIZE 0x80000063 /* added an ability to a weapon or armor */
#define MENU_SE_OVERDRIVE_MODE 0x80000064 /* another mode is set */
#define MENU_SE_SUMMON_LEARN 0x80000066 /* an aeon learns a command */
#define MENU_SE_SUMMON_GROW 0x80000067 /* an aeon's stat increases */
#define MENU_SE_LOAD_COMPLETE 0x8000006A
#define MENU_SE_GRID_CREATE 0x8000006D
#define MENU_SE_GRID_CLEAR 0x8000006E /* removing a lock or clearing a stat node */
#define MENU_SE_GRID_WARP 0x80000070 /* both departure and arrival */

#define PLAY_SE(h) EE_PROTO(int (*)(int), SndSepPlaySimple)(h)

#endif
