typedef unsigned char u8;
void EgdBlur2_hide(void **msg) {
    *(unsigned int *)((u8 *)msg[0] + 108) &= ~1u;
}
