/* One function shared by containers 09044, 09065, 09168, 09169, 09192, 09198, 09214, 09327, 09335, 09466, 09613, 09651, 09652, 09750, 09754: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(void)
{
    OvlR6Obj *o = D_0054D5E8[1];
    u16 t0 = *(volatile u32 *)0x10000000; /* volatile: EE T0_COUNT timer register (HW MMIO) */

    if (o->w58 != 0) {
        o->w54 = o->w58;
    } else {
        o->w54 = D_003F3944;
    }
    func_00294CD8(1, 0);
    if (o->w58 == 0) {
        D_003F3944 = o->w54;
    } else if (o->w58 != o->w54) {
        SHARED_S1(SHARED_S2);
        func_002EA328(1);
    }
    D_00551C98 = *(volatile u32 *)0x10000000 - t0; /* volatile: EE T0_COUNT timer register (HW MMIO) */
}
