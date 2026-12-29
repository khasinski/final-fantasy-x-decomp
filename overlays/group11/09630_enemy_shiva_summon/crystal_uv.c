#include "group11/09206_shiva_summon/three_pass_mesh_state.h"
#include "ffx/oef2.h"

extern MeshEffect09630 *g_scene_work;
extern Oef2Hdr g_effect_oef2_data;
extern void mesh_build_planar_uvs(void *, void *);

void shiva_summon_build_crystal_uvs(void)
{
    MeshPassVector (*s0)[96] = g_scene_work->mesh.uv;
    int i;

    for (i = 0; i < 20; i++) {
        mesh_build_planar_uvs(op_oef2_a_get(&g_effect_oef2_data, OEF2_TABLE_MODELS, i), s0);
        s0++;
    }
}
