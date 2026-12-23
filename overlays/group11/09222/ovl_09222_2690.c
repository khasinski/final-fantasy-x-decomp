#include "common.h"

typedef struct {
    void *p00;
    void *p04;
    void *p08;
} Arg12;

extern u8 D_01B007E0[];
extern u8 D_01B016C0[];
extern s16 D_01B016D8;
extern u8 D_01B02588[];

extern void EgoTask_init(Arg12 *);
extern void EgoTaskTag_push_back(Arg12 *);

void ego_effect_start_task_clear_frame(void)
{
    Arg12 arg;

    arg.p00 = D_01B016C0;
    arg.p04 = D_01B02588;
    arg.p08 = 0;
    EgoTask_init(&arg);
    arg.p00 = D_01B007E0;
    arg.p04 = D_01B016C0;
    EgoTaskTag_push_back(&arg);
    D_01B016D8 = 0;
}
