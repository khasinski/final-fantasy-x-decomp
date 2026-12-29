/* Effect 09744 (Extract Power): the whole scene. When the motion of the caster gives its signal, it plays a sound,
 * applies the result of the command, runs one particle part at the first target and makes the colours of the target
 * paler and brighter for 30 frames. The effect ends with the particle. Extract Mana (09745) differs only in the
 * particle part; in Extract Speed (09746) and Ability (09747) the particle does not wait for the signal. */
/* EE Battle-Effect Overlay: group 0x11, file 09744
 * Load base: 0x01B00000, .text: 0x01B00508..0x01B00B10 (1544 bytes, 10 functions)
 */
#define EXTRACT_INIT extract_power_init
#define EXTRACT_UPDATE extract_power_update
#define EXTRACT_DRAW extract_power_draw
#define EXTRACT_PART 3
#define EXTRACT_SOUND_FIRST
#define EXTRACT_DRAW_WAITS
#include "families/distillers/extract_effect.inc.c"
