/* One function shared by containers 09622, 09693: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(EgoDecayEffect *s0, void *s2) {
    EgoMessages6 args;
    EgoVec *s3 = &s0->origin;
    EgoVec *s4 = &s0->scale;
    EgoStdMat *s5 = &s0->transform;

    args[0] = s0;
    args[1] = (void *)SHARED_S1;
    args[2] = s0;
    SHARED_S2(args);

    args[0] = D_01B00960;
    args[1] = s0;
    SHARED_S3(args);

    args[0] = s3;
    args[1] = D_01B00998;
    args[2] = s2;
    SHARED_S4(args);

    s0->remaining = 80.0f;

    args[0] = s4;
    args[1] = D_01B00998;
    SHARED_S5(args);

    {
        void **p = &args[P6_SECOND];
        *(volatile void **)&args[P6_SECOND] = s5;
        s0->scale.v.x = 1.0f;
        s0->scale.v.y = 1.0f;
        s0->scale.v.z = 1.0f;
        s0->scale.v.w = 0.15f;
        *(volatile void **)&p[2] = D_01B00750;
        args[P6_SECOND + 3] = s3;
        *(volatile void **)&p[4] = D_01B00720;
        args[P6_SECOND + 5] = s4;
        *(volatile void **)&p[1] = D_01B00998;
        SHARED_S6(p);
    }

    s0->transform.order = 1;

    {
        void **p = args;
        p[0] = s0->effect;
        p[1] = D_01B00998;
        p[2] = s5;
        p[3] = SHARED_S7;
        p[4] = SHARED_S8;
        p[5] = (void *)6;
        SHARED_S9(p);
    }

    s0->state = 0;
}
