typedef unsigned char u8;
void EgoThTgt_clear_active(void **a0) {
    *(unsigned int *)((u8 *)a0[0] + 108) &= ~1u;
}
