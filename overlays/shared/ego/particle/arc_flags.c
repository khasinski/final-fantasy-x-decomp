typedef unsigned char u8;
typedef unsigned short u16;
void EgoThCst_path_ended(void **msg) {
    u8 *path = *(u8 **)((u8 *)msg[0] + 48);
    *(int *)&msg[1] = *(u16 *)(path + 62) & 0x800;
}
