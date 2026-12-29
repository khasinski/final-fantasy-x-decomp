/* One function shared by containers 09607, 09656: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(void)
{
    ParticleScene9607 *scene = SHARED_S1;
    ParticleMeshTransform *obj;

    SHARED_S2(0);
    obj = SHARED_S3(0);
    obj->active = 1;
    sceVu0UnitMatrix(obj->matrix);
    sceVu0RotMatrixY(obj->matrix, obj->matrix, scene->heading);
    MMI_COPY_VEC_A3(obj->matrix[3], scene->start);
}
