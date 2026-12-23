#include "particle_runtime.h"
#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09751
 * Load base: 0x01B00000, .text: 0x01B00698..0x01B00F08 (14 functions)
 */
#include "oef_overlay.h"

typedef struct P51Part {
    u8 pad00[8];
    int cnt;           /* 0x08 */
    u8 pad0C[0x12];
    u16 enabled;       /* 0x1E */
    u8 pad20[0x20];
    union {
        float f[4];
        u_long128 q;
    } position_09751;        /* 0x40 */
    int rotation[3];   /* 0x50 */
    int flag5C;        /* 0x5C */
    float scale[4];    /* 0x60 */
    u8 pad70[0x10];
} P51Part;

typedef struct P51Ent {
    int chr;           /* 0x00 */
    struct Chr *hnd;   /* 0x04 */
    int state;         /* 0x08 */
    int dur;           /* 0x0C */
    int cnt;           /* 0x10 */
    short a14;         /* 0x14 */
    short a16;         /* 0x16 */
} P51Ent;

extern T6_PrOps D_01B00040[];
extern int D_01B00680;
extern int D_01B00684;
extern int D_01B00688;
extern int D_01B00F40;
extern void *D_01B00F44;
extern HeapMgr D_01B00F48;
extern u8 D_01B00F80[];
extern u8 D_01C00F80[];
extern P51Part D_01D00F80[16];
extern int D_01D01780;
extern int D_01D01784;
extern P51Ent D_01D01788;
extern HeapCfg D_01D017B0;
extern u8 D_01D12B90[];

void pppGetRotMatrixY(void *mtx, int angle);
void sceVu0ApplyMatrix(void *out, void *m, void *in);
float MsGetChrBtlDir(int id);
int MsEffectMotionLevel(int id);
void MsEffectEndMotion(int h, int v);
int func_001CE050_i(int h, int v) __asm__("MsEffectSetMotion");
int MsGetEff2Chr(int id);
int func_0029B830_i(int id) __asm__("op_et_cue_busy_check");
int op_oef2_se_on(void *h, int a, int b);
void op_oef2_set2(void *res);
int Sg_GetCurExecFrames(void);
void Ch_ModelSetHide(void *h, int a, int b);
float frnd(void);

P51Part *particle_slot_pool_alloc(P51Part *p, int n)
{
    do {
        if (p->enabled == 0) {
            return p;
        }
        p++;
    } while (--n);
    return 0;
}

void vec3_from_yaw_len(float *out, float len, int angle)
{
#include "shared/vec_polar_09559_body.inc.c"
}

void separation_cue_resources(void *res)
{
    void **p0 = &D_01B00F44;

    op_oef2_set2(res);
    op_oef2_tex_clut_cue_multi(res, 0, 1000, 0x100);
    op_oef2_sound_cue_multi(res, 0, 1000, 0x100);
    *p0 = op_oef2_a_get(res, 6, 0);
}

void penance_actor_init(P51Ent *e, int chr)
{
    int v;
    int pad[4];

    e->chr = chr;
    if (chr != 255) {
        e->hnd = MsGetChrHandle(e->chr);
        v = (int)(MsGetChrBtlDir(e->chr) * 32768.0f / 3.1415927f);
        e->a16 = v;
        e->a14 = v;
    }
}

void penance_actor_set_motion(P51Ent *e, int state)
{
    if (e->chr != 255) {
        e->cnt = 0;
        e->state = state;
        e->dur = func_001CE050_i(e->chr, state);
    }
}

void particle_slot_start_transform(P51Part *o, int id,
    float x, float y, float z, float rx, float ry, float rz,
    float sx, float sy, float sz)
{
    g_PppCurrentHeapMgr = &D_01B00F48;
    _pppStartPart((struct PppMngFull *)o, 0x1000, PARTICLE_PART(D_01D017B0.parts, id), 1);
    o->rotation[0] = (int)rx;
    o->rotation[1] = (int)ry;
    o->position_09751.f[0] = x;
    o->rotation[2] = (int)rz;
    o->position_09751.f[1] = y;
    o->position_09751.f[2] = z;
    o->scale[0] = sx;
    o->scale[1] = sy;
    o->scale[2] = sz;
    o->position_09751.f[3] = 1.0f;
    o->enabled = 1;
    o->flag5C = 1;
    o->scale[3] = 1.0f;
}

void particle_slot_update_active(P51Part *o)
{
    if (o->enabled != 0) {
        pppSetMatrix((Slot80 *)o);
        sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
        sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
        g_PppCurrentHeapMgr = &D_01B00F48;
        if (_pppRunPart((Slot80 *)o, PARTICLE_STEP_CALLBACKS) != 0) {
            o->enabled = 0;
        }
    }
}

