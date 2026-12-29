/* One function shared by containers 09356, 09554; the includer declares the types and externs. */
void thrust_kick_eject_spin_phase1(W3Task *t)
{
    int tgt = g_RcefMainCtx.targets[0];
    int hnd;
    float ang;
    float p[4];
    float m[16];

    hnd = rcefGetChrElemNo(tgt, 6);
    if (g_target_motion_frame < 20) {
        ang = rcefLerp(2, 0.0f, 3.1415927f, (float)g_target_motion_frame / 20.0f);
    } else {
        ang = 3.1415927f;
    }
    p[0] = 0;
    p[1] = rcefGetChrDir(tgt);
    p[2] = ang;
    rcefCalcChrElemRotMatrix(tgt, hnd, g_target_base_mtx, p);
    VEC3_ADD(g_target_base_mtx + 48, g_target_base_mtx + 48, g_target_offset);
    VEC3_ADD(g_target_offset, g_target_offset, g_target_velocity);
    VEC3_ADD(g_target_velocity, g_target_velocity, g_target_accel);
    rcefSetChrBaseMatrix(tgt, (float *)g_target_base_mtx, 0);
    g_target_motion_frame++;
    if (g_target_motion_frame >= 21) {
        int caster = g_RcefMainCtx.caster;

        rcefSetDamage(tgt, 28);
        g_target_offset[1] -= g_target_scale[1] * 4.0f;
        g_target_motion_frame = 0;
        rcefBlurStart(2, 64, 30);
        rcefGetChrMatrixOpt(caster, 0, m);
        VEC3_SCALE(g_target_velocity, m + 8, -100.0f);
        g_target_accel[0] = g_target_accel[1] = g_target_accel[2] = g_target_accel[3] = 0;
        rcefPlaySeIfCueIdle(1);
        rcefTaskSetSeq(t, thrust_kick_eject_spin_phase2);
    }
}
