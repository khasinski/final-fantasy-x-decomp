#include "particle_runtime.h"
#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09749
 * Load base: 0x01B00000, .text: 0x01B00618..0x01B019A8 (20 functions)
 */
#include "oef_particle_slot.h"

typedef struct ObliterationActor {
    int id;             /* 0x00 */
    struct Chr *handle; /* 0x04 */
    int motion;         /* 0x08 */
    int endFrame;       /* 0x0C: last frame of the motion */
    int frame;          /* 0x10: since the start of the motion */
    s16 battleYaw, yaw; /* 0x14 */
    u8 pad18[8];
    float pos[4];       /* 0x20 */
} ObliterationActor;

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
extern HeapMgr g_particle_heap_mgr;
extern u8 g_particle_heap_mem[];
extern u8 g_ppp_packet_mem[];
extern int g_effect_frame;
extern int g_caster_id;
extern int g_target_id;
extern struct Chr *g_caster_chr;
extern struct Chr *g_target_chr;
extern float g_target_center[4];
extern ObliterationActor g_caster_actor;
extern ObliterationActor g_target_actors[];
extern int g_target_count;
extern HeapCfg g_particle_cfg_data;
extern u8 g_effect_oef2_data[];
extern Blk176 g_GsEnvInitPacket;

void pppGetRotMatrixY(void *mtx, int angle);
void sceVu0ApplyMatrix(void *out, void *matrix, void *in);
void sceVu0AddVector(float *dst, float *lhs, float *rhs);
void op_packet_add_ot_after_ppp(void *pkt, int qwc, int prio, int unused);
float MsGetChrBtlDir(int id);
float MsGetChrGround(int id);
int MsEffectMotionLevel(int id);
void MsEffectEndMotion(int id, int motion);
int MsEffectSetMotion(int id, int motion);
int MsGetEff2Chr(int id);
int op_oef2_se_on(void *se, int pan, int volumeScale);
int op_et_cue_busy_check(int id);
void op_oef2_set2(void *res);
int Sg_GetCurExecFrames(void);
void Ch_ModelSetHide(void *chr, int index, int hide);
int MsGetChrPos(int chr, float *pos);
void yiSetColorScale(float *scale);
void yiRenderEnable(int flags);
void yiRenderDisable(int flags);
struct SgDBuffDc;
struct SgDBuffDc *Sg_GetDBuffDC(s32 *index);
float frnd(void);

void vec3_from_yaw_len(float *out, float len, int angle)
{
    float matrix[16];
    float z;
    float one;

    pppGetRotMatrixY(matrix, -angle);
    one = 1.0f;
    z = 0.0f;
    out[0] = len;
    out[2] = z;
    out[1] = z;
    out[3] = one;
    sceVu0ApplyMatrix(out, matrix, out);
}

void vec3_rotate_neg_yaw(float *out, int angle, float *in)
{
    float matrix[16];

    pppGetRotMatrixY(matrix, -angle);
    sceVu0ApplyMatrix(out, matrix, in);
}

void obliteration_cue_resources(void *res)
{
    void **cue0 = &g_sound_cue_0;
    void **cue1 = &g_sound_cue_1;

    op_oef2_set2(res);
    op_oef2_tex_clut_cue_multi(res, 0, 1000, 0x100);
    op_oef2_sound_cue_multi(res, 0, 1000, 0x100);
    *cue0 = op_oef2_a_get(res, 6, 0);
    *cue1 = op_oef2_a_get(res, 6, 1);
}

void obliteration_actor_init(ObliterationActor *actor, int chr)
{
    int pad[4]; /* DEBT(PADDING): 16 bytes of the stack, nothing uses them */

    actor->id = chr;
    if (chr != 255) {
        actor->handle = MsGetChrHandle(actor->id);
        actor->battleYaw = (int)(MsGetChrBtlDir(actor->id) * 32768.0f / 3.1415927f);
        MsGetChrPos(actor->id, actor->pos);
    }
}

void penance_actor_set_motion(ObliterationActor *actor, int motion)
{
    if (actor->id != 255) {
        actor->frame = 0;
        actor->motion = motion;
        actor->endFrame = MsEffectSetMotion(actor->id, motion);
    }
}

float effect_trapezoid_envelope(int cur, int start, int fin, int hold, int fout)
{
    int elapsed = cur - start;

    if (elapsed > 0) {
        hold -= start;
        if (elapsed < hold + fout) {
            if (elapsed <= fin) {
                return (float)elapsed / (float)fin;
            }
            if (elapsed > hold) {
                return 1.0f - (float)(elapsed - hold) / (float)fout;
            }
            return 1.0f;
        }
    }
    return 0.0f;
}

