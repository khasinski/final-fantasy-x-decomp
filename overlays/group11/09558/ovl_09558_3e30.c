#include "scene.h"

typedef struct {
    void *a0;
    void *a1;
    void *a2;
    void *a3;
} Msg3E30_09558_3e30;

extern u8 D_01B00B80[];
extern void EgoTask_init(Msg3E30_09558_3e30 *);
extern void EgoTaskTag_push_back(Msg3E30_09558_3e30 *);

void passado_mindy_anim_start(Animation *a0, CharacterNode *a1)
{
    Msg3E30_09558_3e30 m;

    m.a0 = a0;
    m.a1 = passado_mindy_anim_task;
    m.a2 = a0;
    EgoTask_init(&m);

    m.a0 = D_01B00B80;
    m.a1 = a0;
    EgoTaskTag_push_back(&m);

    a0->source = a1;
    a0->state = 0;
}
