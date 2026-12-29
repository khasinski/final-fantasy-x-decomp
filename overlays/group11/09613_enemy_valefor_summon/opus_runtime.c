/* Effect 09613 (Summon): has no scene code of its own in C. The scene is an Opus program in the embedded OEF2
 * archive; this file hands it to the resident Opus interpreter, runs it in three phases per frame and manages up to
 * 64 particle parts for it. The image is byte for byte the same as 09192, which no battle command uses. */
#define OPUS_RUNTIME_NO_SHUTDOWN
#define OPUS_RUNTIME_BOOTS
#include "shared/script/opus/runtime.inc.c"
