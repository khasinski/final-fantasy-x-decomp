    particle = scene->emitter.particles;
    for (i = 0; i < 18; i++, particle++) {
        entry = MESH_MODEL_ENTRY(MESH_MODEL_TABLE, i + MESH_FIRST_MODEL);
        sceVu0UnitMatrix(&mtx[0][0]);
        MESH_ROTATE(&mtx[0][0], particle->angles);
        sceVu0MulMatrix(&mtx[0][0], scene->emitter.matrix[0], &mtx[0][0]);
        /* Compensate for rotation about the mesh centroid before applying displacement. */
        sceVu0ApplyMatrix(rotatedCenter, &mtx[0][0], particle->offset);
        sceVu0ApplyMatrix(mtx[3], scene->emitter.matrix[0], particle->offset);

        __asm__ volatile("lqc2 $vf1, 0(%0)" : : "r"(mtx[3]) : "memory");
        __asm__ volatile("lqc2 $vf2, 0(%0)" : : "r"(rotatedCenter) : "memory");
        __asm__ volatile("vsub.xyz $vf1, $vf1, $vf2");
        __asm__ volatile("sqc2 $vf1, 0(%0)" : : "r"(mtx[3]) : "memory");

        sceVu0ScaleVectorXYZ(mtx[3], mtx[3], 0.045f);

        __asm__ volatile("lqc2 $vf1, 0(%0)" : : "r"(mtx[3]) : "memory");
        __asm__ volatile("lqc2 $vf2, 0(%0)" : : "r"(scene->emitter.position) : "memory");
        __asm__ volatile("vadd.xyz $vf1, $vf1, $vf2");
        __asm__ volatile("sqc2 $vf1, 0(%0)" : : "r"(mtx[3]) : "memory");

        displacement = particle->position;
        __asm__ volatile("lqc2 $vf1, 0(%0)" : : "r"(mtx[3]) : "memory");
        __asm__ volatile("lqc2 $vf2, 0(%0)" : : "r"(displacement) : "memory");
        __asm__ volatile("vadd.xyz $vf1, $vf1, $vf2");
        __asm__ volatile("sqc2 $vf1, 0(%0)" : : "r"(mtx[3]) : "memory");

        MESH_SCALE(&mtx[0][0], 0.045f);
        MESH_DRAW(entry->model, &mtx[0][0]);
    }
