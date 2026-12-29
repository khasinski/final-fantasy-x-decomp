#include "shared/script/effect_script.h"
#include "scene.h"
#include "shared/battle/resident_api.h"

extern s32 effect_target_get_chr_id(s32);
extern s32 MsEffectChrMotionSync(unsigned char);

void effect_allies_motion_sync_wait(EffectScript *command) {
    s32 n;
    u8 *list;
    u8 self;
    s32 done = 1;
    s32 i;

    list = MsGetBattleList(9, &n);
    self = effect_target_get_chr_id(-1);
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