void obliteration_color_scale_step(int cur, int start, int fin, int hold, int fout, int unused,
    float red, float green, float blue, float alpha)
{
    float scale[4];
    float amount;

    amount = effect_trapezoid_envelope(cur, start, fin, hold, fout);
    scale[0] = 1.0f - red * amount;
    scale[1] = 1.0f - green * amount;
    scale[2] = 1.0f - blue * amount;
    scale[3] = 1.0f - alpha * amount;
    yiSetColorScale(scale);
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
    float amount;
    s32 idx;
    u8 *base;
    unsigned long long *rec;
    unsigned long long *quads;
    int *words;
    float *floats;

    amount = effect_trapezoid_envelope(cur, start, fin, hold, fout);
    if (amount != 0.0f) {
        alpha = (int)((float)alpha * amount);
        base = (u8 *)Sg_GetDBuffDC(&idx);
        quads = (unsigned long long *)g_fb_fade_packet;
        words = (int *)g_fb_fade_packet;
        floats = (float *)g_fb_fade_packet;
        rec = (unsigned long long *)(((idx & 1) == 0) ? base + 0x1D0 : base + 0x60);
        quads[2] = 0xE02A400000008001ULL;
        quads[3] = 0x005252525216EEEEULL;
        quads[4] = 0x0000008000000080ULL;
        quads[5] = 0x3B;
        quads[6] = 0x44;
        quads[7] = 0x42;
        quads[8] = rec[4];
        quads[9] = 0x18;
        quads[10] = 0x067C007FC00AULL;
        words[30] = 0x80;
        quads[11] = 8;
        quads[12] = 0x24020000ULL | (long long)(((int)(rec[0] & 0x1FF)) << 5) | 0x240000000ULL;
        quads[13] = 0;
        floats[32] = 0.0f;
        words[29] = 0x80;
        floats[33] = 0.0f;
        floats[34] = 1.0f;
        words[31] = alpha;
        words[28] = 0x80;
        floats[35] = 0.0f;
        words[36] = 0x6FE0;
        words[37] = 0x72E0;
        words[45] = 0x72E0;
        words[38] = 0xFFFFFF;
        words[39] = 0;
        floats[40] = 1.0f;
        floats[41] = 0.0f;
        floats[42] = 1.0f;
        floats[43] = 0.0f;
        words[44] = 0x9010;
        words[46] = 0xFFFFFF;
        words[47] = 0;
        floats[48] = 0.0f;
        floats[49] = 0.8125f;
        floats[50] = 1.0f;
        floats[51] = 0.0f;
        words[52] = 0x6FE0;
        words[53] = 0x8D10;
        words[54] = 0xFFFFFF;
        words[55] = 0;
        floats[57] = 0.8125f;
        floats[56] = 1.0f;
        floats[58] = 1.0f;
        floats[59] = 0.0f;
        words[60] = 0x9010;
        words[63] = 0;
        words[61] = 0x8D10;
        words[62] = 0xFFFFFF;
        op_packet_add_ot_after_ppp(g_fb_fade_packet, 0x10, 1, 0);
        effect_ot_restore_gs_env();
    }
}

void particle_slot_start_transform(OefParticleSlot *slot, int id,
    float x, float y, float z, float rx, float ry, float rz,
    float sx, float sy, float sz)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(&slot->runtime, 0x1000, PARTICLE_PART(g_particle_cfg_data.parts, id), 1);
    slot->effect.rotation[0] = (int)rx;
    slot->effect.rotation[1] = (int)ry;
    slot->effect.position[0] = x;
    slot->effect.rotation[2] = (int)rz;
    slot->effect.position[1] = y;
    slot->effect.position[2] = z;
    slot->effect.scale[0] = sx;
    slot->effect.scale[1] = sy;
    slot->effect.scale[2] = sz;
    slot->effect.position[3] = 1.0f;
    slot->effect.enabled = 1;
    slot->effect.flag5C = 1;
    slot->effect.scale[3] = 1.0f;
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
    ObliterationActor *actor;
    float count;

    g_effect_id = eff_id;
    g_caster_id = MsGetEff2Chr(eff_id);
    g_target_id = *MsGetTargetList(g_effect_id, &targetCount);
    g_caster_chr = MsGetChrHandle(g_caster_id);
    g_target_chr = MsGetChrHandle(g_target_id);
    obliteration_actor_init(&g_caster_actor, g_caster_id);
    g_target_center[0] = g_target_center[1] = g_target_center[2] = 0.0f;
    list = MsGetTargetList(g_effect_id, &g_target_count);
    for (i = 0; i < g_target_count; i++) {
        actor = &g_target_actors[i];
        obliteration_actor_init(actor, list[i]);
        g_target_center[0] += actor->pos[0];
        g_target_center[1] += MsGetChrGround(actor->id);
        g_target_center[2] += actor->pos[2];
    }
    count = (float)g_target_count;
    g_target_center[0] /= count;
    g_target_center[1] /= count;
    g_target_center[2] /= count;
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
    float bone0[4];
    float bone1[4];

    Ch_ElemGetPos(g_caster_actor.handle, 0x11, 0, (struct Vec4 *)bone0);
    Ch_ElemGetPos(g_caster_actor.handle, 0x14, 0, (struct Vec4 *)bone1);
    vec3_from_yaw_len(out, len, g_caster_actor.battleYaw);
    out[0] += (bone0[0] + bone1[0]) * 0.5f;
    out[1] = (bone0[1] + bone1[1]) * 0.5f + 5.0f;
    out[2] += (bone0[2] + bone1[2]) * 0.5f;
    out[3] = 1.0f;
}

