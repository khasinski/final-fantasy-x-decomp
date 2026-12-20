#include "p8_motion.h"
#include "p8_particle_setup.h"
/* Shared 09286/09695/09698/09699/09701 effect init (612 B). */

#include "vu0.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u128 vec00;
    u8 pad10[0x10];
    int w20;
    int w24;
    int w28;
} Ovl09286State;

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern int g_ovl_tab_0478[];
extern u8 g_ovl_dat_0498[];
extern u8 g_ovl_dat_04b0[];
extern const P8MotCmd g_ovl_dat_04e8[];
extern P8Motion g_ovl_5a58;
extern Ovl09286State g_ovl_state;
extern void *g_ovl_5ab0;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx[];
extern void *g_ovl_5d60;
extern void *g_ovl_5d64;

extern void fn_ovl_0bc8(P8Task *);
extern void fn_ovl_0bf8(P8Task *);
extern void fn_ovl_0c78(P8Task *);
extern int fn_ovl_0e88(void);
extern float fn_ovl_1168(int);
extern void fn_ovl_1290(int, float *, int);
extern void fn_ovl_18d8(u128 *);
extern void fn_ovl_2c78(int, P8Motion *, const P8MotCmd *);
extern void fn_ovl_3338(void *, void *, void *);
extern P8Task *fn_ovl_3850(P8TaskFn);
extern void fn_ovl_3a18(P8Task *);
extern void fn_ovl_3ad8(void *, void *, void *, int);
extern void fn_ovl_3bb0(void *, void *, int, int, int, void *, float);
extern void fn_ovl_4150(void);
extern void fn_ovl_55e8(void *, int);

int ovl_09286_0960(void)
{
    u128 v;
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr;
    Ovl09286State *state;
    P8PObj *ctx;
    P8Task *t;
    int idx;
    int val;

    g_ovl_5d60 = p;
    g_ovl_5d64 = p + 0x40000;
    g_ovl_5ab0 = p + 0x140000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    fn_ovl_3ad8(mgr, g_ovl_dat_0040, g_ovl_5d60, 0x40000);

    state = &g_ovl_state;
    idx = fn_ovl_0e88();
    ctx = g_ovl_ctx;
    val = g_ovl_tab_0478[idx];

    fn_ovl_3bb0(mgr, ctx, 0, val - 1, 0, 0, 0.12f);
    fn_ovl_1290(-1, ctx->trans.f, 0);
    ctx->rot.v.y = fn_ovl_1168(-1);
    fn_ovl_3338(p + 0x163000, g_ovl_res, g_ovl_dat_04b0);
    ctx->attachment = p + 0x163000;
    fn_ovl_18d8(&v);

    ctx++;
    fn_ovl_3bb0(mgr, ctx, 1, val + 0x13, 0, (void *)fn_ovl_4150, 0.9f);
    fn_ovl_1290(0, ctx->trans.f, 0);
    ctx->rot.v.y = fn_ovl_1168(-1);
    MMI_COPY_VEC_A3(ctx->trans.f, &v);
    fn_ovl_3338(p + 0x163040, g_ovl_res, g_ovl_dat_0498);
    ctx->attachment = p + 0x163040;

    __asm__ volatile("lq       $7, 0(%0)\n"
                     "sq       $7, 0(%1)"
                     :
                     : "r"(&v), "r"(&state->vec00)
                     : "$7", "memory");
    state->w24 = val;
    state->w28 = idx;
    state->w20 = 0;
    fn_ovl_2c78(-1, &g_ovl_5a58, g_ovl_dat_04e8);

    t = fn_ovl_3850(fn_ovl_0bc8);
    t->group = 1;
    fn_ovl_3a18(t);

    t = fn_ovl_3850(fn_ovl_0c78);
    fn_ovl_3a18(t);

    fn_ovl_55e8(p + 0x160000, 0x80);

    t = fn_ovl_3850(fn_ovl_0bf8);
    t->group = 2;
    fn_ovl_3a18(t);
    return 0;
}
