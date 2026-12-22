    int old;

    if (id >= 4) {
        func_002EF240(D_01B0AE30, id);
        effect_debug_error_screen(15, D_01B0AE10, 384);
    }
    old = D_01B0B420;
    D_01B0B420 = id;
    get_slot(old)->active = 0;
    get_slot(id)->active = 1;
    return old;
