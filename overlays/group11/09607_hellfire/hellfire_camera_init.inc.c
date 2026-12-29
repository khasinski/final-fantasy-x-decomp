/* One function shared by containers 09607, 09656; the includer declares the types and externs. */
void hellfire_camera_init(void)
{
    ParticleScene9607 *scene = g_scene_work;
    ParticleMeshTransform *obj;

    effect_camera_init(0);
    obj = effect_camera_get_slot(0);
    obj->active = 1;
    sceVu0UnitMatrix(obj->matrix);
    sceVu0RotMatrixY(obj->matrix, obj->matrix, scene->heading);
    MMI_COPY_VEC_A3(obj->matrix[3], scene->start);
}
