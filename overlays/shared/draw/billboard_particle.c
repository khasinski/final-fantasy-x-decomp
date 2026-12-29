/* Effect 09755: no battle command uses it; an ATEL script controls it with effect flags. Flag 0 adds a callback to
 * the drawing of the frame, which saves two areas of video memory, loads the effect's textures there, draws one
 * repeating particle part and puts the saved areas back. The part keeps a fixed place in front of the camera. Flag 1
 * ends the effect. */
#include "shared/particle/particle_step.h"
#include "shared/particle/particle_config.h"
/* EE Battle-Effect Overlay: group 0x11, file 09755
 * .text: 0x01B00630..0x01B00D88 (13 functions: GS tex-transfer + ppp part + tt_scene main + matrix norm).
 */
#include "shared/particle/particle_resource_bindings.h"
#include "ffx/op_timed.h"

#include "shared/battle/resident_api.h"
extern u8 g_pppWorldMatrix[];
extern u8 g_pppCameraMatrix[];
extern u8 g_pppWorldViewMatrix[];
extern u8 g_pppScreenMatrix[];
extern u8 g_pppWorldScreenMatrix[];
extern int g_pppUpdatePaused;
extern void *g_pppPacketPtr;

extern T6_PrOps g_particle_prop_ops[];
extern int g_flag0_started;
extern u8 g_effect_timeline[];
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 *g_vram_backup_1;
extern u8 *g_vram_backup_2;
extern u8 *g_unused_work_block_1;
extern u8 *g_unused_work_block_2;
extern void *g_effect_oef2;
extern int g_effect_id;
extern int g_draw_hook_id;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
extern float g_billboard_mtx[16];
extern int g_pad_held;          /* held buttons, not read here */
extern int g_tt_scene;
extern u8 g_vram_store_images[];
extern u8 g_vram_load_images[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

extern void mtx_make_scale_uniform(float *, float);
extern void timed_effect_ring_init_quiet(void *, void *, int);
extern int timed_effect_ring_update(void *);
extern int timed_effect_ring_end_quiet(void *);

extern void op_oef2_tex_clut_cue_trans(int);
extern int TkGetControlerHist(int, int, int);
extern int sceGsSetDefLoadImage(void *, short, short, short, short, short, short, short);
extern int sceGsSetDefStoreImage(void *, short, short, short, short, short, short, short);
extern int sceGsExecLoadImage(void *, void *);
extern int sceGsExecStoreImage(void *, void *);
extern void FlushCache(int);

void vram_swap_draw_cb(void *unused0, void *unused1)
{
    sceGsSetDefStoreImage(g_vram_store_images, 0x2E00, 4, 0, 0, 0, 0x100, 0x100);
    FlushCache(0);
    sceGsExecStoreImage(g_vram_store_images, g_vram_backup_1);
    sceGsSetDefStoreImage(g_vram_store_images + 0x70, 0x3200, 4, 0, 0, 0, 0x100, 0x100);
    FlushCache(0);
    sceGsExecStoreImage(g_vram_store_images + 0x70, g_vram_backup_2);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 0x3E8, 0x2000);
    op_oef2_tex_clut_cue_trans(0x2000);
    op_oef2_tex_clut_ovl_trans(0x2000);
    op_oef2_tex_clut_ovl_clear(0x2000);
    op_zbuf_fill(0);
    g_pppPacketPtr = g_ppp_packet_buf;
    timed_effect_ring_update(&g_tt_scene);
    sceGsSetDefLoadImage(g_vram_load_images, 0x2E00, 4, 0, 0, 0, 0x100, 0x100);
    FlushCache(0);
    sceGsExecLoadImage(g_vram_load_images, g_vram_backup_1);
    sceGsSetDefLoadImage(g_vram_load_images + 0x60, 0x3200, 4, 0, 0, 0, 0x100, 0x100);
    FlushCache(0);
    sceGsExecLoadImage(g_vram_load_images + 0x60, g_vram_backup_2);
}

