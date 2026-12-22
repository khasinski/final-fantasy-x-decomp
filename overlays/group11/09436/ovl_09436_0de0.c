#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern s32 D_01B00748[];

extern void effect_target_get_pos(s32, void *, s32);
extern void func_01B01160(void);
extern void func_01B01288(void);
extern void func_01B01368(void);
extern void func_01B01450(void);

void func_01B00DE0(void) {
    u8 *base = D_01BD9FC0;
    u8 *s;
    s32 id;
    s32 *p;
    s32 res;
    s32 idx;

    s = base + 0x1C0000;
    D_01B09358 = s;
    effect_target_get_pos(-1, s + 0xF70, 0);
    id = MsGetBattleScene();
    res = -1;
    p = D_01B00748;
    idx = 0;
    while (*p != -1) {
        if (*p == id) {
            res = idx;
            break;
        }
        p++;
        idx++;
    }
    *(s32 *)(s + 0x54C4) = res;
    func_01B01160();
    func_01B01288();
    func_01B01368();
    func_01B01450();
    MsEffectSetCameraBuf(0, effect_target_get_chr_id(*(s32 *)(s + 0x54A4)));
    MsEffectSetCameraBuf(1, *(s32 *)(s + 0x54A8));
    MsEffectSetCameraBuf(2, *(s32 *)(s + 0x54B0));
    MsEffectSetCameraBuf(3, *(s32 *)(s + 0x54B4));
}
