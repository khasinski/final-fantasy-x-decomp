#include "common.h"

#include "shared/three_pass_mesh_state.h"
#include "shared/battle/resident_api.h"
#include "ffx/oef2.h"

extern MeshEffect09206 *g_scene_work;
struct Oef2Hdr;
extern struct Oef2Hdr g_effect_oef2_data;
extern void mesh_build_planar_uvs(void *, void *);

void shiva_summon_build_crystal_uvs(void)
{
    MeshEffect09206 *w = g_scene_work;
    int i;
    for (i = 0; i < 20; i++) {
        mesh_build_planar_uvs(op_oef2_a_get(&g_effect_oef2_data, OEF2_TABLE_MODELS, i), w->mesh.uv[i]);
    }
}
