/* Effect 09472 (Hero Drink, Miracle Drink): the task that drives the scene. It dims the light of the map to half,
 * starts the same particle effect with a sound at one target after the other, 8 frames apart, and brings the light
 * back at the end. Apart from the size of the particles it is the same task as shared/ego/group_burst.c
 * (Freedom, Vitality, Mana and others). */
/* EE Battle-Effect Overlay: group 0x11, file 09472
 * .text: 0x01B02CF8..0x01B030E4 (1 function).
 */
#define SHARED_FN hero_drink_scene_task
#define BURST_INTERVAL 15
#define BURST_SCALE 0.2f
#define BURST_PART 0
#include "shared/target/target_burst_scene.inc.c"
