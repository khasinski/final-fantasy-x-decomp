/* EE Battle-Effect Overlay: group 0x11, file 09141 (shared by 9140, 9141)
 * .text: 0x01B01668..0x01B01778 (1 function, 272B).
 */
#include "p6_overlay.h"
#include "ovl_9141_types.h"
#include "ovl_resident.h"

extern int D_01B004E0;
extern Ovl9141ObjC30 D_01B00C30;

extern void EgoBgVal_start_fade_with_threshold(void *);
extern void EgoListItm_unlink(void *);

static __inline__ void call_60e8(Ovl9141ObjC30 *o, void *p1, float f2, float f3)
{
    Ovl9141Msg60E8 m;
    m.p0 = o;
    m.p1 = p1;
    m.f2 = f2;
    m.f3 = f3;
    EgoBgVal_start_fade_with_threshold(&m);
}

static __inline__ void call_c4b8(void *p0)
{
    void *m[1];
    m[0] = p0;
    EgoListItm_unlink(m);
}

void ego_multi_hit_strike_damage_fade_task_015s(Ovl9141Msg1668 *msg)
{
    Ovl9141Eff1668 *eff;
    float t;

    eff = msg->eff;
    t = eff->f2D0 + (1.0f / 30.0f);
    eff->f2D0 = t;
    switch (eff->h2D4) {
    case 0:
        if (t >= 0.15f) {
            u16 h;
            MsSetDamage(D_01B004E0, -5, 0);
            h = eff->h2D4;
            eff->h2D4 = h + 1;
        }
        break;
    case 1:
        if (t >= 1.0f) {
            D_01B00C30.f60 = D_01B00C30.f64 = D_01B00C30.f68 = D_01B00C30.f6C = 1.0f;
            D_01B00C30.f30 = D_01B00C30.f34 = D_01B00C30.f38 = 1.0f;
            call_60e8(&D_01B00C30, 0, 0.05f, 1.0f);
            call_c4b8(msg->p00);
        }
        break;
    }
}
