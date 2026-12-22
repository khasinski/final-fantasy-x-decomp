#include "common.h"
#include "ovl_resident.h"

typedef struct {
    float x, y, z;
} Vec3_4798;

extern Vec3_4798 g_sym_0a5c;
extern Vec3_4798 g_sym_0a74;

extern void func_01B04610(Vec3_4798 *out);

void ovl_09209_01b04798(void)
{
    Vec3_4798 v;
    Vec3_4798 *p;

    func_01B04610(&v);
    p = &g_sym_0a5c;
    p->x = v.x + 15.0f;
    p->y = v.y - 14.0f;
    p->z = v.z + 151.0f;
    if (MsGetBattleScene() == 0x01590000) {
        p->z = v.z + 130.0f;
    }
    p = &g_sym_0a74;
    p->x = v.x - 0.0f;
    p->y = v.y - 28.0f;
    p->z = v.z - 0.0f;
}
