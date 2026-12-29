/* Effect 09747 (Extract Ability): the whole scene. One particle part runs at the first target, whose colours get
 * paler and brighter for 30 frames; the effect ends with the particle. Unlike in Extract Power (09744) and Mana
 * (09745), the particle does not wait for the motion signal of the caster. The sound and the result of the command
 * come only if that signal is there when the scene starts. Extract Speed (09746) differs only in the particle part. */
/* EE Battle-Effect Overlay: group 0x11, file 09747
 * Load base: 0x01B00000, .text: 0x01B00508..0x01B00B00 (1528 bytes, 10 functions)
 */
#define EXTRACT_INIT extract_ability_init
#define EXTRACT_UPDATE extract_effect_update
#define EXTRACT_DRAW extract_effect_draw
#define EXTRACT_PART 0
#include "families/distillers/extract_effect.inc.c"
