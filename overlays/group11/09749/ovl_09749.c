#include "particle_runtime.h"
#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09749
 * Load base: 0x01B00000, .text: 0x01B00618..0x01B019A8 (20 functions)
 */
#include "oef_particle_slot.h"

typedef struct P49Ent {
    int chr;           /* 0x00 */
    struct Chr *hnd;   /* 0x04 */
    int state;         /* 0x08 */
    int dur;           /* 0x0C */
    int cnt;           /* 0x10 */
    short a14;         /* 0x14 */
    short a16;         /* 0x16 */
    u8 pad18[8];
    float pos[4];      /* 0x20 */
} P49Ent;

typedef struct Blk176 {
    unsigned long long q[22];
} Blk176;

extern T6_PrOps D_01B00040[];
extern int D_01B00540;
extern int D_01B00544;
extern int D_01B00548;
extern float D_01B00550[][4];
extern Blk176 D_01B01A00;
extern u8 D_01B01AB0[];
extern int D_01B01BB0;
extern void *D_01B01BB4;
extern void *D_01B01BB8;
extern int D_01B01BBC;
extern int D_01B01BC0;
extern int D_01B01BC4;
extern OefParticleSlot D_01B01BD0;
extern OefParticleSlot D_01B01C50;
extern OefParticleSlot D_01B01CD0[16];
extern OefParticleSlot D_01B024D0[12];
extern void *D_01B019B0[5];
extern HeapMgr D_01B02AD0;
extern u8 D_01B02B00[];
extern u8 D_01C02B00[];
extern int D_01D02B00;
extern int D_01D02B04;
extern int D_01D02B08;
extern struct Chr *D_01D02B0C;
extern struct Chr *D_01D02B10;
extern float D_01D02B20[4];
extern P49Ent D_01D02B30;
extern P49Ent D_01D02B60[];
extern int D_01D02BF0;
extern HeapCfg D_01D02C10;
extern u8 D_01D13500[];
extern Blk176 g_GsEnvInitPacket;

void pppGetRotMatrixY(void *mtx, int angle);
void sceVu0ApplyMatrix(void *out, void *m, void *in);
void sceVu0AddVector(float *d, float *a, float *b);
void op_packet_add_ot_after_ppp(void *p, int a, int b, int c);
float MsGetChrBtlDir(int id);
float MsGetChrGround(int id);
int MsEffectMotionLevel(int id);
void MsEffectEndMotion(int h, int v);
int func_001CE050_i(int h, int v) __asm__("MsEffectSetMotion");
int MsGetEff2Chr(int id);
int op_oef2_se_on(void *h, int a, int b);
int func_0029B830_i(int id) __asm__("op_et_cue_busy_check");
void op_oef2_set2(void *res);
int Sg_GetCurExecFrames(void);
void Ch_ModelSetHide(void *h, int a, int b);
int MsGetChrPos(int chr, float *pos);
void yiSetColorScale(float *v);
void yiRenderEnable(int n);
void yiRenderDisable(int n);
struct SgDBuffDc;
struct SgDBuffDc *Sg_GetDBuffDC(s32 *p);
float frnd(void);

void vec3_from_yaw_len(float *out, float len, int angle)
{
    float m[16];
    float z;
    float one;

    pppGetRotMatrixY(m, -angle);
    one = 1.0f;
    z = 0.0f;
    out[0] = len;
    out[2] = z;
    out[1] = z;
    out[3] = one;
    sceVu0ApplyMatrix(out, m, out);
}

void vec3_rotate_neg_yaw(float *out, int angle, float *in)
{
    float m[16];

    pppGetRotMatrixY(m, -angle);
    sceVu0ApplyMatrix(out, m, in);
}

