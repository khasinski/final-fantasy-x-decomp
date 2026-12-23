    int old;

    if (id >= 4) {
        printf(g_msg_illegal_camera_no, id);
        effect_debug_error_screen(15, g_kacam_file_name, 384);
    }
    old = g_active_camera_index;
    g_active_camera_index = id;
    get_slot(old)->active = 0;
    get_slot(id)->active = 1;
    return old;
