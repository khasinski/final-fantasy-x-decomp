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

extern T6_PrOps g_particle_prop_ops[];
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern float g_attached_part_offsets[][4];
extern Blk176 g_gs_env_restore_packet;
extern u8 g_fb_fade_packet[];
extern int g_effect_id;
extern void *g_sound_cue_0;
extern void *g_sound_cue_1;
extern int g_attached_part_count;
extern int g_impact_part_count;
extern int g_muzzle_second_part_frame;
extern OefParticleSlot g_muzzle_first_part;
extern OefParticleSlot g_muzzle_second_part;
extern OefParticleSlot g_impact_parts[16];
extern OefParticleSlot g_attached_parts[12];
extern void *g_penance_motion_jump_table[5];
extern HeapMgr g_particle_heap_mgr;
extern u8 g_particle_heap_mem[];
extern u8 g_ppp_packet_mem[];
extern int g_effect_frame;
extern int g_caster_id;
extern int g_target_id;
extern struct Chr *g_caster_chr;
extern struct Chr *g_target_chr;
extern float g_target_center[4];
extern P49Ent g_caster_actor;
extern P49Ent g_target_actors[];
extern int g_target_count;
extern HeapCfg g_particle_cfg_data;
extern u8 g_effect_oef2_data[];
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
    void **p0 = &g_sound_cue_0;
    void **p1 = &g_sound_cue_1;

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
    g_gs_env_restore_packet = g_GsEnvInitPacket;
    op_packet_add_ot_after_ppp(&g_gs_env_restore_packet, 0xb, 1, 0);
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
        q = (unsigned long long *)g_fb_fade_packet;
        w = (int *)g_fb_fade_packet;
        f = (float *)g_fb_fade_packet;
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
        op_packet_add_ot_after_ppp(g_fb_fade_packet, 0x10, 1, 0);
        effect_ot_restore_gs_env();
    }
}

void particle_slot_start_transform(OefParticleSlot *o, int id,
    float x, float y, float z, float rx, float ry, float rz,
    float sx, float sy, float sz)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(&o->runtime, 0x1000, PARTICLE_PART(g_particle_cfg_data.parts, id), 1);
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
#define SHARED_S1 g_particle_heap_mgr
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

    g_effect_id = eff_id;
    g_caster_id = MsGetEff2Chr(eff_id);
    g_target_id = *MsGetTargetList(g_effect_id, &targetCount);
    g_caster_chr = MsGetChrHandle(g_caster_id);
    g_target_chr = MsGetChrHandle(g_target_id);
    obliteration_actor_init(&g_caster_actor, g_caster_id);
    g_target_center[0] = g_target_center[1] = g_target_center[2] = 0.0f;
    list = MsGetTargetList(g_effect_id, &g_target_count);
    for (i = 0; i < g_target_count; i++) {
        e = &g_target_actors[i];
        obliteration_actor_init(e, list[i]);
        g_target_center[0] += e->pos[0];
        g_target_center[1] += MsGetChrGround(e->chr);
        g_target_center[2] += e->pos[2];
    }
    n = (float)g_target_count;
    g_target_center[0] /= n;
    g_target_center[1] /= n;
    g_target_center[2] /= n;
    g_target_center[3] = 1.0f;
    g_muzzle_second_part_frame = -1;
    g_effect_frame = 0;
    g_impact_part_count = 0;
    g_attached_part_count = 0;
    obliteration_cue_resources(g_effect_oef2_data);
    _pppInitData(&g_particle_cfg_data, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, &g_particle_cfg_data, g_particle_heap_mem, 0x100000);
    yiRenderEnable(4);
    return 0;
}

int effect_release_stub(void)
{
    return 0;
}

int effect_callback08_stub(void)
{
    return 0;
}

