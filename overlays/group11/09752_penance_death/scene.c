/* Effect 09752 (Death, 4124): the whole scene, in which the caster itself dies. The characters with the next two ids
 * are hidden, and a copy of its model is drawn instead of it, drifting back and up. The model turns white while
 * particles leave its surface; from frame 220 its vertices move onto a sphere that shrinks to its centre. At frame
 * 370 a last particle part, a sound and a white flash follow, and the caster stays hidden. */
/* In the earlier scene, model setup runs at initialization and only the final flash remains. */
#include "ffx/model_work.h"
#include "shared/particle/particle_resource_bindings.h"
#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09752
 * Load base: 0x01B00000, .text: 0x01B00698..0x01B01AF0 (22 functions)
 */
#include "families/penance/oef_particle_slot.h"
#include "ffx/mdc_model.h"
#include "ffx/model_draw_types.h"
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"
#include "families/penance/penance_actor.h"

/* The caster. Its model is drawn from its own copy, whose vertices can be pulled onto a sphere. */
typedef struct PenanceDeathActor {
    PenanceActor actor;         /* 0x00; id 255: none */
    u8 pad18[8];
    union {
        float m[4][4];
        u_long128 q[4];
    } matrix;                   /* 0x20 */
    union {
        float f[4];
        u_long128 q;
    } position;                 /* 0x60; goes to the last row of the matrix */
    float startPosition[4];     /* 0x70 */
    MdcHdr *model;              /* 0x80 */
    Vec4 *vertices;             /* 0x84; of all parts of the model, after the morph */
    u8 pad88[8];
    float center[4];            /* 0x90; of the sphere */
    float width;                /* 0xA0 */
    int vertexCount;            /* 0xA4 */
    struct T6_PackBuf *hsv;     /* 0xA8 */
    u8 baseLevel;               /* 0xAC; see OpMdDrawReq */
} PenanceDeathActor;

extern T6_PrOps g_particle_prop_ops[];
extern u8 *g_SgPacketPtr;
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern int g_effect_id;
extern void *g_sound_cue_0;
extern void *g_sound_cue_1;
extern HeapMgr g_particle_heap_mgr;
extern u8 g_particle_heap_mem[];
extern u8 g_ppp_packet_mem[];
extern OefParticleSlot g_surface_parts[16];
extern OefParticleSlot g_final_burst_part;
extern int g_effect_frame;
extern int g_caster_id;
extern int g_strobe_frames_left;
extern int g_strobe_start_frame;
extern int g_strobe_fade_frames;
extern PenanceDeathActor g_caster_actor;
extern HeapCfg g_particle_cfg_data;
extern struct Oef2Hdr g_effect_oef2_data;

void pppGetRotMatrixY(void *mtx, u32 angle);
void sceVu0ApplyMatrix(void *out, void *matrix, void *in);
void op_flash_path3(s32 rgba, int blend, int fix);
void op_packet_add_ot_after_ppp(void *pkt, int qwc, int prio, int unused);
float MsGetChrBtlDir(int id);
float MsGetChrHeight(int id);
float MsGetChrWidth(int id);
int MsEffectMotionLevel(int id);
void MsEffectEndMotion(int id, int motion);
int MsEffectSetMotion(int id, int motion);
int MsGetEff2Chr(int id);
int op_et_cue_busy_check(int id);
int op_oef2_se_on(void *se, int pan, int volumeScale);
void op_oef2_set2(void *res);
int Sg_GetCurExecFrames(void);
struct Chr;
void *Ch_GetRootGlobalMatrix(struct Chr *chr, void *src);
void sceVu0CopyVector(void *dst, void *src);
void sceVu0CopyMatrix(void *src, void *dst);
void sceVu0UnitMatrix(void *dst);
void sceVu0AddVector(float *dst, float *lhs, float *rhs);
void *op_spr_alloc(int size);
void op_spr_free(int size);
u8 *op_md_chara_path3(OmdH *model, OpMdDrawReq *request);
int op1_mdc_ref_nolight(MdcHdr *mdc, OpMdDrawReq *req, void *rootMatrix, void *cameraMatrix, void *screenMatrix, void *envTex, float scale, void *envRootMatrix);
struct T6_PackBuf;
void op_chara_hsv_make(struct Chr *chr, struct T6_PackBuf *buf);
int MsSetChrVisibleAppear(int chr, int visible);
s32 Ch_TextureSetImageBase(void *chr, int index, int base);
s32 Ch_TextureSetClutBase(void *chr, int index, int base);
void Ch_TextureLoadImage(struct Chr *chr, int index);
void Ch_TextureLoadClut(void *chr, int index);
void Ch_ClutDispose(void *chr);
void Ch_ClutCreate(void *chr);
int op_chara_hsv_size_get(void *chr);
void Ch_SetOrgMatrix(struct Chr *chr, float *matrix);
int op_mdc_size_get(void *chr, int mode, int flag);
void *pppMemAlloc(HHead *heap, HHead *sub, int size);
float frnd(void);
int MsGetChrPos(int chr, float *pos);
void op_chara_hsv(void *chr, void *buf, int hue, int saturation, int value, int blend);

