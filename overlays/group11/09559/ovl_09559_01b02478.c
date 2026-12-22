/* Overlay 09559: rank 321 control array initializer (0x01B02478..0x01B02570). */
#include "scene_camera.h"
#include "externs.h"

extern SceneCamera D_01B0BB10[3];

int MsEffectCameraGet(int, int, int);
void MsBattleSpecialCameraPause(int);
int MsCameraResetMove(int, int);
void func_01B02D10(SceneCamera *);

void effect_camera_init_prio8(void) {
    int i;
    SceneCamera *c;

    D_01B0BAFC = MsEffectCameraGet(8, 0, 7);
    MsBattleSpecialCameraPause(1);
    MsCameraResetMove(D_01B0BAFC, 0);
    MsCameraResetMove(D_01B0BAFC, 1);

    c = D_01B0BB10;
    for (i = 2; i >= 0; i--, c++) {
        c->mode = 0;
        c->targetSelect = 0;
        c->useMatrix = 0;
        c->active = 0;
        c->eye[3] = 1.0f;
        c->ref[3] = 1.0f;
        func_01B02D10(c);
        c->pitch = 0.0f;
        c->yaw = 0.0f;
        c->roll = 0.0f;
        c->eye[0] = 0.0f;
        c->eye[1] = 0.0f;
        c->eye[2] = 0.0f;
        c->ref[0] = 0.0f;
        c->ref[1] = 0.0f;
        c->ref[2] = 0.0f;
        c->screenDepth = 1024.0f;
    }

    D_01B0BB00 = 0;
    D_01B0C7C0 = -1;
}
