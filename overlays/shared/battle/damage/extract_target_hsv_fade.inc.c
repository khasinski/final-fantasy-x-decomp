/* One function shared by containers 09744, 09745, 09746, 09747: the includer defines SHARED_FN and declares the types and externs. */
void SHARED_FN(void *chr, void *buf, int frame, int start, int len, int v0, int v1)
{
    int val;

    frame -= start;
    if (frame > 0 && frame <= len) {
        val = ((v1 - v0) * frame) / len + v0;
        op_chara_hsv(chr, buf, 0, -val, val, 0);
    }
}