void effect_path3_flash_trapezoid(int cur, int start, int in, int hold_end, int out, u32 color, int max, int prio)
{
    int elapsed = cur - start;
    int total;
    int alpha;

    if (elapsed > 0) {
        hold_end -= start;
        total = hold_end + out;
        if (elapsed < total) {
            if (elapsed <= in) {
                alpha = elapsed * max / in;
            } else if (elapsed > hold_end) {
                alpha = (total - elapsed) * max / out;
            } else {
                alpha = max;
            }
            op_flash_path3(color | (alpha << 24), 0x44, 0);
        }
    }
}

#define SHARED_FN scene_screen_flash_draw
#include "shared/draw/screen/screen_flash.inc.c"
#undef SHARED_FN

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

void penance_death_cue_resources(void *res)
{
    void **cue0 = &g_sound_cue_0;
    void **cue1 = &g_sound_cue_1;

    op_oef2_set2(res);
    op_oef2_tex_clut_cue_multi(res, 0, 1000, 0x100);
    op_oef2_sound_cue_multi(res, 0, 1000, 0x100);
    *cue0 = op_oef2_a_get(res, OEF2_TABLE_SOUNDS, 0);
    *cue1 = op_oef2_a_get(res, OEF2_TABLE_SOUNDS, 1);
}

int MsSetChrVisible(int id, int visible);

void penance_actor_set_visible(PenanceActor *actor, int vis)
{
    if (actor->id != 255) {
        MsSetChrVisible(actor->id, vis);
    }
}

