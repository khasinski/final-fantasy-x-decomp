/* One function shared by containers 09194, 09647: the includer defines SHARED_FN and declares the types and externs. */
void SHARED_FN(TaskCtx5008 *s7) {
    void *msg[10];
    void *m3[1];
    Obj5008 *s6 = s7->obj;

    if (g_update_paused == 0) {
    if (s6->f2C94 != 0) {
        s6->fE78 -= 0.04f;
        if (s6->fE78 < 0.0f) {
            s6->fE78 = 0.0f;
        }
    }

    {
    s32 state = s6->f2C8C;
    if (state == 1) {
        s6->f2C98 += (1.0f / 30.0f);
        if (s6->f2C98 >= s6->f2C9C) {
            if (s6->f2C94 >= 5) {
                MsSetDamage(g_caster_id, -5, 0);
            }
            if (s6->f460[s6->f2C94][3] > 0.0f) {
                Obj5008 *b30;

                msg[0] = &BASE30(s6, s6->f2C94)->f27A0[0];
                msg[1] = g_scene_root;
                EgoVec_init(msg);

                sceVu0CopyVector(BASE30(s6, s6->f2C94)->f27A0[0].vec20, s6->f460[s6->f2C94]);
                BASE30(s6, s6->f2C94)->f27A0[0].vec20[3] = 1.0f;

                msg[0] = &BASE30(s6, s6->f2C94)->fEA0[0];
                msg[1] = g_scene_root;
                EgoVec_init(msg);

                BASE30(s6, s6->f2C94)->fEA0[0].vec20[0] = 1.0f;
                BASE30(s6, s6->f2C94)->fEA0[0].vec20[1] = 1.0f;
                BASE30(s6, s6->f2C94)->fEA0[0].vec20[2] = 1.0f;

                if (g_target_model_kind == state) {
                    float f = frnd() - 1.0f;
                    register s32 idx __asm__("$3") = s6->f2C94; /* DEBT(REG): pin to match ee-gcc register allocation */
                    float c1 = 0.4f;
                    float c2 = 0.2f;
                    register void *p0 __asm__("$4"); /* DEBT(REG): pin to match ee-gcc register allocation */
                    void *a1;
                    void *a2;
                    void *a3;
                    void *t0;
                    Obj5008 *b30_2;
                    void **m;
                    f = f * c1;
                    f = f + c2;
                    p0 = &BASE150(s6, idx)->f1080[0];
                    msg[4] = p0;
                    b30_2 = BASE30(s6, idx);
                    m = &msg[4];
                    b30_2->fEA0[0].vec20[3] = f;
                    ((AliasP5008 *)&m[1])->p = g_scene_root;
                    a3 = &b30_2->f27A0[0];
                    a2 = g_root_mat;
                    ((AliasP5008 *)&m[2])->p = a2;
                    t0 = &b30_2->fEA0[0];
                    msg[7] = a3;
                    a1 = g_root_rot;
                    m[4] = a1;
                    msg[9] = t0;
                    EgoStdMat_init(m);

                    {
                        s32 idx2 = s6->f2C94;
                        void *mtx = &BASE150(s6, idx2)->f1080[0];
                        msg[0] = &BASE100(s6, idx2)->f1DA0[0];
                        msg[1] = g_effect_root;
                        msg[2] = mtx;
                        msg[3] = g_particle_cfg;
                        msg[4] = g_particle_heap_mgr;
                        msg[5] = (void *)4;
                        EgoNdPart_init(msg);
                    }
                } else {
                    Obj5008 *b30_2;
                    float f;
                    s32 idx;

                    BASE30(s6, s6->f2C94)->f27A0[0].vec20[1] -= 1.0f;
                    f = (frnd() - 1.0f) * 0.2f + 0.1f;
                    idx = s6->f2C94;

                    b30_2 = BASE30(s6, idx);
                    msg[0] = &BASE150(s6, idx)->f1080[0];
                    b30_2->fEA0[0].vec20[3] = f;
                    msg[1] = g_scene_root;
                    msg[2] = g_root_mat;
                    msg[3] = &b30_2->f27A0[0];
                    msg[4] = g_root_rot;
                    msg[5] = &b30_2->fEA0[0];
                    EgoStdMat_init(msg);

                    {
                        s32 idx2 = s6->f2C94;
                        void *mtx = &BASE150(s6, idx2)->f1080[0];
                        msg[0] = &BASE100(s6, idx2)->f1DA0[0];
                        msg[1] = g_effect_root;
                        msg[2] = mtx;
                        msg[3] = g_particle_cfg;
                        msg[4] = g_particle_heap_mgr;
                        msg[5] = (void *)1;
                        EgoNdPart_init(msg);
                    }
                }
            }

            if (s6->f2C94 == 0) {
                msg[0] = g_hit_ses;
                msg[1] = g_scene_root;
                msg[2] = g_root_mat;
                msg[3] = g_target_center;
                msg[4] = g_effect_oef2;
                msg[5] = (void *)3;
                EgoSe_init(msg);

                msg[0] = g_hit_ses;
                msg[1] = 0;
                EgoSe_start_thunk(msg);

                msg[0] = g_hit_ses + 0x38;
                msg[1] = g_scene_root;
                msg[2] = g_root_mat;
                msg[3] = g_target_center;
                msg[4] = g_effect_oef2;
                msg[5] = (void *)4;
                EgoSe_init(msg);

                msg[0] = g_hit_ses + 0x38;
                msg[1] = 0;
                EgoSe_start_thunk(msg);
            }

            s6->f2C94++;
            if (s6->f2C94 >= 10) {
                m3[0] = s7->task;
                EgoListItm_unlink(m3);
            }
            s6->f2C9C += 0.1f;
        }
    }
    }
    }
}
