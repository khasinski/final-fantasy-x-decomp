#include "effect_script.h"
#include "scene.h"
#include "ovl_resident.h"

extern s32 func_01B030D8(s32);
extern s32 MsEffectChrMotionSync(unsigned char);

void func_01B02EC0(EffectScript *command) {
    s32 n;
    u8 *list;
    u8 self;
    s32 done = 1;
    s32 i;

    list = MsGetBattleList(9, &n);
    self = func_01B030D8(-1);
    for (i = 0; i < n; i++) {
        u8 c = list[i];
        if (c != self && MsEffectChrMotionSync(c) != 0) {
            done = 0;
        }
    }
    if (done == 1) {
        command->state = EFFECT_SCRIPT_RUNNING;
    }
}
