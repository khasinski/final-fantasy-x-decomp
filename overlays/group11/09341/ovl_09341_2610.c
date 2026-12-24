#include "p6_short_visit.h"

#include "ovl_resident.h"
typedef struct EgoChrMat2 EgoChrMat2;
typedef struct TravArg TravArg;

#include "../../types/Vec128.h"

struct EgoChrMat2 {
    EgoClass *klass;
    EgoChrMat2 *prev;
    EgoChrMat2 *next;
    EgoChrMat2 *tail;
    EgoChrMat2 *head;
    EgoChrMat2 *parent;
    u16 h18;
    u8 b1A;
    u8 b1B;
    u8 pad1C[4];
    float mat20[3][4];
    float vec50[4];
    float mat60[4][4];
    float matA0[4][4];
    float matE0[4][4];
    Vec128 vec120;
    float vec130[4];
    u8 pad140[0xC];
    u8 b14C;
    u8 pad14D[3];
    EgoChrMat2 *p150;
};

struct TravArg {
    EgoChrMat2 *node;
    u8 b04;
    u8 b05;
};

typedef struct {
    void *p00;
    void *p04;
} Call2_09341_2610;

typedef void (*RotFn)(float (*)[4], float *);

extern void EgoChr_get_yaw16_thunk(Call2_09341_2610 *);
extern void EgoChr_get_pos_thunk(Call2_09341_2610 *);

extern RotFn g_ego_rot_mtx_funcs[];
extern u8 g_ego_unit_scale_vec;

void EgoChrMat2_visit(TravArg *s1)
{
    EgoChrMat2 *s4 = s1->node;

    if (s4->b1A == s1->b05) {
        s1->b04 = 0;
    } else {
        EgoChrMat2 *s0 = s4->head;
        while (s0 != s4) {
            s1->node = s0;
            s0 = s0->next;
            s1->node->klass->methods[EGO_NODE_VISIT].visitShort((EgoShortVisit *)s1);
        }
        s1->node = s4;
        s4->b1A = s1->b05;
        s1->b04 = 1;
    }

    if (s1->b04 & 1) {
        u8 pad00[0x10];
        Vec128 vec10;
        TravArg ta;
        Call2_09341_2610 c;
        Call2_09341_2610 *cp;
        float (*m60)[4];
        EgoChrMat2 *a1;

        {
            u8 b05 = s1->b05;
            a1 = s4->p150;
            m60 = s4->mat60;
            ta.b05 = b05;
            ta.node = a1;
            {
                EgoClass *klass = a1->klass;
                klass->methods[EGO_NODE_VISIT].visitShort((EgoShortVisit *)&ta);
            }
        }

        cp = &c;
        {
            EgoChrMat2 *v0 = s4->p150;
            cp->p00 = v0;
        }
        cp->p04 = vec10.v;
        EgoChr_get_yaw16_thunk(cp);

        vec10.v[2] = 0.0f;
        vec10.v[0] = 0.0f;
        g_ego_rot_mtx_funcs[s4->b14C](m60, vec10.v);

        sceVu0ScaleVector(s4->mat20[0], m60[0], 0.001f);
        sceVu0ScaleVector(s4->mat20[1], s4->mat60[1], 0.001f);
        sceVu0ScaleVector(s4->mat20[2], s4->mat60[2], 0.001f);

        {
            EgoChrMat2 *v1 = s4->p150;
            c.p04 = s4->vec50;
            c.p00 = v1;
        }
        EgoChr_get_pos_thunk(cp);

        s4->vec120.q = vec10.q;
        s4->vec50[3] = 1.0f;
        sceVu0CopyVector(s4->vec130, &g_ego_unit_scale_vec);
        s4->vec130[3] *= 1000.0f;
        sceVu0CopyMatrix(s4->matE0, m60);
        sceVu0CopyMatrix(s4->matA0, (float (*)[4])s4->mat20);
    }
}
