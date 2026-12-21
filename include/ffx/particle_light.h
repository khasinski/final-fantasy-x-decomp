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
extern s32 D_003258C8;
extern s32 D_003258CC;
extern s32 D_003258D0;
extern s32 D_003258D4;
extern u16 D_0069BE6A;
extern u8 D_0069BE6D;
extern s16 D_0069BE78[];
extern s16 D_0069BE88[];
extern s16 D_0069BE98[];
int func_00242818(void);
int func_002429D0(void);
void func_002429F0(void);
void func_00242980(void);
int func_0024CD78(int idx);
int func_0024CD68(void);
void func_0024E378(Task *t);
int func_0024D888();
void TkMenuMainFreeWindowGroup(int a0);
void func_0024E1C0(int a, int b, int c);
u8 TkMenuGetPlayerFromIndex(int i);
u8 func_00242798(int i);
void func_0024D2B0(int a, int idx);
void func_0024E358(void);
void func_0024C8C0(void);

/* ---- func_0025B6E8 (list window draw) ---- */
#ifndef SCE_GS_SET_SCISSOR
#define SCE_GS_SET_SCISSOR(x0, x1, y0, y1) \
    ((u64)(x0) | ((u64)(x1) << 16) | ((u64)(y0) << 32) | ((u64)(y1) << 48))
#endif
#ifndef GS_REG_SCISSOR_1
#define GS_REG_SCISSOR_1 0x40
#endif
void func_00256B78(int x0, int y0, int x1, int y1);
void func_00257048(s64 val, s64 reg);
void func_0025B558(s16 x, s16 y, s16 h, int pos, int count, int view);
void func_0025B4E0(AbmMenuWindow *w, int top, int ofs);

/* ---- NkzSetLuluLimitTbl: per-level growth digit tables ("1122333344444444") ---- */
void TOBtlSetLuluLimitTbl(u8 *s);
extern u8 D_00573B20[];
extern u8 D_00573B38[];
extern u8 D_00573B50[];
extern u8 D_00573B68[];
extern u8 D_00573B80[];
extern u8 D_00573B98[];
extern u8 D_00573BB0[];
extern u8 D_00573BC8[];
extern u8 D_00573BE0[];
extern u8 D_00573BF8[];
extern u8 D_00573C10[];
extern u8 D_00573C28[];
extern u8 D_00573C40[];
extern u8 D_00573C58[];
extern u8 D_00573C70[];
extern u8 D_00573C88[];
extern u8 D_00573CA0[];

/* ---- func_0029CBD0 (script opcode: camera/actor link) ---- */
extern s16 D_00703FFC;
void func_002B5978(float *dst, float *src, float s);
void MsCameraSetRoll(int h, float a);
void MsCameraSetScrDpt(int h, float a);
int MsCameraResetMove(int h, int i);
int MsEffectCameraGet(int a, int b, int c);
void MsEffectCameraEnd(int flag);
void func_001AAC18(float a, float b);
void MsCameraGetPosNow(int i, float *out);
void func_001AA360(float *a, float *b, float x, float y);
void func_001AA3A8(void);
void opus_camera_limit(OpusPool *pool);
int func_001A6828(int h);

/* ---- func_00263DE8 ---- */
typedef int (*EntFilterFn)(WorkEnt *);
void func_002632D8(EntFilterFn cb);
void func_00263580(void);
void func_00263CE8(int id, float f);
void func_00263D68(AbmMenuWindow *chr, AbmMenuEntry *sub, int sel, int ok);

/* ---- opu_et_etc (script opcode: conditional jumps) ---- */
extern u8 D_00703FFE;
extern u16 D_00704010;
void func_002992B8(Chr *key, u16 v);

/* ---- func_0025B050 ---- */
extern char D_005739D0[]; /* "addMenuPrim error!!!  menu->mprimn >= MAXMENUPRIM\n" */

/* ---- func_0026FAF0 ---- */
float func_0026FA98(u8 range);
float func_0026FA88(float a, float b);

/* ---- func_00270E40 ---- */
float func_002B3DB0(float range);
float func_002B3DF8(float range);

/* ---- func_00270FA8 ---- */
extern char D_00574270[]; /* "TBP0:%04xh TBW:%d PSM:%xh TW:%d TH:%d TCC:%d TFX:%d\n" */
extern char D_005742A8[]; /* "CBP:%04xh CPSM:%xh CSM:%d CSA:%d CLD:%d\n" */
int func_002EF240(char *fmt, ...);

/* ---- func_002713C0 ---- */
/* DEBT(NAME): particle emitter views (0x27A078 family) */
typedef struct T6_PLife { u8 pad0[0x10]; int start; int len; int start2; int len2; } T6_PLife;
typedef struct T6_PObj { u8 pad0[8]; T6_PLife **life; int t; } T6_PObj;

