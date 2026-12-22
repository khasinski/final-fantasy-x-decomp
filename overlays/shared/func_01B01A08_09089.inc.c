/* One function shared by containers 09089, 09250, 09532, 09549, 09571, 09584, 09685, 09705, 09709, 09755: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
int SHARED_FN(void)
{
    if (Sg_GetCurExecFrames() == 0) {
        return 0;
    }
    if (SHARED_S1 == 0) {
        if (op_et_cue_busy_check(0x2000) != 0) {
            return 1;
        }
        SHARED_S1++;
    }
    if (SHARED_S2 == 0) {
        SHARED_S2 = 1;
        MsEffectReady(SHARED_S3, 0);
    }
    if (SHARED_S4 == 0) {
        if (MsEffectMotionLevel(SHARED_S3) > 0) {
            return ++SHARED_S4;
        }
        return 1;
    }
    return SHARED_S4;
}