int obliteration_update(void)
{
    int n;
    float *offset;
    ObliterationActor *actor;
    float pos[4];
    float yaw;
    float scale;
    ObliterationActor *caster;

    if (g_cue_done == 0) {
        if (op_et_cue_busy_check(g_effect_id) != 0) {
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
    actor = &g_caster_actor;
    for (n = 0; n < 1; n++, actor++) {
        switch (actor->motion) {
        case 0xC0:
            if (actor->frame == actor->endFrame) {
                penance_actor_set_motion(actor, 0xC1);
            }
            break;
        case 0xC1:
            if (actor->frame == 0x58) {
                particle_slot_start_transform(&g_muzzle_first_part, 2, 0.0f, 0.0f, 0.0f, 0.0f,
                    (float)(-actor->battleYaw - 0x4000), 0.0f, 0.3f, 0.3f, 0.3f);
                penance_actor_set_motion(actor, 0xC2);
            }
            break;
        case 0xC2:
            if (actor->frame == actor->endFrame) {
                penance_actor_set_motion(actor, 0xC3);
            }
            break;
        case 0xC3:
            if (actor->frame == 0x2C) {
                penance_actor_set_motion(actor, 0xC4);
            }
            break;
        case 0xC4:
            if (actor->frame == actor->endFrame) {
                MsEffectEndMotion(actor->id, 0);
            }
        }
    }
    n = g_effect_frame - 15;
    if ((unsigned)n < 0x58 && (unsigned)n % 7 == 0) {
        if (g_attached_part_count < 12) {
            offset = g_attached_part_offsets[g_attached_part_count];
            particle_slot_start_transform(&g_attached_parts[g_attached_part_count], 3,
                offset[0], offset[1], offset[2],
                0.0f, (float)(-g_caster_actor.battleYaw - 0x4000), 0.0f, 0.4f, 0.4f, 0.4f);
            g_attached_part_count++;
        }
    }
    if (g_muzzle_first_part.effect.enabled != 0) {
        obliteration_get_muzzle_pos(g_muzzle_first_part.effect.position, 20.0f);
        if (g_muzzle_first_part.runtime.currentTime == 0x3C000) {
            particle_slot_start_transform(&g_muzzle_second_part, 1, 0.0f, 0.0f, 0.0f, -3640.0f,
                (float)(-g_caster_actor.battleYaw - 0x4000), 0.0f, 0.3f, 0.3f, 0.3f);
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
            pos[0] = (float)(((double)(frnd() - 1.0f) - 0.5) * 50.0);
            pos[2] = (float)(((double)(frnd() - 1.0f) - 0.5) * 100.0);
            pos[1] = 0.0f;
            pos[3] = 1.0f;
            vec3_rotate_neg_yaw(pos, g_caster_actor.battleYaw, pos);
            sceVu0AddVector(pos, pos, g_target_center);
            yaw = (frnd() - 1.0f) * 65536.0f;
            scale = frnd() - 1.0f;
            scale = scale * 0.1f + 0.25f;
            particle_slot_start_transform(&g_impact_parts[g_impact_part_count], 0, pos[0], pos[1] - 1.0f, pos[2], 0.0f,
                yaw, 0.0f, scale, scale, scale);
            g_impact_part_count++;
        }
        if (n == 0x1E) {
            MsSetDamage(g_effect_id, -5, 0);
        }
        g_muzzle_second_part_frame++;
    }
    if (g_pppUpdatePaused == 0) {
        int j = 0;
        caster = &g_caster_actor;
        do {
            caster->frame++;
            caster++;
        } while (--j >= 0);
    }
    return 0;
}

int obliteration_draw(void)
{
    float boneMatrix[16];
    union { float f[4]; u_long128 q; } t;
    OefParticleSlot *p;
    ObliterationActor *actor;
    int i;
    int left;
    int alive;

    if (g_motion_ready == 0) {
        return 0;
    }
    if (g_effect_frame < 0) {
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
    Ch_ElemGetMatrix(g_caster_actor.handle, 6, boneMatrix);
    for (; i != 0; i--, p++) {
        if (p->effect.enabled != 0) {
            t.q = p->savedPose.position;
            sceVu0ApplyMatrix(&p->runtime.pose.position, boneMatrix, &t);
            particle_slot_update_active(p);
            p->savedPose.position = t.q;
        }
    }
    if (g_impact_part_count != 0 && alive != 0) {
        actor = &g_caster_actor;
        for (left = 0; left >= 0; left--, actor++) {
            MsEffectEndMotion(actor->id, 0);
        }
        yiRenderDisable(4);
        MsEffectTerminate(g_effect_id);
    }
    obliteration_fb_fade_quad_step(g_muzzle_second_part_frame, 0, 1, 100, 20, 96);
    if (g_pppUpdatePaused != 0) {
        return 0;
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
