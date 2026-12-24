#include "ffx/model_work.h"
#include "particle_runtime.h"
#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09752
 * Load base: 0x01B00000, .text: 0x01B00698..0x01B01AF0 (22 functions)
 */
#include "oef_overlay.h"
#include "ffx/mdc_model.h"
#include "ffx/model_draw_types.h"
#include "vu0.h"
#include "vu0_overlay.h"

/* The caster. Its model is drawn from its own copy, whose vertices can be pulled onto a sphere. */
typedef struct PenanceActor {
    int chr;                    /* 0x00; 255: none */
    struct Chr *handle;         /* 0x04 */
    int motion;                 /* 0x08 */
    int motionLength;           /* 0x0C; frames */
    int motionFrame;            /* 0x10 */
    short unk14;                /* 0x14; the same yaw, never read */
    short yaw;                  /* 0x16; 0x10000 is a full turn */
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
} PenanceActor;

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
extern OefPartObj g_surface_parts[16];
extern OefPartObj g_final_burst_part;
extern int g_effect_frame;
extern int g_caster_id;
extern int g_strobe_frames_left;
extern int g_strobe_start_frame;
extern int g_strobe_fade_frames;
extern PenanceActor g_caster_actor;
extern HeapCfg g_particle_cfg_data;
extern struct Oef2Hdr g_effect_oef2_data;

void pppGetRotMatrixY(void *mtx, int angle);
void sceVu0ApplyMatrix(void *out, void *m, void *in);
void op_flash_path3(u32 rgba, int a, int b);
void op_packet_add_ot_after_ppp(void *p, int a, int b, int c);
float MsGetChrBtlDir(int id);
float MsGetChrHeight(int id);
float MsGetChrWidth(int id);
int MsEffectMotionLevel(int id);
void MsEffectEndMotion(int h, int v);
int MsEffectSetMotion(int h, int v);
int MsGetEff2Chr(int id);
int op_et_cue_busy_check(int id);
int op_oef2_se_on(void *h, int a, int b);
void op_oef2_set2(void *res);
int Sg_GetCurExecFrames(void);
struct Chr;
void *Ch_GetRootGlobalMatrix(struct Chr *h, void *m);
void sceVu0CopyVector(void *dst, void *src);
void sceVu0CopyMatrix(void *src, void *dst);
void sceVu0UnitMatrix(void *m);
void sceVu0AddVector(float *d, float *a, float *b);
void *op_spr_alloc(int n);
void op_spr_free(int n);
u8 *op_md_chara_path3(OmdH *model, OpMdDrawReq *request);
int op1_mdc_ref_nolight(MdcHdr *mdc, OpMdDrawReq *req, void *m2, void *m3, void *m4, void *a5, float scale, void *m6);
struct Chr;
struct T6_PackBuf;
void op_chara_hsv_make(struct Chr *chr, struct T6_PackBuf *buf);
int MsSetChrVisibleAppear(int chr, int v);
s32 Ch_TextureSetImageBase(void *h, int a, int b);
s32 Ch_TextureSetClutBase(void *h, int a, int b);
void Ch_TextureLoadImage(struct Chr *h, int a);
void Ch_TextureLoadClut(void *h, int a);
void Ch_ClutDispose(void *h);
void Ch_ClutCreate(void *h);
int op_chara_hsv_size_get(void *h);
void Ch_SetOrgMatrix(struct Chr *h, float *m);
int op_mdc_size_get(void *a, int b, int c);
void *pppMemAlloc(HHead *heap, HHead *sub, int size);
float frnd(void);
int MsGetChrPos(int chr, float *pos);
void op_chara_hsv(void *chr, void *buf, int a, int b, int c, int d);

