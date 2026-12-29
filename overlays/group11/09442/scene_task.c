/* Effect 09442: scene task of a group effect that treats its targets one after the other; no battle command uses this
 * effect number. It dims the light of the battle map to half, then starts a particle and a sound at each target and
 * sets the damage result of that target shortly after. When the last target is done, the light comes back and the
 * task ends. 09443 and 09446 work in the same way; 09444 and 09445 do not set the damage result. */
/* EE Battle-Effect Overlay: group 0x11, file 09442
 * .text: 0x01B02C58..0x01B03094 (1 function).
 */
#define SHARED_FN mix_buff_scene_task
#define BURST_INTERVAL 45
#define BURST_SCALE 1.0f
#define BURST_PART 1
#define BURST_DAMAGE
#include "shared/target/target_burst_scene.inc.c"
