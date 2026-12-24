#include "common.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x418];
    u8 x418[0x100];  /* 0x418 */
    float f518;      /* 0x518 */
    u8 pad51C[6];
    u16 h522;        /* 0x522 */
    u8 pad524[0x1C];
    u8 x540[0x934];  /* 0x540 */
    float fE74;      /* 0xE74 */
    u8 padE78[0x1B58];
    int rot[3];      /* 0x29D0 */
    u8 pad29DC[0x154];
    int drot[3];     /* 0x2B30 */
    u8 pad2B3C[4];
    int state;       /* 0x2B40 */
    u8 pad2B44[0x0C];
    float f2B50;     /* 0x2B50 */
} Obj5310;

typedef struct {
    void *p0;
    Obj5310 *obj;
} Arg5310;

extern int g_update_paused;
extern int g_target_model_kind;
extern u8 g_beam_sweep_vec[];
extern u8 g_beam_sweep_start[];
extern u8 g_beam_aim_pos_vec[];

extern void EgoNode_detach(void *);
extern void EgoLzr_free(void *);
extern void EgoListItm_unlink(void *);

void energy_ray_short_beam_motion_task(Arg5310 *a0)
{
    float v[4];
    void *m1;
    void *m2;
    void *m3;
    Obj5310 *s1;

    s1 = a0->obj;
    if (g_update_paused != 0) {
        return;
    }

    {
        int t0 = s1->rot[0];
        int v1 = s1->rot[1];
        int v0 = s1->rot[2];
        int a2 = s1->drot[0];
        int a3 = s1->drot[1];
        int t1 = s1->drot[2];
        t0 += a2;
        s1->rot[0] = t0;
        s1->rot[1] = v1 + a3;
        s1->rot[2] = v0 + t1;
    }

    sceVu0ScaleVector(v, g_beam_sweep_vec, s1->f518);
    v[3] = 0.0f;
    if (g_target_model_kind == 1) {
        sceVu0AddVector(g_beam_aim_pos_vec, g_beam_sweep_start, v);
    } else {
        sceVu0AddVector(g_beam_aim_pos_vec, g_beam_sweep_start, v);
    }

    switch (s1->state) {
    case 0:
        if (s1->f518 > 0.75f) {
            s1->fE74 -= 0.15f;
        }
        if (s1->fE74 < 0.0f) {
            s1->fE74 = 0.0f;
            s1->state = 2;
            s1->h522 = 0;
            s1->fE74 = 0.0f;
            s1->f2B50 = 0.0f;
        }
        break;
    case 2:
        s1->f2B50 += 0.033333335f;
        if (s1->f2B50 >= 2.0f) {
            u8 *s0 = s1->x540;
            m1 = s0;
            EgoNode_detach(&m1);
            m2 = s0;
            EgoLzr_free(&m2);
            m3 = s1->x418;
            EgoListItm_unlink(&m3);
        }
        break;
    }
}
