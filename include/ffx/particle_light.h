#ifndef FFX_T6_H
#define FFX_T6_H

#include "common.h"
#include "ffx/oef2.h"
#include "ffx/types.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/status_history.h"
#include "ffx/gs_image.h"

/* ---- callees of TkMenuCtrlAbility (battle menu state machine) ---- */
extern s32 g_TkMenuFaceSlideRatio;
extern s32 g_TkMenuFaceSlideFromPos;
extern s32 g_TkMenuFaceSlideToPos;
extern s32 g_TkMenuFacePlayerPos;
extern u16 g_TkMenuUseItemId;
extern u8 g_TkMenuTargetMode;
extern s16 g_TkMenuAbilityCursorRow[];
extern s16 g_TkMenuAbilityCursorColumn[];
extern s16 g_TkMenuAbilityTopRow[];
int TkMenuGetPlayerListMax(void);
int TkMenuGetPlayerSwitchEnabled(void);
void TkMenuSetPrevPlayer(void);
void TkMenuSetNextPlayer(void);
int MenuAbility_RefreshList(int idx);
int MenuAbility_GetRows(void);
void MenuItem_RefreshHelp(Task *t);
int MenuAbility_CommandTargetMask();
void TkMenuMainFreeWindowGroup(int a0);
void MenuItem_OpenTargetWindow(int a, int b, int c);
u8 TkMenuGetPlayerFromIndex(int i);
u8 TkMenuGetSummonFromIndex(int i);
void MenuAbility_ApplyHeal(int a, int idx);
void TkMenuItemCloseWindow2(void);
void TkMenuItemCloseWindow(void);

/* ---- AbmapPadDrawList (list window draw) ---- */
#ifndef SCE_GS_SET_SCISSOR
#define SCE_GS_SET_SCISSOR(x0, x1, y0, y1) \
    ((u64)(x0) | ((u64)(x1) << 16) | ((u64)(y0) << 32) | ((u64)(y1) << 48))
#endif
#ifndef GS_REG_SCISSOR_1
#define GS_REG_SCISSOR_1 0x40
#endif
void abmap_draw_window_frame(int x0, int y0, int x1, int y1);
void abmap_packet_add_gs_reg(s64 val, s64 reg);
void AbmapDrawScrollBar(s16 x, s16 y, s16 h, int pos, int count, int view);
void AbmapDrawPadArrow(AbmMenuWindow *w, int top, int ofs);

/* ---- NkzSetLuluLimitTbl: per-level growth digit tables ("1122333344444444") ---- */
void TOBtlSetLuluLimitTbl(u8 *s);
extern u8 g_NkzLuluLimitSteps1122333344444444[];
extern u8 g_NkzLuluLimitSteps1111222222233333[];
extern u8 g_NkzLuluLimitSteps1111122222222222[];
extern u8 g_NkzLuluLimitSteps1111111122222222[];
extern u8 g_NkzLuluLimitSteps1111111111111222[];
extern u8 g_NkzLuluLimitSteps1111111111111111[];
extern u8 g_NkzLuluLimitSteps1123444444445555[];
extern u8 g_NkzLuluLimitSteps1123334444445555[];
extern u8 g_NkzLuluLimitSteps1346666666666666[];
extern u8 g_NkzLuluLimitSteps1245555555555555[];
extern u8 g_NkzLuluLimitSteps1244445555555555[];
extern u8 g_NkzLuluLimitSteps1233334444555555[];
extern u8 g_NkzLuluLimitSteps1122333344445555[];
extern u8 g_NkzLuluLimitSteps1357777777777777[];
extern u8 g_NkzLuluLimitSteps1356666666666666[];
extern u8 g_NkzLuluLimitSteps1345566666666666[];
extern u8 g_NkzLuluLimitSteps1344555666666666[];

/* ---- opu_camera (script opcode: camera/actor link) ---- */
extern s16 g_OpCameraLimit;
void op_xyz_scale(float *dst, float *src, float s);
void MsCameraSetRoll(int h, float a);
void MsCameraSetScrDpt(int h, float a);
int MsCameraResetMove(int h, int i);
int MsEffectCameraGet(int a, int b, int c);
void MsEffectCameraEnd(int flag);
void MsScreenOffset(float a, float b);
void MsCameraGetPosNow(int i, float *out);
void MsEffectCameraSet(float *a, float *b, float x, float y);
void MsEffectCameraReset(void);
void opus_camera_limit(OpusPool *pool);
int MsCameraIsCurrentID(int h);

