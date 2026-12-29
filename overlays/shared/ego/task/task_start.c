/* EE Battle-Effect Overlay: group 0x11, file 09664 (shared by 41 P6 overlays)
 * .text: 0x01B031D8..0x01B03230 (1 function, 88B).
 */
#include "shared/ego/effect_scheduler.h"

typedef struct {
    u8 pad00[0x18];
    int state;              /* 0x18 */
} EgoEffInit;

extern EgoNode g_task_tag;
extern void ego_effect_task(void *);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);

void ego_effect_start_task(EgoEffInit *eff)
{
    void *msg[3];

    msg[0] = eff;
    msg[1] = (void *)ego_effect_task;
    msg[2] = eff;
    EgoTask_init(msg);

    msg[0] = &g_task_tag;
    msg[1] = eff;
    EgoTaskTag_push_back(msg);

    eff->state = 0;
}