void obliteration_cue_resources(void *res)
{
    void **p0 = &D_01B01BB4;
    void **p1 = &D_01B01BB8;

    op_oef2_set2(res);
    op_oef2_tex_clut_cue_multi(res, 0, 1000, 0x100);
    op_oef2_sound_cue_multi(res, 0, 1000, 0x100);
    *p0 = op_oef2_a_get(res, 6, 0);
    *p1 = op_oef2_a_get(res, 6, 1);
}

void obliteration_actor_init(P49Ent *e, int chr)
{
    int pad[4];

    e->chr = chr;
    if (chr != 255) {
        e->hnd = MsGetChrHandle(e->chr);
        e->a14 = (int)(MsGetChrBtlDir(e->chr) * 32768.0f / 3.1415927f);
        MsGetChrPos(e->chr, e->pos);
    }
}

void penance_actor_set_motion(P49Ent *e, int state)
{
    if (e->chr != 255) {
        e->cnt = 0;
        e->state = state;
        e->dur = func_001CE050_i(e->chr, state);
    }
}

float effect_trapezoid_envelope(int cur, int start, int fin, int hold, int fout)
{
    int t = cur - start;

    if (t > 0) {
        hold -= start;
        if (t < hold + fout) {
            if (t <= fin) {
                return (float)t / (float)fin;
            }
            if (t > hold) {
                return 1.0f - (float)(t - hold) / (float)fout;
            }
            return 1.0f;
        }
    }
    return 0.0f;
}

void obliteration_color_scale_step(int cur, int start, int fin, int hold, int fout, int unused,
    float a, float b, float c, float d)
{
    float v[4];
    float k;

    k = effect_trapezoid_envelope(cur, start, fin, hold, fout);
    v[0] = 1.0f - a * k;
    v[1] = 1.0f - b * k;
    v[2] = 1.0f - c * k;
    v[3] = 1.0f - d * k;
    yiSetColorScale(v);
}

#define SHARED_FN scene_screen_flash_draw
#include "shared/func_01B048A8_09559.inc.c"
#undef SHARED_FN

void effect_ot_restore_gs_env(void)
{
    D_01B01A00 = g_GsEnvInitPacket;
    op_packet_add_ot_after_ppp(&D_01B01A00, 0xb, 1, 0);
}

void obliteration_fb_fade_quad_step(int cur, int start, int fin, int hold, int fout, int alpha)
{
    float k;
    s32 idx;
    u8 *base;
    unsigned long long *rec;
    unsigned long long *q;
    int *w;
    float *f;

    k = effect_trapezoid_envelope(cur, start, fin, hold, fout);
    if (k != 0.0f) {
        alpha = (int)((float)alpha * k);
        base = (u8 *)Sg_GetDBuffDC(&idx);
        q = (unsigned long long *)D_01B01AB0;
        w = (int *)D_01B01AB0;
        f = (float *)D_01B01AB0;
        rec = (unsigned long long *)(((idx & 1) == 0) ? base + 0x1D0 : base + 0x60);
        q[2] = 0xE02A400000008001ULL;
        q[3] = 0x005252525216EEEEULL;
        q[4] = 0x0000008000000080ULL;
        q[5] = 0x3B;
        q[6] = 0x44;
        q[7] = 0x42;
        q[8] = rec[4];
        q[9] = 0x18;
        q[10] = 0x067C007FC00AULL;
        w[30] = 0x80;
        q[11] = 8;
        q[12] = 0x24020000ULL | (long long)(((int)(rec[0] & 0x1FF)) << 5) | 0x240000000ULL;
        q[13] = 0;
        f[32] = 0.0f;
        w[29] = 0x80;
        f[33] = 0.0f;
        f[34] = 1.0f;
        w[31] = alpha;
        w[28] = 0x80;
        f[35] = 0.0f;
        w[36] = 0x6FE0;
        w[37] = 0x72E0;
        w[45] = 0x72E0;
        w[38] = 0xFFFFFF;
        w[39] = 0;
        f[40] = 1.0f;
        f[41] = 0.0f;
        f[42] = 1.0f;
        f[43] = 0.0f;
        w[44] = 0x9010;
        w[46] = 0xFFFFFF;
        w[47] = 0;
        f[48] = 0.0f;
        f[49] = 0.8125f;
        f[50] = 1.0f;
        f[51] = 0.0f;
        w[52] = 0x6FE0;
        w[53] = 0x8D10;
        w[54] = 0xFFFFFF;
        w[55] = 0;
        f[57] = 0.8125f;
        f[56] = 1.0f;
        f[58] = 1.0f;
        f[59] = 0.0f;
        w[60] = 0x9010;
        w[63] = 0;
        w[61] = 0x8D10;
        w[62] = 0xFFFFFF;
        op_packet_add_ot_after_ppp(D_01B01AB0, 0x10, 1, 0);
        effect_ot_restore_gs_env();
    }
}

