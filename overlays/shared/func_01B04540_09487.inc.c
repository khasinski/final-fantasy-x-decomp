/* One function shared by containers 09487, 09730: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
int SHARED_FN(void)
{
    SHARED_S1 = 0;
    if (D_01B00658 == 0) {
        D_01B00658 = (int)Ch_Allocate(0x3015);
        ChN_ReadSystemMGRP(0x3015, 1);
        Ch_SetMotionType(D_01B00658, 1);
        Ch_SetFieldMode(D_01B00658, 1);
        Ch_SetGravMode(D_01B00658, 0);
    }
    SHARED_S2[2] = SHARED_S2[1] = SHARED_S2[0] = SHARED_S3;
    SHARED_S2[3] = 1.0f;
    SHARED_S4[0] = 0.0f;
    SHARED_S4[1] = 0.0f;
    SHARED_S4[2] = 0.0f;
    SHARED_S4[3] = 0.0f;
    SHARED_S5(&SHARED_S6, &SHARED_S7, D_01B00658);
    return 1;
}
