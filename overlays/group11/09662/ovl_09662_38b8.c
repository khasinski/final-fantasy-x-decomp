#include "effect_character.h"
#include "ovl_resident.h"
/* Shared 09662/09455/09718 state machine A (328 B, 09662 @ 0x01B038B8). */

typedef struct {
    u8 pad00[0x108];
    int w108;
    u8 pad10C[0x114];
    u8 b220[0x60];
    u8 b280[0x60];
    u8 b2E0[0x2A0];
    float f580;
    u8 pad584[0x08];
    int state;
    EgoChr *p590;
    u8 b594[4];
} Ovl09662Obj;

extern int g_caster_id;
extern void EgoVec_detach_thunk(void *);
extern void EgoVec_free(void *);
extern void EgoStdMat_detach_thunk(void *);
extern void EgoStdMat_free_thunk(void *);
extern void EgoSe_detach_thunk(void *);
extern void EgoSe_free_thunk(void *);
extern void EgoListItm_unlink(void *);

void ego_multi_hit_strike_damage_task_025s(void **arg)
{
    void *end[9];
    Ovl09662Obj *o = (Ovl09662Obj *)arg[1];

    o->f580 += 1.0f / 30.0f;
    switch (o->state) {
    case 0:
        if (o->f580 >= 0.25f) {
            MsSetDamage(g_caster_id, o->p590->id, 0x20);
            o->state++;
        }
        break;
    case 1:
        if (o->w108 & 4) {
            u8 *p0 = o->b220;
            u8 *p1 = o->b280;
            u8 *p2 = o->b2E0;
            u8 *p3 = o->b594;

            end[0] = p0;
            EgoVec_detach_thunk(&end[0]);
            end[1] = p0;
            EgoVec_free(&end[1]);
            end[2] = p1;
            EgoVec_detach_thunk(&end[2]);
            end[3] = p1;
            EgoVec_free(&end[3]);
            end[4] = p2;
            EgoStdMat_detach_thunk(&end[4]);
            end[5] = p2;
            EgoStdMat_free_thunk(&end[5]);
            end[6] = p3;
            EgoSe_detach_thunk(&end[6]);
            end[7] = p3;
            EgoSe_free_thunk(&end[7]);
            end[8] = arg[0];
            EgoListItm_unlink(&end[8]);
            o->state = 0xFF;
        }
        break;
    }
}
