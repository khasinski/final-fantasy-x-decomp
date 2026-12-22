/* Formation, staged effects and actor motion shared by overlays 09559, 09655, 09711 and 09712.
 * Build with -Btools/cc/ee-as-delay-r5900/: the stock assembler pads backward branches with nops. */
#include "common.h"
#include "ffx/op_timed.h"
#include "vu0.h"
#define SCENE_RESOURCE_READY D_01B00A1C
#define SCENE_READY_SENT D_01B00A20
#define SCENE_MOTION_READY D_01B00A24
#define SCENE_PARTICLE_FILE D_01B00128
#define SCENE_SPRITE_COLOR D_01B00A10
#define SCENE_SPRITE_STYLE D_01B00A00
#define SCENE_BLACK D_01B009F0
#define SCENE_OPENING_SCRIPT D_01B00B08
typedef struct {
    int actorId;
    int model;
    int motion, endFrame;
    u32 frame;
    s16 originalYaw;
    s16 yaw;
    u16 phase, age;
    float width, height;
    float radius, scaledRadius;
    u8 pad2c[4];
    union {
        u_long128 position;
        float coordinates[4];
    } original;
    union {
        u_long128 position;
        float coordinates[4];
    } transform;
    u8 pad50[0x80];
} Actor;
extern u32 SCENE_RESOURCE_READY, SCENE_READY_SENT, SCENE_MOTION_READY, SCENE_PARTICLES_READY, SCENE_STATE,
    g_pppUpdatePaused, SCENE_SECONDARY_ENABLED;
extern s32 SCENE_CHARACTER, SCENE_ACTOR_COUNT, SCENE_SOUND_HANDLE;
typedef union {
    s32 clock[3];
    u8 particle[0x80];
} OpeningParticle;
extern OpeningParticle SCENE_TIME_LINE;
extern s16 SCENE_STATE_FRAME, SCENE_FORMATION_FRAME;
extern s16 SCENE_FORMATION_STARTED;
extern u8 SCENE_PARTICLE_DATA[], SCENE_PARTICLE_FILE[], SCENE_PARTICLE_ENV[], SCENE_PARTICLE_WORKSPACE[],
    SCENE_BACK_COLOR[];
extern Actor SCENE_PARTY[3], SCENE_TARGETS[];
extern int op_et_cue_busy_check(int), MsEffectMotionLevel(int), Sg_GetCurExecFrames(void), op_oef2_tex_clut_cue_check(int);
extern void MsEffectReady(int, int), _pppInitData(void *, void *), pppInitEnv(void *, void *, void *, int);
extern void yiRenderEnable(int), yiSetBackColor(void *), SCENE_APPLY_ACTORS(Actor *, int),
    SCENE_RESET_ACTOR(Actor *, int), SCENE_RESET_VIEW(int), MsEffectTerminate(int);
extern void SCENE_UPDATE_SCENE(void), SCENE_UPDATE_PARTICLES(void), SCENE_DRAW_ACTORS(Actor *, int),
    SCENE_DRAW_SECONDARY(void);
typedef struct {
    u_long128 position;
    u8 pad10[0x70];
} Trail;
typedef struct {
    u8 pad00[0x30];
    u_long128 position;
    u8 pad40[0x10];
} Marker;
typedef struct {
    u8 data[0xb0];
} Sprite;
typedef union {
    float coordinates[4];
    u_long128 position;
} SceneVector;
extern SceneVector SCENE_FORMATION_ORIGIN;
#define formationCenter SCENE_FORMATION_ORIGIN.coordinates
extern int SCENE_FORMATION_SOUND, SCENE_SPRITE_STYLE[3], SCENE_SPRITE_COLOR[3];
extern void *g_PppCurrentHeapMgr;
extern u8 SCENE_FORMATION_PARTICLES[], SCENE_FORMATION_SCRIPT[], SCENE_FORMATION_TEXTURE[],
    SCENE_FORMATION_EFFECT[];
extern Sprite SCENE_SPRITES[];
extern Trail SCENE_TRAILS[];
extern Marker SCENE_MARKERS[];
extern void SCENE_SET_CENTER(float *, int);
extern int op_oef2_tex_clut_cue_multi(int, int, int, int);
extern int SCENE_SET_MOTION(Actor *, int);
extern void SCENE_RESET_SPRITES(void), SCENE_CIRCLE_PARTY(Actor *, int, float *, u16, u16, float);
extern void _pppAllFreePObject(void *), SCENE_START_SCRIPT(void *);
/* The size, speed and acceleration come before the colour words: with the EABI's separate float and integer
 * argument registers this is register-for-register the same call, and it evaluates the floats first. */
extern void SCENE_START_SPRITE(Sprite *sprite, void *path, int points, int life, int a, int b, void *texture,
                               float size, float speed, float accel, int color, int flags, int count);
extern void SCENE_START_EFFECT(void *, int, float, float, float, float, float, float, float, float, float);

extern s16 SCENE_DESCENT_STARTED;
extern s16 SCENE_DESCENT_FRAME;
extern u8 SCENE_DESCENT_SCRIPT[], SCENE_DESCENT_PATH0[], SCENE_DESCENT_PATH1[], SCENE_DESCENT_PATH2[];
extern int SCENE_DESCENT_SOUND;
extern void SCENE_RESET_PATH(void), SCENE_SELECT_VIEW(int), SCENE_PLACE_ACTOR(Actor *, float, float, float);
extern void SCENE_MOVE_ALONG_PATH(Actor *, void *, int, float);
extern int op_oef2_se_on(int, int, int);

extern s16 SCENE_OPENING_FRAME;
extern s16 SCENE_OPENING_STARTED;
extern int SCENE_AUX_COUNT;
#ifdef SCENE_MODEL_PARTS
extern int SCENE_ENABLE_PART_A, SCENE_ENABLE_PART_B;
#endif
extern Actor SCENE_EXTRA_ACTOR, SCENE_AUX_ACTORS[];
extern u8 SCENE_BLACK[];
extern void SCENE_RESET_SCRIPT(void), Ch_ModelSetHide(int, int, int),
    yiRenderDisable(int), yiGetBackColor(void *);
extern void SCENE_HIDE_TARGETS(Actor *, int), SCENE_SHOW_ACTOR(Actor *, int),
    SCENE_SHOW_ACTORS(Actor *, int, int);

extern int SCENE_MOTION_RESOURCE, SCENE_OPENING_SOUND, SCENE_OPENING_MODE, SCENE_OPENING_BUSY;
extern s16 SCENE_OPENING_REMAINING;
extern u8 SCENE_OPENING_SCRIPT[], SCENE_OPENING_PARTICLE[];
extern void TkSetVibrateStream(int, int, int), SCENE_PREPARE_ACTORS(Actor *, int), SCENE_UPDATE_OPENING(void);
extern void Ch_ElemGetPos(int, int, int, float *);
extern float MsGetChrGround(int);
extern float *SCENE_GET_LAYER(int);
extern void SCENE_SET_LAYER_SCALE(float *, int, int, float, float), SCENE_CLEAR_LAYER(float *);

extern void TkSetVibrateStream(int, int, int), Ch_ElemGetPos(int, int, int, float *);
extern void SCENE_SET_LAYER_SCALE(float *, int, int, float, float), SCENE_CLEAR_LAYER(float *);
extern float *SCENE_GET_LAYER(int);
extern int SCENE_MOTION_RESOURCE;
extern s16 SCENE_FINALE_STARTED;
extern s16 SCENE_FINALE_FRAME, SCENE_FADE_FRAME;
extern u8 SCENE_FINALE_SCRIPT[], SCENE_FINALE_EFFECT_A[], SCENE_FINALE_EFFECT_B[];
extern int SCENE_FINALE_SOUND;
extern float SCENE_ORIGINAL_CENTER[4];
extern void sceVu0CopyVector(float *, float *), pppGetRotMatrixY(float (*)[4], int),
    sceVu0ApplyMatrix(float *, float (*)[4], float *);

extern s16 SCENE_BURST_FRAME, SCENE_BURST_SHOTS, SCENE_BURST_DELAY;
extern s16 SCENE_BURST_STARTED;
extern int SCENE_BURST_SOUND;
extern u8 SCENE_BURST_SCRIPT[], SCENE_BURST_A[], SCENE_BURST_B[], SCENE_BURST_C[], SCENE_BURST_BASE[],
    SCENE_BURST_TEXTURE[];
extern float SCENE_BURST_POSITIONS[2][4];
extern void SCENE_TARGET_CIRCLE(Actor *, int, float *, u16, u16, float), SCENE_PREPARE_ACTORS(Actor *, int);
extern int FFXGetLang(void), MsSetDamage(int, int, int);
extern float frnd(void);
#define SET_MODEL_PARTS(on) \
    Ch_ModelSetHide(SCENE_TARGETS[0].model, 4, on); \
    Ch_ModelSetHide(SCENE_TARGETS[0].model, 5, on); \
    Ch_ModelSetHide(SCENE_TARGETS[0].model, 6, on); \
    Ch_ModelSetHide(SCENE_TARGETS[0].model, 7, on)
