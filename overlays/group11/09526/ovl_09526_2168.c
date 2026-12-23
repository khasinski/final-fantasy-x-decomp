/* EE Battle-Effect Overlay: group 0x11, file 09526 (0x01B02168..0x01B021D4)
 * Shared with: 09431 (0x01B1A2D0..0x01B1A33C)
 * .text: 1 function (108 bytes)
 */
#include "common.h"

extern u8 D_01B00A80[];
void jecht_beam_motion_task(void *);
void EgoTask_init(void *m);
void EgoTaskTag_push_back(void *m);

void jecht_beam_motion_start(u8 *a0, int a1)
{
    void *m[4];

    m[0] = a0;
    m[1] = jecht_beam_motion_task;
    m[2] = a0;
    EgoTask_init(m);
    m[0] = D_01B00A80;
    m[1] = a0;
    EgoTaskTag_push_back(m);
    *(int *)(a0 + 0x3C) = a1;
    *(int *)(a0 + 0x30) = 0;
    *(int *)(a0 + 0x18) = 0;
}
