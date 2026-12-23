#include "ovl_resident.h"
typedef unsigned char u8;

typedef struct {
    u8 pad00[0x18];
    unsigned int state;
    u8 pad1C[0x18];
    int w34;
} OvlState_09526_2068;

typedef struct {
    int w00;
    OvlState_09526_2068 *p04;
} OvlTask_09526_2068;

extern int g_caster_id;

extern int MsGetMotionNum(int);
extern void EgoListItm_unlink(void *);

void jecht_beam_motion_task(OvlTask_09526_2068 *task)
{
    int x;
    OvlState_09526_2068 *st;

    st = task->p04;
retry:
    switch (st->state) {
    case 0:
        st->w34 = 10;
        st->state++;
    case 1:
        if (st->w34 <= 0) {
            st->state = 10;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10:
        if (MsGetMotionNum(g_caster_id) == 0x79) {
            MsEffectSetMotion(g_caster_id, 0x7A);
        } else {
            MsEffectSetMotion(g_caster_id, 0x8A);
        }
        st->state++;
        break;
    case 11:
        if (MsEffectCheckMotion(g_caster_id)) {
            x = task->w00;
            EgoListItm_unlink(&x);
            st->state = 20000;
        }
        break;
    }
    st->w34--;
}
