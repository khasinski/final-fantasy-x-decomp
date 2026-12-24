/* Project a scene target into screen coordinates. */
#include "screen_projection.h"
#include "effect_camera.h"
#include "vu0.h"

#include "ovl_resident.h"
void effect_target_get_pos(int a0, void *a1, int a2);
void effect_target_get_bone_pos(int a0, int a1, void *a2, void *a3);
EffectCamera *effect_camera_get_slot(int a0);
void effect_copy_screen_camera_mtx(void *a0, void *a1);
void sceVu0RotTransPers(void *dst, void *m, void *v, int a3);

void effect_project_target_to_screen(ScreenProjection *a0)
{
    float m0[16];
    float m1[16];
    float m2[16];
    float pos[4];
    int scr[4];
    int flag = 0;

    switch (a0->mode) {
    case 0:
        break;
    case 1:
        effect_target_get_pos(a0->actor, pos, a0->target);
        flag = 1;
        break;
    case 2:
        effect_target_get_bone_pos(a0->actor, a0->target, 0, pos);
        flag = 1;
        break;
    case 3:
        effect_target_get_bone_pos(a0->actor, a0->target, a0->offset, pos);
        flag = 1;
        break;
    case 4: {
        EffectCamera *p = effect_camera_get_slot(a0->target);
        if (p->useTransform == 0) {
            MMI_COPY_VEC_A3(pos, &p->target);
        } else {
            sceVu0ApplyMatrix(pos, p, &p->target);
        }
        flag = 1;
        break;
    }
    case 5:
        a0->project(a0);
        break;
    }

    if (flag == 1) {
        effect_copy_screen_camera_mtx(m1, m2);
        sceVu0MulMatrix(m0, m1, m2);
        sceVu0RotTransPers(scr, m0, pos, 0);
        a0->screenX = (scr[0] >> 4) - 0x700;
        a0->screenY = (scr[1] >> 4) - 0x730;
    }
}