/* ---- func_002781D8 ---- */
/* DEBT(NAME): views used by the 0x278000 point-light emitters */
typedef struct T6_LtKey { u8 pad0[4]; float f4; u8 b8; u8 pad9[3]; float size; u32 id; } T6_LtKey;
typedef struct T6_LtRot { s16 x; s16 y; s16 z; u16 s; } T6_LtRot;
typedef struct T6_LtGrp { s16 res; s16 n; u16 *idx; } T6_LtGrp;
typedef struct T6_LtKeyG { u8 pad0[4]; float f4; u8 b8; u8 pad9[3]; float size; s16 grp; } T6_LtKeyG;
void Sg_PLightDefine(int idx, float x, float y, float z, float w, int a, int b, int c, int d);

/* ---- func_00279080 ---- */
void func_00279008(ParticleFloatVectorKey *key, ParticleFloatVectorWork *v);

/* ---- pppFpDispDebug ---- */
extern char D_00574088[];   /* "---- FP Disp Status Start\n\n" */
extern char D_005740A8[];   /* "FP Disp:%s\n\n" */
extern char D_005740B8[];   /* "ON" */
extern char D_005740C0[];   /* "OFF" */
extern char D_005740C8[];   /* table header */
extern char D_005740F8[];   /* table rule */
extern char D_00574168[];   /* "%02d %02d %d %s %s  %s %08x %04x %04x\n" */
extern char D_00574190[];   /* "ON " */
extern char D_00574198[];   /* "\n---- FP Disp Status End\n" */
extern char *D_003708F0[];  /* "END ", "RUN ", "STOP" */
extern char *D_00370900[];  /* "-----", "MAP-D", ... */

/* ---- func_002791A0 ---- */
void func_00279128(ParticleIntVectorKey *key, ParticleIntVectorWork *w);

/* ---- func_002792C0 ---- */
void func_00279248(ParticleFloatVectorKey *key, ParticleFloatVectorWork *v);

/* ---- func_0026FC68 ---- */
float func_0026FC00(u8 range);
float func_0026FBF8(float a, float b);

/* ---- func_0026FDE0 ---- */
float func_0026FD78(u8 range);
float func_0026FD70(float a, float b);

/* ---- func_0026FF70 ---- */
float func_0026FF18(u8 range);
s8 func_0026FEE8(s8 a, float s);

/* ---- func_002702B0 ---- */
float func_00270248(u8 range);
s8 func_00270220(s8 a, float s);

/* ---- func_00270448 ---- */
float func_002703F0(u8 range);
s8 func_002703C0(s16 a, float s);

/* ---- func_002705E8 ---- */
float func_00270580(u8 range);
s8 func_00270558(s16 a, float s);

/* ---- func_00270788 ---- */
float func_00270720(u8 range);
s8 func_002706F8(s16 a, float s);

/* ---- func_0027A078 ---- */
/* DEBT(ORDER): an explicit five-bit shift preserves the table load
 * order in the particle callbacks that use 32-byte resource records. */
#define PARTICLE_RESOURCE(index) \
    ((T6_LtRes *)((u8 *)D_006A3924->res + ((u32)(index) << 5)))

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
    func_0019D008((anim), (cursor).frame); \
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

extern ParticleClutSteps D_00373060;
extern s8 D_00373080[PARTICLE_CLUT_BLOCK];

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
void func_00282B88(u32 startColor, u32 endColor, u32 *colors, float value);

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

/* ---- func_00270110 ---- */
float func_002700A8(u8 range);
s8 func_00270080(s8 a, float s);

void func_00267070(T6_ColMgr *grp);
void func_002670E0(T6_ColMgr *grp);
void func_00267150(T6_ColMgr *grp);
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

ScriptWork *func_00267320(T6_ColMgr *mgr, T6_PrCls *cls);
void func_00282798(void *dst, void *src);
void func_00282810(Vec4 *dst, const Vec4 *lhs, const Vec4 *rhs);
void func_00282830(Vec4 *dst, const Vec4 *lhs, const Vec4 *rhs);
void func_002DCE08(void *out, void *m, void *in);
void func_002DD068(void *dst, void *v, float s);
/* ---- func_002853C0 ---- */
double func_002E76D0(double x); /* newlib libm atan (s_atan.c) */

/* ---- pppKeLnsLpDraw ---- */
typedef struct ParticleLensMessage {
    int id;
    float angularDelta;
    float rangeDelta;
    u8 rangeBias;
    u8 directional;
} ParticleLensMessage;

