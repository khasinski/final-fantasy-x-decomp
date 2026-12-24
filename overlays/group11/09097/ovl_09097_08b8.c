/* Shared 09097/09096 sound wait task (68 B, 09097 @ 0x01B008B8). */

#include "common.h"

extern int g_voice_started;
extern int MsVoiceStart(void);
extern void effect_task_free(void *);

void voice_start_task(void *t)
{
    if (MsVoiceStart() == 0) {
        g_voice_started = 1;
        effect_task_free(t);
    }
}
