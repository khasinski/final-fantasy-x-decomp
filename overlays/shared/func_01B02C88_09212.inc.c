/* One function shared by containers 09212, 09631: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(EffectScript *a0)
{
    u8 *s1 = SHARED_S1;
    int cnt = a0->reg[0].number;

    cnt--;
    if (cnt == 0) {
        SHARED_S2(SHARED_S3, s1 + 0x390);
        SHARED_S2(SHARED_S3, s1 + 0x4C0);
        a0->state = EFFECT_SCRIPT_RUNNING;
    } else {
        int d = 10;
        int val;
        P8PObj *obj;

        a0->reg[0].number = cnt;
        val = (cnt << 12) / d;
        obj = (P8PObj *)(s1 + 0x390);
        obj->channels[2] = val;
        obj->channels[1] = val;
        obj->channels[0] = val;
        obj = (P8PObj *)(s1 + 0x4C0);
        obj->channels[2] = val;
        obj->channels[1] = val;
        obj->channels[0] = val;
    }
}
