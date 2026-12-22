#include "p6_overlay.h"

typedef struct {
    u8 pad00[0x18];
    int state;
} EgoEffInit9190;

extern EgoNode D_01B00A80;
extern void func_01B022F8(void *);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);

void func_01B02B18(EgoEffInit9190 *eff)
{
    void *msg[3];

    msg[0] = eff;
    msg[1] = (void *)func_01B022F8;
    msg[2] = eff;
    EgoTask_init(msg);

    msg[0] = &D_01B00A80;
    msg[1] = eff;
    EgoTaskTag_push_back(msg);

    eff->state = 0;
}