void obliteration_get_muzzle_pos(float *out, float len)
{
    float a[4];
    float b[4];

    Ch_ElemGetPos(g_caster_actor.hnd, 0x11, 0, (struct Vec4 *)a);
    Ch_ElemGetPos(g_caster_actor.hnd, 0x14, 0, (struct Vec4 *)b);
    vec3_from_yaw_len(out, len, g_caster_actor.a14);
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

    if (g_cue_done == 0) {
        if (func_0029B830_i(g_effect_id) != 0) {
            return 0;
        }
        g_cue_done++;
    }
    if (g_ready_sent == 0) {
        g_ready_sent = 1;
        MsEffectReady(g_effect_id, 0);
    }
    if (g_motion_ready == 0) {
        if (MsEffectMotionLevel(g_effect_id) > 0) {
            g_motion_ready += 1;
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
    if (g_effect_frame == 0) {
        op_oef2_se_on(g_sound_cue_0, 64, 256);
        penance_actor_set_motion(&g_caster_actor, 0xC0);
    }
    e = &g_caster_actor;
    for (n = 0; n < 1; n++, e++) {
        sw = e->state - 0xC0;
        if (sw >= 5) {
            continue;
        }
        goto *g_penance_motion_jump_table[sw]; /* DEBT(GOTO): computed goto jump table; switch likely original */
    L_c0:
        if (e->cnt == e->dur) {
            penance_actor_set_motion(e, 0xC1);
        }
        continue;
    L_c1:
        if (e->cnt == 0x58) {
            particle_slot_start_transform(&g_muzzle_first_part, 2, 0.0f, 0.0f, 0.0f, 0.0f,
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
    n = g_effect_frame - 15;
    if ((unsigned)n < 0x58 && (unsigned)n % 7 == 0) {
        if (g_attached_part_count < 12) {
            t = g_attached_part_offsets[g_attached_part_count];
            particle_slot_start_transform(&g_attached_parts[g_attached_part_count], 3,
                t[0], t[1], t[2],
                0.0f, (float)(-g_caster_actor.a14 - 0x4000), 0.0f, 0.4f, 0.4f, 0.4f);
            g_attached_part_count++;
        }
    }
    if (g_muzzle_first_part.effect.enabled != 0) {
        obliteration_get_muzzle_pos(g_muzzle_first_part.effect.position, 20.0f);
        if (g_muzzle_first_part.runtime.currentTime == 0x3C000) {
            particle_slot_start_transform(&g_muzzle_second_part, 1, 0.0f, 0.0f, 0.0f, -3640.0f,
                (float)(-g_caster_actor.a14 - 0x4000), 0.0f, 0.3f, 0.3f, 0.3f);
            g_muzzle_second_part_frame = 0;
        }
    }
    if (g_muzzle_second_part.effect.enabled != 0) {
        obliteration_get_muzzle_pos(g_muzzle_second_part.effect.position, 15.0f);
    }
    if (g_muzzle_second_part_frame >= 0 && g_impact_part_count < 16) {
        n = g_muzzle_second_part_frame - 0x50;
        if (n == 0) {
            op_oef2_se_on(g_sound_cue_1, 64, 256);
        }
        if ((unsigned)n < 0x20 && (n & 1) == 0) {
            v[0] = (float)(((double)(frnd() - 1.0f) - 0.5) * 50.0);
            v[2] = (float)(((double)(frnd() - 1.0f) - 0.5) * 100.0);
            v[1] = 0.0f;
            v[3] = 1.0f;
            vec3_rotate_neg_yaw(v, g_caster_actor.a14, v);
            sceVu0AddVector(v, v, g_target_center);
            ry = (frnd() - 1.0f) * 65536.0f;
            sz = frnd() - 1.0f;
            sz = sz * 0.1f + 0.25f;
            particle_slot_start_transform(&g_impact_parts[g_impact_part_count], 0, v[0], v[1] - 1.0f, v[2], 0.0f,
                ry, 0.0f, sz, sz, sz);
            g_impact_part_count++;
        }
        if (n == 0x1E) {
            MsSetDamage(g_effect_id, -5, 0);
        }
        g_muzzle_second_part_frame++;
    }
    if (g_pppUpdatePaused == 0) {
        int j = 0;
        e2 = &g_caster_actor;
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

    if (g_motion_ready == 0 || g_effect_frame < 0) {
        __asm__(""); /* DEBT(ORDER): prevent early-return block merge */
        return 0;
    }
    g_pppPacketPtr = g_ppp_packet_mem;
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    alive = 1;
    MsCopyCameraMatrix(g_pppCameraMatrix);
    obliteration_color_scale_step(g_effect_frame, 0, 60, 270, 60, 0x44, 0.66f, 0.66f, 0.66f, 0.66f);
    scene_screen_flash_draw(g_muzzle_second_part_frame, 0x50, 1, 0x1E, 0xFF, 0xFF, 0xFF, 0x44);
    particle_slot_update_active(&g_muzzle_first_part);
    particle_slot_update_active(&g_muzzle_second_part);
    p = g_impact_parts;
    for (i = 0; i < 16; i++, p++) {
        particle_slot_update_active(p);
        if (p->effect.enabled != 0) {
            alive = 0;
        }
    }
    p = g_attached_parts;
    i = 12;
    Ch_ElemGetMatrix(g_caster_actor.hnd, 6, m);
    for (; i != 0; i--, p++) {
        if (p->effect.enabled != 0) {
            t.q = p->savedPose.position;
            sceVu0ApplyMatrix(&p->runtime.pose.position, m, &t);
            particle_slot_update_active(p);
            p->savedPose.position = t.q;
        }
    }
    if (g_impact_part_count != 0 && alive != 0) {
        e = &g_caster_actor;
        for (k = 0; k >= 0; k--, e++) {
            MsEffectEndMotion(e->chr, 0);
        }
        yiRenderDisable(4);
        MsEffectTerminate(g_effect_id);
    }
    obliteration_fb_fade_quad_step(g_muzzle_second_part_frame, 0, 1, 100, 20, 96);
    if (g_pppUpdatePaused == 0) {
        g_effect_frame++;
        return 0;
    }
    return 0;
}

int effect_callback3c_stub(void)
{
    return 0;
}

void effect_optional_callbacks_stub(void)
{
}
