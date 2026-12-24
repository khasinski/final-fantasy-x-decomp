#include "battle_effect_init.h"

void dark_anima_summon_battle_effect_init(EgoCamMatInit *command)
{
    EgoCamMat *cam = command->cam;

    ego_ivec_init(&cam->rotation, 0);
    ego_vec_init(&cam->scale, 0);
    ego_vec_init(&cam->position, 0);
    init_cam_mat_base(command);
    append_child(&cam->base.node, &cam->rotation.node);
    append_child(&cam->base.node, &cam->scale.node);
    append_child(&cam->base.node, &cam->position.node);
    OVL_STORE_UNIT_W_ONE(&cam->rotation.v, &cam->scale.v, &cam->position.v);

    cam->flags = 0;
    cam->target = command->target;
    cam->targetOffset = command->targetOffset;
    cam->eye = command->eye;
    cam->eyeOffset = command->eyeOffset;
    MsBattleSpecialCameraPause(1);
    cam->id = MsEffectCameraGet(1, 0, 7);
    MsCameraResetMove(cam->id, 0);
    MsCameraResetMove(cam->id, 1);

    command->cam->base.node.klass = &g_ego_cam_mat_class;
}
