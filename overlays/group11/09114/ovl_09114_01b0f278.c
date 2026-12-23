#include "common.h"

typedef struct {
    u8 pad00[0x18];
    int f18;
    u8 pad1C[0x10];
    int f2C;
} ObjF278;

extern void ixion_summon_scene_task(void);
extern u8 D_01B00F58[];
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);

void ixion_summon_scene_start(ObjF278 *a0)
{
    void *m[4];

    m[0] = a0;
    m[1] = (void *)ixion_summon_scene_task;
    m[2] = a0;
    EgoTask_init(m);

    m[0] = D_01B00F58;
    m[1] = a0;
    EgoTaskTag_push_back(m);

    a0->f2C = 0;
    a0->f18 = 0;
}