/* ---- abmap_state_cursor_mode ---- */
typedef int (*EntFilterFn)(WorkEnt *);
void AbmapFreeCursorStep(EntFilterFn cb);
void AbmapTryChangePlayer(void);
void AbmapSelectNode(int id, float f);
void AbmapPadQuitHandler(AbmMenuWindow *chr, AbmMenuEntry *sub, int sel, int ok);

/* ---- opu_et_etc (script opcode: conditional jumps) ---- */
extern u8 g_OpuEtCondFlags;
extern u16 g_OpEtBindDefaultFlags;
void op_et_bindeff_send_signal(Chr *key, u16 v);

/* ---- addMenuPrim ---- */
extern char g_AbmapMenuPrimOverErrMsg[];

/* ---- pppSRandFV ---- */
float pppSRandFV_Draw(u8 range);
float pppSRandFV_ScaleDelta(float a, float b);

/* ---- KeVecAddRandom ---- */
float op_random(float range);
float op_random_p(float range);

/* ---- prcPrintTex0 ---- */
extern char g_PrcTex0TextureFmt[]; /* "TBP0:%04xh TBW:%d PSM:%xh TW:%d TH:%d TCC:%d TFX:%d\n" */
extern char g_PrcTex0ClutFmt[]; /* "CBP:%04xh CPSM:%xh CSM:%d CSA:%d CLD:%d\n" */
int func_002EF240(char *fmt, ...);

/* ---- pppDrawShapeFieldAlloc ---- */
/* DEBT(NAME): particle emitter views (0x27A078 family) */
typedef struct T6_PLife { u8 pad0[0x10]; int start; int len; int start2; int len2; } T6_PLife;
typedef struct T6_PObj { u8 pad0[8]; T6_PLife **life; int t; } T6_PObj;

/* ---- pppFpPointLight ---- */
/* DEBT(NAME): views used by the 0x278000 point-light emitters */
typedef struct T6_LtKey { u8 pad0[4]; float f4; u8 b8; u8 pad9[3]; float size; u32 id; } T6_LtKey;
typedef struct T6_LtRot { s16 x; s16 y; s16 z; u16 s; } T6_LtRot;
typedef struct T6_LtGrp { s16 res; s16 n; DISC_WORD(u16) idx; } T6_LtGrp;
typedef struct T6_LtKeyG { u8 pad0[4]; float f4; u8 b8; u8 pad9[3]; float size; s16 grp; } T6_LtKeyG;
void Sg_PLightDefine(int idx, float x, float y, float z, float w, int a, int b, int c, int d);

/* ---- pppPointLoop ---- */
void pppPointLoopRestart(ParticleFloatVectorKey *key, ParticleFloatVectorWork *v);

/* ---- pppFpDispDebug ---- */
extern char g_pppFpDispDebugStartMsg[];   /* "---- FP Disp Status Start\n\n" */
extern char g_pppFpDispDebugFlagFmt[];   /* "FP Disp:%s\n\n" */
extern char g_pppFpDispDebugOnStr[];   /* "ON" */
extern char g_pppFpDispDebugOffStr[];   /* "OFF" */
extern char g_pppFpDispDebugHeaderMsg[];   /* table header */
extern char g_pppFpDispDebugRuleMsg[];   /* table rule */
extern char g_pppFpDispDebugRowFmt[];   /* "%02d %02d %d %s %s  %s %08x %04x %04x\n" */
extern char g_pppFpDispDebugOnPaddedStr[];   /* "ON " */
extern char g_pppFpDispDebugEndMsg[];   /* "\n---- FP Disp Status End\n" */
extern char *g_pppFpDebugStateNameTable[];  /* "END ", "RUN ", "STOP" */
extern char *g_pppFpDebugKindNameTable[];  /* "-----", "MAP-D", ... */

/* ---- pppAngleLoop ---- */
void pppAngleLoopRestart(ParticleIntVectorKey *key, ParticleIntVectorWork *w);

