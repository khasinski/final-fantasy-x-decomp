#include "common.h"
#include "externs.h"


extern void ChN_DataDispose(s32, s32);
extern void ChN_DisposeSystemMGRP(s32, s32);
extern void effect_clear_screen_offset(void *);
extern void EgoNode_detach(void *);

s32 jecht_shot_cleanup(void)
{
    void *m0;
    void *m1;
    void *m2;
    void *m3;

    m0 = D_01B015B0;
    func_01B0DF60(&m0);
    m1 = D_01B015B0;
    func_01B0DE58(&m1);
    m2 = D_01B00C10;
    EgoNode_detach(&m2);
    m3 = D_01B00C10;
    effect_clear_screen_offset(&m3);
    ChN_DataDispose(0x301E, 0);
    ChN_DisposeSystemMGRP(0x301E, 1);
    return 0;
}
