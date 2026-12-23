#include "particle_runtime.h"
#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09748
 * Load base: 0x01B00000, .text: 0x01B00738..0x01B01258 (14 functions)
 */
#include "oef_particle_slot.h"

typedef struct P48Ent {
    int chr;           /* 0x00 */
    struct Chr *hnd;   /* 0x04 */
    int state;         /* 0x08 */
    int dur;           /* 0x0C */
    int cnt;           /* 0x10 */
    short a14;         /* 0x14 */
    short a16;         /* 0x16 */
} P48Ent;

extern T6_PrOps D_01B00040[];
extern int D_01B00720;
extern int D_01B00724;
extern int D_01B00728;
extern int D_01B01280;
extern void *D_01B01284;
extern void *D_01B01288;
extern void *D_01B0128C;
extern OefParticleSlot D_01B01290;
extern OefParticleSlot D_01B01310;
extern HeapMgr D_01B01390;
extern u8 D_01B013C0[];
extern u8 D_01C013C0[];
extern int D_01D013C0;
extern int D_01D013C4;
extern int D_01D013C8;
extern struct Chr *D_01D013CC;
extern struct Chr *D_01D013D0;
extern P48Ent D_01D013F0[3];
extern HeapCfg D_01D01450;
extern u8 D_01D158F0[];

void pppGetRotMatrixY(void *mtx, int angle);
void sceVu0ApplyMatrix(void *out, void *m, void *in);
void op_packet_add_ot_after_ppp(void *p, int a, int b, int c);
void op_flash_path3(u32 rgba, int a, int b);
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

#define SHARED_FN scene_screen_flash_draw
#include "shared/func_01B048A8_09559.inc.c"
#undef SHARED_FN

void immolation_cue_resources(void *res)
{
    void **p0 = &D_01B01284;
    void **p1 = &D_01B01288;
    void **p2 = &D_01B0128C;

    op_oef2_set2(res);
    op_oef2_tex_clut_cue_multi(res, 0, 1000, 0x100);
    op_oef2_sound_cue_multi(res, 0, 1000, 0x100);
    *p0 = op_oef2_a_get(res, 6, 0);
    *p1 = op_oef2_a_get(res, 6, 1);
    *p2 = op_oef2_a_get(res, 6, 2);
}

void penance_actor_init(P48Ent *e, int chr)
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

void penance_actor_set_motion(P48Ent *e, int state)
{
    if (e->chr != 255) {
        e->cnt = 0;
        e->state = state;
        e->dur = func_001CE050_i(e->chr, state);
    }
}

