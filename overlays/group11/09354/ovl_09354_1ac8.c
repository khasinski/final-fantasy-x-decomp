/* EE Battle-Effect Overlay: group 0x11, file 09354 (shared by 9354, 9203)
 * .text: 0x01B01AC8..0x01B01B24 (1 function, 92B).
 */
#include "scene.h"

extern EgoTaskTag g_task_tag;
extern void ego_effect_scene_task(EgoTaskCall *);

void ego_effect_start_task_reset_frame(DismissAnimaState *eff)
{
    ego_task_init(&eff->task, ego_effect_scene_task, eff);
    ego_task_push_back(&g_task_tag, &eff->task);
    eff->totalFrames = 0;
    eff->state = 0;
}
