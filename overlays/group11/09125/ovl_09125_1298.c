/* EE Battle-Effect Overlay: group 0x11, file 09125 (shared by 9124, 9125)
 * .text: 0x01B01298..0x01B01314 (1 function, 124B).
 */
#include "p6_overlay.h"
#include "ovl_resident.h"

typedef struct {
    u8 pad00[0x2D0];
    float f2D0;         /* 0x2D0 */
    u16 h2D4;           /* 0x2D4 */
} Ovl9125Eff1298;

typedef struct {
    void *p00;          /* 0x00 */
    Ovl9125Eff1298 *eff; /* 0x04 */
} Ovl9125Msg1298;

extern int g_caster_id;
extern void EgoListItm_unlink(void *);

static __inline__ void call_9cb8(void *a0)
{
    void *m[1];
    m[0] = a0;
    EgoListItm_unlink(m);
}

void ego_multi_hit_strike_damage_task_05s(Ovl9125Msg1298 *msg)
{
    Ovl9125Eff1298 *eff;
    float t;

    eff = msg->eff;
    t = eff->f2D0 + (1.0f / 30.0f);
    eff->f2D0 = t;
    if (eff->h2D4 == 0 && t >= 0.5f) {
        void *p0;
        MsSetDamage(g_caster_id, -5, 0);
        p0 = msg->p00;
        call_9cb8(p0);
    }
}
