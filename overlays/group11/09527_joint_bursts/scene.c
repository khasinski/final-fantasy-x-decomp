/* Effect 09527: an event effect in three scenes that no battle command uses. The event script picks the scene with
 * effect flags 0 to 2. Each scene plays particle parts at or near one character, the one bound to number 20: at bone
 * 14 and beside it, then at bone 21, last between bones 52 and 58 and at bones 12 and 8. The effect ends itself 140
 * frames into the last scene. */
#include "shared/particle/particle_resource_bindings.h"
/* EE Battle-Effect Overlay: group 0x11, file 09527
 * Load base: 0x01B00000, .text: 0x01B005F8..0x01B011D0 (9 functions)
 */
#include "shared/particle/looping_particle.h"
#include "shared/draw/vu0_overlay.h"

int printf(const char *format, ...); /* printf */
void *AtelGetCharHandleFromBindPC2(int chr_id);
void pppEffectInitStub(void);

extern void *g_pppPacketPtr;
extern T6_PrOps g_particle_prop_ops[];
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern int g_effect_id;
extern Slot80 g_phase0_bone_part;
extern Slot80 g_phase0_fixed_part;
extern Slot80 g_phase1_part;
extern Slot80 g_phase2_midpoint_part;
extern Slot80 g_phase2_bone12_part;
extern Slot80 g_phase2_bone8_part;
extern int g_effect_frame;
extern void *g_target_chr;
extern int g_phase0_frame;
extern int g_phase1_frame;
extern int g_phase2_frame;
extern int g_phase0_started;
extern int g_phase1_started;
extern int g_phase2_started;
extern float g_target_pos[3];
extern float g_phase1_bone_pos[3];
extern HeapCfg g_particle_cfg_data;
extern u8 g_particle_heap_mem[];
extern u8 g_effect_oef2_data[];
extern u8 g_ppp_packet_mem[];

void Ch_GetPos(void *chr, float *x, float *y, float *z);
void oef2_cue_tex_and_sound_100(void *res);
void oblitzerator_dust_slot_update(Slot80 *o, int bone, float dx);

void oef2_cue_tex_and_sound_100(void *res)
{
    op_oef2_set2(res);
    op_oef2_tex_clut_cue_multi(res, 0, 1000, 0x100);
    op_oef2_sound_cue_multi(res, 0, 1000, 0x100);
}

int oblitzerator_dust_init(int eff_id)
{
    g_effect_id = eff_id;
    pppEffectInitStub();
    printf("mag0483 eff_init\n");
    g_target_chr = AtelGetCharHandleFromBindPC2(20);
    printf("tgthd=0x%x\n", g_target_chr);
    oef2_cue_tex_and_sound_100(g_effect_oef2_data);
    g_effect_frame = g_phase0_frame = g_phase1_frame = g_phase2_frame = g_phase0_started = g_phase1_started = g_phase2_started = 0;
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

int oblitzerator_dust_ready_poll(void)
{
    float unused[20]; /* DEBT(PADDING): 80 bytes of the stack, nothing uses them; the same in 09385 and 09543 */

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
            g_motion_ready++;
        }
    }
    return 0;
}

void oblitzerator_dust_slot_update(Slot80 *o, int bone, float dx)
{
    if (o->slotIndex != 0) {
        o->pose.angles[2] = 0;
        o->pose.angles[1] = 0;
        o->pose.angles[0] = 0;
        o->pose.scale[2] = 0.25f;
        o->pose.scale[1] = 0.25f;
        o->pose.scale[0] = 0.25f;
        o->pose.scale[3] = 1.0f;
        Ch_ElemGetPos(g_target_chr, bone, 0, &o->pose.position);
        o->pose.position.x -= dx;
        o->pose.position.y -= 4.0f;
        o->pose.position.z -= 6.0f;
        if (!RunPart(o)) {
            o->slotIndex = 0;
        }
    }
}

