/* Effect 09445 (Eccentrick): scene task that treats the targets one after the other. It dims the light of the battle
 * map to half and starts a particle and a sound at each target, with a short wait between two targets. When the last
 * one is started, it waits, brings the light back and ends. It does not set the damage result itself. Also used by
 * 09449 (Quartet of 9, Trio of 9999). */
/* EE Battle-Effect Overlay: group 0x11, file 09445 (also shared by 09449)
 * .text: 0x01B02C78..0x01B03064 (1 function).
 */
#define SHARED_FN eccentrick_scene_task
#define BURST_INTERVAL 15
#define BURST_SCALE 0.3f
#define BURST_PART 0
#include "shared/target/target_burst_scene.inc.c"
