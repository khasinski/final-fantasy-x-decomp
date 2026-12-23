#include "three_pass_mesh_state.h"
#include "ffx/oef2.h"

extern MeshEffect09630 *D_01B0C0B0;
extern Oef2Hdr D_01B11810;
extern void mesh_build_planar_uvs(void *, void *);

void shiva_summon_build_crystal_uvs(void)
{
    MeshPassVector (*s0)[96] = D_01B0C0B0->mesh.uv;
    int i;

    for (i = 0; i < 20; i++) {
        mesh_build_planar_uvs(op_oef2_a_get(&D_01B11810, 4, i), s0);
        s0++;
    }
}
