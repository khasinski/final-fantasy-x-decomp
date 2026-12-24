#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct Obj3020 {
    u8 pad00[0xE50];
    void *pE50;               /* 0xE50 (3664) */
    u8 subE54[0x18];          /* 0xE54 (3668) */
    s32 wE6C;                 /* 0xE6C (3692) */
    u8 padE70[8];
    void *pE78;               /* 0xE78 (3704) */
} Obj3020;

extern u8 draws_sword_blade_trail_task[];

extern void EgoChr_get_bone_mtx_thunk(void *msg);

void draws_sword_blade_trail_start(Obj3020 *a0, void *a1)
{
    float mtx[16];            /* sp+0x00 */
    float vec[4];             /* sp+0x40 */
    void *msg[3];             /* sp+0x50 */
    void **p = msg;

    p[1] = draws_sword_blade_trail_task;
    msg[0] = a0->subE54;
    msg[2] = a0;
    EgoTask_init(p);

    msg[0] = g_sym_0a20;
    msg[1] = a0->subE54;
    EgoTaskTag_push_back(p);

    p[1] = (void *)250;
    msg[0] = a1;
    msg[2] = mtx;
    EgoChr_get_bone_mtx_thunk(p);

    vec[0] = 0.0f;
    vec[1] = 10.0f;
    vec[2] = 0.0f;
    vec[3] = 1.0f;
    sceVu0ApplyMatrix(a0, mtx, vec);

    a0->pE50 = op_oef2_a_get(g_ptr_0618, 9, 0);
    a0->wE6C = 0;
    a0->pE78 = a1;
}
