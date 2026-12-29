/* One function shared by containers 09351, 09649; the includer declares the types and externs. */
void hellfire_face_map_center(void)
{
    Vec4Q v0;
    Vec4Q v1;
    Vec4Q v2;
    float ang;

    effect_target_get_pos(-1, &v0, 0);
    effect_get_map_center(&v1);
    vec3_dir_to_pitch_yaw(&v2, &v0, &v1);
    ang = -v2.f[1] + 1.5707964f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    v2.f[1] = ang;
    MsSetChrTargetDir(effect_target_get_chr_id(-1), 1, v2.f[1]);
}