void particle_slot_start_transform(OefParticleSlot *o, int id,
    float x, float y, float z, float rx, float ry, float rz,
    float sx, float sy, float sz)
{
    g_PppCurrentHeapMgr = &D_01B02AD0;
    _pppStartPart(&o->runtime, 0x1000, PARTICLE_PART(D_01D02C10.parts, id), 1);
    o->effect.rotation[0] = (int)rx;
    o->effect.rotation[1] = (int)ry;
    o->effect.position[0] = x;
    o->effect.rotation[2] = (int)rz;
    o->effect.position[1] = y;
    o->effect.position[2] = z;
    o->effect.scale[0] = sx;
    o->effect.scale[1] = sy;
    o->effect.scale[2] = sz;
    o->effect.position[3] = 1.0f;
    o->effect.enabled = 1;
    o->effect.flag5C = 1;
    o->effect.scale[3] = 1.0f;
}

#define SHARED_FN particle_slot_update_active
#define SHARED_S1 D_01B02AD0
#include "shared/func_01B00B28_09748.inc.c"
#undef SHARED_FN
#undef SHARED_S1

int obliteration_init(int eff_id)
{
    int targetCount;
    u8 *list;
    int i;
    P49Ent *e;
    float n;

    D_01B01BB0 = eff_id;
    D_01D02B04 = MsGetEff2Chr(eff_id);
    D_01D02B08 = *MsGetTargetList(D_01B01BB0, &targetCount);
    D_01D02B0C = MsGetChrHandle(D_01D02B04);
    D_01D02B10 = MsGetChrHandle(D_01D02B08);
    obliteration_actor_init(&D_01D02B30, D_01D02B04);
    D_01D02B20[0] = D_01D02B20[1] = D_01D02B20[2] = 0.0f;
    list = MsGetTargetList(D_01B01BB0, &D_01D02BF0);
    for (i = 0; i < D_01D02BF0; i++) {
        e = &D_01D02B60[i];
        obliteration_actor_init(e, list[i]);
        D_01D02B20[0] += e->pos[0];
        D_01D02B20[1] += MsGetChrGround(e->chr);
        D_01D02B20[2] += e->pos[2];
    }
    n = (float)D_01D02BF0;
    D_01D02B20[0] /= n;
    D_01D02B20[1] /= n;
    D_01D02B20[2] /= n;
    D_01D02B20[3] = 1.0f;
    D_01B01BC4 = -1;
    D_01D02B00 = 0;
    D_01B01BC0 = 0;
    D_01B01BBC = 0;
    obliteration_cue_resources(D_01D13500);
    _pppInitData(&D_01D02C10, D_01B00040);
    pppInitEnv(&D_01B02AD0, &D_01D02C10, D_01B02B00, 0x100000);
    yiRenderEnable(4);
    return 0;
}

int func_01B010A8(void)
{
    return 0;
}

int func_01B010B0(void)
{
    return 0;
}

