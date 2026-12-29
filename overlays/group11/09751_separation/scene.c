/* Effect 09751 (Separation): the whole scene. The caster plays three motions while, for 300 frames, a particle starts
 * every eight frames at a random offset from one bone of its model and moves with that bone; up to 16 run at a time.
 * The effect shows a part of the model at the start and hides it at the end. It ends with the last motion and applies
 * no damage itself. */
/* The earlier effect cues two sounds without playing them or changing model visibility. */
#include "shared/particle/particle_resource_bindings.h"
#include "ffx/particle_step.h"
#include "families/penance/penance_actor.h"
/* EE Battle-Effect Overlay: group 0x11, file 09751
 * Load base: 0x01B00000, .text: 0x01B00698..0x01B00F08 (14 functions)
 */
#include "families/penance/oef_particle_slot.h"

extern T6_PrOps g_particle_prop_ops[];
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern int g_effect_id;
extern void *g_sound_cue_0;
#ifdef FFX_EFFECT_EARLY_PENANCE
extern void *g_sound_cue_1;
#endif
extern HeapMgr g_particle_heap_mgr;
extern u8 g_particle_heap_mem[];
extern u8 g_ppp_packet_mem[];
extern OefParticleSlot g_attached_parts[16];
extern int g_effect_frame;
extern int g_caster_id;
extern PenanceActor g_caster_actor;
extern HeapCfg g_particle_cfg_data;
extern u8 g_effect_oef2_data[];

void pppGetRotMatrixY(void *mtx, int angle);
void sceVu0ApplyMatrix(void *out, void *matrix, void *in);
float MsGetChrBtlDir(int id);
int MsEffectMotionLevel(int id);
void MsEffectEndMotion(int id, int motion);
int MsEffectSetMotion(int id, int motion);
int MsGetEff2Chr(int id);
int op_et_cue_busy_check(int id);
int op_oef2_se_on(void *se, int pan, int volumeScale);
void op_oef2_set2(void *res);
int Sg_GetCurExecFrames(void);
s8 Ch_ModelSetHide(void *chr, int index, int hide);
float frnd(void);

OefParticleSlot *particle_slot_pool_alloc(OefParticleSlot *slot, int count)
{
    do {
        if (slot->effect.enabled == 0) {
            return slot;
        }
        slot++;
    } while (--count);
    return 0;
}

void vec3_from_yaw_len(float *out, int angle, float len)
{
#include "shared/math/vector_from_yaw.inc.c"
}

void separation_cue_resources(void *res)
{
    void **cue0 = &g_sound_cue_0;
#ifdef FFX_EFFECT_EARLY_PENANCE
    void **cue1 = &g_sound_cue_1;
#endif

    op_oef2_set2(res);
    op_oef2_tex_clut_cue_multi(res, 0, 1000, 0x100);
    op_oef2_sound_cue_multi(res, 0, 1000, 0x100);
    *cue0 = op_oef2_a_get(res, OEF2_TABLE_SOUNDS, 0);
#ifdef FFX_EFFECT_EARLY_PENANCE
    *cue1 = op_oef2_a_get(res, OEF2_TABLE_SOUNDS, 1);
#endif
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

#include "families/penance/oef_slot_start.inc.c"

#define SHARED_FN particle_slot_update_active
#define SHARED_S1 g_particle_heap_mgr
#include "families/penance/particle_slot_active_update.inc.c"
#undef SHARED_FN
#undef SHARED_S1

int separation_init(int eff_id)
{
    g_effect_id = eff_id;
    g_caster_id = MsGetEff2Chr(eff_id);
    penance_actor_init(&g_caster_actor, g_caster_id);
    g_effect_frame = 0;
    separation_cue_resources(g_effect_oef2_data);
    _pppInitData(&g_particle_cfg_data, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, &g_particle_cfg_data, g_particle_heap_mem, 0x100000);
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

int separation_update(void)
{
    unsigned frame;
    OefParticleSlot *part;
    float yaw;
    float random;
    float scale;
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
        penance_actor_set_motion(&g_caster_actor, 200);
#ifndef FFX_EFFECT_EARLY_PENANCE
        Ch_ModelSetHide(g_caster_actor.handle, 0, 0);
        Ch_ModelSetHide(g_caster_actor.handle, 3, 0);
#endif
    }
    switch (g_caster_actor.motion) {
    case 200:
        if (g_caster_actor.frame == g_caster_actor.endFrame) {
            penance_actor_set_motion(&g_caster_actor, 201);
        }
        break;
    case 201:
        if (g_caster_actor.frame == 90) {
            penance_actor_set_motion(&g_caster_actor, 202);
        }
        break;
    case 202:
        break;
    }
    frame = g_effect_frame - 5;
    if (frame < 300 && (frame & 7) == 0) {
        part = particle_slot_pool_alloc(g_attached_parts, 16);
        if (part != 0) {
            random = frnd() - 1.0f;
            random = random * 1000.0f + 5000.0f;
            yaw = frnd() - 1.0f;
            yaw = yaw * 65536.0f;
            vec3_from_yaw_len(offset, (int)yaw, random);
            offset[1] = offset[0];
            random = frnd() - 1.0f;
            offset[0] = random * 25000.0f;
            scale = frnd() - 1.0f; scale = 0.15f + scale * 0.075f;
            particle_slot_start_transform(part, 0, offset[0], offset[1], offset[2], 0.0f, yaw, 0.0f, scale, scale, scale);
        }
#ifndef FFX_EFFECT_EARLY_PENANCE
        if (frame == 0) {
            op_oef2_se_on(g_sound_cue_0, 64, 256);
        }
#endif
    }
    if (g_pppUpdatePaused == 0) {
        g_caster_actor.frame++;
    }
    return 0;
}

int separation_draw(void)
{
    float boneMatrix[16];
    union { float f[4]; u_long128 q; } localPosition;
    OefParticleSlot *part;
    int i;

    if (g_motion_ready == 0) {
        return 0;
    }
    if (g_effect_frame < 0) {
        return 0;
    }
    g_pppPacketPtr = g_ppp_packet_mem;
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    i = 16;
    part = g_attached_parts;
    Ch_ElemGetMatrix(g_caster_actor.handle, 6, boneMatrix);
    for (; i != 0; i--, part++) {
        if (part->effect.enabled != 0) {
            localPosition.q = part->savedPose.position;
            sceVu0ApplyMatrix(part->effect.position, boneMatrix, &localPosition);
            particle_slot_update_active(part);
            part->savedPose.position = localPosition.q;
        }
    }
    if (g_caster_actor.motion == 202 && g_caster_actor.frame == g_caster_actor.endFrame) {
#ifndef FFX_EFFECT_EARLY_PENANCE
        Ch_ModelSetHide(g_caster_actor.handle, 0, 1);
        Ch_ModelSetHide(g_caster_actor.handle, 3, 0);
#endif
        MsEffectEndMotion(g_caster_actor.id, 0);
        MsEffectTerminate(g_effect_id);
    }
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
