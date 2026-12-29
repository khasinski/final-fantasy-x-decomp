/* Effect 09754: no battle command uses it. The scene is no C code but an Opus program in the embedded OEF2 archive,
 * with 13 textures, one particle file and no sound. The boot function here hands the program to the Opus interpreter
 * of the main program; the other functions run it each frame and manage up to 64 particle parts for it. The init in
 * opus_init.c differs from the usual one: it does not clear video memory first. */
#define OPUS_RUNTIME_KEEPS_VRAM
#define OPUS_RUNTIME_BOOTS
#include "shared/script/opus/runtime.inc.c"
