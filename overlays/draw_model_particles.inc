    particle = scene->emitter.particles;
    for (i = 0; i < 18; i++, particle++) {
        entry = MESH_MODEL_ENTRY(MESH_MODEL_TABLE, i + MESH_FIRST_MODEL);
        sceVu0UnitMatrix(&mtx[0][0]);
        MESH_ROTATE(&mtx[0][0], particle->angles);
        sceVu0MulMatrix(&mtx[0][0], scene->emitter.matrix[0], &mtx[0][0]);
        /* Compensate for rotation about the mesh centroid before applying displacement. */
        sceVu0ApplyMatrix(rotatedCenter, &mtx[0][0], particle->offset);
        sceVu0ApplyMatrix(mtx[3], scene->emitter.matrix[0], particle->offset);

        OVL_SUB_XYZ_SRC_FIRST(mtx[3], mtx[3], rotatedCenter);

        sceVu0ScaleVectorXYZ(mtx[3], mtx[3], 0.045f);

        VU0_ADD_XYZ_SRC_FIRST(mtx[3], mtx[3], scene->emitter.position);

        displacement = particle->position;
        VU0_ADD_XYZ_SRC_FIRST(mtx[3], mtx[3], displacement);

        MESH_SCALE(&mtx[0][0], 0.045f);
        MESH_DRAW(entry->model, &mtx[0][0]);
    }
