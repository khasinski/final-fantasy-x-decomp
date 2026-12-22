/* One function shared by containers 09622, 09693: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(EgoFadeModel *s0, EgoPairActor *s3, EgoStdMat *s2, void *s4, s32 size) {
    EgoMessages5 args;
    EgoFadeDraw *s1 = &s0->draw;

    args[0] = s0;
    args[1] = (void *)SHARED_S1;
    args[2] = s0;
    SHARED_S2(args);

    args[0] = D_01B00960;
    args[1] = s0;
    SHARED_S3(args);

    {
        void *v0 = op_oef2_a_get(D_01B004D8, 2, 2);
        void **p = &args[P6_SECOND];
        args[P6_SECOND] = s1;
        *(volatile void **)&p[1] = D_01B00998;
        args[P6_SECOND + 2] = s3;
        args[P6_SECOND + 3] = s2;
        args[P6_SECOND + 4] = v0;
        SHARED_S4(p);
    }

    {
        void **p = args;
        p[0] = s1;
        p[1] = s4;
        p[2] = (void *)size;
        p[3] = (void *)0xF0000;
        p[4] = (void *)0xBB800;
        p[5] = (void *)2;
        p[6] = g_SgPacketPtr;
        p[7] = (void *)1;
        SHARED_S5(p);
    }

    s0->target = s3;
    s0->draw.red = 0x80;
    s0->draw.green = 0x20;
    s0->draw.blue = 0x80;
    s0->draw.alpha = 0;
    s0->speed0 = 0;
    s0->state = 0;
}
