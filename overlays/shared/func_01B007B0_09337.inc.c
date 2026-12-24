/* One function shared by containers 09337, 09412, 09702: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
#include "ffx/oef2.h"
int SHARED_FN(int a)
{
    u8 *base;
    HeapCfg *c;

    SHARED_S1(SHARED_S2);
    base = SHARED_S3;
    SHARED_S4 = base;
    SHARED_S5 = base + 0x80000;
    SHARED_S6 = a;
    SHARED_S7 = (Oef2Hdr *)SHARED_S8;
    op_oef2_set2(SHARED_S7);
    op_oef2_tex_clut_cue_multi(SHARED_S7, 0, 1000, 0x2000);
    SHARED_S9 = op_oef2_a_get(SHARED_S7, OEF2_TABLE_PARTICLES, 0);
    _pppInitData(SHARED_S9, g_particle_prop_ops);
    pppInitEnv(&SHARED_S10, SHARED_S9, SHARED_S4, 0x80000);
    c = SHARED_S9;
    BindParticleResources(&SHARED_S10, c);
    SHARED_S11(&SHARED_S12, SHARED_S13, 1);
    return 1;
}