/* Frees one of the storm's flight or ascent objects: the object address is taken after the environment store. */
#define freeParticle(object) \
    { \
        u8 *obj; \
        g_PppCurrentHeapMgr = SCENE_PARTICLE_ENV; \
        obj = (object); \
        _pppAllFreePObject(obj); \
        *(u16 *)(obj + 0x1e) = 0; \
    }
#define resetParticle(obj) \
    { \
        g_PppCurrentHeapMgr = SCENE_PARTICLE_ENV; \
        _pppAllFreePObject(obj); \
        ((u16 *)(obj))[15] = 0; \
    }
#define centerEffect(obj, effect, scale) \
    SCENE_START_EFFECT(obj, effect, 0, formationCenter[0], 0, 0, 0, 0, scale, scale, scale)

extern s16 SCENE_ASCENT_FRAME;
extern s16 SCENE_ASCENT_STARTED;
extern int SCENE_ASCENT_SOUND;
extern u8 SCENE_ASCENT_SCRIPT[], SCENE_ASCENT_FLASH[], SCENE_ASCENT_OBJECTS[][0x80];
extern float eff_sin_t[4096];
static inline float sampleAngle(u32 angle) { return eff_sin_t[(angle >> 4) & 4095]; }
extern u8 SCENE_DESCENT_PATH0[], SCENE_DESCENT_PATH1[], SCENE_DESCENT_PATH2[];
extern void SCENE_MOVE_ALONG_PATH(Actor *, void *, int, float);
static inline void descendActor(Actor *a, void *path, float drop)
{
    SCENE_MOVE_ALONG_PATH(a, path, 4, 0.06f);
    a->transform.coordinates[1] -= drop;
}
#define scaleAngle(value, range, total) ((value) * (range) / (total))
/* Rise along a descent path; the height combines the overall ascent with a bob of the given phase. */
#define ASCEND_ALONG(a, path, TOTAL) \
    SCENE_MOVE_ALONG_PATH(a, path, 4, 0.06f); \
    (a)->transform.coordinates[1] = -550.0f - (1.0f - sampleAngle(scaleAngle((a)->age, 0x4000, TOTAL))) * -275.0f - \
                                    (sampleAngle(phase + 0x4000) + 1.0f) * 20.0f
/* One actor of the ascent; expands inside a switch case, so break leaves the case. The rising motion jumps back
 * into the shared path step (RISE labels it). */
#define ASCEND_ACTOR(a, MOTION, DELAY, PERIOD, path, RISE, EXTRA) \
    { \
        int phase; \
        if ((a)->motion == MOTION) { \
            if ((a)->age == DELAY) \
                SCENE_SET_MOTION(a, MOTION + 1); \
            phase = 0; \
        RISE: \
            ASCEND_ALONG(a, path, DELAY + PERIOD); \
        } else if ((a)->motion == MOTION + 1) { \
            if ((s32)(a)->frame >= (a)->endFrame) \
                SCENE_SET_MOTION(a, MOTION + 2); \
            else { \
                phase = ((a)->age - DELAY) * 0x8000 / (PERIOD); \
                goto RISE; /* goto: shared ASCEND_ALONG tail with previous motion branch */ \
            } \
        } else { \
            EXTRA \
        } \
    }

extern s16 SCENE_FLIGHT_STARTED;
extern s16 SCENE_FLIGHT_FRAME;
extern u8 SCENE_FLIGHT_SCRIPT[], SCENE_FLIGHT_OBJECTS[][0x80], SCENE_FLIGHT_SPLINE[];
extern float SCENE_FLIGHT_PATHS[][3][4];
extern float SCENE_FLIGHT_POINTS[3][4];
extern int SCENE_FLIGHT_ARMED, SCENE_FLIGHT_STEP, SCENE_FLIGHT_ELAPSED, SCENE_FLIGHT_SOUND,
    SCENE_IMPACT_SOUND;
extern void op_spline_xyz_table(void *, void *, int), op_spline_xyz(void *, float, void *, void *, int);

extern s16 SCENE_GATHER_FRAME;
/* VU0 square root of a float, as in VU0_ABM_SQRT; the float goes through a GPR in both directions.
 * DEBT(ORDER): memory clobber so memory reads keep the retail order around the block. */
#define SQRT_FLOAT(r, x) \
    __asm__ volatile("qmtc2.ni %1, $vf2\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tvaddq.x $vf2, $vf0, Q\n\tqmfc2.ni %0, $vf2" \
                     : "=r"(r) \
                     : "r"(x) \
                     : "memory")
extern s16 SCENE_GATHER_STARTED;
extern int SCENE_GATHER_SOUND, SCENE_GATHER_EFFECTS[3];
extern u8 SCENE_GATHER_SCRIPT[], SCENE_GATHER_SCALE_EFFECT[];
extern float SCENE_FRAME_RATIO(int, int);
extern void SCENE_EFFECT_OFFSET(float *, s16, float), SCENE_UPDATE_OPENING(void);

typedef struct {
    float position[4], velocity[3], spin[3];
    void *texture;
    int type;
    void (*update)(void *);
    float size, growth, acceleration;
    int pad40, color;
    u16 age, flags;
} Spark;
extern s16 SCENE_SPARKS_FRAME;
extern s16 SCENE_SPARKS_STARTED;
#ifdef SCENE_MODEL_PARTS
extern int SCENE_ENABLE_AUX_A, SCENE_ENABLE_AUX_B, SCENE_ALTERNATE_SCRIPT;
#endif
extern u8 SCENE_ENDING_SCRIPTS[][0x48], SCENE_SPARK_TEXTURE[];
extern void SCENE_RESET_SPARKS(void), SCENE_REFRESH_ACTORS(Actor *, int), MsGetChrScale(int, float *),
    Ch_SetOrgMatrix(int, int), SCENE_TICK_SPARK(void *);
extern float Ch_GetDataScale(int), MsGetChrGround(int);
extern Spark *SCENE_ALLOCATE_SPARK(void);
#define variedSpark(center, range) (((frnd() - 1.0f) - (center)) * (range))
typedef float Position[4];
typedef struct {
    u_long128 from, to;
    int active, subdivisions, age, lifetime;
    u32 color;
    float width;
    u8 pad38[8];
} Beam;
extern s16 SCENE_STORM_STARTED;
extern s16 SCENE_STORM_FRAME;
extern u8 SCENE_STORM_SCRIPT[];
extern int SCENE_STORM_SOUND, SCENE_BEAM_COUNT;
extern Position SCENE_STORM_DIRS[3], SCENE_STORM_PATHS[3][3], SCENE_FINISH_PATH[2];
extern float SCENE_STORM_MATRICES[3][4][4], SCENE_CAMERA_KEYS[6], SCENE_CAMERA_TARGET[6];
extern Beam SCENE_BEAMS[512];
extern void sceVu0Normalize(Position, Position), sceVu0ScaleVector(Position, Position, float),
    sceVu0AddVector(Position, Position, Position), sceVu0SubVector(Position, Position, Position);
extern int SCENE_DIRECTION_ANGLE(float, float);
extern void SCENE_DIRECTION_MATRIX(float (*)[4], Position), SCENE_CLEAR_BEAMS(void);
extern int SCENE_BEAM(Position, Position, int, void *, int, int, float);
extern Sprite *SCENE_ALLOCATE_SPRITE(void);

#define GRAY(c) ((c) | (c) << 8 | (c) << 16 | (c) << 24)
/* Each batch connects all three actor pairs in both directions. Selected emissions use a three-point sprite
 * path. */


