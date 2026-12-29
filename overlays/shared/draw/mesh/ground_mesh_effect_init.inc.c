/* One function shared by containers 09316, 09317: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
int SHARED_FN(void)
{
    Arg8 a0;
    Arg4 a1;
    u8 *p;

    SHARED_S1();
    p = SHARED_S2;
    SHARED_S3 = p;
    g_packet_buf_start = p + 0x40000;
    a1.p00 = SHARED_S4;
    SHARED_S5(&a1);
    a0.p00 = &SHARED_S6;
    a0.p04 = 0;
    SHARED_S7(&a0);
    SHARED_S6.b1B = 1;
    a0.p00 = SHARED_S8;
    a0.p04 = 0;
    SHARED_S7(&a0);
    op_oef2_set2(SHARED_S9);
    SHARED_S10 = P8ParticleConfig(SHARED_S9, 0);
    _pppInitData(SHARED_S10, &g_particle_prop_ops);
    pppInitEnv(&SHARED_S11, SHARED_S10, SHARED_S12, 0x200000);
    op_oef2_tex_clut_cue_multi(SHARED_S9, 0, 1000, 2);
    op_oef2_sound_cue_multi(SHARED_S9, 0, 1000, 2);
    SHARED_S13(SHARED_S14);
    return 0;
}
