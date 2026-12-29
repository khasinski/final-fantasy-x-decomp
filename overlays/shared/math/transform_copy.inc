    EgoStdMat *target = args->target;

    EgoAttachNode(&target->node, args->parent, &g_ego_fix_mat_class);
    sceVu0CopyMatrix(target->localRotation, args->source->localRotation);
    sceVu0CopyMatrix(target->worldMatrix, args->source->worldMatrix);
    sceVu0CopyMatrix(target->worldRotation, args->source->worldRotation);
    copy_transform_vector(&target->scale, &args->source->scale);
