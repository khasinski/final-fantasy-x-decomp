/* Effect 09443 (Panacea, Ultra Cure): scene task that treats the targets one after the other. It dims the light of
 * the battle map to half, then starts a particle and a sound at each target and sets the damage result of that target
 * shortly after. Flying targets get another particle than those on the ground, where it stands just above the floor.
 * When the last target is done, the light comes back and the task ends. */
/* EE Battle-Effect Overlay: group 0x11, file 09443
 * .text: 0x01B02D98..0x01B0327C (1 function).
 */
#define SHARED_FN panacea_scene_task
#define BURST_INTERVAL 25
#define BURST_SCALE 1.0f
#define BURST_FLYING
#define BURST_DAMAGE
#include "shared/target/target_burst_scene.inc.c"
