#include "p8_motion.h"
#include "p9_vm.h"
#include "three_pass_mesh_state.h"
#include "vu0.h"

extern s32 D_01B00D54;
extern P9Vm D_01B0BF90;
extern P9Vm D_01B0BFF0;
extern P8Motion D_01B0C050;
extern P8Motion D_01B0C070;
extern P8Motion D_01B0C090;
extern MeshEffect09630 *D_01B0C0B0;
extern s32 D_01B0C0B4;

extern void func_01B08A50(void);
extern s32 func_01B0AC78(P9Vm *);
extern int func_01B06848(P8Motion *);
extern void func_01B09278(void);
extern void func_01B0B2D0(P8Fade *, s32, s32, float, float);
extern void func_01B03908(void);
extern void func_01B073E8(void *);

void func_01B034A0(void *s2) {
    MeshEffect09630 *s1 = D_01B0C0B0;
    s32 s0;

    func_01B08A50();
    D_01B00D54 = D_01B0C0B4;
    s0 = func_01B0AC78(&D_01B0BF90);
    func_01B0AC78(&D_01B0BFF0);
    if (s0 == 0) {
        MMI_COPY_LQ_A3(s1->transforms[0].r[3].f, s1->poses[0].position.f);
        MMI_COPY_SQ_A3(s1->transforms[0].r[3].f);
        MMI_COPY_LQ_A3(s1->transforms[1].r[3].f, s1->poses[1].position.f);
        MMI_COPY_SQ_A3(s1->transforms[1].r[3].f);
        MMI_COPY_LQ_A3(s1->transforms[2].r[3].f, s1->poses[2].position.f);
        MMI_COPY_SQ_A3(s1->transforms[2].r[3].f);
        func_01B06848(&D_01B0C050);
        func_01B06848(&D_01B0C070);
        func_01B06848(&D_01B0C090);
        func_01B09278();
    } else {
        func_01B0B2D0(&s1->fades[1], 1, 0, 0.5f, 1.0f);
        s1->finished = 1;
        func_01B03908();
        func_01B073E8(s2);
    }
}
