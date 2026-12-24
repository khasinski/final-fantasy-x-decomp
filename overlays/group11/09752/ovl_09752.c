#include "ffx/model_work.h"
#include "particle_runtime.h"
#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09752
 * Load base: 0x01B00000, .text: 0x01B00698..0x01B01AF0 (22 functions)
 */
#include "oef_overlay.h"
#include "vu0.h"
#include "vu0_overlay.h"

typedef struct P52Part {
    u8 pad00[8];
    int cnt;           /* 0x08 */
    u8 pad0C[0x12];
    u16 enabled;       /* 0x1E */
    u8 pad20[0x20];
    union {
        float f[4];
        u_long128 q;
    } position_09752;        /* 0x40 */
    int rotation[3];   /* 0x50 */
    int flag5C;        /* 0x5C */
    float scale[4];    /* 0x60 */
    u8 pad70[0x10];
} P52Part;

typedef struct P52Ent {
    int chr;           /* 0x00 */
    struct Chr *hnd;   /* 0x04 */
    int state;         /* 0x08 */
    int dur;           /* 0x0C */
    int cnt;           /* 0x10 */
    short a14;         /* 0x14 */
    short a16;         /* 0x16 */
    u8 pad18[8];
    float m20[12];     /* 0x20 */
    union {
        float f[4];
        u_long128 q;
    } v50;             /* 0x50 */
    union {
        float f[4];
        u_long128 q;
    } v60;             /* 0x60 */
    float pos[4];      /* 0x70 */
    void *p80;         /* 0x80 */
    void *p84;         /* 0x84 */
    u8 pad88[8];
    float v90[4];      /* 0x90 */
    float wid;         /* 0xA0 */
    int cntA4;         /* 0xA4 */
    void *pA8;         /* 0xA8 */
    u8 bAC;            /* 0xAC */
} P52Ent;

typedef struct MdlSub {
    u8 pad00[8];
    int off;           /* 0x08 */
    u8 pad0C[6];
    short n;           /* 0x12 */
} MdlSub;

typedef struct MdlEnt {
    MdlSub *sub;
    void *q;
    u8 pad08[8];
} MdlEnt;

typedef struct Mdl {
    u8 pad00[4];
    u16 cnt;           /* 0x04 */
    u8 pad06[10];
    MdlEnt e[1];       /* 0x10 */
} Mdl;

typedef struct DrawCtx_09752 {
    int f00;
    int f04;
    short f08;
    u8 f0A;
    u8 pad0B;
    int f0C;
    long long f10;
    union {
        int w;
        u8 b[4];
    } f18;
    int f1C;
    void *p20;
    void *p24;
    void *p28;
    void *p2C;
    u8 pad30[8];
    u8 *f38;
    int f3C;
    int f40;
    int f44;
    u8 b48[4];
    u8 b4C;
    u8 b4D;
    u8 pad4E[0x22];
} DrawCtx_09752;

extern T6_PrOps g_particle_prop_ops[];
extern s32 g_SgPacketPtr;
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern int g_effect_id;
extern void *g_sound_cue_0;
extern void *g_sound_cue_1;
extern HeapMgr g_particle_heap_mgr;
extern u8 g_particle_heap_mem[];
extern u8 g_ppp_packet_mem[];
extern P52Part g_surface_parts[16];
extern P52Part g_final_burst_part;
extern int g_effect_frame;
extern int g_caster_id;
extern int g_strobe_frames_left;
extern int g_strobe_start_frame;
extern int g_strobe_fade_frames;
extern P52Ent g_caster_actor;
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
int func_001CE050_i(int h, int v) __asm__("MsEffectSetMotion");
int MsGetEff2Chr(int id);
int func_0029B830_i(int id) __asm__("op_et_cue_busy_check");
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
void op_md_chara_path3(void *sub, void *ctx);
int op1_mdc_ref_nolight(void *mdc, void *req, void *m2, void *m3, void *m4, void *a5, float scale, void *m6);
struct Chr;
struct T6_PackBuf;
void func_002A3BD8_v(struct Chr *chr, struct T6_PackBuf *buf) __asm__("op_chara_hsv_make");
int func_001B57F0_v(int chr, int v) __asm__("MsSetChrVisibleAppear");
s32 Ch_TextureSetImageBase(void *h, int a, int b);
s32 Ch_TextureSetClutBase(void *h, int a, int b);
void Ch_TextureLoadImage(struct Chr *h, int a);
void func_0010D4D8_v(void *h, int a) __asm__("Ch_TextureLoadClut");
void Ch_ClutDispose(void *h);
void Ch_ClutCreate(void *h);
int op_chara_hsv_size_get(void *h);
void Ch_SetOrgMatrix(struct Chr *h, float *m);
int func_002A7120_v(void *a, int b, int c) __asm__("op_mdc_size_get");
void *pppMemAlloc(HHead *heap, HHead *sub, int size);
float frnd(void);
int MsGetChrPos(int chr, float *pos);
void op_chara_hsv_v(void *chr, void *buf, int a, int b, int c, int d) __asm__("op_chara_hsv");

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