void penance_death_actor_init(PenanceDeathActor *actor, int chr)
{
    int yaw;
    int pad[4]; /* DEBT(PADDING): 16 bytes of the stack, nothing uses them */

    actor->actor.id = chr;
    if (chr != 255) {
        actor->actor.handle = MsGetChrHandle(actor->actor.id);
        Ch_GetRootGlobalMatrix(actor->actor.handle, actor->matrix.m[0]);
        yaw = (int)(MsGetChrBtlDir(actor->actor.id) * 32768.0f / 3.1415927f);
        actor->actor.yaw = yaw;
        actor->actor.battleYaw = yaw;
        MsGetChrPos(actor->actor.id, actor->startPosition);
        sceVu0CopyVector(&actor->position, actor->startPosition);
        sceVu0CopyVector(actor->center, actor->startPosition);
        actor->center[1] -= MsGetChrHeight(actor->actor.id) * 0.25f;
        actor->width = MsGetChrWidth(actor->actor.id);
        actor->baseLevel = 0x80;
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

void penance_death_apply_org_pos(PenanceDeathActor *actor)
{
    actor->matrix.q[3] = actor->position.q;
}

void penance_death_hsv_fade_step(void *chr, void *hsv, int frame, int start, int duration, int from, int to)
{
    int elapsed = frame - start;
    int level;

    if (elapsed > 0 && elapsed <= duration) {
        level = (to - from) * elapsed / duration + from;
        op_chara_hsv(chr, hsv, 0, -level, level, 0);
        g_caster_actor.baseLevel = -0x80 - (elapsed << 7) / duration;
    }
}

void penance_death_morph_vertices(MdcHdr *model, float *mtx, float *center, Vec4 *out, float radius, float blend)
{
    MdcModelEntry *entry = model->entries;
    int i = model->count;
    float *work;
    OmdH *part;
    float *src;
    float *matrix;
    int vertexCount;
    int lenBits;
    float len;

    work = op_spr_alloc(0x80);
    for (i--; i != -1; i--) {
        part = mdcModel(entry);
        matrix = entry->mat;
        vertexCount = part->vc;
        src = (float *)((u8 *)part + part->va);
        VU0_ABM_MUL_MATRIX(work, mtx, matrix);
        for (vertexCount--; vertexCount != -1; vertexCount--) {
            VU0_ABM_APPLY_POINT(work + 16, work, src);
            sceVu0SubVector(work + 20, work + 16, center);
            OVL_NORMALIZE_XYZ(work + 24, lenBits, work + 20);
            OVL_MTC1(len, lenBits);
            work[28] = len;
            OVL_SCALE_XYZ_BITS_FIRST(work + 24, work + 24, radius);
            sceVu0InterVector(work + 16, work + 24, work + 20, blend);
            src += 4;
            sceVu0AddVector(&out->x, work + 16, center);
            out++;
        }
        entry++;
    }
    op_spr_free(0x80);
}

void penance_death_draw_morphed_mdc(MdcHdr *model, OpMdDrawReq *request, Vec4 *vertices)
{
    MdcModelEntry *entry = model->entries;
    int i = model->count;
    void *buf = op_spr_alloc(0x40);

    request->matrix = buf;
    sceVu0MulMatrix(buf, g_pppScreenMatrix, g_pppCameraMatrix);
    for (i--; i != -1; i--) {
        OmdH *part = mdcModel(entry);

        request->geometry.points = vertices;
        entry++;
        vertices += part->vc;
        op_md_chara_path3(part, request);
    }
    op_spr_free(0x40);
}

int mdc_count_total_vertices(MdcHdr *model)
{
    MdcModelEntry *entry;
    int i = model->count;
    int sum = 0;

    entry = model->entries;
    for (i--; i != -1; i--) {
        sum += mdcModel(entry)->vc;
        entry++;
    }
    return sum;
}

#include "families/penance/oef_slot_start.inc.c"

#define SHARED_FN particle_slot_update_active
#define SHARED_S1 g_particle_heap_mgr
#include "families/penance/particle_slot_active_update.inc.c"
#undef SHARED_FN
#undef SHARED_S1

static __inline__ void penance_death_prepare_model(void)
{
    int size;

    Ch_TextureSetImageBase(g_caster_actor.actor.handle, -1, 0x3C00);
    Ch_TextureSetClutBase(g_caster_actor.actor.handle, -1, 0x2EE0);
    size = op_mdc_size_get(g_caster_actor.actor.handle, 1, 1);
    g_caster_actor.model = pppMemAlloc(&g_particle_heap_mgr.main, &g_particle_heap_mgr.sub, size + 0x400);
    op_mdc_all_make_delhide(g_caster_actor.model, g_caster_actor.actor.handle, 1, 0);
    g_caster_actor.vertexCount = mdc_count_total_vertices(g_caster_actor.model);
    g_caster_actor.vertices = pppMemAlloc(&g_particle_heap_mgr.main, &g_particle_heap_mgr.sub, (g_caster_actor.vertexCount << 4) + 0x400);
    penance_actor_set_visible(&g_caster_actor.actor, 0);
    Ch_ClutCreate(g_caster_actor.actor.handle);
    g_caster_actor.hsv = pppMemAlloc(&g_particle_heap_mgr.main, &g_particle_heap_mgr.sub, op_chara_hsv_size_get(g_caster_actor.actor.handle) + 0x400);
}

int penance_death_init(int eff_id)
{
    g_effect_id = eff_id;
    g_caster_id = MsGetEff2Chr(eff_id);
    penance_death_actor_init(&g_caster_actor, g_caster_id);
#ifdef FFX_EFFECT_EARLY_PENANCE
    MsSetChrVisible(g_caster_id + 1, 0);
    MsSetChrVisible(g_caster_id + 2, 0);
    g_effect_frame = 0;
#else
    g_effect_frame = g_strobe_frames_left = 0;
#endif
    penance_death_cue_resources(&g_effect_oef2_data);
    _pppInitData(&g_particle_cfg_data, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, &g_particle_cfg_data, g_particle_heap_mem, 0x200000);
#ifdef FFX_EFFECT_EARLY_PENANCE
    penance_death_prepare_model();
#endif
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

int penance_death_update(void)
{
    u32 frame;
    OefParticleSlot *part;
    float yaw;
    float random;
    float scale;
    float offset[4];
    int pad[4]; /* DEBT(PADDING): 16 bytes of the stack, nothing uses them */
    float pos[4];
    float rise;
    float blend;
    float shrink;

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
#ifndef FFX_EFFECT_EARLY_PENANCE
        MsSetChrVisibleAppear(g_caster_id + 1, 0);
        MsSetChrVisibleAppear(g_caster_id + 2, 0);
        penance_death_prepare_model();
#endif
        Ch_SetOrgMatrix(g_caster_actor.actor.handle, g_caster_actor.matrix.m[0]);
#ifndef FFX_EFFECT_EARLY_PENANCE
        op_oef2_se_on(g_sound_cue_0, 64, 256);
#endif
    }
    op_chara_hsv_make(g_caster_actor.actor.handle, g_caster_actor.hsv);
    penance_death_hsv_fade_step(g_caster_actor.actor.handle, g_caster_actor.hsv, g_effect_frame, 120, 150, 0, 255);
    if (g_effect_frame == 0) {
        penance_actor_set_motion(&g_caster_actor.actor, 0x48);
    }
    frame = g_effect_frame;
    if (frame < 370) {
        rise = (float)frame / (rise = 370.0f);
        vec3_from_yaw_len(offset, g_caster_actor.actor.yaw + 0x8000, rise * 200.0f);
        rise = rise * 100.0f;
        g_caster_actor.position.f[0] = g_caster_actor.center[0] = g_caster_actor.startPosition[0] + offset[0];
        g_caster_actor.position.f[2] = g_caster_actor.center[2] = g_caster_actor.startPosition[2] + offset[2];
        g_caster_actor.position.f[1] = g_caster_actor.center[1] = g_caster_actor.startPosition[1] - rise;
    }
    penance_death_apply_org_pos(&g_caster_actor);
    if (g_caster_actor.actor.motion == 0x48 && g_caster_actor.actor.frame == g_caster_actor.actor.endFrame) {
        penance_actor_set_motion(&g_caster_actor.actor, 0x49);
    }
    if (g_effect_frame < 0xDC) {
        penance_death_morph_vertices(g_caster_actor.model, g_caster_actor.matrix.m[0], g_caster_actor.center, g_caster_actor.vertices, 0.0f, 0.0f);
    } else if ((u32)(g_effect_frame - 0xDC) < 0xB4) {
        shrink = (float)(u32)(g_effect_frame - 0xDC) / 180.0f;
        blend = shrink + shrink;
        if (1.0f < blend) {
            blend = 1.0f;
        }
        penance_death_morph_vertices(g_caster_actor.model, g_caster_actor.matrix.m[0], g_caster_actor.center, g_caster_actor.vertices, g_caster_actor.width * (1.0f - shrink * shrink), blend);
    }
    frame = g_effect_frame;
    if (frame < 0x163 && (frame & 7) == 0) {
        part = particle_slot_pool_alloc(g_surface_parts, 16);
        if (part != 0) {
            random = frnd() - 1.0f;
            *(u_long128 *)pos = ((u_long128 *)g_caster_actor.vertices)[(int)(random * (float)g_caster_actor.vertexCount)];
            yaw = frnd() - 1.0f;
            yaw = yaw * 65536.0f;
            scale = frnd() - 1.0f;
            scale = scale * 0.075f + 0.15f;
            particle_slot_start_transform(part, 0, pos[0], pos[1], pos[2], 0.0f, yaw, 0.0f, scale, scale, scale);
        }
    }
    if (g_effect_frame == 0x172) {
#ifndef FFX_EFFECT_EARLY_PENANCE
        op_oef2_se_on(g_sound_cue_1, 64, 256);
#endif
        particle_slot_start_transform(&g_final_burst_part, 1, g_caster_actor.center[0], g_caster_actor.center[1], g_caster_actor.center[2],
            0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
    }
    if (g_pppUpdatePaused == 0) {
        g_caster_actor.actor.frame++;
    }
    return 0;
}

int penance_death_draw(void)
{
    OpMdDrawBlock draw;
    float world[16];
    float worldScreen[16];
    float lightColors[16];
    float lightPositions[16];
    float localMatrix[16];
    float envMatrix[16];
    void *envTexture;
    int i;
    u32 frame;
    OefParticleSlot *part;
    float random;
    float unit;
    float frames;

    if (g_motion_ready == 0 || g_effect_frame < 0) {
        return 0;
    }
    g_pppPacketPtr = g_ppp_packet_mem;
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    effect_path3_flash_trapezoid(g_effect_frame, 0, 90, 460, 90, 0, 0x58, 0x44);
    Ch_TextureLoadImage(g_caster_actor.actor.handle, -1);
    Ch_TextureLoadClut(g_caster_actor.actor.handle, -1);
    sceVu0CopyMatrix(world, g_caster_actor.matrix.m[0]);
    sceVu0MulMatrix(worldScreen, g_pppCameraMatrix, world);
    sceVu0MulMatrix(worldScreen, g_pppScreenMatrix, worldScreen);
    draw.request.color.packed = 0x80808080;
    draw.request.flags = 0x1C;
    draw.request.drawId = 0x44;
    draw.request.specular = 0x808080;
    draw.request.workBuffer = g_SgPacketPtr;
    draw.request.x0A = 0;
    draw.request.geometry.normals = 0;
    draw.request.geometry.points = 0;
    draw.request.textureOffsets.packed = 0;
    draw.request.uv.packed = 0;
    draw.request.x40 = 0;
    sceVu0UnitMatrix(lightColors);
    sceVu0UnitMatrix(lightPositions);
    sceVu0UnitMatrix(localMatrix);
    draw.request.lightColors = (Vec4 *)lightColors;
    draw.request.lightPositions = (Vec4 *)lightPositions;
    draw.request.localMatrix = localMatrix;
    draw.request.baseLevel = g_caster_actor.baseLevel;
    draw.request.secondMatrix = 0;
    draw.request.lightLevel = 0;
    if (g_effect_frame < 0x191) {
        penance_death_draw_morphed_mdc(g_caster_actor.model, &draw.request, g_caster_actor.vertices);
    }
    envTexture = op_oef2_a_get(&g_effect_oef2_data, OEF2_TABLE_TEXTURES, 0);
    pppGetRotMatrixX(envMatrix, g_effect_frame << 10);
    draw.request.color.packed = 0x80000080;
    if (g_effect_frame >= 0xF) {
        if (g_effect_frame < 0x69) {
            frame = g_effect_frame - 0xF;
            draw.request.color.channel[3] = (frame << 7) / 0x5A;
        } else if (g_effect_frame < 0x78) {
            draw.request.color.channel[3] = 0x80;
        } else {
            frame = g_effect_frame - 0x78;
            if (frame >= 0x64) {
                goto skip; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            draw.request.color.channel[3] = ((0x64 - frame) << 7) / 0x64;
        }
        draw.request.workBuffer = g_SgPacketPtr;
        draw.request.matrix = worldScreen;
        draw.request.geometry.normals = 0;
        draw.request.geometry.points = 0;
        op1_mdc_ref_nolight(g_caster_actor.model, &draw.request, world, g_pppCameraMatrix, g_pppScreenMatrix, envTexture, 0.0f, envMatrix);
    }
skip:
#ifndef FFX_EFFECT_EARLY_PENANCE
    frame = g_effect_frame - 0xBE;
    if (frame < 0xB4) {
        if (g_strobe_frames_left == 0) {
            if (frame < 0x96) {
                g_strobe_start_frame = frame;
                frames = 20.0f;
                random = frnd();
                unit = random - 1.0f;
                g_strobe_fade_frames = (int)(unit * frames + 10.0f);
                random = frnd();
                unit = random - 1.0f;
                frames = unit * frames;
                frames = frames + (float)g_strobe_fade_frames;
                g_strobe_frames_left = (int)frames;
            }
        }
        g_strobe_frames_left--;
        scene_screen_flash_draw(frame, g_strobe_start_frame, 1, g_strobe_fade_frames, 255, 255, 255, 0x44);
    }
#endif
    part = g_surface_parts;
    for (i = 16; i != 0; i--, part++) {
        if (part->effect.enabled != 0) {
            particle_slot_update_active(part);
        }
    }
    particle_slot_update_active(&g_final_burst_part);
    scene_screen_flash_draw(g_effect_frame, 0x172, 1, 12, 255, 255, 255, 0x44);
    if (g_effect_frame >= 0x173 && g_final_burst_part.effect.enabled == 0) {
        Ch_TextureSetImageBase(g_caster_actor.actor.handle, -1, -1);
        Ch_TextureSetClutBase(g_caster_actor.actor.handle, -1, -1);
        Ch_ClutDispose(g_caster_actor.actor.handle);
        Ch_SetOrgMatrix(g_caster_actor.actor.handle, 0);
#ifndef FFX_EFFECT_EARLY_PENANCE
        MsSetChrVisibleAppear(g_caster_actor.actor.id, 0);
#endif
        MsEffectEndMotion(g_caster_actor.actor.id, 0);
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
