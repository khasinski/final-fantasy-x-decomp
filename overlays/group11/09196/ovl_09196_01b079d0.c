#include "common.h"

typedef struct Work79D0 {
    u8 pad00[0x18];
    float f18;          /* 0x18 */
    float f1C;          /* 0x1C */
} Work79D0;

extern u8 D_01B00B00[];
extern int D_01B00B2C;

void anima_summon_camera_task(void *);
void EgoTask_init(void *);
void EgoTaskTag_push_back(void *);

void anima_summon_camera_start(Work79D0 *w)
{
    void *m[3];

    m[0] = w;
    m[1] = (void *)anima_summon_camera_task;
    m[2] = w;
    EgoTask_init(m);

    m[0] = D_01B00B00;
    m[1] = w;
    EgoTaskTag_push_back(m);

    {
        float z = 0.0f;
        w->f1C = z;
        w->f18 = z;
    }
    D_01B00B2C = 0;
}
