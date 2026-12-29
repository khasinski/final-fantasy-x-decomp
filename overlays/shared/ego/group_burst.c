/* Effect 09448 (Freedom, Freedom X, Twin Stars, Three Stars): scene task that treats the targets one after the other.
 * It dims the light of the battle map to half and starts a particle and a sound at each target, with a short wait
 * between two targets. When the last one is started, it waits, brings the light back and ends. Also used by 09470
 * (Vitality, Stamina items) and 09471 (Mana items). */
/* EE Battle-Effect Overlay: group 0x11, file 09448 (also shared by 09471)
 * .text: 0x01B02ED8..0x01B032B8 (1 function).
 */
#define SHARED_FN ego_group_staggered_burst_task
#define BURST_INTERVAL 15
#define BURST_SCALE 1.0f
#define BURST_PART 0
#include "shared/target/target_burst_scene.inc.c"
