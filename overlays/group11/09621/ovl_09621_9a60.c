#include "common.h"

extern u8 D_01B00B80[];
extern u8 jecht_shot_scene_task[];

extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);

void jecht_shot_scene_start(u8 *s0, s32 s2, s32 s1)
{
    struct {
        void *a;
        void *b;
        void *c;
    } m;

    m.a = s0;
    m.b = jecht_shot_scene_task;
    m.c = s0;
    EgoTask_init(&m);
    m.a = D_01B00B80;
    m.b = s0;
    EgoTaskTag_push_back(&m);
    *(s32 *)(s0 + 0x1400) = s1;
    *(s32 *)(s0 + 0x570) = s2;
    *(s32 *)(s0 + 0x1C) = 0;
    *(s32 *)(s0 + 0x18) = 0;
}