int billboard_event_part0_start(Slot80 *part)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(part, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    part->pose.position.x = -16.0f;
    part->pose.position.y = -13.0f;
    part->pose.position.z = 259.0f;
    part->pose.position.w = 1.0f;
    part->pose.angles[0] = 0;
    part->pose.angles[1] = 0;
    part->pose.angles[2] = 0;
    part->pose.angles[3] = 1;
    part->pose.scale[0] = 0.091646f;
    part->pose.scale[1] = 0.091646f;
    part->pose.scale[2] = 0.091646f;
    part->pose.scale[3] = 1.0f;
    return 1;
}

int billboard_event_part0_update(Slot80 *part)
{
    float camera_mtx[16];
    float inv_camera_mtx[16];
    float m2[16];
    float scale_mtx[16];
    float pos[4];

    MsCopyCameraMatrix(camera_mtx);
    sceVu0InversMatrix(inv_camera_mtx, camera_mtx);
    sceVu0CopyMatrix(g_billboard_mtx, inv_camera_mtx);
    sceVu0ApplyMatrix(pos, inv_camera_mtx, &part->pose.position.x);
    sceVu0CopyVector(&g_billboard_mtx[12], pos);
    mtx_make_scale_uniform(scale_mtx, part->pose.scale[0]);
    sceVu0MulMatrix(g_billboard_mtx, g_billboard_mtx, scale_mtx);
    sceVu0CopyMatrix(g_pppWorldMatrix, g_billboard_mtx);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    if (g_tt_scene >= 0x321) {
        g_pppUpdatePaused = 1;
    }
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    if (_pppRunPart(part, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppAllFreePObject(part);
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(part, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    }
    return 1;
}

int billboard_event_part0_end(Slot80 *part)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(part);
    return 1;
}

int billboard_event_init(int effect_id)
{
    HeapCfg *cfg;

    g_effect_id = effect_id;
    g_particle_heap_buf = g_work_mem;
    g_ppp_packet_buf = g_particle_heap_buf + 0x80000;
    g_vram_backup_1 = g_ppp_packet_buf + 0x80000;
    g_vram_backup_2 = g_vram_backup_1 + 0x40000;
    g_unused_work_block_1 = g_vram_backup_2 + 0x40000;
    g_unused_work_block_2 = g_unused_work_block_1 + 0x40000;
    g_effect_oef2 = g_effect_oef2_data;
    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    cfg = g_particle_cfg;
    BindParticleResources(&g_particle_heap_mgr, cfg);
    timed_effect_ring_init_quiet(&g_tt_scene, g_effect_timeline, 1);
    return 1;
}

int effect_release_stub(void)
{
    return 1;
}

int effect_callback08_stub(void)
{
    return 1;
}

#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 g_cue_done
#define SHARED_S2 g_ready_sent
#define SHARED_S3 g_effect_id
#define SHARED_S4 g_motion_ready
#include "shared/task/timed/timed_effect_ready_preincrement.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

int billboard_event_update(void)
{
    if (g_motion_ready == 0) {
        return 0;
    }
    {
        int *held = &g_pad_held;    /* a pointer as in title_update of 09706 */

        *held = TkGetControlerHist(0, 0, 0);
    }
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    if (AtelGetEffectFlag(0) != 0) {
        if (g_flag0_started == 0) {
            g_draw_hook_id = op_func_before_wot_set(vram_swap_draw_cb, 0, 0, 0);
            op_wot_triger(1);
            g_flag0_started++;
        }
    }
    if (AtelGetEffectFlag(1) != 0) {
        op_func_before_wot_free(g_draw_hook_id);
        op_wot_triger(0);
        timed_effect_ring_end_quiet(&g_tt_scene);
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    g_effect_frame++;
    return 1;
}

int effect_callback3c_stub(void)
{
    return 1;
}

int effect_optional_callbacks_stub(void)
{
    return 1;
}

void mtx_normalize_3x3(float *matrix)
{
    sceVu0Normalize(matrix, matrix);
    sceVu0Normalize(matrix + 4, matrix + 4);
    sceVu0Normalize(matrix + 8, matrix + 8);
}

void chr_get_elem_mtx_normalized(void *chr, int bone, float *matrix)
{
    Ch_ElemGetMatrix(chr, bone, matrix);
    mtx_normalize_3x3(matrix);
}
