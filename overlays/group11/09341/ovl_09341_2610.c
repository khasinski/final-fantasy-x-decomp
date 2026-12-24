#include "p6_short_visit.h"
#include "ego_chr_mat2.h"
#include "ovl_resident.h"
#include "../../types/Vec128.h"

typedef void (*RotFn)(void *, void *);

extern void EgoChr_get_yaw16_thunk(void *);
extern void EgoChr_get_pos_thunk(void *);

extern RotFn g_ego_rot_mtx_funcs[];
extern u8 g_ego_unit_scale_vec;

void EgoChrMat2_visit(EgoShortVisit *s1)
{
    EgoNode *s4Node = s1->cur;
    EgoChrMat2 *s4 = (EgoChrMat2 *)s4Node;

    if (s4Node->mark == s1->mark) {
        s1->done = 0;
    } else {
        EgoNode *s0 = s4Node->last;
        while (s0 != s4Node) {
            s1->cur = s0;
            s0 = s0->prev;
            EgoVisitShortNode(s1->cur, s1);
        }
        s1->cur = s4Node;
        s4Node->mark = s1->mark;
        s1->done = 1;
    }

    if (s1->done & 1) {
        u8 pad00[0x10];
        Vec128 vec10;
        EgoShortVisit ta;
        struct {
            void *p00;
            void *p04;
        } c;
        __typeof__(c) *cp;
        EgoFloat4 *m60;
        EgoNode *a1;

        {
            u8 b05 = s1->mark;
            a1 = (EgoNode *)s4->character;
            m60 = s4->base.m60;
            ta.mark = b05;
            ta.cur = a1;
            {
                EgoClass *klass = a1->klass;
                klass->methods[EGO_NODE_VISIT].visitShort(&ta);
            }
        }

        cp = &c;
        {
            EgoChr *v0 = s4->character;
            cp->p00 = v0;
        }
        cp->p04 = vec10.v;
        EgoChr_get_yaw16_thunk(cp);

        vec10.v[2] = 0.0f;
        vec10.v[0] = 0.0f;
        g_ego_rot_mtx_funcs[s4->base.order](m60, vec10.v);

        sceVu0ScaleVector(&s4->base.m20[0], &m60[0], 0.001f);
        sceVu0ScaleVector(&s4->base.m20[1], &s4->base.m60[1], 0.001f);
        sceVu0ScaleVector(&s4->base.m20[2], &s4->base.m60[2], 0.001f);

        {
            EgoChr *v1 = s4->character;
            c.p04 = &s4->base.m20[3];
            c.p00 = v1;
        }
        EgoChr_get_pos_thunk(cp);

        ((Vec128 *)&s4->base.u120)->q = vec10.q;
        s4->base.m20[3].w = 1.0f;
        sceVu0CopyVector(&s4->base.scale, &g_ego_unit_scale_vec);
        s4->base.scale.w *= 1000.0f;
        sceVu0CopyMatrix(s4->base.mE0, m60);
        sceVu0CopyMatrix(s4->base.mA0, s4->base.m20);
    }
}
