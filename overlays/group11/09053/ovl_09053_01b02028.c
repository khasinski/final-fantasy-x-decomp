/* Shared 09053-family helper (TU rank 28, 225 containers): average target position via VU0. */
#include "p8_overlay.h"
#include "vu0.h"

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
    __asm__ volatile(
        "lqc2 $vf1, 0(%1)\n\t"
        "qmtc2 %2, $vf2\n\t"
        "vdiv Q, $vf0w, $vf2x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf1, $vf1, Q\n\t"
        "sqc2 $vf1, 0(%0)"
        : : "r"(out), "r"(sum), "r"((float)cnt) : "memory"
    );
    out[3] = 1.0f;
}
