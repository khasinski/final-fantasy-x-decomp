/* Effect 09192: no battle command has this effect number, but the image is byte for byte the same as 09613, the
 * effect of a Summon command. The scene is an Opus program in the embedded OEF2 archive; this file starts it in the
 * overlay's own pool, runs it in three phases per frame and manages up to 64 particle parts for it. The shutdown in
 * group11/09192_valefor_summon/direction_restore.c turns the caster back to the battle direction. */
#define OPUS_RUNTIME_NO_SHUTDOWN
#define OPUS_RUNTIME_BOOTS
#include "shared/script/opus/runtime.inc.c"