/* ---- pppScaleLoop ---- */
void pppScaleLoopRestart(ParticleFloatVectorKey *key, ParticleFloatVectorWork *v);

/* ---- pppSRandUpFV ---- */
float pppSRandUpFV_Draw(u8 range);
float pppSRandUpFV_ScaleDelta(float a, float b);

/* ---- pppSRandDownFV ---- */
float pppSRandDownFV_Draw(u8 range);
float pppSRandDownFV_Scale(float a, float b);

/* ---- pppSRandCV ---- */
float pppSRandCV_Draw(u8 range);
s8 pppSRandCV_ScaleMinusSelf(s8 a, float s);

/* ---- pppSRandDownCV ---- */
float pppSRandDownCV_Draw(u8 range);
s8 pppSRandDownCV_Scale(s8 a, float s);

/* ---- pppSRandHCV ---- */
float pppSRandHCV_Draw(u8 range);
s8 pppSRandHCV_ScaleMinusSelf(s16 a, float s);

/* ---- pppSRandUpHCV ---- */
float pppSRandUpHCV_Draw(u8 range);
s8 pppSRandUpHCV_Scale(s16 a, float s);

/* ---- pppSRandDownHCV ---- */
float pppSRandDownHCV_Draw(u8 range);
s8 pppSRandDownHCV_Scale(s16 a, float s);

/* ---- ppp_mdl_rev_random_flags ---- */
/* DEBT(ORDER): an explicit five-bit shift preserves the table load
 * order in the particle callbacks that use 32-byte resource records. */
#define PARTICLE_RESOURCE(index) \
    ((T6_LtRes *)((u8 *)g_PppCurrentHeapMgr->res + ((u32)(index) << 5)))

/* Model events start with the trigger time and a resource index.
 * The draw options follow the optional draw ID or UV animation data. */
typedef struct ParticleModelOptions {
    u8 flags;
    u8 enable200;
    u8 useMatrix;
    u8 enable100;
    u8 useExtraWork;
} ParticleModelOptions;

typedef struct ParticleModelKey {
    s32 triggerTime;
    u32 resIdx;
    ParticleModelOptions options;
    u8 randomize[3];
} ParticleModelKey;

typedef struct ParticleDrawIdKey {
    s32 triggerTime;
    u32 resIdx;
    u16 drawId;
    ParticleModelOptions options;
} ParticleDrawIdKey;

/* The image and palette share a frame. Initializing frame to count
 * makes the first advance wrap to frame zero. */
typedef struct ParticleTextureCursor {
    u8 elapsed, frame, count;
} ParticleTextureCursor;

#define PARTICLE_ADVANCE_TEXTURE(anim, cursor) { \
    (cursor).frame++; \
    if ((cursor).frame >= (cursor).count) { \
        (cursor).frame = 0; \
    } \
    rcbgTrxPairSetNo_thunk((anim), (cursor).frame); \
}

typedef struct ParticleUvMotion {
    float u, vu, au;
    float v, vv, av;
} ParticleUvMotion;

typedef struct ParticleModelUv {
    s32 triggerTime;
    u32 resIdx;
    ParticleUvMotion delta;
} ParticleModelUv;

typedef struct ParticleUvKey {
    ParticleModelUv motion;
    ParticleModelOptions options;
} ParticleUvKey;

/* CLUT storage swaps the middle two groups of eight colors in
 * each 32-entry block. The step table advances one logical color. */
enum { PARTICLE_CLUT_COUNT = 256, PARTICLE_CLUT_BLOCK = 32 };

typedef union ParticleClutSteps {
    u_long128 quad[2];
    s8 step[PARTICLE_CLUT_BLOCK];
} ParticleClutSteps;

extern ParticleClutSteps g_KeMdlClutSteps;
extern s8 g_KeMdlClutBlockOfs[PARTICLE_CLUT_BLOCK];

typedef struct ParticleClutBuffer {
    u32 colors[PARTICLE_CLUT_COUNT];
    ParticleClutSteps steps;
} ParticleClutBuffer;

typedef struct ParticleFadeWork {
    float value, velocity, acceleration;
} ParticleFadeWork;

