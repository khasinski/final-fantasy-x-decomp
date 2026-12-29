/* Effect 09503 (Panacea and Ultra Cure, underwater): the scene task, run every tick by the Ego task queue. It dims
 * the map to half and then, one target after the other, 12 ticks apart, starts a particle and a sound at a fixed
 * attach point of the character. The result of the item is applied 11 ticks after each start. After the last target
 * the map gets its normal light back and the task removes itself. 09443 is the version above water. */
/* EE Battle-Effect Overlay: group 0x11, file 09503
 * .text: 0x01B02D68..0x01B031A0 (1 function).
 */
#define SHARED_FN panacea_uw_scene_task
#define BURST_INTERVAL 15
#define BURST_SCALE 1.0f
#define BURST_PART 0
#define BURST_DAMAGE
#include "shared/target/target_burst_scene.inc.c"