int separation_init(int eff_id)
{
    D_01B00F40 = eff_id;
    D_01D01784 = MsGetEff2Chr(eff_id);
    penance_actor_init(&D_01D01788, D_01D01784);
    D_01D01780 = 0;
    separation_cue_resources(D_01D12B90);
    _pppInitData(&D_01D017B0, D_01B00040);
    pppInitEnv(&D_01B00F48, &D_01D017B0, D_01B00F80, 0x100000);
    return 0;
}

int func_01B00A88(void)
{
    return 0;
}

int func_01B00A90(void)
{
    return 0;
}

int separation_update(void)
{
    unsigned n;
    P51Part *p;
    float s;
    float a;
    float r4;
    float k;
    float b;
    float v[4];

    if (D_01B00680 == 0) {
        if (func_0029B830_i(D_01B00F40) != 0) {
            return 0;
        }
        D_01B00680++;
    }
    if (D_01B00684 == 0) {
        D_01B00684 = 1;
        MsEffectReady(D_01B00F40, 0);
    }
    if (D_01B00688 == 0) {
        if (MsEffectMotionLevel(D_01B00F40) > 0) {
            D_01B00688 += 1;
        } else {
            /* DEBT(ORDER): keep this early return separate from the common exit. */
            __asm__("");
            return 0;
        }
    }
    if (Sg_GetCurExecFrames() == 0) {
        g_pppUpdatePaused = 1;
    } else {
        g_pppUpdatePaused = 0;
    }
    if (g_pppUpdatePaused != 0) {
        return g_pppUpdatePaused;
    }
    if (D_01D01780 == 0) {
        penance_actor_set_motion(&D_01D01788, 200);
        Ch_ModelSetHide(D_01D01788.hnd, 0, 0);
        Ch_ModelSetHide(D_01D01788.hnd, 3, 0);
    }
    switch (D_01D01788.state) {
    case 200:
        if (D_01D01788.cnt == D_01D01788.dur) {
            penance_actor_set_motion(&D_01D01788, 201);
        }
        break;
    case 201:
        if (D_01D01788.cnt == 90) {
            penance_actor_set_motion(&D_01D01788, 202);
        }
        break;
    case 202:
        break;
    }
    n = D_01D01780 - 5;
    if (n < 300 && (n & 7) == 0) {
        p = particle_slot_pool_alloc(D_01D00F80, 16);
        if (p != 0) {
            a = frnd() - 1.0f;
            a = a * 1000.0f + 5000.0f;
            s = frnd() - 1.0f;
            s = s * 65536.0f;
            vec3_from_yaw_len(v, a, (int)s);
            v[1] = v[0];
            a = frnd() - 1.0f;
            v[0] = a * 25000.0f;
            b = frnd() - 1.0f; b = 0.15f + b * 0.075f;
            particle_slot_start_transform(p, 0, v[0], v[1], v[2], 0.0f, s, 0.0f, b, b, b);
        }
        if (n == 0) {
            op_oef2_se_on(D_01B00F44, 64, 256);
        }
    }
    if (g_pppUpdatePaused == 0) {
        D_01D01788.cnt++;
    }
    return 0;
}

int separation_draw(void)
{
    float m[16];
    union { float f[4]; u_long128 q; } t;
    P51Part *p;
    int i;

    if (D_01B00688 == 0 || D_01D01780 < 0) {
        /* DEBT(ORDER): keep this early return separate from the common exit. */
        __asm__("");
        return 0;
    }
    g_pppPacketPtr = D_01C00F80;
    g_PppCurrentHeapMgr = &D_01B00F48;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    i = 16;
    p = D_01D00F80;
    Ch_ElemGetMatrix(D_01D01788.hnd, 6, m);
    for (; i != 0; i--, p++) {
        if (p->enabled != 0) {
            t.q = p->position_09751.q;
            sceVu0ApplyMatrix(&p->position_09751, m, &t);
            particle_slot_update_active(p);
            p->position_09751.q = t.q;
        }
    }
    if (D_01D01788.state == 202 && D_01D01788.cnt == D_01D01788.dur) {
        Ch_ModelSetHide(D_01D01788.hnd, 0, 1);
        Ch_ModelSetHide(D_01D01788.hnd, 3, 0);
        MsEffectEndMotion(D_01D01788.chr, 0);
        MsEffectTerminate(D_01B00F40);
    }
    if (g_pppUpdatePaused != 0) {
        return 0;
    }
    D_01D01780++;
    return 0;
}

int func_01B00EF8(void)
{
    return 0;
}

void func_01B00F00(void)
{
}