void obliteration_get_muzzle_pos(float *out, float len)
{
    float a[4];
    float b[4];

    Ch_ElemGetPos(D_01D02B30.hnd, 0x11, 0, (struct Vec4 *)a);
    Ch_ElemGetPos(D_01D02B30.hnd, 0x14, 0, (struct Vec4 *)b);
    vec3_from_yaw_len(out, len, D_01D02B30.a14);
    out[0] += (a[0] + b[0]) * 0.5f;
    out[1] = (a[1] + b[1]) * 0.5f + 5.0f;
    out[2] += (a[2] + b[2]) * 0.5f;
    out[3] = 1.0f;
}

int obliteration_update(void)
{
    int n;
    unsigned sw;
    float *t;
    P49Ent *e;
    float v[4];
    float ry;
    float sz;
    P49Ent *e2;
    static void *keep[5] = { &&L_c0, &&L_c1, &&L_c2, &&L_c3, &&L_c4 };

    if (D_01B00540 == 0) {
        if (func_0029B830_i(D_01B01BB0) != 0) {
            return 0;
        }
        D_01B00540++;
    }
    if (D_01B00544 == 0) {
        D_01B00544 = 1;
        MsEffectReady(D_01B01BB0, 0);
    }
    if (D_01B00548 == 0) {
        if (MsEffectMotionLevel(D_01B01BB0) > 0) {
            D_01B00548 += 1;
        } else {
            return 0;
        }
    }
    if (Sg_GetCurExecFrames() == 0) {
        g_pppUpdatePaused = 1;
    } else {
        g_pppUpdatePaused = 0;
    }
    if (g_pppUpdatePaused != 0) {
        return 0;
    }
    if (D_01D02B00 == 0) {
        op_oef2_se_on(D_01B01BB4, 64, 256);
        penance_actor_set_motion(&D_01D02B30, 0xC0);
    }
    e = &D_01D02B30;
    for (n = 0; n < 1; n++, e++) {
        sw = e->state - 0xC0;
        if (sw >= 5) {
            continue;
        }
        goto *D_01B019B0[sw]; /* DEBT(GOTO): computed goto jump table; switch likely original */
    L_c0:
        if (e->cnt == e->dur) {
            penance_actor_set_motion(e, 0xC1);
        }
        continue;
    L_c1:
        if (e->cnt == 0x58) {
            particle_slot_start_transform(&D_01B01BD0, 2, 0.0f, 0.0f, 0.0f, 0.0f,
                (float)(-e->a14 - 0x4000), 0.0f, 0.3f, 0.3f, 0.3f);
            penance_actor_set_motion(e, 0xC2);
        }
        continue;
    L_c2:
        if (e->cnt == e->dur) {
            penance_actor_set_motion(e, 0xC3);
        }
        continue;
    L_c3:
        if (e->cnt == 0x2C) {
            penance_actor_set_motion(e, 0xC4);
        }
        continue;
    L_c4:
        if (e->cnt == e->dur) {
            MsEffectEndMotion(e->chr, 0);
        }
    }
    n = D_01D02B00 - 15;
    if ((unsigned)n < 0x58 && (unsigned)n % 7 == 0) {
        if (D_01B01BBC < 12) {
            t = D_01B00550[D_01B01BBC];
            particle_slot_start_transform(&D_01B024D0[D_01B01BBC], 3,
                t[0], t[1], t[2],
                0.0f, (float)(-D_01D02B30.a14 - 0x4000), 0.0f, 0.4f, 0.4f, 0.4f);
            D_01B01BBC++;
        }
    }
    if (D_01B01BD0.effect.enabled != 0) {
        obliteration_get_muzzle_pos(D_01B01BD0.effect.position, 20.0f);
        if (D_01B01BD0.runtime.currentTime == 0x3C000) {
            particle_slot_start_transform(&D_01B01C50, 1, 0.0f, 0.0f, 0.0f, -3640.0f,
                (float)(-D_01D02B30.a14 - 0x4000), 0.0f, 0.3f, 0.3f, 0.3f);
            D_01B01BC4 = 0;
        }
    }
    if (D_01B01C50.effect.enabled != 0) {
        obliteration_get_muzzle_pos(D_01B01C50.effect.position, 15.0f);
    }
    if (D_01B01BC4 >= 0 && D_01B01BC0 < 16) {
        n = D_01B01BC4 - 0x50;
        if (n == 0) {
            op_oef2_se_on(D_01B01BB8, 64, 256);
        }
        if ((unsigned)n < 0x20 && (n & 1) == 0) {
            v[0] = (float)(((double)(frnd() - 1.0f) - 0.5) * 50.0);
            v[2] = (float)(((double)(frnd() - 1.0f) - 0.5) * 100.0);
            v[1] = 0.0f;
            v[3] = 1.0f;
            vec3_rotate_neg_yaw(v, D_01D02B30.a14, v);
            sceVu0AddVector(v, v, D_01D02B20);
            ry = (frnd() - 1.0f) * 65536.0f;
            sz = frnd() - 1.0f;
            sz = sz * 0.1f + 0.25f;
            particle_slot_start_transform(&D_01B01CD0[D_01B01BC0], 0, v[0], v[1] - 1.0f, v[2], 0.0f,
                ry, 0.0f, sz, sz, sz);
            D_01B01BC0++;
        }
        if (n == 0x1E) {
            MsSetDamage(D_01B01BB0, -5, 0);
        }
        D_01B01BC4++;
    }
    if (g_pppUpdatePaused == 0) {
        int j = 0;
        e2 = &D_01D02B30;
        do {
            e2->cnt++;
            e2++;
        } while (--j >= 0);
    }
    return 0;
}