int UPDATE_FORMATION_SCENE(void)
{
    int i;
    int t;
    if (!SCENE_RESOURCE_READY) {
        if (op_et_cue_busy_check(SCENE_CHARACTER))
            return 0;
        SCENE_RESOURCE_READY++;
    }
    if (!SCENE_READY_SENT) {
        SCENE_READY_SENT = 1;
        MsEffectReady(SCENE_CHARACTER, 0);
    }
    if (!SCENE_MOTION_READY) {
        if (MsEffectMotionLevel(SCENE_CHARACTER) <= 0)
            return 0;
        SCENE_MOTION_READY++;
    }
    if (Sg_GetCurExecFrames() == 0)
        g_pppUpdatePaused = 1;
    else
        g_pppUpdatePaused = 0;
    if (!SCENE_PARTICLES_READY) {
        if (op_oef2_tex_clut_cue_check(256))
            return 0;
        SCENE_PARTICLES_READY = 1;
        _pppInitData(SCENE_PARTICLE_DATA, SCENE_PARTICLE_FILE);
        pppInitEnv(SCENE_PARTICLE_ENV, SCENE_PARTICLE_DATA, SCENE_PARTICLE_WORKSPACE, 0x80000);
    }
    switch (SCENE_STATE) {
    /* Start the full or abbreviated opening. */
    case 0:
#ifdef SCENE_SHORT_OPENING
    /* DEBT(FAKE): the abbreviated builds still compile the full opening behind a constant-false test. It
     * emits nothing, but its pseudos shift the numbering of the later PRE registers so the burst sprite
     * loop's spill slots come out in retail's order. */
    if (0)
#endif
    {
        float scale;
        int i;
        float *layer;
        if (!SCENE_OPENING_STARTED) {
            SCENE_OPENING_STARTED = 1;
#ifdef SCENE_MODEL_PARTS
            if (SCENE_ENABLE_PART_A) {
                SET_MODEL_PARTS(1);
            } else if (SCENE_ENABLE_PART_B) {
                SET_MODEL_PARTS(1);
            }
#endif
            TkSetVibrateStream(7, 0, SCENE_MOTION_RESOURCE);
            SCENE_SELECT_VIEW(0);
            SCENE_HIDE_TARGETS(SCENE_TARGETS, SCENE_ACTOR_COUNT);
            SCENE_SHOW_ACTOR(&SCENE_PARTY[1], 0);
            SCENE_SHOW_ACTOR(&SCENE_PARTY[2], 0);
            SCENE_SHOW_ACTOR(&SCENE_EXTRA_ACTOR, 0);
            SCENE_SHOW_ACTORS(SCENE_AUX_ACTORS, SCENE_AUX_COUNT, 0);
            SCENE_PREPARE_ACTORS(SCENE_PARTY, 3);
            SCENE_PREPARE_ACTORS(SCENE_TARGETS, SCENE_ACTOR_COUNT);
            SCENE_OPENING_REMAINING = SCENE_SET_MOTION(SCENE_PARTY, 192);
            {
                u_long128 *p = &SCENE_PARTY[0].transform.position;
                *p = SCENE_FORMATION_ORIGIN.position;
            }
            SCENE_SET_CENTER(formationCenter, SCENE_PARTY[0].yaw);
            SCENE_START_SCRIPT(SCENE_OPENING_SCRIPT);
        }
        if (!g_pppUpdatePaused) {
            if (SCENE_OPENING_MODE == 2 && !SCENE_OPENING_BUSY)
                SCENE_UPDATE_OPENING();
            if (SCENE_OPENING_REMAINING == 62) {
                op_oef2_se_on(SCENE_OPENING_SOUND, 64, 256);
                SCENE_START_EFFECT(SCENE_OPENING_PARTICLE, 10, formationCenter[0], formationCenter[1],
                                   formationCenter[2], 0, SCENE_PARTY[0].yaw, 0, 0.2f, 0.2f, 0.2f);
            } else if (SCENE_OPENING_REMAINING == 25) {
                Ch_ElemGetPos(SCENE_PARTY[0].model, 5, 0, formationCenter);
                formationCenter[1] = MsGetChrGround(SCENE_PARTY[0].actorId) - 0.1f;
                SCENE_START_EFFECT(SCENE_TIME_LINE.particle, 12, formationCenter[0], formationCenter[1],
                                   formationCenter[2], 0, SCENE_PARTY[0].yaw, 0, 0.09f, 0.09f, 0.09f);
                SCENE_RESET_ACTOR(SCENE_PARTY, 1);
            }
            if (SCENE_OPENING_REMAINING >= 6 && SCENE_OPENING_REMAINING <= 21) {
                scale = (SCENE_OPENING_REMAINING - 6) / 15.0f;
                layer = SCENE_GET_LAYER(0);
                SCENE_SET_LAYER_SCALE(layer, 1, 1, scale, scale);
            } else
                SCENE_CLEAR_LAYER(SCENE_GET_LAYER(0));
            SCENE_OPENING_FRAME++;
            if (!--SCENE_OPENING_REMAINING) {
                SCENE_OPENING_REMAINING = SCENE_SET_MOTION(SCENE_PARTY, 193);
                SCENE_STATE = 1;
            }
        }
        break;
    }
#ifdef SCENE_SHORT_OPENING
    else
    {
        int i;
        if (!SCENE_OPENING_STARTED) {
            SCENE_OPENING_STARTED = 1;
            SCENE_RESET_SCRIPT();
            SCENE_SELECT_VIEW(0);
            op_oef2_tex_clut_cue_multi(SCENE_FORMATION_SOUND, 0, 29, 256);
#ifdef SCENE_MODEL_PARTS
            if (SCENE_ENABLE_PART_A) {
                SET_MODEL_PARTS(1);
            } else if (SCENE_ENABLE_PART_B) {
                SET_MODEL_PARTS(1);
            }
#endif
        }
        if (!g_pppUpdatePaused && (s16)++SCENE_OPENING_FRAME >= 20) {
            yiRenderDisable(1);
            yiRenderDisable(4);
            yiRenderDisable(16);
            yiGetBackColor(SCENE_BACK_COLOR);
            yiSetBackColor(SCENE_BLACK);
            SCENE_HIDE_TARGETS(SCENE_TARGETS, SCENE_ACTOR_COUNT);
            SCENE_SHOW_ACTOR(&SCENE_EXTRA_ACTOR, 0);
            SCENE_SHOW_ACTORS(SCENE_AUX_ACTORS, SCENE_AUX_COUNT, 0);
            SCENE_SHOW_ACTOR(&SCENE_PARTY[0], 0);
            SCENE_SHOW_ACTOR(&SCENE_PARTY[1], 0);
            SCENE_SHOW_ACTOR(&SCENE_PARTY[2], 0);
            SCENE_STATE = 21;
        }
        break;
    }
#endif
    case 1:
        if (!g_pppUpdatePaused)
            SCENE_STATE_FRAME++;
        if (SCENE_TIME_LINE.clock[2] >= (s32)((u32)SCENE_TIME_LINE.clock[1] - 0x2d000))
            SCENE_STATE = 3;
        break;
    /* Gather the party and scale the target formation. */
    case 3: {
        int i, frame;
        float root, ratio;
        Actor *a;
        if (!SCENE_GATHER_STARTED) {
            SCENE_GATHER_STARTED = 1;
            resetParticle(SCENE_TIME_LINE.particle);
            op_oef2_tex_clut_cue_multi(SCENE_FORMATION_SOUND, 0, 3, 256);
            formationCenter[0] = formationCenter[1] = formationCenter[2] = 0;
            SCENE_SET_CENTER(formationCenter, 0);
            SCENE_START_SCRIPT(SCENE_GATHER_SCRIPT);
            SCENE_RESET_ACTOR(SCENE_PARTY, 0);
            yiRenderDisable(1);
            yiRenderDisable(4);
            yiRenderDisable(16);
            yiGetBackColor(SCENE_BACK_COLOR);
            yiSetBackColor(SCENE_BLACK);
            SCENE_UPDATE_OPENING();
            SCENE_SHOW_ACTOR(&SCENE_PARTY[0], 1);
            SCENE_SHOW_ACTOR(&SCENE_PARTY[1], 1);
            SCENE_SHOW_ACTOR(&SCENE_PARTY[2], 1);
            SCENE_SELECT_VIEW(1);
            SCENE_SET_MOTION(&SCENE_PARTY[0], 194);
            SCENE_SET_MOTION(&SCENE_PARTY[1], 192);
            SCENE_SET_MOTION(&SCENE_PARTY[2], 192);
            SCENE_CIRCLE_PARTY(SCENE_PARTY, 3, formationCenter, 0, 0x8000, 100);
            SCENE_TARGET_CIRCLE(SCENE_TARGETS, SCENE_ACTOR_COUNT, formationCenter, 0, 0, 25);
            SCENE_START_EFFECT(SCENE_BURST_BASE, 0, formationCenter[0], -410, formationCenter[2], 0, 5461, 0,
                               0.051f, 0.051f, 0.051f);
        }
        if (!g_pppUpdatePaused) {
            ratio = SCENE_FRAME_RATIO((s16)SCENE_GATHER_FRAME - 205, 60);
            if (!(s16)SCENE_GATHER_FRAME)
                op_oef2_se_on(SCENE_GATHER_SOUND, 64, 256);
            SQRT_FLOAT(root, ratio);
#ifndef SCENE_MODEL_PARTS
            ratio = root;
#endif
            frame = (s16)++SCENE_GATHER_FRAME;
            if (frame == 90) {
                Actor *a = SCENE_PARTY;
                for (i = 0; i < 3; i++, a++) {
                    float pos[4];
                    SCENE_EFFECT_OFFSET(pos, a->yaw, 2 * a->width);
                    pos[0] += a->transform.coordinates[0];
                    pos[1] = a->transform.coordinates[1] - a->height * 0.25f;
                    pos[2] += a->transform.coordinates[2];
                    SCENE_START_EFFECT(SCENE_ASCENT_OBJECTS[i], SCENE_GATHER_EFFECTS[i], pos[0], pos[1], pos[2],
                                       0, -a->yaw - 0x4000, 0, 0.5f, 0.5f, 0.5f);
                }
            } else if (frame == 110) {
                SCENE_START_EFFECT(SCENE_GATHER_SCALE_EFFECT, 16, 0, 0, 0, 0, 0, 0, 0.5f, 0.5f, 0.5f);
            } else if (frame == 215) {
                SCENE_START_EFFECT(SCENE_FORMATION_EFFECT, 2, 0, 0, 0, 0, -5461, 0, 0.5f, 0.5f, 0.5f);
            } else if (frame == 278) {
                resetParticle(SCENE_GATHER_SCALE_EFFECT);
            }
            if ((s16)SCENE_GATHER_FRAME >= 260) {
                if ((s16)SCENE_GATHER_FRAME == 260) {
                    SCENE_SET_MOTION(&SCENE_PARTY[0], 195);
                    SCENE_SET_MOTION(&SCENE_PARTY[1], 193);
                    SCENE_SET_MOTION(&SCENE_PARTY[2], 193);
                }
                a = SCENE_PARTY;
                for (i = 0; i < 3; i++, a++) {
                    switch (i) {
                    case 0:
                        if (a->motion == 195) {
                            if ((s32)a->frame < 23)
                                break;
                            if (a->frame == a->endFrame)
                                SCENE_SET_MOTION(a, 196);
                        } else if (a->motion != 196)
                            break;
                        SCENE_MOVE_ALONG_PATH(a, SCENE_DESCENT_PATH0, 4, 0.06f);
                        a->transform.coordinates[1] -= 1.5f;
                        break;
                    case 1:
                        if (a->motion == 193) {
                            if ((s32)a->frame < 20)
                                break;
                            if (a->frame == a->endFrame)
                                SCENE_SET_MOTION(a, 194);
                        } else if (a->motion != 194)
                            break;
                        SCENE_MOVE_ALONG_PATH(a, SCENE_DESCENT_PATH1, 4, 0.06f);
                        a->transform.coordinates[1] -= 5.0f;
                        break;
                    case 2:
                        if (a->motion == 193) {
                            if ((s32)a->frame < 28)
                                break;
                            if (a->frame == a->endFrame)
                                SCENE_SET_MOTION(a, 194);
                        } else if (a->motion != 194)
                            break;
                        SCENE_MOVE_ALONG_PATH(a, SCENE_DESCENT_PATH2, 4, 0.06f);
                        a->transform.coordinates[1] -= 5.0f;
                        break;
                    }
                }
            }
            if ((s16)SCENE_GATHER_FRAME >= 205) {
                float half = root * 0.5f;
                float *scale = (float *)SCENE_GATHER_SCALE_EFFECT;
                scale[26] = half;
                scale[25] = half;
                scale[24] = half;
            }
            a = SCENE_TARGETS;
    #ifdef SCENE_MODEL_PARTS
            root = root * 0.5f + 0.5f;
            SCENE_TARGET_CIRCLE(a, SCENE_ACTOR_COUNT, formationCenter, (u16)(SCENE_GATHER_FRAME << 8), 0,
                                root * 25);
    #else
            root = root * 0.5f + 0.5f;
            SCENE_TARGET_CIRCLE(a, SCENE_ACTOR_COUNT, formationCenter, (u16)(SCENE_GATHER_FRAME << 8), 0,
                                root * 25);
            root = ratio / 3.0f + 1.0f / 3.0f;
    #endif
            {
                int n;
                for (n = 0; n < SCENE_ACTOR_COUNT; n++, a++)
                    a->scaledRadius = a->radius * root;
            }
            if ((s16)SCENE_GATHER_FRAME >= 320)
                SCENE_STATE = 6;
        }
        break;
    }
    /* Move the three actors down their individual paths. */
    case 6: {
        int i;
        Actor *a;
        if (!SCENE_DESCENT_STARTED) {
            op_oef2_tex_clut_cue_multi(SCENE_FORMATION_SOUND, 5, 9, 256);
            SCENE_DESCENT_STARTED = 1;
            {
                float *center = formationCenter;
                center[1] = -400.0f;
                SCENE_SET_CENTER(center, 0);
            }
            SCENE_START_SCRIPT(SCENE_DESCENT_SCRIPT);
            SCENE_RESET_PATH();
            SCENE_SELECT_VIEW(0);
            SCENE_PLACE_ACTOR(&SCENE_PARTY[0], 0, -390, 0);
            SCENE_PARTY[0].yaw = 0x5400;
            SCENE_PLACE_ACTOR(&SCENE_PARTY[1], 15, -405, 0);
            SCENE_PARTY[1].yaw = 0x6800;
            SCENE_PLACE_ACTOR(&SCENE_PARTY[2], -15, -400, 0);
            SCENE_PARTY[2].yaw = -0x400;
        }
        if (!g_pppUpdatePaused) {
            if (SCENE_DESCENT_FRAME == 0)
                op_oef2_se_on(SCENE_DESCENT_SOUND, 64, 256);
            if (SCENE_DESCENT_FRAME == 45) {
                SCENE_RESET_PATH();
                SCENE_PLACE_ACTOR(&SCENE_PARTY[0], 0, -390, 0);
                SCENE_PARTY[0].yaw = 0x4000;
                SCENE_PLACE_ACTOR(&SCENE_PARTY[1], 15, -405, 0);
                SCENE_PLACE_ACTOR(&SCENE_PARTY[2], -15, -400, 0);
            }
            a = SCENE_PARTY;
            for (i = 0; i < 3; i++, a++) {
                switch (i) {
                case 0:
                    descendActor(a, SCENE_DESCENT_PATH0, 1.5f);
                    break;
                case 1:
                    descendActor(a, SCENE_DESCENT_PATH1, 5.0f);
                    break;
                case 2:
                    descendActor(a, SCENE_DESCENT_PATH2, 5.0f);
                    break;
                }
            }
            if (++SCENE_DESCENT_FRAME >= 105)
                SCENE_STATE = 8;
        }
        break;
    }
    /* Advance the ascent animations and trigger their effects. */
    case 8: {
        int i, frame;
        Actor *a;
        if (!SCENE_ASCENT_STARTED) {
            SCENE_ASCENT_STARTED = 1;
            SCENE_START_SCRIPT(SCENE_ASCENT_SCRIPT);
            SCENE_RESET_PATH();
            {
                int n;
                Actor *p;
                for (n = 0, p = SCENE_PARTY; n < 3; n++, p++)
                    p->phase = p->age = 0;
            }
            SCENE_CIRCLE_PARTY(SCENE_PARTY, 3, formationCenter, 0, 0x8000, 72);
            SCENE_PARTY[0].transform.coordinates[1] = -275;
        }
        if (!g_pppUpdatePaused) {
            if (SCENE_ASCENT_FRAME == 85)
                op_oef2_se_on(SCENE_ASCENT_SOUND, 64, 256);
            a = SCENE_PARTY;
            for (i = 0; i < 3; i++, a++) {
                switch (i) {
                case 0:
                    ASCEND_ACTOR(a, 196, 50, 44, SCENE_DESCENT_PATH0, rise0, ;);
                    break;
                case 1:
                    ASCEND_ACTOR(a, 194, 20, 30, SCENE_DESCENT_PATH1, rise1, ;);
                    break;
                case 2:
                    ASCEND_ACTOR(a, 194, 20, 30, SCENE_DESCENT_PATH2, rise2,
                                 if (a->motion == 197 && (s32)a->frame >= a->endFrame) SCENE_SET_MOTION(a, 198););
                    break;
                }
                a->age++;
            }
            frame = SCENE_ASCENT_FRAME;
            if (frame == 105) {
                TkSetVibrateStream(7, 1, SCENE_MOTION_RESOURCE);
                SCENE_SET_MOTION(&SCENE_PARTY[2], 197);
            } else if (frame == 125) {
                SCENE_START_EFFECT(SCENE_ASCENT_FLASH, 13, SCENE_PARTY[2].transform.coordinates[0],
                                   SCENE_PARTY[2].transform.coordinates[1] + 8,
                                   SCENE_PARTY[2].transform.coordinates[2], 0, 0, 0, 0.05f, 0.05f, 0.05f);
            } else if (frame == 165) {
                int i;
                Actor *p = SCENE_PARTY;
                for (i = 0; i < 3; i++, p++)
                    SCENE_START_EFFECT(SCENE_ASCENT_OBJECTS[i], 18, p->transform.coordinates[0],
                                       p->transform.coordinates[1], p->transform.coordinates[2], 0, 0, 0, 0.084f,
                                       0.084f, 0.084f);
            } else if (frame == 225) {
                op_oef2_tex_clut_cue_multi(SCENE_FORMATION_SOUND, 10, 14, 256);
            }
            if (++SCENE_ASCENT_FRAME >= 265)
                SCENE_STATE = 9;
        }
        break;
    }
    /* Follow the second actor's joint, then sample the effect spline. */
    case 9: {
        Actor *a;
        u8 *flash;
        const float ground = -2954.7095f;
        int i;
        if (!SCENE_FLIGHT_STARTED) {
            SCENE_FLIGHT_STARTED = 1;
            resetParticle(SCENE_FORMATION_EFFECT);
            SCENE_START_SCRIPT(SCENE_FLIGHT_SCRIPT);
            SCENE_START_EFFECT(SCENE_FORMATION_PARTICLES, 5, 0, ground, 0, 0, 0, 0, 0.195998f, 0.195998f,
                               0.195998f);
            SCENE_SET_MOTION(&SCENE_PARTY[1], 197);
            SCENE_FLIGHT_ARMED = SCENE_FLIGHT_STEP = 0;
            SCENE_FLIGHT_ELAPSED = -1;
        }
        if (!g_pppUpdatePaused) {
            a = &SCENE_PARTY[1];
            if (!SCENE_FLIGHT_FRAME)
                op_oef2_se_on(SCENE_FLIGHT_SOUND, 64, 256);
            if (a->motion == 197) {
                if (a->frame == (u32)a->endFrame - 10) {
                    SCENE_START_EFFECT(SCENE_ASCENT_FLASH, 7, 0, 0, 0, 0, 0, 0, 0.05f, 0.05f, 0.05f);
                } else if ((s32)a->frame >= a->endFrame)
                    SCENE_SET_MOTION(a, 198);
            } else if (a->motion == 198) {
                if ((s32)a->frame >= 28)
                    SCENE_SET_MOTION(a, 199);
            } else if (a->motion == 199) {
                if ((s32)a->frame >= 23 && !SCENE_FLIGHT_ARMED) {
                    Ch_ElemGetPos(a->model, 123, 0, SCENE_FLIGHT_POINTS[0]);
                    SCENE_FLIGHT_POINTS[0][3] = SCENE_FLIGHT_POINTS[1][3] = SCENE_FLIGHT_POINTS[2][3] = 1;
                    SCENE_FLIGHT_POINTS[2][0] = SCENE_FLIGHT_POINTS[2][2] = 0;
                    SCENE_FLIGHT_POINTS[2][1] = ground;
                    SCENE_FLIGHT_POINTS[1][0] = SCENE_FLIGHT_POINTS[0][0] * 0.7 + SCENE_FLIGHT_POINTS[2][0] * 0.3;
                    SCENE_FLIGHT_POINTS[1][1] = SCENE_FLIGHT_POINTS[0][1] * 0.5 + SCENE_FLIGHT_POINTS[2][1] * 0.5;
                    SCENE_FLIGHT_POINTS[1][2] = SCENE_FLIGHT_POINTS[0][2] * 0.7 + SCENE_FLIGHT_POINTS[2][2] * 0.3;
                    op_spline_xyz_table(SCENE_FLIGHT_SPLINE, SCENE_FLIGHT_POINTS, 3);
                    SCENE_FLIGHT_ELAPSED = 0;
                    SCENE_FLIGHT_ARMED = 1;
                }
            }
            flash = SCENE_ASCENT_FLASH;
            if (*(u16 *)(flash + 0x1e)) {
                if (!SCENE_FLIGHT_ARMED)
                    Ch_ElemGetPos(SCENE_PARTY[1].model, 123, 0, (float *)(flash + 0x40));
                else if (SCENE_FLIGHT_STEP >= 51) {
                    resetParticle(flash);
                } else
                    op_spline_xyz(flash + 0x40, SCENE_FLIGHT_STEP++ / 50.0f,
                                  SCENE_FLIGHT_POINTS, SCENE_FLIGHT_SPLINE, 3);
                {
                    u8 *g = SCENE_ASCENT_FLASH;
                    *(float *)(g + 0x4c) = 1;
                }
            }
            if (SCENE_FLIGHT_FRAME == 131) {
                op_oef2_se_on(SCENE_IMPACT_SOUND, 64, 256);
                SCENE_START_EFFECT(SCENE_BURST_A, 4, 0, ground, 0, 0, 0, 0, 1.1f, 1.1f, 1.1f);
            } else if (SCENE_FLIGHT_FRAME == 151) {
                /* DEBT(REG): Reserve a1 while the flight object and style bases are formed. */
                register int guard __asm__("$5");
                int unused;
                /* DEBT(FAKE): This dead reference makes GCC consider sprites before colors
                 * for common address calculations across the flight and storm cases. */
                __asm__("" : "=r"(unused) : "m"(*(u32 *)SCENE_SPRITES));
                /* DEBT(FAKE): The dummy output keeps v0 free for the path address. */
                __asm__("" : "=r"(guard) : : "$2");
                /* DEBT(ORDER): Consume the dummy guard to form the color and object bases before the style table. */
                __asm__("" : "+m"(SCENE_FLIGHT_OBJECTS[0][0]) : "m"(SCENE_SPRITE_COLOR[0]), "r"(guard) : "$3");
                /* DEBT(FAKE): The style output only constrains address allocation to t3.
                 * The empty block emits no store and the table retains its contents. */
                __asm__("" : "+m"(*(u32 *)SCENE_SPRITES), "=m"(SCENE_SPRITE_STYLE[0])
                        : : "$3", "$5", "$6", "$7", "$8", "$9", "$10");
                for (i = 0; i < 3; i++) {
                    float zero = 0;
                    u8 *obj = SCENE_FLIGHT_OBJECTS[i];
                    float *p = SCENE_FLIGHT_PATHS[i][0];
                    SCENE_START_EFFECT(obj, 3, p[0], p[1], p[2], zero, zero, zero, 1.2f, 1.2f, 1.2f);
                    SCENE_START_SPRITE(&SCENE_SPRITES[i], p, 3, 76, 0, 0, SCENE_FORMATION_TEXTURE, 2, -0.2f, 0.04f,
                                SCENE_SPRITE_STYLE[i], SCENE_SPRITE_COLOR[i], 4);
                }
            }
            if (SCENE_FLIGHT_ELAPSED >= 0)
                SCENE_FLIGHT_ELAPSED++;
            if ((s16)++SCENE_FLIGHT_FRAME >= 190)
                SCENE_STATE = 13;
        }
        break;
    }
    /* Place the three actors and start their marker sprites. */
    case 13:
        if (!SCENE_FORMATION_STARTED) {
            int i;
            formationCenter[1] = -2400.0f;
            SCENE_SET_CENTER(formationCenter, 0);
            op_oef2_tex_clut_cue_multi(SCENE_FORMATION_SOUND, 15, 15, 256);
            SCENE_SET_MOTION(&SCENE_PARTY[0], 198);
            SCENE_SET_MOTION(&SCENE_PARTY[1], 196);
            SCENE_SET_MOTION(&SCENE_PARTY[2], 196);
            SCENE_FORMATION_STARTED = 1;
            SCENE_RESET_SPRITES();
            SCENE_CIRCLE_PARTY(SCENE_PARTY, 3, formationCenter, 0, 0x8000, 72.0f);
            g_PppCurrentHeapMgr = SCENE_PARTICLE_ENV;
            _pppAllFreePObject(SCENE_FORMATION_PARTICLES);
            *(u16 *)(SCENE_FORMATION_PARTICLES + 0x1e) = 0;
            SCENE_START_SCRIPT(SCENE_FORMATION_SCRIPT);
            /* DEBT(FAKE): Model a style-table write to reuse t3 for its high half.
             * No store is emitted here or in the corresponding storm setup. */
            __asm__("" : "=m"(SCENE_SPRITE_STYLE[0]) : : "$4", "$5", "$6", "$7", "$8", "$9", "$10");
            {
                Actor *party = SCENE_PARTY;
                for (i = 0; i < 3; i++) {
                    u_long128 p = party[i].transform.position;
                    u_long128 *mp = &SCENE_MARKERS[i].position;
                    SCENE_TRAILS[i].position = *mp = p;
                    SCENE_START_SPRITE(&SCENE_SPRITES[i], &SCENE_MARKERS[i], 4, 64, 0, 0, SCENE_FORMATION_TEXTURE, 2.0f,
                                -0.2f, 0.04f, SCENE_SPRITE_STYLE[i], SCENE_SPRITE_COLOR[i], 2);
                }
            }
            SCENE_START_EFFECT(SCENE_FORMATION_EFFECT, 21, 0, 0, 0, 0, 0, 0, 0.5f, 0.5f, 0.5f);
        }
        if (!g_pppUpdatePaused && (s16)++SCENE_FORMATION_FRAME >= 60)
            SCENE_STATE = 16;
        break;
    /* Charge the party with beams and sprites. */
    case 16: {
        int k, life, color;
        Beam *beam;
        if (!SCENE_STORM_STARTED) {
            int i;
            float *n;
            Position (*paths)[3];
            Trail *trail;
            SCENE_STORM_STARTED = 1;
            SCENE_RESET_SPRITES();
            formationCenter[1] = -1000;
            SCENE_SET_CENTER(formationCenter, 0);
            SCENE_CIRCLE_PARTY(SCENE_PARTY, 3, formationCenter, 0, 0x8000, 112.32f);
            resetParticle(SCENE_FORMATION_EFFECT);
            resetParticle(SCENE_FORMATION_PARTICLES);
            SCENE_START_SCRIPT(SCENE_STORM_SCRIPT);
            /* DEBT(FAKE): Keep the style and direction addresses in t3 and a0.
             * Only the subsequent loop actually writes the directions. */
            __asm__("" : "=m"(SCENE_SPRITE_STYLE[0]), "+m"(SCENE_STORM_DIRS[0][0])
                    : : "$5", "$6", "$7", "$8", "$9", "$10");
            for (i = 0, paths = SCENE_STORM_PATHS, trail = SCENE_TRAILS, n = SCENE_STORM_DIRS[0]; i < 3;
                 trail++, n += 4, i++) {
                Position *path;
                Actor *a = &SCENE_PARTY[i];
                float x, y, z;
                n[1] = n[3] = 0;
                n[0] = a->transform.coordinates[0];
                n[2] = a->transform.coordinates[2];
                sceVu0Normalize(n, n);
                path = paths[i];
                x = a->transform.coordinates[0];
                y = a->transform.coordinates[1];
                z = a->transform.coordinates[2];
                {
                    u_long128 *src = &a->transform.position;
                    trail->position = *src;
                }
                path[0][0] = x * 8;
                path[0][2] = z * 8;
                path[1][0] = x * 4;
                path[1][2] = z * 4;
                path[2][0] = x + n[0] * 10;
                path[2][1] = path[1][1] = path[0][1] = y;
                path[2][2] = z + n[2] * 10;
                SCENE_START_SPRITE(&SCENE_SPRITES[i], path, 3, 20, 0, 0, SCENE_FORMATION_TEXTURE, 2, -0.2f, 0.04f,
                            SCENE_SPRITE_STYLE[i], SCENE_SPRITE_COLOR[i], 8);
            }
            for (i = 0; i < 3; i++)
                freeParticle(SCENE_FLIGHT_OBJECTS[i]);
        }
        if (!g_pppUpdatePaused) {
            if (!SCENE_STORM_FRAME)
                op_oef2_se_on(SCENE_STORM_SOUND, 64, 256);
            if (SCENE_STORM_FRAME == 20) {
                /* DEBT(FAKE): The fictitious output schedules the object base before
                 * the direction base. The effect call initializes the object. */
                __asm__("" : "=m"(SCENE_FLIGHT_OBJECTS[0][0]) : : "$3");
                {
                    Actor *a = SCENE_PARTY;
                    float *n = SCENE_STORM_DIRS[0];
                    int i;
                    for (i = 0; i < 3; n += 4, i++, a++) {
                        Position pos, delta;
                        int angle;
                        pos[0] = a->transform.coordinates[0] + n[0] * 10;
                        pos[1] = a->transform.coordinates[1];
                        pos[2] = a->transform.coordinates[2] + n[2] * 10;
                        angle = SCENE_DIRECTION_ANGLE(n[0], n[2]);
                        SCENE_START_EFFECT(SCENE_FLIGHT_OBJECTS[i], 20, pos[0], pos[1], pos[2], 0, angle, 0, 0.5f, 0.5f,
                                           0.5f);
                        {
                            Actor *b;
                            if (i >= 2)
                                b = SCENE_PARTY;
                            else
                                b = &SCENE_PARTY[i + 1];
                            sceVu0SubVector(delta, b->transform.coordinates, a->transform.coordinates);
                            SCENE_DIRECTION_MATRIX(SCENE_STORM_MATRICES[i], delta);
                            SCENE_BEAM(a->transform.coordinates, b->transform.coordinates, 10, SCENE_BURST_TEXTURE, 0, 1, 5);
                        }
                    }
                    SCENE_BEAM_COUNT = 3;
                }
            }
            t = SCENE_STORM_FRAME - 20;
            if (t >= 0) {
                if (t < 100) {
                int age = t;
                float fraction = age / 100.f;
                int count = (age >> 3) + 2;
                float width = (fraction + 3.0f) * 0.025;
                float life = (60.0f - fraction * 24.0f) * 0.25f;
                int sequence = SCENE_STORM_FRAME;
                int i, j;
                if (age == 0)
                    count = 32;
                do {
                    Actor *actor = SCENE_PARTY;
                    for (i = 0; i < 3; i++, actor++) {
                        for (j = 0; j < 2; j++, sequence++) {
                            Position v, extra, mirror, pad[2], path[3];
                            float w, *to;
                            int steps;
                            int fork;
                            v[0] = variedSpark(0.5, 2);
                            v[1] = variedSpark(0.5, 2);
                            v[2] = (frnd() - 1.0f) + 0.2;
                            if (age > 0 && age < 70 && (sequence & 31) == 0) {
                                fork = 1;
                                if (v[0] > 0)
                                    v[0] += 1;
                                else
                                    v[0] -= 1;
                                if (v[1] > 0)
                                    v[1] += 1;
                                else
                                    v[1] -= 1;
                            } else
                                fork = 0;
                            v[3] = 0;
                            sceVu0Normalize(v, v);
                            sceVu0ScaleVector(v, v, 20);
                            v[3] = 1;
                            mirror[0] = v[0];
                            mirror[1] = v[1];
                            mirror[2] = -v[2];
                            mirror[3] = 1;
                            if (fork) {
                                extra[0] = 2 * v[0];
                                extra[1] = 2 * v[1];
                                extra[2] = 0;
                                extra[3] = 1;
                            }
                            sceVu0ApplyMatrix(v, SCENE_STORM_MATRICES[i], v);
                            sceVu0ApplyMatrix(mirror, SCENE_STORM_MATRICES[i], mirror);
                            if (fork)
                                sceVu0ApplyMatrix(extra, SCENE_STORM_MATRICES[i], extra);
                            {
                                Actor *b = i < 2 ? &SCENE_PARTY[i + 1] : SCENE_PARTY;
                                to = b->transform.coordinates;
                            }
                            sceVu0AddVector(path[0], actor->transform.coordinates, v);
                            path[0][3] = 1;
                            sceVu0AddVector(path[2], to, mirror);
                            path[2][3] = 1;
                            w = (frnd() - 1.0f) * 3.0 * width;
                            steps = (int)((frnd() - 1.0f) * 3.0 * life);
                            if (fork) {
                                Sprite *sprite;
                                sceVu0AddVector(path[1], actor->transform.coordinates, to);
                                sceVu0ScaleVector(path[1], path[1], 0.5);
                                sceVu0AddVector(path[1], path[1], extra);
                                path[1][3] = 1;
                                sprite = SCENE_ALLOCATE_SPRITE();
                                if (sprite)
                                    SCENE_START_SPRITE(sprite, path, 3, (steps >> 2) + 5, 1, j & 1, SCENE_SPARK_TEXTURE, 0.05f,
                                                0.0015625f, 0, 0x80808ca0, 0x04040404, 1);
                            } else if (j == 0)
                                SCENE_BEAM(path[0], path[2], steps, SCENE_SPARK_TEXTURE, 0x40808080, 1, w);
                            else
                                SCENE_BEAM(path[2], path[0], steps, SCENE_SPARK_TEXTURE, 0x40808080, 1, w);
                        }
                    }
                } while (--count);
                }
                if (SCENE_STORM_FRAME < 184) {
                    int i;
                    {
                        int n = 512 - 3;
                        Beam *b = &SCENE_BEAMS[3];
                        do {
                            if (b->active && ++b->age >= b->lifetime)
                                b->active = 0;
                            b++;
                        } while (--n);
                    }
                    if (t >= 15) {
                        int fade = t - 15;
                        int n = 3;
                        Beam *b = SCENE_BEAMS;
                        color = fade * 96 / 85;
                        life = 30 - fade * 30 / 85;
                        k = fade >> 2;
                        if (k > 20)
                            k = 20;
                        if (color > 96)
                            color = 96;
                        if (life < 4)
                            life = 4;
                        color = GRAY(color);
                        do {
                            if (b->active) {
                                b->subdivisions = k;
                                b->lifetime = life;
                                b->color = color;
                                if (++b->age >= life)
                                    b->age = 0;
                            }
                            b++;
                        } while (--n);
                    }
                }
                if (SCENE_STORM_FRAME == 150) {
                    Actor *a = SCENE_PARTY;
                    float *layer = SCENE_GET_LAYER(0);
                    int i;
                    SCENE_CAMERA_KEYS[0] = layer[36];
                    SCENE_CAMERA_KEYS[1] = layer[37];
                    SCENE_CAMERA_KEYS[2] = layer[38];
                    SCENE_CAMERA_TARGET[0] = layer[40];
                    SCENE_CAMERA_TARGET[1] = layer[41];
                    SCENE_CAMERA_TARGET[2] = layer[42];
                    op_oef2_tex_clut_cue_multi(SCENE_FORMATION_SOUND, 20, 24, 256);
                    for (i = 0; i < 3; i++, a++)
                        SCENE_SHOW_ACTOR(a, 0);
                }
                t = SCENE_STORM_FRAME - 150;
                if (t >= 0 && t <= 70) {
                    int yaw = (int)((t / 70.0f) * 16384) + 0x4000;
                    int i;
                    Actor *a = SCENE_PARTY;
                    Trail *trail;
                    SCENE_CIRCLE_PARTY(a, 3, formationCenter, 0, 0x8000, sampleAngle(yaw) * 112.32000000000001);
                    trail = SCENE_TRAILS;
                    beam = SCENE_BEAMS;
                    /* DEBT(ORDER): Keep the beam address high part ahead of the trail's. The first
                     * assignment below overwrites this whole field before it can be read. */
                    __asm__("" : "=m"(*(u32 *)&SCENE_BEAMS[0].from));
                    for (i = 0; i < 3; i++, a++, beam++, trail++) {
                        beam->from = a->transform.position;
                        {
                            Actor *b;
                            if (i >= 2)
                                b = SCENE_PARTY;
                            else
                                b = &SCENE_PARTY[i + 1];
                            beam->to = b->transform.position;
                        }
                        trail->position = a->transform.position;
                    }
                    if (t < 30) {
                        s16 fade = (int)(4096.0f - (t << 12) / 30.0f);
                        u8 *o = SCENE_ASCENT_OBJECTS[0];
                        int n;
                        for (n = 0; n < 3; n++, o += 0x80) {
                            *(s16 *)(o + 0x76) = fade;
                            *(s16 *)(o + 0x74) = fade;
                            *(s16 *)(o + 0x72) = fade;
                            *(s16 *)(o + 0x70) = fade;
                        }
                    }
                }
                t = SCENE_STORM_FRAME - 190;
                if (t >= 0 && t < 60) {
                    int rest = 60 - t;
                    float width = rest / 12.0f;
                    int n = 3;
                    Beam *b;
                    int gray;
                    b = SCENE_BEAMS;
                    gray = rest * 96 / 60;
                    k = rest / 3;
                    gray = GRAY(gray);
                    do {
                        if (b->active) {
                            b->color = gray;
                            b->subdivisions = k;
                            b->width = width;
                        }
                        b++;
                    } while (--n);
                } else if (t == 60)
                    SCENE_CLEAR_BEAMS();
                if (SCENE_STORM_FRAME == 184) {
                    SCENE_START_EFFECT(SCENE_BURST_B, 15, 0, formationCenter[1], 0, 0, 0, 0, 0.4f, 0.4f, 0.4f);
                } else if (SCENE_STORM_FRAME == 194) {
                    int i;
                    for (i = 0; i < 3; i++)
                        freeParticle(SCENE_ASCENT_OBJECTS[i]);
                    SCENE_RESET_SPRITES();
                } else if (SCENE_STORM_FRAME == 274) {
                    sceVu0CopyVector(SCENE_FINISH_PATH[0], formationCenter);
                    sceVu0CopyVector(SCENE_FINISH_PATH[1], formationCenter);
                    SCENE_FINISH_PATH[1][1] += 2000;
                    SCENE_START_SPRITE(SCENE_SPRITES, SCENE_FINISH_PATH, 2, 60, 0, 0, SCENE_BURST_TEXTURE, 4, -0.4f, 0.08f,
                                0x10808ca0, 0, 8);
                    SCENE_START_EFFECT(SCENE_BURST_A, 14, 0, formationCenter[1] + 100, 0, 0, 0, 0, 1, 1, 1);
                }
            }
            if (++SCENE_STORM_FRAME >= 304)
                SCENE_STATE = 21;
        }
        break;
    }
    /* Time the burst effects and target cues. */
    case 21: {
        int i, frame;
        float scale;
#ifdef SCENE_SHORT_OPENING
        const int delay = 30;
#else
        const int delay = 0;
#endif
        if (!SCENE_BURST_STARTED) {
            SCENE_BURST_STARTED = 1;
            op_oef2_tex_clut_cue_multi(SCENE_FORMATION_SOUND, 30, 32, 256);
            SCENE_RESET_SPRITES();
            formationCenter[1] = formationCenter[0] = formationCenter[2] = 0;
            formationCenter[3] = 1;
            SCENE_SET_CENTER(formationCenter, 0);
#ifdef SCENE_SHORT_OPENING
            {
                Actor *a = SCENE_TARGETS;
#ifdef SCENE_MODEL_PARTS
                float k = 0.5f;
#else
                float k = 1.0f / 3.0f;
#endif
                for (i = 0; i < SCENE_ACTOR_COUNT; i++, a++)
                    a->scaledRadius = a->radius * k;
            }
            SCENE_PREPARE_ACTORS(SCENE_PARTY, 3);
            SCENE_PREPARE_ACTORS(SCENE_TARGETS, SCENE_ACTOR_COUNT);
            SCENE_START_EFFECT(SCENE_BURST_BASE, 0, formationCenter[0], -410, formationCenter[2], 0, 5461, 0,
                               0.051f, 0.051f, 0.051f);
#else
            do {} while (0); /* DEBT(FAKE): another empty debug-macro loop; keeps the particle-env high part after the centre call */
            resetParticle(SCENE_BURST_A);
            resetParticle(SCENE_BURST_B);
            resetParticle(SCENE_FORMATION_PARTICLES);
#endif
            SCENE_START_SCRIPT(SCENE_BURST_SCRIPT);
            centerEffect(SCENE_FORMATION_EFFECT, 21, 0.5f);
            SCENE_SELECT_VIEW(1);
            SCENE_TARGET_CIRCLE(SCENE_TARGETS, SCENE_ACTOR_COUNT, formationCenter, 0, 0, 10.0f);
        }
        if (!g_pppUpdatePaused) {
            if (!SCENE_BURST_FRAME) {
    #ifndef SCENE_SHORT_OPENING
                op_oef2_se_on(SCENE_BURST_SOUND, 64, 256);
    #endif
                TkSetVibrateStream(7, 2, SCENE_MOTION_RESOURCE);
            }
    #ifdef SCENE_SHORT_OPENING
            if (SCENE_BURST_FRAME == 5)
                op_oef2_se_on(SCENE_BURST_SOUND, 64, 256);
    #endif
            /* DEBT(TYPE): retail re-reads the counter with lhu here and sign-extends it by hand */
            if ((s16)*(u16 *)&SCENE_BURST_FRAME == delay) {
                sceVu0CopyVector(SCENE_BURST_POSITIONS[0], formationCenter);
                sceVu0CopyVector(SCENE_BURST_POSITIONS[1], formationCenter);
                SCENE_BURST_POSITIONS[0][1] -= 2000;
                SCENE_START_SPRITE(SCENE_SPRITES, SCENE_BURST_POSITIONS, 2, 15, 0, 0, SCENE_BURST_TEXTURE, 5.6f, -0.4f, 0.08f,
                            0x40808ca0, 0x02000000, 4);
            }
            frame = (s16)*(u16 *)&SCENE_BURST_FRAME;
            if (frame >= delay + 15 && frame < delay + 30) {
                float *layer;
                {
                    /* DEBT(FAKE): hand-expanded u32->float; the asm stops gas from moving cvt.s.w into the
                     * b delay slot, which retail leaves as a nop */
                    u32 d = frame - delay - 15;
                    float f;
                    if ((s32)d >= 0) {
                        f = (s32)d;
                        /* DEBT(FAKE): Preserve the empty branch delay slot. */
                        __asm__ volatile(".set noreorder\n\t.set reorder");
                    } else {
                        f = (s32)((d & 1) | (d >> 1));
                        f += f;
                    }
                    scale = 1.0f;
                    scale -= f / 15.0f;
                }
                layer = SCENE_GET_LAYER(0);
                scale *= 5.0f;
                SCENE_SET_LAYER_SCALE(layer, 1, 1, scale, scale);
            } else if (frame >= delay + 55) {
                float fade = 1.0f - (frame / 150);
                SCENE_SET_LAYER_SCALE(SCENE_GET_LAYER(0), 1, 1, fade, fade);
                if (FFXGetLang() != 1) {
                    if (!SCENE_BURST_DELAY && (s16)SCENE_BURST_SHOTS > 0) {
                        SCENE_BURST_DELAY = (int)(((frnd() - 1.0f) * 10.0f + 20.0f) / SCENE_ACTOR_COUNT);
                        MsSetDamage(SCENE_CHARACTER,
                                      SCENE_TARGETS[(s16)SCENE_BURST_SHOTS % SCENE_ACTOR_COUNT].actorId, 0);
                        SCENE_BURST_SHOTS--;
                    }
                    SCENE_BURST_DELAY--;
                }
            } else
                SCENE_CLEAR_LAYER(SCENE_GET_LAYER(0));
            if ((s16)SCENE_BURST_FRAME == delay + 15) {
                centerEffect(SCENE_BURST_C, 8, 2);
                centerEffect(SCENE_BURST_A, 23, 2);
            } else if ((s16)SCENE_BURST_FRAME == delay + 55)
                centerEffect(SCENE_BURST_B, 1, 2);
            if ((s16)SCENE_BURST_FRAME == delay + 61) {
                resetParticle(SCENE_FORMATION_EFFECT);
                SCENE_SELECT_VIEW(0);
            }
            if ((s16)++SCENE_BURST_FRAME >= delay + 205)
                SCENE_STATE = 23;
        }
        break;
    }
    /* Restore the scene and scatter sparks. */
    case 23: {
        float scale[4];
        int i;
        if (!SCENE_SPARKS_STARTED) {
            float minX, maxX, minZ, maxZ;
            Actor *a;
            SCENE_SPARKS_STARTED = 1;
            SCENE_RESET_SPRITES();
            SCENE_RESET_PATH();
            SCENE_RESET_SPARKS();
            op_oef2_tex_clut_cue_multi(SCENE_FORMATION_SOUND, 35, 36, 256);
            minZ = 1e17f;
            maxZ = -1e17f;
            resetParticle(SCENE_BURST_BASE);
            minX = minZ;
            resetParticle(SCENE_FORMATION_EFFECT);
            maxX = maxZ;
            resetParticle(SCENE_BURST_A);
            resetParticle(SCENE_BURST_B);
            yiRenderEnable(1);
            yiRenderEnable(4);
            yiRenderEnable(16);
            yiSetBackColor(SCENE_BACK_COLOR);
            formationCenter[1] = formationCenter[2] = formationCenter[0] = 0;
            SCENE_REFRESH_ACTORS(SCENE_TARGETS, SCENE_ACTOR_COUNT);
            for (i = 0, a = SCENE_TARGETS; i < SCENE_ACTOR_COUNT; i++, a++) {
                if (a->original.coordinates[0] < minX)
                    minX = a->original.coordinates[0];
                if (a->original.coordinates[0] > maxX)
                    maxX = a->original.coordinates[0];
                if (a->original.coordinates[2] < minZ)
                    minZ = a->original.coordinates[2];
                if (a->original.coordinates[2] > maxZ)
                    maxZ = a->original.coordinates[2];
                a->transform.position = a->original.position;
                MsGetChrScale(a->actorId, scale);
                a->scaledRadius = Ch_GetDataScale(a->model) * scale[1] * 0.001f;
                a->yaw = a->originalYaw;
                SCENE_SHOW_ACTOR(a, 1);
                Ch_SetOrgMatrix(a->model, 0);
            }
            formationCenter[0] = (minX + maxX) * 0.5f;
            formationCenter[1] = MsGetChrGround(SCENE_TARGETS[0].actorId);
            formationCenter[2] = (minZ + maxZ) * 0.5f;
            formationCenter[3] = 1;
            SCENE_SET_CENTER(formationCenter, SCENE_TARGETS[0].yaw);
    #ifdef SCENE_MODEL_PARTS
            if (SCENE_ENABLE_PART_A) {
                SET_MODEL_PARTS(0);
                Ch_SetOrgMatrix(SCENE_TARGETS[0].model, 0);
                SCENE_START_SCRIPT(SCENE_ENDING_SCRIPTS[1]);
            } else if (SCENE_ENABLE_PART_B) {
                SET_MODEL_PARTS(0);
                Ch_SetOrgMatrix(SCENE_TARGETS[0].model, 0);
                SCENE_START_SCRIPT(SCENE_ENDING_SCRIPTS[2]);
            } else if (SCENE_ENABLE_AUX_A) {
                SCENE_SHOW_ACTORS(SCENE_AUX_ACTORS, SCENE_AUX_COUNT, 1);
                SCENE_START_SCRIPT(SCENE_ENDING_SCRIPTS[3]);
            } else if (SCENE_ENABLE_AUX_B) {
                SCENE_SHOW_ACTORS(SCENE_AUX_ACTORS, SCENE_AUX_COUNT, 1);
                SCENE_START_SCRIPT(SCENE_ENDING_SCRIPTS[4]);
            } else if (SCENE_ALTERNATE_SCRIPT)
                SCENE_START_SCRIPT(SCENE_ENDING_SCRIPTS[5]);
            else
    #endif
                SCENE_START_SCRIPT(SCENE_ENDING_SCRIPTS[0]);
        }
        if (!g_pppUpdatePaused) {
            if ((s16)SCENE_SPARKS_FRAME < 60) {
                int n = 16;
                while (n--) {
                    float r;
                    Spark *s = SCENE_ALLOCATE_SPARK();
                    if (!s)
                        break;
                    s->update = SCENE_TICK_SPARK;
                    s->flags = s->age = 0;
                    s->texture = SCENE_SPARK_TEXTURE;
                    s->type = 1;
                    s->color = 0x20808080;
                    s->size = 0.005f;
                    s->growth = 0.001f;
                    s->acceleration = -0.0002f;
                    s->position[0] = variedSpark(0.5, 8);
                    s->position[1] = variedSpark(0.5, 8);
                    r = frnd() - 1.0f;
                    s->position[2] = (r + 1.0f) * 10.0f;
                    s->position[3] = 1;
                    s->velocity[0] = variedSpark(0.5, 0.1f);
                    s->velocity[1] = variedSpark(0.3, 0.02f);
                    s->velocity[2] = variedSpark(0.5, 0.1f);
                    s->spin[0] = variedSpark(0.5, 0.01f);
                    r = frnd() - 1.0f;
                    s->spin[1] = r * 0.002f;
                    s->spin[2] = variedSpark(0.5, 0.01f);
                }
            }
            if (SCENE_SPARKS_FRAME == 30)
                MsSetDamage(SCENE_CHARACTER, -5, 0);
            if ((s16)++SCENE_SPARKS_FRAME >= 90)
                SCENE_STATE = 24;
        }
        break;
    }
    /* Finish the actor animations and fade the effect layer. */
    case 24: {
        float offset[4], matrix[4][4], right[4], left[4], scale;
        int i;
        Actor *actor;
        if (!SCENE_FINALE_STARTED) {
            int i;
            Actor *p;
            SCENE_FINALE_STARTED = 1;
            SCENE_SELECT_VIEW(0);
            sceVu0CopyVector(formationCenter, SCENE_ORIGINAL_CENTER);
            for (i = 0, p = SCENE_PARTY; i < 3; i++, p++) {
                p->yaw = SCENE_PARTY[0].yaw;
                p->transform.position = SCENE_FORMATION_ORIGIN.position;
            }
            offset[0] = 9.5f;
            offset[1] = 0;
            offset[2] = 10.5f;
            offset[3] = 1;
            pppGetRotMatrixY(matrix, 0x4000 - SCENE_PARTY[0].yaw);
            sceVu0ApplyMatrix(offset, matrix, offset);
            SCENE_PARTY[1].transform.coordinates[0] += offset[0];
            SCENE_PARTY[1].transform.coordinates[2] += offset[2];
            SCENE_SHOW_ACTOR(&SCENE_PARTY[1], 1);
            SCENE_SET_MOTION(&SCENE_PARTY[1], 200);
            SCENE_SET_CENTER(formationCenter, SCENE_PARTY[0].yaw);
            SCENE_START_SCRIPT(SCENE_FINALE_SCRIPT);
        }
        if (!g_pppUpdatePaused) {
            if (SCENE_FINALE_FRAME == 0) {
                op_oef2_se_on(SCENE_FINALE_SOUND, 64, 256);
                TkSetVibrateStream(7, 3, SCENE_MOTION_RESOURCE);
            }
            actor = SCENE_PARTY;
            for (i = 0; i < 3; i++, actor++) {
                switch (i) {
                case 0:
                    if (SCENE_FINALE_FRAME == 40) {
                        SCENE_SHOW_ACTOR(actor, 1);
                        SCENE_SET_MOTION(actor, 200);
                    }
                    if (actor->motion == 200) {
                        if (actor->frame == 17) {
                            SCENE_START_EFFECT(SCENE_FINALE_EFFECT_A, 11, actor->transform.coordinates[0],
                                               actor->transform.coordinates[1] - 0.1f,
                                               actor->transform.coordinates[2], 0, 0, 0, 0.17f, 0.17f, 0.17f);
                            SCENE_FADE_FRAME = 0;
                        } else if (actor->frame == actor->endFrame)
                            SCENE_SET_MOTION(actor, 201);
                    }
                    break;
                case 1:
                    if (actor->motion == 200) {
                        if (actor->frame == actor->endFrame)
                            SCENE_SET_MOTION(actor, 201);
                    }
                    break;
                case 2:
                    if (SCENE_FINALE_FRAME == 40) {
                        SCENE_SHOW_ACTOR(actor, 1);
                        SCENE_SET_MOTION(actor, 200);
                    }
                    if (actor->motion == 200) {
                        if (actor->frame == 84) {
                            Ch_ElemGetPos(actor->model, 28, 0, right);
                            Ch_ElemGetPos(actor->model, 17, 0, left);
                            right[0] = (right[0] + left[0]) * 0.5f;
                            right[1] = (right[1] + left[1]) * 0.5f;
                            right[2] = (right[2] + left[2]) * 0.5f;
                            SCENE_START_EFFECT(SCENE_FINALE_EFFECT_B, 19, right[0], right[1], right[2], 0, 0, 0,
                                               0.1f, 0.1f, 0.1f);
                        } else if (actor->frame == actor->endFrame)
                            SCENE_SET_MOTION(actor, 201);
                    }
                    break;
                }
            }
            if ((s16)SCENE_FADE_FRAME < 15) {
                scale = 1.0f - (s16)SCENE_FADE_FRAME / 15.0f;
                SCENE_SET_LAYER_SCALE(SCENE_GET_LAYER(0), 1, 1, scale, scale);
                SCENE_FADE_FRAME++;
            } else
                SCENE_CLEAR_LAYER(SCENE_GET_LAYER(0));
            if ((s16)++SCENE_FINALE_FRAME >= 160)
                SCENE_STATE = 100;
        }
        break;
    }
    case 100:
        op_func_after_ot3d_free(SCENE_SOUND_HANDLE);
        yiRenderEnable(1);
        yiRenderEnable(4);
        yiRenderEnable(16);
        yiSetBackColor(SCENE_BACK_COLOR);
        SCENE_APPLY_ACTORS(SCENE_PARTY, 3);
        SCENE_APPLY_ACTORS(SCENE_TARGETS, SCENE_ACTOR_COUNT);
        SCENE_RESET_ACTOR(SCENE_PARTY, 0);
        SCENE_RESET_VIEW(0);
        MsEffectTerminate(SCENE_CHARACTER);
        break;
    }
    if (!g_pppUpdatePaused) {
        Actor *a;
        SCENE_UPDATE_SCENE();
        for (i = 0, a = SCENE_PARTY; i < 3; i++, a++)
            a->frame++;
        {
            Actor *t;
            int n;
            for (n = 0, t = SCENE_TARGETS; n < SCENE_ACTOR_COUNT; n++, t++)
                t->frame++;
        }
        SCENE_UPDATE_PARTICLES();
    }
    SCENE_DRAW_ACTORS(SCENE_PARTY, 3);
    SCENE_DRAW_ACTORS(SCENE_TARGETS, SCENE_ACTOR_COUNT);
    if (SCENE_SECONDARY_ENABLED)
        SCENE_DRAW_SECONDARY();
    return 0;
}