int oblitzerator_dust_update(void)
{
    float a[4];
    float b[4];
    Slot80 *part;
    PppPdt *pd;
    float x, y, z;

    if (g_motion_ready == 0) {
        return 0;
    }
    if (g_effect_frame == 0) {
        _pppInitData(&g_particle_cfg_data, g_particle_prop_ops);
        pppInitEnv(&g_particle_heap_mgr, &g_particle_cfg_data, g_particle_heap_mem, 0x80000);
    }
    if (Sg_GetCurExecFrames() == 0) {
        g_pppUpdatePaused = 1;
    } else {
        g_pppUpdatePaused = 0;
    }
    MsCopyScreenMatrix(g_pppScreenMatrix);
    EE_PROTO(int (*)(void *), MsCopyCameraMatrix)(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_mem;
    if (AtelGetEffectFlag(2) != 0) {
        if (g_phase2_frame == 0 && g_phase2_started == 0) {
            FreePart(&g_phase1_part);
            g_PppCurrentHeapMgr = &g_particle_heap_mgr;
            _pppStartPart(&g_phase2_midpoint_part, 0x1000, PARTICLE_PART(g_particle_cfg_data.parts, 0), 1);
            pd = PARTICLE_PART(g_particle_cfg_data.parts, 4);
            g_phase2_midpoint_part.slotIndex = 1;
            g_phase2_midpoint_part.pose.angles[2] = 0;
            g_phase2_midpoint_part.pose.angles[1] = 0;
            g_phase2_midpoint_part.pose.angles[0] = 0;
            g_phase2_midpoint_part.pose.scale[2] = 0.1f;
            g_phase2_midpoint_part.pose.scale[1] = 0.1f;
            g_phase2_midpoint_part.pose.scale[3] = 1.0f;
            g_phase2_midpoint_part.pose.scale[0] = 0.1f;
            g_phase2_midpoint_part.pose.position.w = 1.0f;
            g_PppCurrentHeapMgr = &g_particle_heap_mgr;
            _pppStartPart(&g_phase2_bone12_part, 0x1000, pd, 1);
            g_phase2_bone12_part.slotIndex = 1;
            g_phase2_bone12_part.pose.position.w = 1.0f;
            g_PppCurrentHeapMgr = &g_particle_heap_mgr;
            _pppStartPart(&g_phase2_bone8_part, 0x1000, PARTICLE_PART(g_particle_cfg_data.parts, 4), 1);
            g_phase2_bone8_part.slotIndex = 1;
            g_phase2_bone8_part.pose.position.w = 1.0f;
            g_phase2_started = 1;
        }
        part = &g_phase2_midpoint_part;
        if (part->slotIndex != 0) {
            Ch_ElemGetPos(g_target_chr, 52, 0, (struct Vec4 *)a);
            Ch_ElemGetPos(g_target_chr, 58, 0, (struct Vec4 *)b);
            x = (a[0] + b[0]) * 0.5f;
            y = (a[1] + b[1]) * 0.5f;
            z = (a[2] + b[2]) * 0.5f;
            part->pose.position.x = x;
            part->pose.position.y = y;
            part->pose.position.z = z;
            if (!RunPart(part)) {
                part->slotIndex = 0;
            }
        }
        if (g_phase2_frame >= 58) {
            oblitzerator_dust_slot_update(&g_phase2_bone12_part, 12, -2.0f);
            oblitzerator_dust_slot_update(&g_phase2_bone8_part, 8, 2.0f);
        }
        if (g_pppUpdatePaused == 0) {
            g_phase2_frame++;
        }
    } else if (AtelGetEffectFlag(1) != 0) {
        if (g_phase1_frame == 0 && g_phase1_started == 0) {
            FreePart(&g_phase0_bone_part);
            FreePart(&g_phase0_fixed_part);
            Ch_ElemGetPos(g_target_chr, 21, 0, (struct Vec4 *)g_phase1_bone_pos);
            g_PppCurrentHeapMgr = &g_particle_heap_mgr;
            _pppStartPart(&g_phase1_part, 0x1000, PARTICLE_PART(g_particle_cfg_data.parts, 1), 1);
            g_phase1_part.slotIndex = 1;
            g_phase1_part.pose.angles[2] = 0;
            g_phase1_started++;
            g_phase1_part.pose.angles[0] = 0;
            g_phase1_part.pose.scale[2] = 0.13333334f;
            g_phase1_part.pose.scale[1] = 0.13333334f;
            g_phase1_part.pose.angles[1] = -8192;
            g_phase1_part.pose.scale[3] = 1.0f;
            g_phase1_part.pose.scale[0] = 0.13333334f;
            g_phase1_part.pose.position.x = g_phase1_bone_pos[0] - 6.0f;
            g_phase1_part.pose.position.y = g_phase1_bone_pos[1];
            g_phase1_part.pose.position.z = g_phase1_bone_pos[2] - 2.0f;
            g_phase1_part.pose.position.w = 1.0f;
        }
        if (g_phase1_frame >= 10) {
            part = &g_phase1_part;
            if (part->slotIndex != 0) {
                if (!RunPart(part)) {
                    part->slotIndex = 0;
                }
            }
        }
        if (g_pppUpdatePaused == 0) {
            g_phase1_frame++;
        }
    } else if (AtelGetEffectFlag(0) != 0) {
        if (g_phase0_frame <= 80) {
            if (g_phase0_frame == 0 && g_phase0_started == 0) {
                Ch_GetPos(g_target_chr, &g_target_pos[0], &g_target_pos[1], &g_target_pos[2]);
                g_PppCurrentHeapMgr = &g_particle_heap_mgr;
                _pppStartPart(&g_phase0_bone_part, 0x1000, PARTICLE_PART(g_particle_cfg_data.parts, 2), 1);
                g_PppCurrentHeapMgr = &g_particle_heap_mgr;
                pd = PARTICLE_PART(g_particle_cfg_data.parts, 3);
                g_phase0_bone_part.pose.position.w = 1.0f;
                g_phase0_bone_part.slotIndex = 1;
                g_phase0_bone_part.pose.angles[2] = 0;
                g_phase0_bone_part.pose.angles[1] = 0;
                g_phase0_bone_part.pose.angles[0] = 0;
                g_phase0_bone_part.pose.scale[2] = 0.080000006f;
                g_phase0_bone_part.pose.scale[1] = 0.080000006f;
                g_phase0_bone_part.pose.scale[3] = 1.0f;
                g_phase0_bone_part.pose.scale[0] = 0.080000006f;
                _pppStartPart(&g_phase0_fixed_part, 0x1000, pd, 1);
                g_phase0_fixed_part.pose.angles[1] = 16384;
                g_phase0_fixed_part.pose.angles[2] = 0;
                g_phase0_fixed_part.pose.angles[0] = 0;
                g_phase0_fixed_part.pose.scale[2] = 0.077999994f;
                g_phase0_fixed_part.pose.scale[1] = 0.077999994f;
                g_phase0_fixed_part.pose.scale[0] = 0.077999994f;
                g_phase0_fixed_part.pose.scale[3] = 1.0f;
                g_phase0_fixed_part.slotIndex = 1;
                g_phase0_fixed_part.pose.position.x = g_target_pos[0] - 17.399979f - 10.628233f + 40.469913 + 1.9855420589447021 + 16.288742065429688;
                g_phase0_fixed_part.pose.position.y = g_target_pos[1] - 31.336260f + 0.191337f + 9.999991f + 1.599997 + 8.619505882263184;
                g_phase0_started = 1;
                g_phase0_fixed_part.pose.position.w = 1.0f;
                g_phase0_fixed_part.pose.position.z = g_target_pos[2] - 20.799959f - 5.998105f + 5.866839f + 8.367645f - 3.86512f;
            }
            part = &g_phase0_bone_part;
            if (part->slotIndex != 0) {
                Ch_ElemGetPos(g_target_chr, 14, 0, &part->pose.position);
                part->pose.position.x += -1.0f;
                part->pose.position.y += -3.0f;
                part->pose.position.z += -2.0f;
                if (!RunPart(part)) {
                    part->slotIndex = 0;
                }
            }
            if (g_phase0_frame >= 60) {
                part = &g_phase0_fixed_part;
                if (part->slotIndex != 0) {
                    if (!RunPart(part)) {
                        part->slotIndex = 0;
                    }
                }
            }
        }
        if (g_pppUpdatePaused == 0) {
            g_phase0_frame++;
        }
    }
    if (g_phase2_frame == 140) {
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