void effect_path3_flash_trapezoid(int cur, int start, int in, int hold_end, int out, u32 color, int max, int prio)
{
    int t = cur - start;
    int total;
    int alpha;

    if (t > 0) {
        hold_end -= start;
        total = hold_end + out;
        if (t < total) {
            if (t <= in) {
                alpha = t * max / in;
            } else if (t > hold_end) {
                alpha = (total - t) * max / out;
            } else {
                alpha = max;
            }
            op_flash_path3(color | (alpha << 24), 0x44, 0);
        }
    }
}

#define SHARED_FN scene_screen_flash_draw
#include "shared/func_01B048A8_09559.inc.c"
#undef SHARED_FN

OefPartObj *particle_slot_pool_alloc(OefPartObj *p, int n)
{
    do {
        if (p->enabled == 0) {
            return p;
        }
        p++;
    } while (--n);
    return 0;
}

void vec3_from_yaw_len(float *out, int angle, float len)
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

void penance_death_cue_resources(void *res)
{
    void **p0 = &g_sound_cue_0;
    void **p1 = &g_sound_cue_1;

    op_oef2_set2(res);
    op_oef2_tex_clut_cue_multi(res, 0, 1000, 0x100);
    op_oef2_sound_cue_multi(res, 0, 1000, 0x100);
    *p0 = op_oef2_a_get(res, 6, 0);
    *p1 = op_oef2_a_get(res, 6, 1);
}

int MsSetChrVisible(int id, int b);

void penance_actor_set_visible(PenanceActor *actor, int vis)
{
    if (actor->chr != 255) {
        MsSetChrVisible(actor->chr, vis);
    }
}

void penance_death_actor_init(PenanceActor *actor, int chr)
{
    int v;
    int pad[4];

    actor->chr = chr;
    if (chr != 255) {
        actor->handle = MsGetChrHandle(actor->chr);
        Ch_GetRootGlobalMatrix(actor->handle, actor->matrix.m[0]);
        v = (int)(MsGetChrBtlDir(actor->chr) * 32768.0f / 3.1415927f);
        actor->yaw = v;
        actor->unk14 = v;
        MsGetChrPos(actor->chr, actor->startPosition);
        sceVu0CopyVector(&actor->position, actor->startPosition);
        sceVu0CopyVector(actor->center, actor->startPosition);
        actor->center[1] -= MsGetChrHeight(actor->chr) * 0.25f;
        actor->width = MsGetChrWidth(actor->chr);
        actor->baseLevel = 0x80;
    }
}

void penance_actor_set_motion(PenanceActor *actor, int motion)
{
    if (actor->chr != 255) {
        actor->motionFrame = 0;
        actor->motion = motion;
        actor->motionLength = MsEffectSetMotion(actor->chr, motion);
    }
}

void penance_death_apply_org_pos(PenanceActor *actor)
{
    actor->matrix.q[3] = actor->position.q;
}

void penance_death_hsv_fade_step(void *hnd, void *buf, int cur, int start, int dur, int v0, int v1)
{
    int t = cur - start;
    int val;

    if (t > 0 && t <= dur) {
        val = (v1 - v0) * t / dur + v0;
        op_chara_hsv(hnd, buf, 0, -val, val, 0);
        g_caster_actor.baseLevel = -0x80 - (t << 7) / dur;
    }
}