P52Part *particle_slot_pool_alloc(P52Part *p, int n)
{
    do {
        if (p->enabled == 0) {
            return p;
        }
        p++;
    } while (--n);
    return 0;
}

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

void penance_actor_set_visible(P52Ent *e, int vis)
{
    if (e->chr != 255) {
        MsSetChrVisible(e->chr, vis);
    }
}

void penance_death_actor_init(P52Ent *e, int chr)
{
    int v;
    int pad[4];

    e->chr = chr;
    if (chr != 255) {
        e->hnd = MsGetChrHandle(e->chr);
        Ch_GetRootGlobalMatrix(e->hnd, e->m20);
        v = (int)(MsGetChrBtlDir(e->chr) * 32768.0f / 3.1415927f);
        e->a16 = v;
        e->a14 = v;
        MsGetChrPos(e->chr, e->pos);
        sceVu0CopyVector(&e->v60, e->pos);
        sceVu0CopyVector(e->v90, e->pos);
        e->v90[1] -= MsGetChrHeight(e->chr) * 0.25f;
        e->wid = MsGetChrWidth(e->chr);
        e->bAC = 0x80;
    }
}

void penance_actor_set_motion(P52Ent *e, int state)
{
    if (e->chr != 255) {
        e->cnt = 0;
        e->state = state;
        e->dur = func_001CE050_i(e->chr, state);
    }
}

void penance_death_apply_org_pos(P52Ent *e)
{
    e->v50.q = e->v60.q;
}

void penance_death_hsv_fade_step(void *hnd, void *buf, int cur, int start, int dur, int v0, int v1)
{
    int t = cur - start;
    int val;

    if (t > 0 && t <= dur) {
        val = (v1 - v0) * t / dur + v0;
        op_chara_hsv_v(hnd, buf, 0, -val, val, 0);
        g_caster_actor.bAC = -0x80 - (t << 7) / dur;
    }
}

void penance_death_morph_vertices(Mdl *m, float *mtx, float *ref, float *out, float k0, float k1)
{
    MdlEnt *e = m->e;
    int i = m->cnt;
    float *w;
    MdlSub *sub;
    float *src;
    float *q;
    int n;
    int tmp;
    float len;

    w = op_spr_alloc(0x80);
    for (i--; i != -1; i--) {
        sub = e->sub;
        q = e->q;
        n = sub->n;
        src = (float *)((u8 *)sub + sub->off);
        VU0_ABM_MUL_MATRIX(w, mtx, q);
        for (n--; n != -1; n--) {
            VU0_ABM_APPLY_POINT(w + 16, w, src);
            sceVu0SubVector(w + 20, w + 16, ref);
            OVL_NORMALIZE_XYZ(w + 24, tmp, w + 20);
            OVL_MTC1(len, tmp);
            w[28] = len;
            OVL_SCALE_XYZ_BITS_FIRST(w + 24, w + 24, k0);
            sceVu0InterVector(w + 16, w + 24, w + 20, k1);
            src += 4;
            sceVu0AddVector(out, w + 16, ref);
            out += 4;
        }
        e++;
    }
    op_spr_free(0x80);
}

void penance_death_draw_morphed_mdc(Mdl *m, DrawCtx_09752 *c, u8 *base)
{
    MdlEnt *e = m->e;
    int i = m->cnt;
    void *buf = op_spr_alloc(0x40);

    c->p20 = buf;
    sceVu0MulMatrix(buf, g_pppScreenMatrix, g_pppCameraMatrix);
    for (i--; i != -1; i--) {
        MdlSub *sub = e->sub;

        c->f38 = base;
        e++;
        base += sub->n << 4;
        op_md_chara_path3(sub, c);
    }
    op_spr_free(0x40);
}