typedef struct ParticleFadeUvWork {
    ParticleFadeWork fade;
    u8 pad0C[4];
    ParticleUvMotion uv;
} ParticleFadeUvWork;

/* The queued path reserves 0x107 quadwords, although the gradient
 * generator writes only the first 256 colors after the image command. */
typedef struct ParticleFadePacket {
    OpChain10 chain;
    GsLoadImage image;
    u32 colors[PARTICLE_CLUT_COUNT];
    u8 reserved[0xC00];
} ParticleFadePacket;

/* DEBT(CAST): write the low GIF tag word before reloading the packet cursor. */
#define PARTICLE_SET_FADE_TAG(image) \
    (*(u64 *)((u8 *)(image) + offsetof(GsLoadImage, giftag2)) = (0x08000000ULL << 32) | 0x8100)

enum { PARTICLE_FADE_QWC = sizeof(ParticleFadePacket) / 16 };
void KeMdl_MkTkClut(u32 startColor, u32 endColor, u32 *colors, float value);

/* The direct palette callback consumes only this prefix. */
typedef struct ParticleClutKey {
    s32 triggerTime;
    s32 resIdx;
    ParticleFadeWork delta;
    u32 startColor, endColor;
} ParticleClutKey;

/* Fade keys use one flag byte or five combined bytes according to
 * the callback. UV keys place them after the two motion triples. */
typedef struct PppTexFadeParam {
    ParticleClutKey gradient;
    u8 palette;
    u8 flags[0];
} PppTexFadeParam;

typedef struct PppTexFadeUvParam {
    ParticleClutKey gradient;
    u8 palette;
    u8 pad1D[3];
    ParticleUvMotion delta;
    u8 flags[0];
} PppTexFadeUvParam;

#define PARTICLE_ADD_UV_MOTION(work, delta) { \
    (work)->u += (delta)->u; \
    (work)->vu += (delta)->vu; \
    (work)->au += (delta)->au; \
    (work)->v += (delta)->v; \
    (work)->vv += (delta)->vv; \
    (work)->av += (delta)->av; \
}

#define PARTICLE_RESET_UV(w) \
    ((w)->u = (w)->vu = (w)->au = (w)->v = (w)->vv = (w)->av = 0.0f)

/* Model events add the key after integrating both texture coordinates. */
#define PARTICLE_STEP_MODEL_UV(w, key, base) { \
    (w)->vu += (w)->au; \
    (w)->vv += (w)->av; \
    (w)->u += (w)->vu; \
    (w)->v += (w)->vv; \
    if ((key)->triggerTime == (base)->frameTime) { \
        PARTICLE_ADD_UV_MOTION(w, &(key)->delta); \
    } \
}

typedef struct ParticleShapeKey {
    s32 triggerTime;
    u32 animation;
    u16 frameStep;
    u8 pad0A[2];
    u8 enable800;
    u8 enable400;
    u8 useSlot4;
    u8 randomMask;
} ParticleShapeKey;

/* ---- pppSRandUpCV ---- */
float pppSRandUpCV_Draw(u8 range);
s8 pppSRandUpCV_Scale(s8 a, float s);

void pppPartCall10(T6_ColMgr *grp);
void pppPartCall14(T6_ColMgr *grp);
void pppPartCall18(T6_ColMgr *grp);
extern T6_ColMgr *ppvMng;

#define SCRIPT_CLASS_NONE 0xFFFFFFFFU

/* Check SCRIPT_CLASS_NONE before resolving the reference. */
#define SCRIPT_WORK_CLASS(ref) (&ppvMng->classes[(ref)->classIndex])

/* A spawned child may differ from the first live object of its class. */
#define SCRIPT_WORK_FIELD(object, ref) ((void *)((object)->data + (ref)->offset))

/* Readers use the first live object. */
static inline void *scriptWorkRef(const ScriptWorkRef *ref)
{
    return SCRIPT_WORK_FIELD(SCRIPT_WORK_CLASS(ref)->first, ref);
}

