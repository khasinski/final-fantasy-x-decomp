    EgoStdMat *target = args->target;

    EgoAttachNode(&target->node, args->parent, &g_ego_fix_mat_class);
    sceVu0CopyMatrix(target->m60, args->source->m60);
    sceVu0CopyMatrix(target->mA0, args->source->mA0);
    sceVu0CopyMatrix(target->mE0, args->source->mE0);
    copy_transform_vector(&target->scale, &args->source->scale);
