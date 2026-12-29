/* Project a scene target into screen coordinates. */
#include "shared/draw/screen/screen_projection.h"
#include "shared/camera/effect_camera.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
void effect_target_get_pos(int idx, void *pos, int mode);
void effect_target_get_bone_pos(int idx, int bone, void *offset, void *out);
EffectCamera *effect_camera_get_slot(int id);
void effect_copy_screen_camera_mtx(void *screen, void *camera);
void sceVu0RotTransPers(void *dst, void *matrix, void *src, int integerDepth);

void effect_project_target_to_screen(ScreenProjection *proj)
{
    float view_screen[16];
    float screen_mtx[16];
    float camera_mtx[16];
    float pos[4];
    int scr[4];
    int flag = 0;

    switch (proj->mode) {
    case 0:
        break;
    case 1:
        effect_target_get_pos(proj->actor, pos, proj->target);
        flag = 1;
        break;
    case 2:
        effect_target_get_bone_pos(proj->actor, proj->target, 0, pos);
        flag = 1;
        break;
    case 3:
        effect_target_get_bone_pos(proj->actor, proj->target, proj->offset, pos);
        flag = 1;
        break;
    case 4: {
        EffectCamera *p = effect_camera_get_slot(proj->target);
        if (p->useTransform == 0) {
            MMI_COPY_VEC_A3(pos, &p->target);
        } else {
            sceVu0ApplyMatrix(pos, p, &p->target);
        }
        flag = 1;
        break;
    }
    case 5:
        proj->project(proj);
        break;
    }

    if (flag == 1) {
        effect_copy_screen_camera_mtx(screen_mtx, camera_mtx);
        sceVu0MulMatrix(view_screen, screen_mtx, camera_mtx);
        sceVu0RotTransPers(scr, view_screen, pos, 0);
        proj->screenX = (scr[0] >> 4) - 0x700;
        proj->screenY = (scr[1] >> 4) - 0x730;
    }
}
