/* The place of the reaper in front of the target, on the line from the target to the caster, or along the target's own axis
 * when both stand on the same side. Camera scripts read the distances and the place. Shared by 09232 and 09734: the includer declares the types and externs. */
void doom_compute_anchor_pos(float *anchor, void *target) {
    float root[16];
    float rootPosition[4];
    float direction[4];
    float optPosition[4];
    float offset[4];
    float mapCenter[4];
    float targetPosition[4];
    float casterPosition[4];
    s32 side[2];
    float thickness;

    Ch_GetRootGlobalMatrix(target, root);
    sceVu0CopyVector(rootPosition, &root[12]);
    side[0] = effect_chr_get_team_side(g_caster_id);
    side[1] = effect_chr_get_team_side(g_target_id);
    if (side[0] == 1 && side[1] == 1) {
        sceVu0CopyVector(direction, &root[8]);
        sceVu0Normalize(direction, direction);
        sceVu0ScaleVectorXYZ(direction, direction, -1.0f);
    } else if (side[0] == 0 && side[1] == 0) {
        sceVu0CopyVector(direction, &root[8]);
        sceVu0Normalize(direction, direction);
        sceVu0ScaleVectorXYZ(direction, direction, -1.0f);
    } else {
        MsGetChrPos(g_target_id, targetPosition);
        MsGetChrPos(g_caster_id, casterPosition);
        sceVu0SubVector(direction, casterPosition, targetPosition);
        sceVu0Normalize(direction, direction);
    }
    thickness = doom_get_target_thickness(g_target_id) + g_target_thickness_bias;
    Ch_GetFixHeight(target);
    Ch_OptposGet(target, 16, optPosition);
    sceVu0ScaleVectorXYZ(offset, direction, thickness + g_reaper_target_distance);
    sceVu0AddVector(anchor, rootPosition, offset);
    MsGetMapCenter(mapCenter);
    anchor[1] += g_reaper_anchor_offset_y;
    MsEffectSetCameraBufFloat(0, g_reaper_target_distance);
    MsEffectSetCameraBufFloat(1, thickness);
    MsEffectSetCameraBufFloat(2, anchor[0]);
    MsEffectSetCameraBufFloat(3, anchor[1]);
    MsEffectSetCameraBufFloat(4, anchor[2]);
}
