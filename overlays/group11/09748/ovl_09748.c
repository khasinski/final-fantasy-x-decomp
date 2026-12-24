#include "particle_runtime.h"
#include "ffx/particle_step.h"
#include "penance_actor.h"
/* EE Battle-Effect Overlay: group 0x11, file 09748
 * Load base: 0x01B00000, .text: 0x01B00738..0x01B01258 (14 functions)
 */
#include "oef_particle_slot.h"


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
extern PenanceActor g_penance_actors[3];
extern HeapCfg g_particle_cfg_data;
extern u8 g_effect_oef2_data[];

void pppGetRotMatrixY(void *mtx, int angle);
void sceVu0ApplyMatrix(void *out, void *matrix, void *in);
void op_packet_add_ot_after_ppp(void *pkt, int qwc, int prio, int unused);
void op_flash_path3(u32 rgba, int blend, int fix);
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

void vec3_from_yaw_len(float *out, int angle, float len)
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

#define SHARED_FN scene_screen_flash_draw
#include "shared/func_01B048A8_09559.inc.c"
#undef SHARED_FN

void immolation_cue_resources(void *res)
{
    void **cue0 = &g_sound_cue_0;
    void **cue1 = &g_sound_cue_1;
    void **cue2 = &g_sound_cue_2;

    op_oef2_set2(res);
    op_oef2_tex_clut_cue_multi(res, 0, 1000, 0x100);
    op_oef2_sound_cue_multi(res, 0, 1000, 0x100);
    *cue0 = op_oef2_a_get(res, 6, 0);
    *cue1 = op_oef2_a_get(res, 6, 1);
    *cue2 = op_oef2_a_get(res, 6, 2);
}

void penance_actor_init(PenanceActor *actor, int chr)
{
    int yaw;
    int pad[4]; /* DEBT(PADDING): 16 bytes of the stack, nothing uses them */

    actor->id = chr;
    if (chr != 255) {
        actor->handle = MsGetChrHandle(actor->id);
        yaw = (int)(MsGetChrBtlDir(actor->id) * 32768.0f / 3.1415927f);
        actor->yaw = yaw;
        actor->battleYaw = yaw;
    }
}

void penance_actor_set_motion(PenanceActor *actor, int motion)
{
    if (actor->id != 255) {
        actor->frame = 0;
        actor->motion = motion;
        actor->endFrame = MsEffectSetMotion(actor->id, motion);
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
    Ch_ModelSetHide(g_penance_actors[0].handle, 0, 1);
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
    int left;
    PenanceActor *actor;
    float offset[4];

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
        if (MsEffectMotionLevel(g_effect_id) <= 0) {
            return 0;
        }
        g_motion_ready++;
    }
    if (Sg_GetCurExecFrames() == 0) {
        g_pppUpdatePaused = 1;
    } else {
        g_pppUpdatePaused = 0;
    }
    if (g_pppUpdatePaused != 0) {
        /* The original has no value here and leaves the flag in the result register. */
        EE_ONLY(return;)
        HOST_ONLY(return g_pppUpdatePaused;)
    }
    if (g_effect_frame == 0) {
        op_oef2_se_on(g_sound_cue_0, 64, 256);
        penance_actor_set_motion(&g_penance_actors[0], 176);
        penance_actor_set_motion(&g_penance_actors[1], 176);
        penance_actor_set_motion(&g_penance_actors[2], 176);
    }
    actor = g_penance_actors;
    for (i = 0; i < 3; i++, actor++) {
        switch (actor->motion) {
        case 176:
            if (actor->frame == actor->endFrame) {
                penance_actor_set_motion(actor, 177);
            }
            break;
        case 177:
            if (i == 0 && actor->frame == 34) {
                particle_slot_start_transform(&g_caster_part, 0, 0.0f, 0.0f, 0.0f, 0.0f,
                    (float)(-actor->yaw - 0x4000), 0.0f, 0.15f, 0.15f, 0.15f);
                Ch_ElemGetPos(g_penance_actors[0].handle, 38, 0, &g_caster_part.runtime.pose.position);
                vec3_from_yaw_len(offset, g_penance_actors[0].yaw, 10.0f);
                g_caster_part.effect.position[0] += offset[0];
                g_caster_part.effect.position[1] -= 20.0f;
                g_caster_part.effect.position[2] += offset[2];
                g_caster_part.effect.position[3] = 1.0f;
                op_oef2_se_on(g_sound_cue_1, 64, 256);
            }
            if (actor->frame == 90) {
                penance_actor_set_motion(actor, 178);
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
        left = 2;
        actor = g_penance_actors;
        do {
            actor->frame++;
            actor++;
        } while (--left >= 0);
    }
    return 0;
}

int immolation_draw(void)
{
    u32 frame;
    int i;
    PenanceActor *actor;

    if (g_motion_ready == 0 || g_effect_frame < 0) {
        return 0;
    }
    g_pppPacketPtr = g_ppp_packet_mem;
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    if (g_caster_part.effect.enabled != 0) {
        frame = g_caster_part.runtime.currentTime >> 12;
        if (frame < 30) {
            op_flash_path3(((frame << 6) / 30) << 24, 0x44, 0);
        } else if (frame < 80) {
            op_flash_path3(0x40000000, 0x44, 0);
        } else {
            scene_screen_flash_draw(frame, 80, 1, 8, 255, 255, 255, 0x44);
        }
    }
    particle_slot_update_active(&g_caster_part);
    particle_slot_update_active(&g_target_part);
    if (g_penance_actors[0].motion == 178 && g_penance_actors[0].frame == g_penance_actors[0].endFrame) {
        actor = g_penance_actors;
        for (i = 2; i >= 0; i--, actor++) {
            MsEffectEndMotion(actor->id, 0);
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