int obliteration_draw(void)
{
    float m[16];
    union { float f[4]; u_long128 q; } t;
    OefParticleSlot *p;
    P49Ent *e;
    int i;
    int k;
    int alive;

    if (D_01B00548 == 0 || D_01D02B00 < 0) {
        __asm__(""); /* DEBT(ORDER): prevent early-return block merge */
        return 0;
    }
    g_pppPacketPtr = D_01C02B00;
    g_PppCurrentHeapMgr = &D_01B02AD0;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    alive = 1;
    MsCopyCameraMatrix(g_pppCameraMatrix);
    obliteration_color_scale_step(D_01D02B00, 0, 60, 270, 60, 0x44, 0.66f, 0.66f, 0.66f, 0.66f);
    scene_screen_flash_draw(D_01B01BC4, 0x50, 1, 0x1E, 0xFF, 0xFF, 0xFF, 0x44);
    particle_slot_update_active(&D_01B01BD0);
    particle_slot_update_active(&D_01B01C50);
    p = D_01B01CD0;
    for (i = 0; i < 16; i++, p++) {
        particle_slot_update_active(p);
        if (p->effect.enabled != 0) {
            alive = 0;
        }
    }
    p = D_01B024D0;
    i = 12;
    Ch_ElemGetMatrix(D_01D02B30.hnd, 6, m);
    for (; i != 0; i--, p++) {
        if (p->effect.enabled != 0) {
            t.q = p->savedPose.position;
            sceVu0ApplyMatrix(&p->runtime.pose.position, m, &t);
            particle_slot_update_active(p);
            p->savedPose.position = t.q;
        }
    }
    if (D_01B01BC0 != 0 && alive != 0) {
        e = &D_01D02B30;
        for (k = 0; k >= 0; k--, e++) {
            MsEffectEndMotion(e->chr, 0);
        }
        yiRenderDisable(4);
        MsEffectTerminate(D_01B01BB0);
    }
    obliteration_fb_fade_quad_step(D_01B01BC4, 0, 1, 100, 20, 96);
    if (g_pppUpdatePaused == 0) {
        D_01D02B00++;
        return 0;
    }
    return 0;
}

int func_01B01998(void)
{
    return 0;
}

void func_01B019A0(void)
{
}
