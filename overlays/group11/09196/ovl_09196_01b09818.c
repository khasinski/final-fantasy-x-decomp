#include "common.h"

typedef struct Ovl09196Work32C0 {
    u8 pad00[0x2A00];
    u8 f2A00[0x18];
    s32 w2A18;
    float f2A1C;
    float f2A20;
} Ovl09196Work32C0;

extern u8 D_01B00B18[];
extern u8 anima_summon_scene_task[];

void EgoTask_init(void *);
void EgoTaskTag_push_back(void *);

void anima_summon_scene_start(Ovl09196Work32C0 *a0)
{
    void *args[3];

    args[0] = a0->f2A00;
    args[1] = anima_summon_scene_task;
    args[2] = a0;
    EgoTask_init(args);

    args[0] = D_01B00B18;
    args[1] = a0->f2A00;
    EgoTaskTag_push_back(args);

    a0->w2A18 = 0;
    a0->f2A1C = a0->f2A20 = 0.0f;
}