extern u8 D_006A3A70[];
void pppKeLnsLpDraw(ScriptWork *base, ParticleLensMessage *msg, T6_PrEnt *ctx);

/* ---- func_0028B658 ---- */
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

/* ---- func_0028C940 ---- */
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

/* ---- func_0028D7D0 ---- */
/* ---- func_0028DA50 ---- */
typedef float T6_Row[4]; /* one matrix row / vector */

/* ---- op_et_tex_load_triger ---- */
extern s8 D_00703FF3;

/* ---- func_00294188 ---- */
int func_00294130(Oef2SoundCue *o);

/* ---- op_oef2_sep_wave_load_all ---- */
int func_00294188(Oef2SoundCue *o, int flags);

/* ---- op_oef2_sound_cue_multi ---- */
int func_00294408(Oef2SoundCue *ent, int arg);

/* ---- op_oef2_sound_cue_check ---- */
/* DEBT(CAST): SndDataSendSync is void but this caller tests the value left in v0 (SqsDataSendingCompleted's result) */
#define T6_D85A8(a) (((int (*)(int))SndDataSendSync)(a))

/* ---- op_oef2_se_3d_on ---- */
int op_3d_vol_pan_get(const float *position, int volumeScale, int *outVolume);
void func_00120108(char *fmt, ...); /* DEBT(NAME): debug print */
extern Oef2SoundCue *D_006EA8A0[2]; /* DEBT(NAME): the two entries currently on the streaming channels */
extern char D_005745F0[];

/* ---- op_oef2_se_3d_move ---- */
void func_002D8508(int v);

/* ---- opu_end ---- */
int func_00295E28(OpusPool *pool, s16 id, int key);
void func_00295EB8(OpusPool *pool, s16 id);
void func_2069EB8(int id); /* DEBT(NAME): jal target outside the image (address 0x2069EB8) */

/* ---- opu_et_end ---- */
extern char D_00574610[];
extern char D_00574638[];
extern char D_00574660[];
extern char D_00574688[];
u16 *opu_end(ScriptThread *th, u16 *pc);
void MsEffectTerminate(int key);

/* ---- func_00295418 ---- */
int func_002B3D68(int n);
/* ---- opus_cscale_get ---- */
float MsGetChrHeight(int id); /* same as q4.h */
float MsGetChrWidth(int id);
/* DEBT(CAST): the original called these two without a prototype and converted the int left in v0 */
#define T6_INTCALL(f, a) (((int (*)(Chr *))(f))(a))

/* ---- opu_damage ---- */
extern char D_005754D8[];
extern char D_00575510[];
int MsMergeDamage(int key, int id);

/* ---- opu_damage_motion ---- */
float opus_cscale_get(int id, int live);
void opus_set_chr_pos(int id, float *pos);
void opus_get_bone_vertex(Vec4 *out, Chr *chr, int bone);
float func_002965F8(int id, int live);
float func_002A0618(float angle);
float func_002A0660(float angle);
void func_002A06D0(int id, float *out);
float func_002B3E38(float range, float minimum);
void func_002B6440(void *dst, void *src, float angle);
float op_deg_get(float *v, float x0, float z0, float x1, float z1);

/* ---- func_0029FD20 ---- */
float MsGetChrGround(int id);
float op_length_get(float *a, float *b);
int op_deg_in_check(float v, float lo, float hi);

/* ---- opu_s_div ---- */

/* ---- func_0029FF10 ---- */
extern s16 D_003735B0[]; /* byte offsets of the vectors inside ScriptSub */

/* ---- opus_set_chr_pos ---- */
void Ch_SetPos3(Chr *chr, float x, float y, float z);
int MsSetChrDirF(int id, float v);
int MsSetChrPos(int id, float *pos);

/* ---- func_002A0820 ---- */
int func_00295D58(OpusPool *pool, int key);
void func_00295C50(ScriptSub *sub);
void func_00295CA0(OpusPool *pool, ScriptSub *sub, ScriptSub *parent);
ScriptSub *func_002A0820(OpusPool *pool, ScriptSub *parent, u16 *pc, int key);

float opus_cwidth_scale_get(int id, int v);

void func_002A3BD8(Chr *chr, OpPaletteSnapshot *snapshot);
void op_chara_hsv(Chr *chr, OpPaletteSnapshot *snapshot, int hue, int saturation, int value, int blend);
OpHsv *op_hsv_to_rgba(void *dst, OpHsv *src, long count, int hue, int saturation, int value, int blend);

extern char D_005756A0[];
void func_002EA328(int a) __attribute__((noreturn)); /* exit(): never returns */

/* ---- opu_unit_ex ---- */
u16 *opu_unit(ScriptThread *th, u16 *pc);

