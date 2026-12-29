/* Project a scene target into screen coordinates. */
#include "shared/draw/screen/screen_projection.h"
#include "shared/camera/effect_camera.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"
void sceVu0RotTransPers(void *dst, void *m, void *v, int flag);

void effect_project_target_to_screen(ScreenProjection *projection)
{
    float worldScreen[16];
    float screen[16];
    float camera[16];
    float pos[4];
    int xy[4];
    int found = 0;

    switch (projection->mode) {
    case 0:
        break;
    case 1:
        effect_target_get_pos(projection->actor, pos, projection->target);
        found = 1;
        break;
    case 2:
        effect_target_get_bone_pos(projection->actor, projection->target, 0, pos);
        found = 1;
        break;
    case 3:
        effect_target_get_bone_pos(projection->actor, projection->target, projection->offset, pos);
        found = 1;
        break;
    case 4: {
        EffectCamera *p = effect_camera_get_slot(projection->target);
        if (p->useTransform == 0) {
            MMI_COPY_VEC_A3(pos, &p->target);
        } else {
            sceVu0ApplyMatrix(pos, p, &p->target);
        }
        found = 1;
        break;
    }
    case 5:
        projection->project(projection);
        break;
    }

    if (found == 1) {
        effect_copy_screen_camera_mtx(screen, camera);
        sceVu0MulMatrix(worldScreen, screen, camera);
        sceVu0RotTransPers(xy, worldScreen, pos, 0);
        projection->screenX = (xy[0] >> 4) - 0x700;
        projection->screenY = (xy[1] >> 4) - 0x730;
    }
}
