/* EE Battle-Effect Overlay: group 0x11, file 09141 (shared by 9140, 9141)
 * .text: 0x01B01668..0x01B01778 (1 function, 272B).
 */
#include "p6_overlay.h"
#include "ovl_9141_types.h"
#include "ovl_resident.h"

extern int g_caster_id;
extern Ovl9141ObjC30 g_bg_light;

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

void ego_multi_hit_strike_damage_fade_task_095s(Ovl9141Msg1668 *msg)
{
    Ovl9141Eff1668 *eff;
    float t;

    eff = msg->eff;
    t = eff->f2D0 + (1.0f / 30.0f);
    eff->f2D0 = t;
    switch (eff->h2D4) {
    case 0:
        if (t >= 0.95f) {
            u16 h;
            MsSetDamage(g_caster_id, -5, 0);
            h = eff->h2D4;
            eff->h2D4 = h + 1;
        }
        break;
    case 1:
        if (t >= 2.0f) {
            g_bg_light.f60 = g_bg_light.f64 = g_bg_light.f68 = g_bg_light.f6C = 1.0f;
            g_bg_light.f30 = g_bg_light.f34 = g_bg_light.f38 = 1.0f;
            call_60e8(&g_bg_light, 0, 0.05f, 1.0f);
            call_c4b8(msg->p00);
        }
        break;
    }
}
