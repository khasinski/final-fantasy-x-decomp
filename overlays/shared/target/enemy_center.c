/* Shared 09053-family helper (TU rank 28, 225 containers): average target position via VU0. */
#include "shared/particle/effect_particle_api.h"
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"

extern u8 *MsGetBattleList(int, int *);
struct Chr;
extern struct Chr *MsGetChrHandle(int);
extern void Ch_GetPos(void *, float *, float *, float *);

void effect_get_enemies_center_pos(float *out)
{
    float pos[4];
    float sum[4];
    int cnt;
    u8 *ids;
    int i;

    ids = MsGetBattleList(0x13, &cnt);
    sum[0] = sum[1] = sum[2] = 0.0f;
    for (i = 0; i < cnt; i++) {
        Ch_GetPos(MsGetChrHandle(ids[i]), &pos[0], &pos[1], &pos[2]);
        VU0_ADD_XYZ(sum, sum, pos);
    }
    OVL_DIV_XYZ(out, sum, (float)cnt);
    out[3] = 1.0f;
}