void particle_slot_start_transform(OefParticleSlot *o, int id,
    float x, float y, float z, float rx, float ry, float rz,
    float sx, float sy, float sz)
{
    g_PppCurrentHeapMgr = &D_01B01390;
    _pppStartPart(&o->runtime, 0x1000, PARTICLE_PART(D_01D01450.parts, id), 1);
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
#define SHARED_S1 D_01B01390
#include "shared/func_01B00B28_09748.inc.c"
#undef SHARED_FN
#undef SHARED_S1

int immolation_init(int eff_id)
{
    int targetCount;

    D_01B01280 = eff_id;
    D_01D013C4 = MsGetEff2Chr(eff_id);
    D_01D013C8 = *MsGetTargetList(D_01B01280, &targetCount);
    D_01D013CC = MsGetChrHandle(D_01D013C4);
    D_01D013D0 = MsGetChrHandle(D_01D013C8);
    penance_actor_init(&D_01D013F0[0], D_01D013C4);
    penance_actor_init(&D_01D013F0[1], D_01D013C4 + 1);
    penance_actor_init(&D_01D013F0[2], D_01D013C4 + 2);
    D_01D013C0 = 0;
    immolation_cue_resources(D_01D158F0);
    _pppInitData(&D_01D01450, D_01B00040);
    pppInitEnv(&D_01B01390, &D_01D01450, D_01B013C0, 0x100000);
    Ch_ModelSetHide(D_01D013F0[0].hnd, 0, 1);
    return 0;
}

int func_01B00CD0(void)
{
    return 0;
}

int func_01B00CD8(void)
{
    return 0;
}

int immolation_update(void)
{
    int i;
    int j;
    P48Ent *e;
    float v[4];

    if (D_01B00720 == 0) {
        if (func_0029B830_i(D_01B01280) != 0) {
            return 0;
        }
        D_01B00720++;
    }
    if (D_01B00724 == 0) {
        D_01B00724 = 1;
        MsEffectReady(D_01B01280, 0);
    }
    if (D_01B00728 == 0) {
        if (MsEffectMotionLevel(D_01B01280) > 0) {
            D_01B00728 += 1;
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
    if (D_01D013C0 == 0) {
        op_oef2_se_on(D_01B01284, 64, 256);
        penance_actor_set_motion(&D_01D013F0[0], 176);
        penance_actor_set_motion(&D_01D013F0[1], 176);
        penance_actor_set_motion(&D_01D013F0[2], 176);
    }
    e = D_01D013F0;
    for (i = 0; i < 3; i++, e++) {
        switch (e->state) {
        case 176:
            if (e->cnt == e->dur) {
                penance_actor_set_motion(e, 177);
            }
            break;
        case 177:
            if (i == 0 && e->cnt == 34) {
                particle_slot_start_transform(&D_01B01290, 0, 0.0f, 0.0f, 0.0f, 0.0f,
                    (float)(-e->a16 - 0x4000), 0.0f, 0.15f, 0.15f, 0.15f);
                Ch_ElemGetPos(D_01D013F0[0].hnd, 38, 0, &D_01B01290.runtime.pose.position);
                /* DEBT(REG): stage the angle in a1 for the vector helper. */
                { register int ang __asm__("$5") = D_01D013F0[0].a16;
                vec3_from_yaw_len(v, 10.0f, ang); }
                D_01B01290.effect.position[0] += v[0];
                D_01B01290.effect.position[1] -= 20.0f;
                D_01B01290.effect.position[2] += v[2];
                D_01B01290.effect.position[3] = 1.0f;
                op_oef2_se_on(D_01B01288, 64, 256);
            }
            if (e->cnt == 90) {
                penance_actor_set_motion(e, 178);
            }
            break;
        case 178:
            break;
        }
    }
    if (D_01B01290.effect.enabled != 0) {
        if (D_01B01290.runtime.currentTime == 0x50000) {
            op_oef2_se_on(D_01B0128C, 64, 256);
            particle_slot_start_transform(&D_01B01310, 1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.3f, 0.3f, 0.3f);
        }
    }
    if (D_01B01310.effect.enabled != 0) {
        MsGetChrPos(D_01D013C8, D_01B01310.effect.position);
        D_01B01310.effect.position[1] = MsGetChrGround(D_01D013C8) - 1.0f;
        if (D_01B01310.runtime.currentTime == 0xf000) {
            MsSetDamage(D_01B01280, -5, 0);
        }
    }
    if (g_pppUpdatePaused == 0) {
        j = 2;
        e = D_01D013F0;
        do {
            e->cnt++;
            e++;
        } while (--j >= 0);
    }
    return 0;
}

int immolation_draw(void)
{
    u32 n;
    int i;
    P48Ent *e;

    if (D_01B00728 == 0 || D_01D013C0 < 0) {
        return 0;
    }
    g_pppPacketPtr = D_01C013C0;
    g_PppCurrentHeapMgr = &D_01B01390;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    if (D_01B01290.effect.enabled != 0) {
        n = D_01B01290.runtime.currentTime >> 12;
        if (n < 30) {
            op_flash_path3(((n << 6) / 30) << 24, 0x44, 0);
        } else if (n < 80) {
            op_flash_path3(0x40000000, 0x44, 0);
        } else {
            scene_screen_flash_draw(n, 80, 1, 8, 255, 255, 255, 0x44);
        }
    }
    particle_slot_update_active(&D_01B01290);
    particle_slot_update_active(&D_01B01310);
    if (D_01D013F0[0].state == 178 && D_01D013F0[0].cnt == D_01D013F0[0].dur) {
        e = D_01D013F0;
        for (i = 2; i >= 0; i--, e++) {
            MsEffectEndMotion(e->chr, 0);
        }
        MsEffectTerminate(D_01B01280);
    }
    D_01D013C0++;
    return 0;
}

int func_01B01248(void)
{
    return 0;
}

void func_01B01250(void)
{
}
