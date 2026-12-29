/* One function shared by containers 09439, 09441: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
#include "ffx/oef2.h"
int SHARED_FN(void)
{
    u8 *buf = SHARED_S1;
    P8PppMgr *mgr = &SHARED_S2;
    P8Task *t;

    SHARED_S3 = buf + 0x40000;
    SHARED_S4 = buf + 0x140000;
    SHARED_S5 = (SceneWork *)(buf + 0x1A8000);
    SHARED_S6 = buf;
    mgr->cfg = op_oef2_a_get(&SHARED_S7, OEF2_TABLE_PARTICLES, 0);
    SHARED_S8(mgr, g_particle_prop_ops, SHARED_S6, 0x40000);
    SHARED_S9();
    SHARED_S10(&SHARED_S11, SHARED_S12);
    SHARED_S13(1);
    t = SHARED_S14(SHARED_S15);
    t->group = 1;
    SHARED_S16(t);
    t = SHARED_S14(SHARED_S17);
    t->group = 2;
    SHARED_S16(t);
    return 0;
}