ScriptWork *pppCreatePObject(T6_ColMgr *mgr, T6_PrCls *cls);
void KeVu0CopyVecXYZ(void *dst, void *src);
void KeVu0SubVecXYZ(Vec4 *dst, const Vec4 *lhs, const Vec4 *rhs);
void KeVu0AddVecXYZ(Vec4 *dst, const Vec4 *lhs, const Vec4 *rhs);
void sceVu0ApplyMatrix(void *out, void *m, void *in);
void sceVu0ScaleVector(void *dst, void *v, float s);
/* ---- KeBornPtAtan2 ---- */
double func_002E76D0(double x); /* newlib libm atan (s_atan.c) */

/* ---- pppKeLnsLpDraw ---- */
typedef struct ParticleLensMessage {
    int id;
    float angularDelta;
    float rangeDelta;
    u8 rangeBias;
    u8 directional;
} ParticleLensMessage;

extern u8 g_pppScreenMatrix[];
void pppKeLnsLpDraw(ScriptWork *base, ParticleLensMessage *msg, T6_PrEnt *ctx);

/* ---- KeLnsAttach_Step ---- */
/* Each script slot owns the list node for its deferred draw. */
typedef struct ParticleAttachEmitter {
    AttachWork work;
    float axisScale[4];
    ListNode node;
    float scale;
    ParticleDrawColor color;
} ParticleAttachEmitter;

typedef struct ParticleLineEmitter {
    KeLnsSlot slot;
    KeLnsItem items[4];
    float axisScale[4];
    ListNode node;
    float length;
    float scale;
    ParticleDrawColor color;
} ParticleLineEmitter;

typedef struct ParticleTimedEmitter {
    ParticleAttachEmitter draw;
    float duration;
    float fade;
} ParticleTimedEmitter;

typedef struct ParticleAxisEmitter {
    ParticleAttachEmitter draw;
    float duration;
    u16 mode;
} ParticleAxisEmitter;

/* ---- pppKeLnsLpTDraw ---- */
/* Sampling uses the two tail padding bytes of the base message. */
typedef union ParticleLensSampleMessage {
    ParticleLensMessage lens;
    struct {
        int id;
        float angularDelta;
        float rangeDelta;
        u8 rangeBias;
        u8 directional;
        u8 width;
        u8 height;
        u8 intervalMinusOne;
    } sample;
} ParticleLensSampleMessage;

typedef struct ParticleLensEmitter {
    ParticleLensWork work;
    ListNode node;
    /* Projection stores all four lanes before the frame stamp replaces part of W. */
    union {
        float vector[4];
        struct {
            float xyz[3];
            u16 frame;
            u16 pad;
        } stamped;
    } projected;
    u8 sampleWidth;
    u8 sampleHeight;
} ParticleLensEmitter;

/* ---- KeLnsLens_DeltaStep ---- */
typedef struct ParticleLensDelta {
    float angularDelta;
    float rangeDelta;
} ParticleLensDelta;

/* Shared by the sphere test and the follow-up spawn command. */
typedef struct ParticleHitMessage {
    int frameTime;
    ScriptWorkRef target;
    u8 option;
} ParticleHitMessage;

typedef struct ParticleSphere {
    float radius;
    Vec4 *center;
} ParticleSphere;

typedef struct ParticleHit {
    Vec4 position;
    u8 flags;
    ParticleSphere *sphere;
} ParticleHit;

enum {
    PARTICLE_HIT_FOUND = 1,
    PARTICLE_HIT_STOP = 2,
    PARTICLE_SPAWN_AT_SOURCE = 1,
    PARTICLE_SPAWN_DONE = 2
};

typedef struct ParticlePullField {
    float radius;
    float strength;
    Vec4 *center;
} ParticlePullField;

/* ---- pppKeDMatFrDraw ---- */
/* ---- pppKeDMatPhtFrDraw ---- */
typedef float T6_Row[4]; /* one matrix row / vector */

/* ---- op_et_tex_load_triger ---- */
extern s8 g_OpEtTexLoadTrigger;

/* ---- op_oef2_sep_wave_load ---- */
int op_oef2_sep_is_loaded(Oef2SoundCue *o);

/* ---- op_oef2_sep_wave_load_all ---- */
int op_oef2_sep_wave_load(Oef2SoundCue *o, int flags);

/* ---- op_oef2_sound_cue_multi ---- */
int op_oef2_sound_cue_push(Oef2SoundCue *ent, int arg);

