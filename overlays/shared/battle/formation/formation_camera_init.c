/* Overlay 09559: rank 321 control array initializer (0x01B02478..0x01B02570). */
#include "shared/camera/scene_camera.h"
#include "formation_camera_state.h"

extern SceneCamera g_scene_cameras[3];

int MsEffectCameraGet(int, u32, int);
void MsBattleSpecialCameraPause(int);
int MsCameraResetMove(int, int);
void effect_camera_reset_tracks(SceneCamera *);

void effect_camera_init_prio8(int unused) {
    int i;
    SceneCamera *c;

    g_effect_camera_id = MsEffectCameraGet(8, 0, 7);
    MsBattleSpecialCameraPause(1);
    MsCameraResetMove(g_effect_camera_id, 0);
    MsCameraResetMove(g_effect_camera_id, 1);

    c = g_scene_cameras;
    for (i = 2; i >= 0; i--, c++) {
        c->mode = 0;
        c->targetSelect = 0;
        c->useMatrix = 0;
        c->active = 0;
        c->eye[3] = 1.0f;
        c->ref[3] = 1.0f;
        effect_camera_reset_tracks(c);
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

    g_active_camera_index = 0;
    g_camera_edit_last_key = -1;
}
