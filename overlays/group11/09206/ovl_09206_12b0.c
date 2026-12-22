#include "common.h"

#include "../../three_pass_mesh_state.h"
#include "ovl_resident.h"

extern MeshEffect09206 *D_01B0C888;
struct Oef2Hdr;
extern struct Oef2Hdr D_01B11E30;
extern void func_01B01320(void *, void *);

void func_01B012B0(void)
{
    MeshEffect09206 *w = D_01B0C888;
    int i;
    for (i = 0; i < 20; i++) {
        func_01B01320(op_oef2_a_get(&D_01B11E30, 4, i), w->mesh.uv[i]);
    }
}