/* ---- op_oef2_sound_cue_check ---- */
/* DEBT(CAST): SndDataSendSync is void but this caller tests the value left in v0 (SqsDataSendingCompleted's result) */
#define T6_D85A8(a) (((int (*)(int))SndDataSendSync)(a))

/* ---- op_oef2_se_3d_on ---- */
int op_3d_vol_pan_get(const float *position, int volumeScale, int *outVolume);
void DebugPrintf(char *fmt, ...); /* DEBT(NAME): debug print */
extern Oef2SoundCue *g_OpOef2StreamCueRefs[2]; /* DEBT(NAME): the two entries currently on the streaming channels */
extern char g_OpStreamFalseFmt[];

/* ---- op_oef2_se_3d_move ---- */
void SndVagStreamPanDirect(int v);

/* ---- opu_end ---- */
int opus_prog_on_id(OpusPool *pool, s16 id, int key);
void opus_prog_off(OpusPool *pool, s16 id);
void func_2069EB8(int id); /* DEBT(NAME): jal target outside the image (address 0x2069EB8) */

/* ---- opu_et_end ---- */
extern char g_OpuEtEndEffectTerminateFmt[];
extern char g_OpuEtEndBindTerminateFmt[];
extern char g_OpuEtEndBind2TerminateFmt[];
extern char g_OpuEtEndWeaponTerminateFmt[];
u16 *opu_end(ScriptThread *th, u16 *pc);
void MsEffectTerminate(int key);

/* ---- opu_wait_cond ---- */
int op_irandom_p(int n);
/* ---- opus_cscale_get ---- */
float MsGetChrHeight(int id); /* same as q4.h */
float MsGetChrWidth(int id);
/* DEBT(CAST): the original called these two without a prototype and converted the int left in v0 */
#define T6_INTCALL(f, a) (((int (*)(Chr *))(f))(a))

/* ---- opu_damage ---- */
extern char g_OpuDamageSetMotionCancelFmt[];
extern char g_OpuDamageSetFmt[];
int MsMergeDamage(int key, int id);

/* ---- opu_damage_motion ---- */
float opus_cscale_get(int id, int live);
void opus_set_chr_pos(int id, float *pos);
void opus_get_bone_vertex(Vec4 *out, Chr *chr, int bone);
float opus_cheight_get(int id, int live);
float opus_ffxdeg_to_normaldeg(float angle);
float opus_normaldeg_to_ffxdeg(float angle);
void opus_get_chr_dirf(int id, float *out);
float op_random_min_ratio(float range, float minimum);
void op_rot_m_y_apply(void *dst, void *src, float angle);
float op_deg_get(float *v, float x0, float z0, float x1, float z1);

/* ---- opu_ground ---- */
float MsGetChrGround(int id);
float op_length_get(float *a, float *b);
int op_deg_in_check(float v, float lo, float hi);

/* ---- opu_s_div ---- */

/* ---- opu_v_rev ---- */
extern s16 g_OpuVRevOffsetTable[]; /* byte offsets of the vectors inside ScriptSub */

/* ---- opus_set_chr_pos ---- */
void Ch_SetPos3(Chr *chr, float x, float y, float z);
int MsSetChrDirF(int id, float v);
int MsSetChrPos(int id, float *pos);

/* ---- opus_osu_set ---- */
int opus_prog_on(OpusPool *pool, int key);
void opus_osu_init(ScriptSub *sub);
void opus_osu_copy(OpusPool *pool, ScriptSub *sub, ScriptSub *parent);
ScriptSub *opus_osu_set(OpusPool *pool, ScriptSub *parent, u16 *pc, int key);

float opus_cwidth_scale_get(int id, int v);

void op_chara_hsv_make(Chr *chr, OpPaletteSnapshot *snapshot);
void op_chara_hsv(Chr *chr, OpPaletteSnapshot *snapshot, int hue, int saturation, int value, int blend);
OpHsv *op_hsv_to_rgba(void *dst, OpHsv *src, long count, int hue, int saturation, int value, int blend);

extern char g_OpMdcMakeCueOverMsg[];
void func_002EA328(int a) __attribute__((noreturn)); /* exit(): never returns */

