/* Shared 09097/09096 sound wait task (68 B, 09097 @ 0x01B008B8). */

#include "common.h"

extern int g_54bc;
extern int MsVoiceStart(void);
extern void effect_task_free(void *);

void ovl_09097_08b8(void *t)
{
    if (MsVoiceStart() == 0) {
        g_54bc = 1;
        effect_task_free(t);
    }
}
