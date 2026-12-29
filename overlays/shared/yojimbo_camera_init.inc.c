/* Shared by the long (09474) and the short (09644) Yojimbo summon. */
void yojimbo_summon_camera_init(void)
{
    YojimboWork *w = g_scene;
    EffectCamera *camera;

    effect_camera_init(0);
    camera = effect_camera_get_slot(0);
    camera->useTransform = 1;
    sceVu0UnitMatrix(camera);
    sceVu0RotMatrixY(camera, camera, w->yaw);
    copy_vec(&camera->transform.q[3], &w->yunaPosition);
}
