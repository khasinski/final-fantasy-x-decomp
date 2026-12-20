/* One function shared by containers 09607, 09656: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(void)
{
    ParticleScene9607 *scene = SHARED_S1;
    ParticleMeshTransform *obj;

    SHARED_S2(0);
    obj = SHARED_S3(0);
    obj->active = 1;
    func_002DD128(obj->matrix);
    func_002DD318(obj->matrix, obj->matrix, scene->heading);
    __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(obj->matrix[3]), "r"(scene->start) : "$7", "memory");
}