int mdc_count_total_vertices(Mdl *m)
{
    MdlEnt *e;
    int i = m->cnt;
    int sum = 0;

    e = m->e;
    for (i--; i != -1; i--) {
        sum += e->sub->n;
        e++;
    }
    return sum;
}

void particle_slot_start_transform(P52Part *o, int id,
    float x, float y, float z, float rx, float ry, float rz,
    float sx, float sy, float sz)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart((struct PppMngFull *)o, 0x1000, PARTICLE_PART(g_particle_cfg_data.parts, id), 1);
    o->rotation[0] = (int)rx;
    o->rotation[1] = (int)ry;
    o->position_09752.f[0] = x;
    o->rotation[2] = (int)rz;
    o->position_09752.f[1] = y;
    o->position_09752.f[2] = z;
    o->scale[0] = sx;
    o->scale[1] = sy;
    o->scale[2] = sz;
    o->position_09752.f[3] = 1.0f;
    o->enabled = 1;
    o->flag5C = 1;
    o->scale[3] = 1.0f;
}

void particle_slot_update_active(P52Part *o)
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
    P52Part *p;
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
        func_001B57F0_v(g_caster_id + 1, 0);
        func_001B57F0_v(g_caster_id + 2, 0);
        Ch_TextureSetImageBase(g_caster_actor.hnd, -1, 0x3C00);
        Ch_TextureSetClutBase(g_caster_actor.hnd, -1, 0x2EE0);
        sz = func_002A7120_v(g_caster_actor.hnd, 1, 1);
        g_caster_actor.p80 = pppMemAlloc(&g_particle_heap_mgr.main, &g_particle_heap_mgr.sub, sz + 0x400);
        op_mdc_all_make_delhide(g_caster_actor.p80, g_caster_actor.hnd, 1, 0);
        g_caster_actor.cntA4 = mdc_count_total_vertices(g_caster_actor.p80);
        g_caster_actor.p84 = pppMemAlloc(&g_particle_heap_mgr.main, &g_particle_heap_mgr.sub, (g_caster_actor.cntA4 << 4) + 0x400);
        penance_actor_set_visible(&g_caster_actor, 0);
        Ch_ClutCreate(g_caster_actor.hnd);
        g_caster_actor.pA8 = pppMemAlloc(&g_particle_heap_mgr.main, &g_particle_heap_mgr.sub, op_chara_hsv_size_get(g_caster_actor.hnd) + 0x400);
        Ch_SetOrgMatrix(g_caster_actor.hnd, g_caster_actor.m20);
        op_oef2_se_on(g_sound_cue_0, 64, 256);
    }
    func_002A3BD8_v(g_caster_actor.hnd, g_caster_actor.pA8);
    penance_death_hsv_fade_step(g_caster_actor.hnd, g_caster_actor.pA8, g_effect_frame, 120, 150, 0, 255);
    if (g_effect_frame == 0) {
        penance_actor_set_motion(&g_caster_actor, 0x48);
    }
    n = g_effect_frame;
    if (n < 370) {
        t = (float)n / (t = 370.0f);
        vec3_from_yaw_len(v, t * 200.0f, g_caster_actor.a16 + 0x8000);
        t = t * 100.0f;
        g_caster_actor.v60.f[0] = g_caster_actor.v90[0] = g_caster_actor.pos[0] + v[0];
        g_caster_actor.v60.f[2] = g_caster_actor.v90[2] = g_caster_actor.pos[2] + v[2];
        g_caster_actor.v60.f[1] = g_caster_actor.v90[1] = g_caster_actor.pos[1] - t;
    }
    penance_death_apply_org_pos(&g_caster_actor);
    if (g_caster_actor.state == 0x48 && g_caster_actor.cnt == g_caster_actor.dur) {
        penance_actor_set_motion(&g_caster_actor, 0x49);
    }
    if (g_effect_frame < 0xDC) {
        penance_death_morph_vertices(g_caster_actor.p80, g_caster_actor.m20, g_caster_actor.v90, g_caster_actor.p84, 0.0f, 0.0f);
    } else if ((u32)(g_effect_frame - 0xDC) < 0xB4) {
        u = (float)(u32)(g_effect_frame - 0xDC) / 180.0f;
        tt = u + u;
        if (1.0f < tt) {
            tt = 1.0f;
        }
        penance_death_morph_vertices(g_caster_actor.p80, g_caster_actor.m20, g_caster_actor.v90, g_caster_actor.p84, g_caster_actor.wid * (1.0f - u * u), tt);
    }
    n = g_effect_frame;
    if (n < 0x163 && (n & 7) == 0) {
        p = particle_slot_pool_alloc(g_surface_parts, 16);
        if (p != 0) {
            a = frnd() - 1.0f;
            *(u_long128 *)pv = ((u_long128 *)g_caster_actor.p84)[(int)(a * (float)g_caster_actor.cntA4)];
            s = frnd() - 1.0f;
            s = s * 65536.0f;
            b = frnd() - 1.0f;
            b = b * 0.075f + 0.15f;
            particle_slot_start_transform(p, 0, pv[0], pv[1], pv[2], 0.0f, s, 0.0f, b, b, b);
        }
    }
    if (g_effect_frame == 0x172) {
        op_oef2_se_on(g_sound_cue_1, 64, 256);
        particle_slot_start_transform(&g_final_burst_part, 1, g_caster_actor.v90[0], g_caster_actor.v90[1], g_caster_actor.v90[2],
            0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
    }
    if (g_pppUpdatePaused == 0) {
        g_caster_actor.cnt++;
    }
    return 0;
}

