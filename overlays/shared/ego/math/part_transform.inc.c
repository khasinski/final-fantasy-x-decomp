/* Shared by the early and later EgoNdPart visitors. Both compile at
 * -O0, so keep the matrix updates in the visitor's stack frame. */
    g_pppChrScale.x = 1.0f;
    g_pppChrScale.y = 1.0f;
    g_pppChrScale.z = 1.0f;
    g_pppChrScale.w = 1.0f;
#ifdef FFX_EFFECT_JP_060
    sceVu0CopyVector(&o->particle.early.pose.position, &o->transform->worldMatrix[3]);
    o->particle.early.pose.angles[0] = o->transform->rot.x;
    o->particle.early.pose.angles[1] = o->transform->rot.y;
    o->particle.early.pose.angles[2] = o->transform->rot.z;
#endif
    sceVu0CopyVector(&scl, &o->scale);
    sceVu0CopyMatrix(g_pppWorldMatrix, o->transform->worldMatrix);
    sceVu0ScaleVector(&g_pppWorldMatrix[0], &g_pppWorldMatrix[0], scl.x);
    sceVu0ScaleVector(&g_pppWorldMatrix[1], &g_pppWorldMatrix[1], scl.y);
    sceVu0ScaleVector(&g_pppWorldMatrix[2], &g_pppWorldMatrix[2], scl.z);
    ego_vec3_scale(&scl, &scl, o->transform->scale.w);
    sceVu0MulVector(&scl, &scl, &o->transform->scale);
    scl.w = 1.0f;
#ifdef FFX_EFFECT_JP_060
    sceVu0CopyVector(o->particle.early.pose.scale, &scl);
#else
    sceVu0CopyVector(o->particle.pose.scale, &scl);
#endif
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_pppPacketPtr = g_ego_packet_ptr;
