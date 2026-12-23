#include "common.h"

#include "../../three_pass_mesh_state.h"
#include "ovl_resident.h"

extern MeshEffect09206 *D_01B0C888;
struct Oef2Hdr;
extern struct Oef2Hdr D_01B11E30;
extern void mesh_build_planar_uvs(void *, void *);

void shiva_summon_build_crystal_uvs(void)
{
    MeshEffect09206 *w = D_01B0C888;
    int i;
    for (i = 0; i < 20; i++) {
        mesh_build_planar_uvs(op_oef2_a_get(&D_01B11E30, 4, i), w->mesh.uv[i]);
    }
}
