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

extern T6_PrOps g_particle_prop_ops[];
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern int g_effect_id;
extern void *g_sound_cue_0;
extern void *g_sound_cue_1;
extern void *g_sound_cue_2;
extern OefParticleSlot g_caster_part;
extern OefParticleSlot g_target_part;
extern HeapMgr g_particle_heap_mgr;
extern u8 g_particle_heap_mem[];
extern u8 g_ppp_packet_mem[];
extern int g_effect_frame;
extern int g_caster_id;
extern int g_target_id;
extern struct Chr *g_caster_chr;
extern struct Chr *g_target_chr;
extern P48Ent g_penance_actors[3];
extern HeapCfg g_particle_cfg_data;
extern u8 g_effect_oef2_data[];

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
    void **p0 = &g_sound_cue_0;
    void **p1 = &g_sound_cue_1;
    void **p2 = &g_sound_cue_2;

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

int immolation_init(int eff_id)
{
    int targetCount;

    g_effect_id = eff_id;
    g_caster_id = MsGetEff2Chr(eff_id);
    g_target_id = *MsGetTargetList(g_effect_id, &targetCount);
    g_caster_chr = MsGetChrHandle(g_caster_id);
    g_target_chr = MsGetChrHandle(g_target_id);
    penance_actor_init(&g_penance_actors[0], g_caster_id);
    penance_actor_init(&g_penance_actors[1], g_caster_id + 1);
    penance_actor_init(&g_penance_actors[2], g_caster_id + 2);
    g_effect_frame = 0;
    immolation_cue_resources(g_effect_oef2_data);
    _pppInitData(&g_particle_cfg_data, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, &g_particle_cfg_data, g_particle_heap_mem, 0x100000);
    Ch_ModelSetHide(g_penance_actors[0].hnd, 0, 1);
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

int immolation_update(void)
{
    int i;
    int j;
    P48Ent *e;
    float v[4];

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
    if (g_effect_frame == 0) {
        op_oef2_se_on(g_sound_cue_0, 64, 256);
        penance_actor_set_motion(&g_penance_actors[0], 176);
        penance_actor_set_motion(&g_penance_actors[1], 176);
        penance_actor_set_motion(&g_penance_actors[2], 176);
    }
    e = g_penance_actors;
    for (i = 0; i < 3; i++, e++) {
        switch (e->state) {
        case 176:
            if (e->cnt == e->dur) {
                penance_actor_set_motion(e, 177);
            }
            break;
        case 177:
            if (i == 0 && e->cnt == 34) {
                particle_slot_start_transform(&g_caster_part, 0, 0.0f, 0.0f, 0.0f, 0.0f,
                    (float)(-e->a16 - 0x4000), 0.0f, 0.15f, 0.15f, 0.15f);
                Ch_ElemGetPos(g_penance_actors[0].hnd, 38, 0, &g_caster_part.runtime.pose.position);
                /* DEBT(REG): stage the angle in a1 for the vector helper. */
                { register int ang __asm__("$5") = g_penance_actors[0].a16;
                vec3_from_yaw_len(v, 10.0f, ang); }
                g_caster_part.effect.position[0] += v[0];
                g_caster_part.effect.position[1] -= 20.0f;
                g_caster_part.effect.position[2] += v[2];
                g_caster_part.effect.position[3] = 1.0f;
                op_oef2_se_on(g_sound_cue_1, 64, 256);
            }
            if (e->cnt == 90) {
                penance_actor_set_motion(e, 178);
            }
            break;
        case 178:
            break;
        }
    }
    if (g_caster_part.effect.enabled != 0) {
        if (g_caster_part.runtime.currentTime == 0x50000) {
            op_oef2_se_on(g_sound_cue_2, 64, 256);
            particle_slot_start_transform(&g_target_part, 1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.3f, 0.3f, 0.3f);
        }
    }
    if (g_target_part.effect.enabled != 0) {
        MsGetChrPos(g_target_id, g_target_part.effect.position);
        g_target_part.effect.position[1] = MsGetChrGround(g_target_id) - 1.0f;
        if (g_target_part.runtime.currentTime == 0xf000) {
            MsSetDamage(g_effect_id, -5, 0);
        }
    }
    if (g_pppUpdatePaused == 0) {
        j = 2;
        e = g_penance_actors;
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

    if (g_motion_ready == 0 || g_effect_frame < 0) {
        return 0;
    }
    g_pppPacketPtr = g_ppp_packet_mem;
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    if (g_caster_part.effect.enabled != 0) {
        n = g_caster_part.runtime.currentTime >> 12;
        if (n < 30) {
            op_flash_path3(((n << 6) / 30) << 24, 0x44, 0);
        } else if (n < 80) {
            op_flash_path3(0x40000000, 0x44, 0);
        } else {
            scene_screen_flash_draw(n, 80, 1, 8, 255, 255, 255, 0x44);
        }
    }
    particle_slot_update_active(&g_caster_part);
    particle_slot_update_active(&g_target_part);
    if (g_penance_actors[0].state == 178 && g_penance_actors[0].cnt == g_penance_actors[0].dur) {
        e = g_penance_actors;
        for (i = 2; i >= 0; i--, e++) {
            MsEffectEndMotion(e->chr, 0);
        }
        MsEffectTerminate(g_effect_id);
    }
    g_effect_frame++;
    return 0;
}

int effect_callback3c_stub(void)
{
    return 0;
}

void effect_optional_callbacks_stub(void)
{
}