int penance_death_draw(void)
{
    DrawCtx_09752 c;
    float mi[16];
    float mv[16];
    float m1[16];
    float m2[16];
    float m3[16];
    float mr[16];
    void *s2;
    int i;
    int n;
    P52Part *p;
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
    Ch_TextureLoadImage(g_caster_actor.hnd, -1);
    func_0010D4D8_v(g_caster_actor.hnd, -1);
    sceVu0CopyMatrix(mi, g_caster_actor.m20);
    sceVu0MulMatrix(mv, g_pppCameraMatrix, mi);
    sceVu0MulMatrix(mv, g_pppScreenMatrix, mv);
    c.f18.w = 0x80808080;
    c.f00 = 0x1C;
    c.f08 = 0x44;
    c.f1C = 0x808080;
    c.f04 = g_SgPacketPtr;
    c.f0A = 0;
    c.f3C = 0;
    c.f38 = 0;
    c.f0C = 0;
    c.f10 = 0;
    c.f40 = 0;
    sceVu0UnitMatrix(m1);
    sceVu0UnitMatrix(m2);
    sceVu0UnitMatrix(m3);
    c.p24 = m1;
    c.p28 = m2;
    c.p2C = m3;
    c.b4C = g_caster_actor.bAC;
    c.f44 = 0;
    c.b4D = 0;
    if (g_effect_frame < 0x191) {
        penance_death_draw_morphed_mdc(g_caster_actor.p80, &c, g_caster_actor.p84);
    }
    s2 = op_oef2_a_get(&g_effect_oef2_data, 2, 0);
    pppGetRotMatrixX(mr, g_effect_frame << 10);
    c.f18.w = 0x80000080;
    if (g_effect_frame >= 0xF) {
        if (g_effect_frame < 0x69) {
            n = g_effect_frame - 0xF;
            c.f18.b[3] = (u32)(n << 7) / 0x5A;
        } else if (g_effect_frame < 0x78) {
            c.f18.b[3] = 0x80;
        } else {
            n = g_effect_frame - 0x78;
            if ((u32)n >= 0x64) {
                goto skip; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            c.f18.b[3] = (u32)((0x64 - n) << 7) / 0x64;
        }
        c.f04 = g_SgPacketPtr;
        c.p20 = mv;
        c.f3C = 0;
        c.f38 = 0;
        op1_mdc_ref_nolight(g_caster_actor.p80, &c, mi, g_pppCameraMatrix, g_pppScreenMatrix, s2, 0.0f, mr);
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
        Ch_TextureSetImageBase(g_caster_actor.hnd, -1, -1);
        Ch_TextureSetClutBase(g_caster_actor.hnd, -1, -1);
        Ch_ClutDispose(g_caster_actor.hnd);
        Ch_SetOrgMatrix(g_caster_actor.hnd, 0);
        func_001B57F0_v(g_caster_actor.chr, 0);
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