/* ---- opu_unit_ex ---- */
u16 *opu_unit(ScriptThread *th, u16 *pc);

/* ---- SqsInitWaveInfo ---- */
extern int g_SqsIopWaveInfoBuf;

/* ---- PcReadFunc_set ---- */
#define T6_VT (&D_0078E498)
int CDfileSize_PC();
void sa_HddExFileRead(void);

/* ---- abmap_send_line ---- */
#ifndef GIF_CHCR
#define GIF_CHCR (*(volatile u32 *)0x1000A000) /* volatile: GIF DMA D2_CHCR, bit 8 = STR (HW MMIO) */
#endif

/* ---- abmap_draw_window_bg ---- */
void abmap_draw_gradient_rect(int x0, int y0, int x1, int y1, u64 c0, u64 c1, u64 c2, u64 c3, int z);

/* ---- AbmapItemEffectAtNode ---- */
typedef int (*AbmSphereVisitor)(WorkEnt *entry, AbmSphereRequest *req);
void AbmapForEachNode(AbmSphereVisitor fn, AbmSphereRequest *req);
void AbmapForNodeAndLinked(u16 id, AbmSphereVisitor fn, AbmSphereRequest *req);
int AbmapItemApplyNode(WorkEnt *e, AbmSphereRequest *req);

/* ---- abmap_find_link ---- */
WorkEnt2 *abmap_find_link(u16 id, WorkEnt2 *from, u16 *other, u8 mask, u8 val);

/* ---- AbmapCalcMoveCosts ---- */
void AbmapFlagConnectedLinks(u8 mask);
int AbmapCalcMoveCost(u16 id, u16 dist);

/* ---- AbmapCalcLinkPoints ---- */
AbmGridPoint *AbmapInitPlyTag(int i, int idx, float f, int a2, int a3, int a4);
AbmGridPoint *AbmapPositionPlyTag(int i);
u16 AbmapFindNextConnectingNode(u16 start, u16 cur, WorkEnt2 **out);
AbmLinkSample *abmap_calc_one_link_points(WorkEnt2 *l);

/* ---- eiAbmDrawImmediate ---- */
extern struct Oef2Hdr *g_AbmapOef;
void abmap_send_gs_env(void);
void abmap_send_zbuf_packet(void);
void AbmapProjectGrid(void);
void AbmapDrawGridCells(void);
void AbmapDrawMap(void);
void AbmapDrawNodesEamap(void);
void AbmapDrawBoard(void);
void AbmapDrawLinks(void);
void AbmapDrawGridMarks(void);
void AbmapDrawNodeHalos(void);
void abmap_draw_cursor_ring(void);
void abmap_draw_fade_overlay(void);
void AbmapDrawChrPanel(void);
void abmap_draw_chr_rings_and_labels(void);
void AbmapDrawPanels(void);

/* ---- AbmapPadCommandHandler ---- */
extern int g_AbmapCjkText;
void AbmapInitChoosingMoveTarget(void);
void AbmapEnterItemMenu(void);
void abmap_start_window_tween(int i, int a, int b, int c, int d);

/* ---- AbmapSelectNode ---- */
void AbmapEnterCommandMenu(void);
void AbmapWaitMoveEnterCommandMenu(void);

/* ---- AbmapMarkLockedEntries ---- */
/* ---- eiAbmDraw ---- */
extern int g_OpGs1DBuffIndex;
extern SgDBuff g_OpGs1DBuff;
void op_loop_ffx_before(void);
void op_loop_ffx_after(void);
void op_oef2_tex_clut_cue_loop(void);
void op_oef2_tex_clut_ovl_trans(u32 mask);
void eiAbmDrawImmediate(void);
void op_ot_draw(void);
void op_loop_end_ffx(void);

/* ---- Sqs_CallRpc ---- */
extern SifClientData g_SqsIopRpcClient[2];
extern int *g_SqsRpcRecvBuf;

/* ---- Sqs_CallRpc2 ---- */
extern SifClientData g_SqsIopRpcClient2; /* second client, also addressed directly by the command sender */

/* ---- SqsSifDmaState ---- */
int sceSifDmaStat(int a);

