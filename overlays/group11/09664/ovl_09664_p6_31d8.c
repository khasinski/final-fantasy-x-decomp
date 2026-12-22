/* EE Battle-Effect Overlay: group 0x11, file 09664 (shared by 41 P6 overlays)
 * .text: 0x01B031D8..0x01B03230 (1 function, 88B).
 */
#include "p6_overlay.h"

typedef struct {
    u8 pad00[0x18];
    int state;              /* 0x18 */
} EgoEffInit;

extern EgoNode D_01B009F0;
extern void func_01B02D50(void *);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);

void ego_effect_start_task(EgoEffInit *eff)
{
    void *msg[3];

    msg[0] = eff;
    msg[1] = (void *)func_01B02D50;
    msg[2] = eff;
    EgoTask_init(msg);

    msg[0] = &D_01B009F0;
    msg[1] = eff;
    EgoTaskTag_push_back(msg);

    eff->state = 0;
}
