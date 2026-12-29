/* Effect 09543: particles on two actors of an event scene, the ones bound to the ids 20 and 21. When the event script
 * sets effect flag 0, a frame count starts. At frame 1 three particle effects start on three model elements of each
 * actor, at frame 30 two smaller ones follow on two of these elements, and at frame 100 the effect ends. All of them
 * follow the elements. */
#include "shared/particle/particle_resource_bindings.h"
#include "shared/particle/particle_slot_pose.h"
#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09543
 * Load base: 0x01B00000, .text: 0x01B00450..0x01B00C58 (2056 bytes, 12 functions)
 *
 * Two machines in Luca. Each has five particles: three follow the matrices of its bones, two only the positions. Frames are
 * counted from effect flag 0: the first three start in frame 1, the others in frame 30, the end is frame 100.
 */
#include "shared/battle/oef_overlay.h"

typedef struct OefChrPartGroup {
    void *chr;             /* 0x000 */
    int pad04[3];          /* 0x004 */
    Slot80 parts[5];       /* 0x010, slotIndex is 0 while a part does not run */
} OefChrPartGroup;

extern T6_PrOps g_particle_prop_ops[];
extern int g_machina_part_bones[5];
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern int g_effect_id;
extern HeapMgr g_particle_heap_mgr;
extern OefChrPartGroup g_machina_groups[2];
extern int g_draw_frame_count;
extern int g_particles_ready;
extern int g_flag0_frame;
extern HeapCfg g_particle_cfg_data;
extern u8 g_particle_heap_mem[];
extern u8 g_tex_oef2_data[];
extern u8 g_ppp_packet_mem[];

void particle_slot_start_transform(Slot80 *part, int id,
    float x, float y, float z, float rx, float ry, float rz,
    float sx, float sy, float sz)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(part, 0x1000, PARTICLE_PART(g_particle_cfg_data.parts, id), 1);
    SetSlotTransform(part, x, y, z, rx, ry, rz, sx, sy, sz);
}

void particle_slot_update_active(Slot80 *part)
{
    if (part->slotIndex != 0) {
        pppSetMatrix(part);
        sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
        sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        if (_pppRunPart(part, PARTICLE_STEP_CALLBACKS) != 0) {
            part->slotIndex = 0;
        }
    }
}

void luca_machina_load_resources(void *res)
{
    op_oef2_set2(res);
    op_oef2_tex_clut_cue_multi(res, 0, 1000, 0x100);
}

void luca_machina_group_init(OefChrPartGroup *grp, int chr_id)
{
    int i;

    grp->chr = AtelGetCharHandleFromBindPC2(chr_id);
    for (i = 0; i < 5; i++) {
        grp->parts[i].slotIndex = 0;
    }
}

void luca_machina_group_update(OefChrPartGroup *grp)
{
    float elem_mtx[4][4];
    float rot_x_mtx[4][4];
    float unused[4]; /* DEBT(PADDING): stack space of the original */
    Slot80 *part;
    HeapMgr *heap;
    int i;

    for (i = 0; i < 5; i++) {
        part = &grp->parts[i];
        if (part->slotIndex != 0) {
            if (i < 3) {
                Ch_ElemGetMatrix(grp->chr, g_machina_part_bones[i], elem_mtx);
                elem_mtx[3][0] = elem_mtx[3][1] = elem_mtx[3][2] = 0.0f;
                elem_mtx[3][3] = 1.0f;
                pppGetRotMatrixX(rot_x_mtx, 0x8000);
                sceVu0MulMatrix(elem_mtx, elem_mtx, rot_x_mtx);
                sceVu0ScaleVector(&g_pppWorldMatrix[0], elem_mtx[0], part->pose.scale[0]);
                sceVu0ScaleVector(&g_pppWorldMatrix[16], elem_mtx[1], part->pose.scale[1]);
                sceVu0ScaleVector(&g_pppWorldMatrix[32], elem_mtx[2], part->pose.scale[2]);
                Ch_ElemGetPos(grp->chr, g_machina_part_bones[i], 0, (struct Vec4 *)&g_pppWorldMatrix[48]);
                sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
                heap = &g_particle_heap_mgr;
                sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
                g_PppCurrentHeapMgr = heap;
                if (_pppRunPart(part, PARTICLE_STEP_CALLBACKS) != 0) {
                    part->slotIndex = 0;
                }
            } else {
                Ch_ElemGetPos(grp->chr, g_machina_part_bones[i], 0, &part->pose.position);
                particle_slot_update_active(part);
            }
        }
    }
}

int luca_machina_init(int eff_id)
{
    g_effect_id = eff_id;
    pppEffectInitStub();
    luca_machina_group_init(&g_machina_groups[0], 20);
    luca_machina_group_init(&g_machina_groups[1], 21);
    luca_machina_load_resources(g_tex_oef2_data);
    g_draw_frame_count = g_particles_ready = g_flag0_frame = 0;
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

int luca_machina_ready_and_trigger_step(void)
{
    float unused[20]; /* DEBT(PADDING): stack space of the original */
    OefChrPartGroup *grp;
    int i;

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
    if (g_particles_ready == 0) {
        g_particles_ready = 1;
        _pppInitData(&g_particle_cfg_data, g_particle_prop_ops);
        pppInitEnv(&g_particle_heap_mgr, &g_particle_cfg_data, g_particle_heap_mem, 0x80000);
    }
    if (AtelGetEffectFlag(0) != 0) {
        if (g_pppUpdatePaused != 0) {
            return 0;
        }
        g_flag0_frame++;
    }
    if (g_pppUpdatePaused != 0) {
        return 0;
    }
    if (g_flag0_frame == 1) {
        grp = g_machina_groups;
        for (i = 0; i < 2; i++, grp++) {
            particle_slot_start_transform(&grp->parts[0], 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.16f, 0.16f, 0.16f);
            particle_slot_start_transform(&grp->parts[1], 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.16f, 0.16f, 0.16f);
            particle_slot_start_transform(&grp->parts[2], 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.16f, 0.16f, 0.16f);
        }
    } else if (g_flag0_frame == 30) {
        grp = g_machina_groups;
        for (i = 0; i < 2; i++, grp++) {
            particle_slot_start_transform(&grp->parts[3], 1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.05f, 0.05f, 0.05f);
            particle_slot_start_transform(&grp->parts[4], 1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.05f, 0.05f, 0.05f);
        }
    } else if (g_flag0_frame == 100) {
        MsEffectTerminate(g_effect_id);
    }
    return 0;
}

int luca_machina_update(void)
{
    if (g_motion_ready == 0) {
        return 0;
    }
    if (Sg_GetCurExecFrames() == 0) {
        g_pppUpdatePaused = 1;
    } else {
        g_pppUpdatePaused = 0;
    }
    MsCopyScreenMatrix(g_pppScreenMatrix);
    EE_PROTO(int (*)(void *), MsCopyCameraMatrix)(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_mem;
    luca_machina_group_update(&g_machina_groups[0]);
    luca_machina_group_update(&g_machina_groups[1]);
    if (g_pppUpdatePaused == 0) {
        g_draw_frame_count++;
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