/* ---- SqsReportStandbyStatus ---- */
/* g_SqsStandbyCounts is advanced by the SIF RPC end callback (interrupt context); SqsReportStandbyStatus busy-waits on it and the
   original reloads it every pass, hence the volatile view. */
#define T6_REQ_CNT ((volatile int *)g_SqsStandbyCounts) /* DEBT(CAST): globals.h declares it non-volatile */
extern int *g_SqsCmdPacketBase;
extern int *g_SqsCmdPacketCursor;

extern char g_SqsMusicHeadErrFmt[]; /* "Music Data Head Error !! ( Head = %2.2X %2.2X %2.2X %2.2X )\n" */
extern char g_SqsMusicSizeErrFmt[]; /* "Music Data Size Error !! ( Size = 0x%8.8X )\n" */

/* @@T6_INSERT@@ */

extern DISC_WORD(PppPdt) *g_AbmapPppPartTable;

/* Two-byte language codes embedded in writable host paths. */
enum {
    BATTLE_LANG_OFFSET = sizeof("host:/ffx/proj/battle/") - 1,
    CDIDX_LANG_OFFSET = sizeof("host:/ffx/proj/prog/cdidx/") - 1
};
extern char g_BtlFatIndexFileName[], g_BtlGroupOffsetsFileName[], g_BtlFileNamesFileName[];
extern char g_CdIdxFatFileName[], g_CdIdxGroupOffsetsFileName[], g_CdIdxSizeTblFileName[], g_CdIdxModuleSizeFileName[];
extern s8 D_005661F4;
/* DEBT(TYPE): the helper returns int; its shared declaration is still void. */
#define CALL_MsSetCountryName_INT ((int (*)(void *))MsSetCountryName)

/* DEBT(NAME)/DEBT(TYPE): payload attribute views inferred from KeThAttr_Step. */
typedef struct T6AttributeDelta {
    int id;
    u8 pad4[4];
    u16 channels[16];
    float values[4];
    u8 enabled;
} T6AttributeDelta;
typedef struct T6AttributeValues {
    u16 channels[16];
    float values[4];
} T6AttributeValues;

typedef union T6AttributeWork {
    T6AttributeValues delta;
    struct {
        u64 channelGroups[4];
        u32 valueBits[4];
    } reset;
} T6AttributeWork;
typedef struct T6AttributeVectors {
    u8 pad0[0xC];
    float value0C;
    u8 pad10[0x14];
    float value24;
    u8 pad28[4];
    float value2C;
    u8 pad30[0x10];
} T6AttributeVectors;
typedef struct T6AttributeOutput {
    u8 pad0[0x10];
    T6AttributeVectors vectors;
    u8 enabled;
    u8 pad51[0x1B];
    float value6C;
    u16 channels[16];
} T6AttributeOutput;

/* ---- abmap_alloc_draw_work ---- */
typedef struct AbmStripPoint {
    int x, y, z, w;
} AbmStripPoint;

typedef union AbmScreenPoint {
    AbmStripPoint pos;
    u_long128 q;
} AbmScreenPoint;

typedef union AbmColorQuad {
    int w[4];
    u_long128 q;
} AbmColorQuad;

/* The two strip routines share the same scratch buffer. Unvisited links
 * use five vertices per cross-section, traversed links use all seven. */
typedef struct AbmPlainStrip {
    float input[3][4];
    float projected[3][4];
    AbmStripPoint previous[7];
    AbmStripPoint current[7];
    int colors[8];
    u8 pad160[0x80];
    int abe, z, outerZ;
} AbmPlainStrip;

typedef struct AbmLitStrip {
    float input[3][4];
    float projected[3][4];
    AbmScreenPoint previous[7];
    AbmScreenPoint current[7];
    int colors[8];
    AbmColorQuad unvisited[2];
    AbmColorQuad traversed[2];
    AbmColorQuad pulse;
    u8 pad1B0[0x10];
    AbmColorQuad alternate[2];
    int abe;
    int z;
    int outerZ;
    int w1EC;
} AbmLitStrip;

typedef union T6_AbmDrawWork {
    AbmPlainStrip plain;
    AbmLitStrip lit;
    struct {
        u8 pad[0x140];
        AbmColorQuad colors[2];
    } packed;
} T6_AbmDrawWork;

#endif
