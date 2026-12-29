/* One function shared by containers 09420, 09521, 09534: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
int SHARED_FN(void)
{
    if (SHARED_S1 == 0) {
        if (op_et_cue_busy_check(0x2000) != 0) {
            return 1;
        }
        SHARED_S1 = SHARED_S1 + 1;
    }
    if (SHARED_S2 == 0) {
        SHARED_S2 = 1;
        MsEffectReady(SHARED_S3, 0);
    }
    if (SHARED_S4 == 0) {
        if (MsEffectMotionLevel(SHARED_S3) > 0) {
            SHARED_S4 = SHARED_S4 + 1;
            return SHARED_S4;
        }
        return 1;
    }
    return SHARED_S4;
}