void penance_death_morph_vertices(MdcHdr *model, float *mtx, float *ref, Vec4 *out, float k0, float k1)
{
    MdcModelEntry *entry = model->entries;
    int i = model->count;
    float *w;
    OmdH *part;
    float *src;
    float *matrix;
    int n;
    int tmp;
    float len;

    w = op_spr_alloc(0x80);
    for (i--; i != -1; i--) {
        part = mdcModel(entry);
        matrix = entry->mat;
        n = part->vc;
        src = (float *)((u8 *)part + part->va);
        VU0_ABM_MUL_MATRIX(w, mtx, matrix);
        for (n--; n != -1; n--) {
            VU0_ABM_APPLY_POINT(w + 16, w, src);
            sceVu0SubVector(w + 20, w + 16, ref);
            OVL_NORMALIZE_XYZ(w + 24, tmp, w + 20);
            OVL_MTC1(len, tmp);
            w[28] = len;
            OVL_SCALE_XYZ_BITS_FIRST(w + 24, w + 24, k0);
            sceVu0InterVector(w + 16, w + 24, w + 20, k1);
            src += 4;
            sceVu0AddVector(&out->x, w + 16, ref);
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

        request->geometry.vectors.points = vertices;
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

void particle_slot_start_transform(OefPartObj *o, int id,
    float x, float y, float z, float rx, float ry, float rz,
    float sx, float sy, float sz)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart((struct PppMngFull *)o, 0x1000, PARTICLE_PART(g_particle_cfg_data.parts, id), 1);
    o->rotation[0] = (int)rx;
    o->rotation[1] = (int)ry;
    o->position[0] = x;
    o->rotation[2] = (int)rz;
    o->position[1] = y;
    o->position[2] = z;
    o->scale[0] = sx;
    o->scale[1] = sy;
    o->scale[2] = sz;
    o->position[3] = 1.0f;
    o->enabled = 1;
    o->flag5C = 1;
    o->scale[3] = 1.0f;
}

void particle_slot_update_active(OefPartObj *o)
{
    if (o->enabled != 0) {
        pppSetMatrix((Slot80 *)o);
        sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
        sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        if (_pppRunPart((Slot80 *)o, PARTICLE_STEP_CALLBACKS) != 0) {
            o->enabled = 0;
        }
    }
}

int penance_death_init(int eff_id)
{
    g_effect_id = eff_id;
    g_caster_id = MsGetEff2Chr(eff_id);
    penance_death_actor_init(&g_caster_actor, g_caster_id);
    g_effect_frame = g_strobe_frames_left = 0;
    penance_death_cue_resources(&g_effect_oef2_data);
    _pppInitData(&g_particle_cfg_data, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, &g_particle_cfg_data, g_particle_heap_mem, 0x200000);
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
    u32 n;
    OefPartObj *p;
    float s;
    float a;
    float b;
    float v[4];
    int pad[4];
    float pv[4];
    float t;
    float tt;
    float u;
    int sz;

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
        MsSetChrVisibleAppear(g_caster_id + 1, 0);
        MsSetChrVisibleAppear(g_caster_id + 2, 0);
        Ch_TextureSetImageBase(g_caster_actor.handle, -1, 0x3C00);
        Ch_TextureSetClutBase(g_caster_actor.handle, -1, 0x2EE0);
        sz = op_mdc_size_get(g_caster_actor.handle, 1, 1);
        g_caster_actor.model = pppMemAlloc(&g_particle_heap_mgr.main, &g_particle_heap_mgr.sub, sz + 0x400);
        op_mdc_all_make_delhide(g_caster_actor.model, g_caster_actor.handle, 1, 0);
        g_caster_actor.vertexCount = mdc_count_total_vertices(g_caster_actor.model);
        g_caster_actor.vertices = pppMemAlloc(&g_particle_heap_mgr.main, &g_particle_heap_mgr.sub, (g_caster_actor.vertexCount << 4) + 0x400);
        penance_actor_set_visible(&g_caster_actor, 0);
        Ch_ClutCreate(g_caster_actor.handle);
        g_caster_actor.hsv = pppMemAlloc(&g_particle_heap_mgr.main, &g_particle_heap_mgr.sub, op_chara_hsv_size_get(g_caster_actor.handle) + 0x400);
        Ch_SetOrgMatrix(g_caster_actor.handle, g_caster_actor.matrix.m[0]);
        op_oef2_se_on(g_sound_cue_0, 64, 256);
    }
    op_chara_hsv_make(g_caster_actor.handle, g_caster_actor.hsv);
    penance_death_hsv_fade_step(g_caster_actor.handle, g_caster_actor.hsv, g_effect_frame, 120, 150, 0, 255);
    if (g_effect_frame == 0) {
        penance_actor_set_motion(&g_caster_actor, 0x48);
    }
    n = g_effect_frame;
    if (n < 370) {
        t = (float)n / (t = 370.0f);
        vec3_from_yaw_len(v, g_caster_actor.yaw + 0x8000, t * 200.0f);
        t = t * 100.0f;
        g_caster_actor.position.f[0] = g_caster_actor.center[0] = g_caster_actor.startPosition[0] + v[0];
        g_caster_actor.position.f[2] = g_caster_actor.center[2] = g_caster_actor.startPosition[2] + v[2];
        g_caster_actor.position.f[1] = g_caster_actor.center[1] = g_caster_actor.startPosition[1] - t;
    }
    penance_death_apply_org_pos(&g_caster_actor);
    if (g_caster_actor.motion == 0x48 && g_caster_actor.motionFrame == g_caster_actor.motionLength) {
        penance_actor_set_motion(&g_caster_actor, 0x49);
    }
    if (g_effect_frame < 0xDC) {
        penance_death_morph_vertices(g_caster_actor.model, g_caster_actor.matrix.m[0], g_caster_actor.center, g_caster_actor.vertices, 0.0f, 0.0f);
    } else if ((u32)(g_effect_frame - 0xDC) < 0xB4) {
        u = (float)(u32)(g_effect_frame - 0xDC) / 180.0f;
        tt = u + u;
        if (1.0f < tt) {
            tt = 1.0f;
        }
        penance_death_morph_vertices(g_caster_actor.model, g_caster_actor.matrix.m[0], g_caster_actor.center, g_caster_actor.vertices, g_caster_actor.width * (1.0f - u * u), tt);
    }
    n = g_effect_frame;
    if (n < 0x163 && (n & 7) == 0) {
        p = particle_slot_pool_alloc(g_surface_parts, 16);
        if (p != 0) {
            a = frnd() - 1.0f;
            *(u_long128 *)pv = ((u_long128 *)g_caster_actor.vertices)[(int)(a * (float)g_caster_actor.vertexCount)];
            s = frnd() - 1.0f;
            s = s * 65536.0f;
            b = frnd() - 1.0f;
            b = b * 0.075f + 0.15f;
            particle_slot_start_transform(p, 0, pv[0], pv[1], pv[2], 0.0f, s, 0.0f, b, b, b);
        }
    }
    if (g_effect_frame == 0x172) {
        op_oef2_se_on(g_sound_cue_1, 64, 256);
        particle_slot_start_transform(&g_final_burst_part, 1, g_caster_actor.center[0], g_caster_actor.center[1], g_caster_actor.center[2],
            0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
    }
    if (g_pppUpdatePaused == 0) {
        g_caster_actor.motionFrame++;
    }
    return 0;
}

int penance_death_draw(void)
{
    OpMdDrawBlock draw;
    float mi[16];
    float mv[16];
    float m1[16];
    float m2[16];
    float m3[16];
    float mr[16];
    void *s2;
    int i;
    int n;
    OefPartObj *p;
    float ra;
    float rb;
    float kk;

    if (g_motion_ready == 0 || g_effect_frame < 0) {
        return 0;
    }
    g_pppPacketPtr = g_ppp_packet_mem;
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    effect_path3_flash_trapezoid(g_effect_frame, 0, 90, 460, 90, 0, 0x58, 0x44);
    Ch_TextureLoadImage(g_caster_actor.handle, -1);
    Ch_TextureLoadClut(g_caster_actor.handle, -1);
    sceVu0CopyMatrix(mi, g_caster_actor.matrix.m[0]);
    sceVu0MulMatrix(mv, g_pppCameraMatrix, mi);
    sceVu0MulMatrix(mv, g_pppScreenMatrix, mv);
    draw.request.color.packed = 0x80808080;
    draw.request.flags = 0x1C;
    draw.request.drawId = 0x44;
    draw.request.specular = 0x808080;
    draw.request.workBuffer = g_SgPacketPtr;
    draw.request.x0A = 0;
    draw.request.geometry.tables.normals = 0;
    draw.request.geometry.tables.points = 0;
    draw.request.textureOffsets.packed = 0;
    draw.request.uv.packed = 0;
    draw.request.x40 = 0;
    sceVu0UnitMatrix(m1);
    sceVu0UnitMatrix(m2);
    sceVu0UnitMatrix(m3);
    draw.request.lightColors = (Vec4 *)m1;
    draw.request.lightPositions = (Vec4 *)m2;
    draw.request.localMatrix = m3;
    draw.request.baseLevel = g_caster_actor.baseLevel;
    draw.request.secondMatrix = 0;
    draw.request.lightLevel = 0;
    if (g_effect_frame < 0x191) {
        penance_death_draw_morphed_mdc(g_caster_actor.model, &draw.request, g_caster_actor.vertices);
    }
    s2 = op_oef2_a_get(&g_effect_oef2_data, 2, 0);
    pppGetRotMatrixX(mr, g_effect_frame << 10);
    draw.request.color.packed = 0x80000080;
    if (g_effect_frame >= 0xF) {
        if (g_effect_frame < 0x69) {
            n = g_effect_frame - 0xF;
            draw.request.color.channel[3] = (u32)(n << 7) / 0x5A;
        } else if (g_effect_frame < 0x78) {
            draw.request.color.channel[3] = 0x80;
        } else {
            n = g_effect_frame - 0x78;
            if ((u32)n >= 0x64) {
                goto skip; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            draw.request.color.channel[3] = (u32)((0x64 - n) << 7) / 0x64;
        }
        draw.request.workBuffer = g_SgPacketPtr;
        draw.request.matrix = mv;
        draw.request.geometry.tables.normals = 0;
        draw.request.geometry.tables.points = 0;
        op1_mdc_ref_nolight(g_caster_actor.model, &draw.request, mi, g_pppCameraMatrix, g_pppScreenMatrix, s2, 0.0f, mr);
    }
skip:
    n = g_effect_frame - 0xBE;
    if ((u32)n < 0xB4) {
        if (g_strobe_frames_left == 0) {
            if ((u32)n < 0x96) {
                g_strobe_start_frame = n;
                kk = 20.0f;
                ra = frnd();
                rb = ra - 1.0f;
                g_strobe_fade_frames = (int)(rb * kk + 10.0f);
                ra = frnd();
                rb = ra - 1.0f;
                kk = rb * kk;
                kk = kk + (float)g_strobe_fade_frames;
                g_strobe_frames_left = (int)kk;
            }
        }
        g_strobe_frames_left--;
        scene_screen_flash_draw(n, g_strobe_start_frame, 1, g_strobe_fade_frames, 255, 255, 255, 0x44);
    }
    p = g_surface_parts;
    for (i = 16; i != 0; i--, p++) {
        if (p->enabled != 0) {
            particle_slot_update_active(p);
        }
    }
    particle_slot_update_active(&g_final_burst_part);
    scene_screen_flash_draw(g_effect_frame, 0x172, 1, 12, 255, 255, 255, 0x44);
    if (g_effect_frame >= 0x173 && g_final_burst_part.enabled == 0) {
        Ch_TextureSetImageBase(g_caster_actor.handle, -1, -1);
        Ch_TextureSetClutBase(g_caster_actor.handle, -1, -1);
        Ch_ClutDispose(g_caster_actor.handle);
        Ch_SetOrgMatrix(g_caster_actor.handle, 0);
        MsSetChrVisibleAppear(g_caster_actor.chr, 0);
        MsEffectEndMotion(g_caster_actor.chr, 0);
        MsEffectTerminate(g_effect_id);
    }
    if (g_pppUpdatePaused != 0) {
        return 0;
    }
    {
        int c2;
        c2 = g_effect_frame;
        g_effect_frame = c2 + 1;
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
