#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct Obj32E8 {
    u8 pad00[0x18];
    s32 w18;                  /* 0x18 (24) */
    u8 pad1C[0x20];
    u8 sub3C[0x2C];           /* 0x3C (60) */
    u32 flags68;              /* 0x68 (104) */
} Obj32E8;

extern u8 g_root_pos[];
extern u8 g_root_mat[];
extern u8 g_sym_0a38[];
extern u8 draws_sword_aura_fp_task[];


void draws_sword_aura_fp_start(Obj32E8 *a0)
{
    void *msg[4];             /* sp+0x00 */
    void *msg2[6];            /* sp+0x10 */

    msg[0] = a0;
    msg[1] = draws_sword_aura_fp_task;
    msg[2] = a0;
    EgoTask_init(msg);

    msg[0] = g_sym_0a20;
    msg[1] = a0;
    EgoTaskTag_push_back(msg);

    pppFpIDon(50);

    {
        void **q = msg2;
        void *v = g_ptr_0618;
        q[1] = g_sym_0a38;
        q[2] = g_root_mat;
        q[3] = g_root_pos;
        msg2[4] = v;
        q[5] = (void *)1;
        msg2[0] = a0->sub3C;
        EgoSe_init(q);
    }

    a0->flags68 |= 6;

    msg[0] = a0->sub3C;
    msg[1] = 0;
    EgoSe_start_thunk(msg);

    a0->w18 = 0;
}