/* ---- func_00251EE8 ---- */
extern int D_0069CD40;

/* ---- PcReadFunc_set ---- */
#define T6_VT (&D_0078E498)
int CDfileSize_PC();
void func_00255238(void);

/* ---- func_00256708 ---- */
#ifndef GIF_CHCR
#define GIF_CHCR (*(volatile u32 *)0x1000A000) /* volatile: GIF DMA D2_CHCR, bit 8 = STR (HW MMIO) */
#endif

/* ---- func_00257090 ---- */
void func_00256970(int x0, int y0, int x1, int y1, u64 c0, u64 c1, u64 c2, u64 c3, int z);

/* ---- func_00257F20 ---- */
typedef int (*AbmSphereVisitor)(WorkEnt *entry, AbmSphereRequest *req);
void func_00257C68(AbmSphereVisitor fn, AbmSphereRequest *req);
void func_00257D00(u16 id, AbmSphereVisitor fn, AbmSphereRequest *req);
int func_00258060(WorkEnt *e, AbmSphereRequest *req);

/* ---- func_00258140 ---- */
WorkEnt2 *func_00258140(u16 id, WorkEnt2 *from, u16 *other, u8 mask, u8 val);

/* ---- func_00258618 ---- */
void func_00258278(u8 mask);
int func_002584C0(u16 id, u16 dist);

/* ---- func_002595E8 ---- */
AbmGridPoint *func_00259708(int i, int idx, float f, int a2, int a3, int a4);
AbmGridPoint *func_002599C0(int i);
u16 func_00258698(u16 start, u16 cur, WorkEnt2 **out);
AbmLinkSample *func_00259510(WorkEnt2 *l);

/* ---- func_00260980 ---- */
extern int D_006A38F8;
void func_00260600(void);
void func_00260670(void);
void func_0025EDA0(void);
void func_0025EFC0(void);
void func_0025C350(void);
void func_0025CD18(void);
void func_0025F770(void);
void func_0025E950(void);
void func_0025F2A0(void);
void func_0025D050(void);
void func_0025CB68(void);
void func_00260930(void);
void func_00260370(void);
void func_0025F898(void);
void func_0025BE90(void);

/* ---- func_00262ED8 ---- */
extern int D_006A3600;
void func_00262A40(void);
void func_00264248(void);
void func_00262C40(int i, int a, int b, int c, int d);

/* ---- func_00263CE8 ---- */
void func_00264210(void);
void func_00263C98(void);

/* ---- func_002644C0 ---- */
/* ---- func_002659F8 ---- */
extern int D_006A36BC;
extern SgDBuff D_006A36C0;
void func_00293570(void);
void op_loop_ffx_after(void);
void func_002D0408(void);
void func_002D0698(u32 mask);
void func_00260980(void);
void func_002B2810(void);
void func_00293740(void);

/* ---- func_00251178 ---- */
extern SifClientData D_0069BF20[2];
extern int *D_00327020;

/* ---- func_00251260 ---- */
extern SifClientData D_0069BF48; /* second client, also addressed directly by the command sender */

/* ---- func_002517A8 ---- */
int func_002F8780(int a);

/* ---- func_002518C8 ---- */
/* D_00327010 is advanced by the SIF RPC end callback (interrupt context); func_002518C8 busy-waits on it and the
   original reloads it every pass, hence the volatile view. */
#define T6_REQ_CNT ((volatile int *)D_00327010) /* DEBT(CAST): globals.h declares it non-volatile */
extern int *D_00327028;
extern int *D_0032702C;

extern char D_00573700[]; /* "Music Data Head Error !! ( Head = %2.2X %2.2X %2.2X %2.2X )\n" */
extern char D_00573740[]; /* "Music Data Size Error !! ( Size = 0x%8.8X )\n" */

/* @@T6_INSERT@@ */

extern PppPdt **D_00327980;

/* Two-byte language codes embedded in writable host paths. */
enum {
    BATTLE_LANG_OFFSET = sizeof("host:/ffx/proj/battle/") - 1,
    CDIDX_LANG_OFFSET = sizeof("host:/ffx/proj/prog/cdidx/") - 1
};
extern char D_00327080[], D_003270B0[], D_003270E0[];
extern char D_00327110[], D_00327138[], D_00327160[], D_00327190[];
extern s8 D_005661F4;
/* DEBT(TYPE): the helper returns int; its shared declaration is still void. */
#define CALL_MsSetCountryName_INT ((int (*)(void *))MsSetCountryName)

/* DEBT(NAME)/DEBT(TYPE): payload attribute views inferred from func_00284328. */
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

/* ---- func_0025D750 ---- */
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
