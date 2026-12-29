/* One function shared by containers 09559, 09563; the includer declares the types and externs. */
void scene_camera_debug_edit_update(void)
{
    float mtx[16];
    float vec[4];
    float ang[4];
    float cameraPos[4];
    float mapCenter[4];
    int p0, t0, p1, t1;
    int t1_2;
    SceneCamera *cam;
    float da, dv;
    int i;

    p0 = scene_pad_get_held(0);
    t0 = scene_pad_get_trigger(0);
    p1 = scene_pad_get_held(1);
    t1 = scene_pad_get_trigger(1);

    op_num(g_msg_camera_edit_head);
    op_num(g_msg_camera_active, effect_camera_get_active_index());

    if (t1 & 0x10) {
        if (effect_camera_get_active_index() == 0) {
            effect_camera_set_active(1);
        } else {
            effect_camera_set_active(0);
        }
    }

    t1_2 = t1 & 2;
    if (t1_2) {
        if (g_camera_marker_enabled == 1) {
            g_camera_marker_enabled = 0;
        } else {
            g_camera_marker_enabled = 1;
        }
    }

    cam = scene_camera_get_slot(-1);
    if (t0 & 0x10) {
        cam->targetSelect = (cam->targetSelect + 1) & 1;
    }
    if (cam->targetSelect == 0) {
        op_num(g_msg_camera_move_eye);
    } else {
        op_num(g_msg_camera_move_ref);
    }

    if (p0 & 0x40) {
        da = 0.034906585f;
        dv = 4.0f;
    } else {
        da = 0.00087266468f;
        dv = 0.1f;
    }

    if (p1 & 0x2000) {
        wrap_angle(&cam->roll, da);
    } else if (p1 & 0x8000) {
        wrap_angle(&cam->roll, -da);
    }
    if (t1 & 0x40) {
        cam->roll = 0.0f;
    }

    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[2] = 0.0f;
    vec[3] = 1.0f;

    if (!(p0 & 4)) {
        if (!(p0 & 1)) {
            float *dst = (cam->targetSelect == 0) ? cam->eye : cam->ref;
            if (p0 & 0x2000) {
                vec[0] = -dv;
            } else if (p0 & 0x8000) {
                vec[0] = dv;
            }
            if (cam->targetSelect == 1) {
                vec[0] = -vec[0];
            }
            if (p0 & 8) {
                vec[2] = dv;
            } else if (p0 & 2) {
                vec[2] = -dv;
            }
            if (p0 & 0x1000) {
                dst[1] -= dv;
            } else if (p0 & 0x4000) {
                dst[1] += dv;
            }
            if (cam->targetSelect == 0) {
                sceVu0UnitMatrix(mtx);
                sceVu0RotMatrixY(mtx, mtx, cam->yaw);
                sceVu0ApplyMatrix(vec, mtx, vec);
            }
            dst[0] += vec[0];
            dst[1] += vec[1];
            dst[2] += vec[2];
            vec3_dir_to_pitch_yaw(ang, cam->eye, cam->ref);
            cam->pitch = ang[0];
            cam->yaw = ang[1];
        } else {
            if (p0 & 0x2000) {
                wrap_angle(&cam->yaw, da);
            } else if (p0 & 0x8000) {
                wrap_angle(&cam->yaw, -da);
            }
            if (p0 & 0x1000) {
                wrap_angle(&cam->pitch, -da);
            } else if (p0 & 0x4000) {
                wrap_angle(&cam->pitch, da);
            }
            vec[2] = -cam->dist;
            if (p0 & 8) {
                vec[2] += dv;
            } else if (p0 & 2) {
                vec[2] -= dv;
            }
            sceVu0UnitMatrix(mtx);
            sceVu0RotMatrixX(mtx, mtx, cam->pitch);
            sceVu0RotMatrixY(mtx, mtx, cam->yaw);
            mtx[12] = cam->eye[0];
            mtx[13] = cam->eye[1];
            mtx[14] = cam->eye[2];
            sceVu0ApplyMatrix(cam->ref, mtx, vec);
        }
    }

    if (p1 & 0x1000) {
        cam->screenDepth += 10.0f;
    } else if (p1 & 0x4000) {
        cam->screenDepth -= 10.0f;
    }

    if (t1 & 0x80) {
        printf(g_msg_camera_log_frame, cam->frame);
        printf(g_msg_camera_log_angles, (double)cam->pitch, (double)cam->yaw, (double)cam->roll);
        printf(g_msg_camera_log_eye, (double)cam->eye[0], (double)cam->eye[1], (double)cam->eye[2]);
        printf(g_msg_camera_log_ref, (double)cam->ref[0], (double)cam->ref[1], (double)cam->ref[2]);
        printf(g_msg_camera_log_dist, (double)cam->dist, (double)cam->screenDepth);
    } else if (t1 & 8) {
        if (g_camera_edit_last_key >= 0) {
            g_camera_edit_last_key--;
        }
    } else if (!t1_2 && (t1 & 1)) {
        if (g_camera_edit_last_key >= 0) {
            effect_camera_track_set_table(cam, 0, g_camera_edit_eyes, g_camera_edit_last_key + 1, 32);
            effect_camera_track_set_table(cam, 1, g_camera_edit_refs, g_camera_edit_last_key + 1, 32);
            effect_camera_roll_set_table(cam, g_camera_edit_rolls, g_camera_edit_last_key + 1, 32);
            effect_camera_depth_set_table(cam, g_camera_edit_depths, g_camera_edit_last_key + 1, 32);
        }
    }

    sceVu0SubVector(vec, cam->ref, cam->eye);
    cam->dist = (float)sqrt((double)(vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2]));

    op_num(g_msg_camera_angles, (double)cam->pitch, (double)cam->yaw, (double)cam->roll);
    op_num(g_msg_camera_eye, (double)cam->eye[0], (double)cam->eye[1], (double)cam->eye[2]);
    op_num(g_msg_camera_ref, (double)cam->ref[0], (double)cam->ref[1], (double)cam->ref[2]);
    op_num(g_msg_camera_dist, (double)cam->dist, (double)cam->screenDepth);

    mapCenter[0] = 0.0f;
    mapCenter[1] = 0.0f;
    mapCenter[2] = 0.0f;
    mapCenter[3] = 1.0f;
    effect_get_map_center(mapCenter);
    Cam_GetPos(g_effect_camera_id, 1, &cameraPos[0], &cameraPos[1], &cameraPos[2]);
    cameraPos[3] = 1.0f;
    cameraPos[1] = 0.0f;
    op_num(g_msg_field_len, (double)vec3_distance(mapCenter, cameraPos));

    for (i = 0; i <= g_camera_edit_last_key; i++) {
        Vec3 *p = &g_camera_edit_eyes[i];
        op_num(g_msg_camera_key_eye, (double)p->x, (double)p->y, (double)p->z, (double)g_camera_edit_rolls[i]);
        p = &g_camera_edit_refs[i];
        op_num(g_msg_camera_key_ref, (double)p->x, (double)p->y, (double)p->z, (double)g_camera_edit_depths[i]);
    }
    op_num(g_msg_camera_edit_tail);
}
