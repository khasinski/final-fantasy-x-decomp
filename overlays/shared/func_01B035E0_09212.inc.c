/* One function shared by containers 09212, 09643: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(void)
{
    float rot[4];
    float ofs[4];
    u8 *s0;
    u8 *s2;
    u8 *s3;
    BlurTrack *v0;
    ParticleShake *q;

    func_00118098(0, 0x10000);
    func_00118098(1, 0x20000);
    s0 = SHARED_S1;
    s2 = s0 + 0x260;
    s3 = s0 + 0xAC0;
    SHARED_S2(SHARED_S3, s0 + 0x720);
    SHARED_S2(SHARED_S3, s0 + 0x850);
    rot[0] = 0.0f;
    rot[1] = *(float *)(s0 + 0x31C8);
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    ofs[0] = 0.0f;
    ofs[1] = 0.0f;
    ofs[2] = -50.0f;
    ofs[3] = 1.0f;
    SHARED_S4(rot, s0 + 0xA90, ofs);
    *(float *)(s0 + 0xAA4) = *(float *)(s0 + 0x31C8);
    *(float *)(s0 + 0xAB4) = *(float *)(s0 + 0xAC4);
    SHARED_S5(-1, s0 + 0x9C0, s0 + 0xAA0);
    SHARED_S6(SHARED_S3, s2, 2, 0x15, 0, 0, 0.15f);
    {
        u8 *dst = s0 + 0x330;
        MMI_COPY_VEC_A3(dst, s3);
    }
    *(float *)(s2 + 0xC4) = *(float *)(s0 + 0x31C8);
    *(float *)(s2 + 0xD4) = *(float *)(s0 + 0xAB4) - 120.0f;
    SHARED_S6(SHARED_S3, s0, 0, 0x3A, 0, 0, 0.22500001f);
    {
        u8 *dst = s0 + 0xD0;
        MMI_COPY_VEC_A3(dst, s3);
    }
    *(float *)(s0 + 0xC4) = *(float *)(s0 + 0x31C8);
    *(float *)(s0 + 0xD4) -= 1.0f;
    v0 = (BlurTrack *)(s0 + 0xC5C);
    v0->onFinish = 0;
    v0->start = 0x28;
    v0->delay = 0x28;
    v0->end = 0;
    SHARED_S7(v0, 0x96);
    q = (ParticleShake *)(s0 + 0xC78);
    SHARED_S8(q, 0x1E);
    q->curve[0][0] = 1.0f;
    q->curve[0][1] = 1.0f;
    q->curve[1][0] = 4.0f;
    q->curve[1][1] = 2.0f;
    q->delay = 0x3A;
    q->curve[0][2] = 0.0f;
    q->curve[1][2] = 0.0f;
    q->flags |= 3;
    SHARED_S9(1);
}
