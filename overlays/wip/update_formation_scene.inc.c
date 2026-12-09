/* Formation, staged effects and actor motion shared by overlays 09559, 09655, 09711 and 09712. */
#include "common.h"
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
    D_006A3BC4, SCENE_SECONDARY_ENABLED;
extern s32 SCENE_CHARACTER, SCENE_ACTOR_COUNT, SCENE_SOUND_HANDLE;
typedef union {
    s32 clock[3];
    u8 particle[0x80];
} OpeningParticle;
extern OpeningParticle SCENE_TIME_LINE;
extern u16 SCENE_STATE_FRAME, SCENE_FORMATION_FRAME;
extern s16 SCENE_FORMATION_STARTED;
extern u8 SCENE_PARTICLE_DATA[], SCENE_PARTICLE_FILE[], SCENE_PARTICLE_ENV[], SCENE_PARTICLE_WORKSPACE[],
    SCENE_BACK_COLOR[];
extern Actor SCENE_PARTY[3], SCENE_TARGETS[];
extern int func_0029B830(int), MsEffectMotionLevel(int), Sg_GetCurExecFrames(void), func_002D0570(int);
extern void MsEffectReady(int, int), _pppInitData(void *, void *), pppInitEnv(void *, void *, void *, int);
extern void func_002B2F18(int), yiRenderEnable(int), func_00173650(void *), SCENE_APPLY_ACTORS(Actor *, int),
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
extern void *D_006A3924;
extern u8 SCENE_FORMATION_PARTICLES[], SCENE_FORMATION_SCRIPT[], SCENE_FORMATION_TEXTURE[],
    SCENE_FORMATION_EFFECT[];
extern Sprite SCENE_SPRITES[];
extern Trail SCENE_TRAILS[];
extern Marker SCENE_MARKERS[];
extern void SCENE_SET_CENTER(float *, int), func_002D02E8(int, int, int, int);
extern int SCENE_SET_MOTION(Actor *, int);
extern void SCENE_RESET_SPRITES(void), SCENE_CIRCLE_PARTY(Actor *, int, float *, u16, u16, float);
extern void _pppAllFreePObject(void *), SCENE_START_SCRIPT(void *);
extern void SCENE_START_SPRITE(Sprite *, void *, int, int, int, int, void *, int, int, int, float, float,
                               float);
extern void SCENE_START_EFFECT(void *, int, float, float, float, float, float, float, float, float, float);

extern s16 SCENE_DESCENT_STARTED;
extern u16 SCENE_DESCENT_FRAME;
extern u8 SCENE_DESCENT_SCRIPT[], SCENE_DESCENT_PATH0[], SCENE_DESCENT_PATH1[], SCENE_DESCENT_PATH2[];
extern int SCENE_DESCENT_SOUND;
extern void SCENE_RESET_PATH(void), SCENE_SELECT_VIEW(int), SCENE_PLACE_ACTOR(Actor *, float, float, float);
extern void SCENE_MOVE_ALONG_PATH(Actor *, void *, int, float), op_oef2_se_on(int, int, int);

extern u16 SCENE_OPENING_FRAME;
extern s16 SCENE_OPENING_STARTED;
extern int SCENE_AUX_COUNT;
#ifdef SCENE_MODEL_PARTS
extern int SCENE_ENABLE_PART_A, SCENE_ENABLE_PART_B;
#endif
extern Actor SCENE_EXTRA_ACTOR, SCENE_AUX_ACTORS[];
extern u8 SCENE_BLACK[];
extern void SCENE_RESET_SCRIPT(void), graphicCharacterInstanceSetMeshSegmentAlpha(int, int, int),
    yiRenderDisable(int), yiGetBackColor(void *);
extern void SCENE_HIDE_TARGETS(Actor *, int), SCENE_SHOW_ACTOR(Actor *, int),
    SCENE_SHOW_ACTORS(Actor *, int, int);

#ifndef SCENE_SHORT_OPENING
extern int SCENE_MOTION_RESOURCE, SCENE_OPENING_SOUND, SCENE_OPENING_MODE, SCENE_OPENING_BUSY;
extern u16 SCENE_OPENING_REMAINING;
extern u8 SCENE_OPENING_SCRIPT[], SCENE_OPENING_PARTICLE[];
extern void func_0014D3F0(int, int, int), SCENE_PREPARE_ACTORS(Actor *, int), SCENE_UPDATE_OPENING(void);
extern void func_00107428(int, int, int, float *);
extern float MsGetChrGround(int);
extern int SCENE_GET_LAYER(int);
extern void SCENE_SET_LAYER_SCALE(int, int, int, float, float), SCENE_CLEAR_LAYER(int);

#endif

extern void func_0014D3F0(int, int, int), func_00107428(int, int, int, float *);
extern void SCENE_SET_LAYER_SCALE(int, int, int, float, float), SCENE_CLEAR_LAYER(int);
extern int SCENE_GET_LAYER(int), SCENE_MOTION_RESOURCE;
extern s16 SCENE_FINALE_STARTED;
extern u16 SCENE_FINALE_FRAME, SCENE_FADE_FRAME;
extern u8 SCENE_FINALE_SCRIPT[], SCENE_FINALE_EFFECT_A[], SCENE_FINALE_EFFECT_B[];
extern int SCENE_FINALE_SOUND;
extern float SCENE_ORIGINAL_CENTER[4];
extern void func_002DD0B0(float *, float *), func_0026BE48(float (*)[4], int),
    func_002DCE08(float *, float (*)[4], float *);

extern u16 SCENE_BURST_FRAME, SCENE_BURST_SHOTS, SCENE_BURST_DELAY;
extern s16 SCENE_BURST_STARTED;
extern int SCENE_BURST_SOUND;
extern u8 SCENE_BURST_SCRIPT[], SCENE_BURST_A[], SCENE_BURST_B[], SCENE_BURST_C[], SCENE_BURST_BASE[],
    SCENE_BURST_TEXTURE[];
extern float SCENE_BURST_POSITIONS[2][4];
extern void SCENE_TARGET_CIRCLE(Actor *, int, float *, u16, u16, float), SCENE_PREPARE_ACTORS(Actor *, int);
extern int FFXGetLang(void), func_001C5E90(int, int, int);
extern float func_001ACED8(void);
static inline void resetParticle(u8 *obj)
{
    D_006A3924 = SCENE_PARTICLE_ENV;
    _pppAllFreePObject(obj);
    *(u16 *)(obj + 0x1e) = 0;
}
static inline void centerEffect(void *obj, int effect, float scale)
{
    SCENE_START_EFFECT(obj, effect, 0, formationCenter[0], 0, 0, 0, 0, scale, scale, scale);
}

extern u16 SCENE_ASCENT_FRAME;
extern s16 SCENE_ASCENT_STARTED;
extern int SCENE_ASCENT_SOUND;
extern u8 SCENE_ASCENT_SCRIPT[], SCENE_ASCENT_FLASH[], SCENE_ASCENT_OBJECTS[][0x80];
extern float eff_sin_t[4096];
static inline float sampleAngle(u32 angle) { return eff_sin_t[(angle >> 4) & 4095]; }

extern s16 SCENE_FLIGHT_STARTED;
extern u16 SCENE_FLIGHT_FRAME;
extern u8 SCENE_FLIGHT_SCRIPT[], SCENE_FLIGHT_OBJECTS[][0x80], SCENE_FLIGHT_SPLINE[];
extern float SCENE_FLIGHT_PATHS[][3][4];
extern float SCENE_FLIGHT_POINTS[3][4];
extern int SCENE_FLIGHT_ARMED, SCENE_FLIGHT_STEP, SCENE_FLIGHT_ELAPSED, SCENE_FLIGHT_SOUND,
    SCENE_IMPACT_SOUND;
extern void op_spline_xyz_table(void *, void *, int), op_spline_xyz(void *, void *, void *, int, float);

extern u16 SCENE_GATHER_FRAME;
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
extern u16 SCENE_SPARKS_FRAME;
extern s16 SCENE_SPARKS_STARTED;
#ifdef SCENE_MODEL_PARTS
extern int SCENE_ENABLE_AUX_A, SCENE_ENABLE_AUX_B, SCENE_ALTERNATE_SCRIPT;
#endif
extern u8 SCENE_ENDING_SCRIPTS[][0x48], SCENE_SPARK_TEXTURE[];
extern void SCENE_RESET_SPARKS(void), SCENE_REFRESH_ACTORS(Actor *, int), MsGetChrScale(int, float *),
    Ch_SetOrgMatrix(int, int), SCENE_TICK_SPARK(void *);
extern float func_00110AF0(int), MsGetChrGround(int);
extern Spark *SCENE_ALLOCATE_SPARK(void);
static inline float variedSpark(double center, double range)
{
    return ((double)(func_001ACED8() - 1.0f) - center) * range;
}
static inline void sparks(void)
{
    float minX = 1e17f, maxX = -1e17f, minZ = 1e17f, maxZ = -1e17f;
    float scale[4];
    int i, script;
    if (!SCENE_SPARKS_STARTED) {
        SCENE_SPARKS_STARTED = 1;
        SCENE_RESET_SPRITES();
        SCENE_RESET_PATH();
        SCENE_RESET_SPARKS();
        func_002D02E8(SCENE_FORMATION_SOUND, 35, 36, 256);
        resetParticle(SCENE_BURST_BASE);
        resetParticle(SCENE_FORMATION_EFFECT);
        resetParticle(SCENE_BURST_A);
        resetParticle(SCENE_BURST_B);
        yiRenderEnable(1);
        yiRenderEnable(4);
        yiRenderEnable(16);
        func_00173650(SCENE_BACK_COLOR);
        formationCenter[0] = formationCenter[1] = formationCenter[2] = 0;
        SCENE_REFRESH_ACTORS(SCENE_TARGETS, SCENE_ACTOR_COUNT);
        for (i = 0; i < SCENE_ACTOR_COUNT; i++) {
            Actor *a = &SCENE_TARGETS[i];
            float x = a->original.coordinates[0], z = a->original.coordinates[2];
            if (x < minX)
                minX = x;
            if (x > maxX)
                maxX = x;
            if (z < minZ)
                minZ = z;
            if (z > maxZ)
                maxZ = z;
            a->transform.position = a->original.position;
            MsGetChrScale(a->actorId, scale);
            a->scaledRadius = func_00110AF0(a->model) * scale[1] * 0.001f;
            a->yaw = a->originalYaw;
            SCENE_SHOW_ACTOR(a, 1);
            Ch_SetOrgMatrix(a->model, 0);
        }
        formationCenter[0] = (minX + maxX) * 0.5f;
        formationCenter[1] = MsGetChrGround(SCENE_TARGETS[0].actorId);
        formationCenter[2] = (minZ + maxZ) * 0.5f;
        formationCenter[3] = 1;
        SCENE_SET_CENTER(formationCenter, SCENE_TARGETS[0].yaw);
        script = 0;
#ifdef SCENE_MODEL_PARTS
        if (SCENE_ENABLE_PART_A || SCENE_ENABLE_PART_B) {
            for (i = 4; i <= 7; i++)
                graphicCharacterInstanceSetMeshSegmentAlpha(SCENE_TARGETS[0].model, i, 0);
            Ch_SetOrgMatrix(SCENE_TARGETS[0].model, 0);
            script = SCENE_ENABLE_PART_A ? 1 : 2;
        } else if (SCENE_ENABLE_AUX_A || SCENE_ENABLE_AUX_B) {
            SCENE_SHOW_ACTORS(SCENE_AUX_ACTORS, SCENE_AUX_COUNT, 1);
            script = SCENE_ENABLE_AUX_A ? 3 : 4;
        } else if (SCENE_ALTERNATE_SCRIPT)
            script = 5;
#endif
        SCENE_START_SCRIPT(SCENE_ENDING_SCRIPTS[script]);
    }
    if (D_006A3BC4)
        return;
    if ((s16)SCENE_SPARKS_FRAME < 60) {
        for (i = 0; i < 16; i++) {
            Spark *s = SCENE_ALLOCATE_SPARK();
            if (!s)
                break;
            s->update = SCENE_TICK_SPARK;
            s->age = s->flags = 0;
            s->texture = SCENE_SPARK_TEXTURE;
            s->type = 1;
            s->color = 0x20808080;
            s->size = 0.005f;
            s->growth = 0.001f;
            s->acceleration = -0.0002f;
            s->position[0] = variedSpark(0.5, 8);
            s->position[1] = variedSpark(0.5, 8);
            s->position[2] = ((func_001ACED8() - 1.0f) + 1.0f) * 10.0f;
            s->position[3] = 1;
            s->velocity[0] = variedSpark(0.5, 0.1f);
            s->velocity[1] = variedSpark(0.3, 0.02f);
            s->velocity[2] = variedSpark(0.5, 0.1f);
            s->spin[0] = variedSpark(0.5, 0.01f);
            s->spin[1] = (func_001ACED8() - 1.0f) * 0.002f;
            s->spin[2] = variedSpark(0.5, 0.01f);
        }
    }
    if (SCENE_SPARKS_FRAME == 30)
        func_001C5E90(SCENE_CHARACTER, -5, 0);
    if ((s16)++SCENE_SPARKS_FRAME >= 90)
        SCENE_STATE = 24;
}
typedef float Position[4];
typedef struct {
    u_long128 from, to;
    int active, subdivisions, age, lifetime;
    u32 color;
    float width;
    u8 pad38[8];
} Beam;
extern s16 SCENE_STORM_STARTED;
extern u16 SCENE_STORM_FRAME;
extern u8 SCENE_STORM_SCRIPT[];
extern int SCENE_STORM_SOUND, SCENE_BEAM_COUNT;
extern Position SCENE_STORM_DIRS[3], SCENE_STORM_PATHS[3][3], SCENE_FINISH_PATH[2];
extern float SCENE_STORM_MATRICES[3][4][4], SCENE_CAMERA_KEYS[2][6];
extern Beam SCENE_BEAMS[512];
extern void func_002DCEC8(Position, Position), func_002DD068(Position, Position, float),
    func_002DD020(Position, Position, Position), func_002DD038(Position, Position, Position);
extern int SCENE_DIRECTION_ANGLE(float, float);
extern void SCENE_DIRECTION_MATRIX(float (*)[4], Position),
    SCENE_BEAM(Position, Position, int, void *, int, int, float), SCENE_CLEAR_BEAMS(void);
extern Sprite *SCENE_ALLOCATE_SPRITE(void);

/* Each batch connects all three actor pairs in both directions. Selected emissions use a three-point sprite
 * path. */
static inline void spawnStormBeams(int frame)
{
    int age = frame - 20;
    float fraction = age / 100.f;
    float width = (fraction + 3.0f) * 0.025;
    int count = age ? (age >> 3) + 2 : 32;
    int sequence = frame, i, j;
    for (; count > 0; count--) {
        for (i = 0; i < 3; i++) {
            int next = i == 2 ? 0 : i + 1;
            float *from = SCENE_PARTY[i].transform.coordinates, *to = SCENE_PARTY[next].transform.coordinates;
            for (j = 0; j < 2; j++, sequence++) {
                Position v, mirror, extra, path[3];
                float w;
                int steps;
                int fork = frame >= 21 && frame < 90 && (sequence & 31) == 0;
                v[0] = variedSpark(0.5, 2);
                v[1] = variedSpark(0.5, 2);
                v[2] = (func_001ACED8() - 1.0f) + 0.2;
                if (fork) {
                    v[0] += v[0] > 0 ? 1 : -1;
                    v[1] += v[1] > 0 ? 1 : -1;
                }
                v[3] = 0;
                func_002DCEC8(v, v);
                func_002DD068(v, v, 20);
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
                func_002DCE08(v, SCENE_STORM_MATRICES[i], v);
                func_002DCE08(mirror, SCENE_STORM_MATRICES[i], mirror);
                if (fork)
                    func_002DCE08(extra, SCENE_STORM_MATRICES[i], extra);
                func_002DD020(path[0], from, v);
                path[0][3] = 1;
                func_002DD020(path[2], to, mirror);
                path[2][3] = 1;
                w = (func_001ACED8() - 1.0f) * 3.0 * width;
                steps = (int)((func_001ACED8() - 1.0f) * 3.0 * ((60.0f - fraction * 24.0f) * 0.25f));
                if (fork) {
                    Sprite *sprite;
                    func_002DD020(path[1], from, to);
                    func_002DD068(path[1], path[1], 0.5);
                    func_002DD020(path[1], path[1], extra);
                    path[1][3] = 1;
                    sprite = SCENE_ALLOCATE_SPRITE();
                    if (sprite)
                        SCENE_START_SPRITE(sprite, path, 3, (steps >> 2) + 5, 1, j & 1, SCENE_SPARK_TEXTURE,
                                           0x80808ca0, 0x04040404, 1, 0.05f, 0.0015625f, 0);
                } else
                    SCENE_BEAM(path[j ? 2 : 0], path[j ? 0 : 2], steps, SCENE_SPARK_TEXTURE, 0x40808080, 1,
                               w);
            }
        }
    }
}

static inline void storm(void)
{
    int i, j, frame, t, k, life, color;
    float *p, *n, angle;
    Position delta;
    if (!SCENE_STORM_STARTED) {
        SCENE_STORM_STARTED = 1;
        SCENE_RESET_SPRITES();
        formationCenter[1] = -1000;
        SCENE_SET_CENTER(formationCenter, 0);
        SCENE_CIRCLE_PARTY(SCENE_PARTY, 3, formationCenter, 0, 0x8000, 112.32f);
        resetParticle(SCENE_FORMATION_EFFECT);
        resetParticle(SCENE_FORMATION_PARTICLES);
        SCENE_START_SCRIPT(SCENE_STORM_SCRIPT);
        for (i = 0; i < 3; i++) {
            p = SCENE_PARTY[i].transform.coordinates;
            n = SCENE_STORM_DIRS[i];
            n[0] = p[0];
            n[1] = 0;
            n[2] = p[2];
            n[3] = 0;
            func_002DCEC8(n, n);
            SCENE_TRAILS[i].position = SCENE_PARTY[i].transform.position;
            SCENE_STORM_PATHS[i][0][0] = p[0] * 8;
            SCENE_STORM_PATHS[i][0][1] = p[1];
            SCENE_STORM_PATHS[i][0][2] = p[2] * 8;
            SCENE_STORM_PATHS[i][1][0] = p[0] * 4;
            SCENE_STORM_PATHS[i][1][1] = p[1];
            SCENE_STORM_PATHS[i][1][2] = p[2] * 4;
            SCENE_STORM_PATHS[i][2][0] = p[0] + n[0] * 10;
            SCENE_STORM_PATHS[i][2][1] = p[1];
            SCENE_STORM_PATHS[i][2][2] = p[2] + n[2] * 10;
            SCENE_START_SPRITE(&SCENE_SPRITES[i], SCENE_STORM_PATHS[i], 3, 20, 0, 0, SCENE_FORMATION_TEXTURE,
                               SCENE_SPRITE_STYLE[i], SCENE_SPRITE_COLOR[i], 8, 2, -0.2f, 0.04f);
        }
        for (i = 0; i < 3; i++)
            resetParticle(SCENE_FLIGHT_OBJECTS[i]);
    }
    if (D_006A3BC4)
        return;
    frame = (s16)SCENE_STORM_FRAME;
    if (!frame)
        op_oef2_se_on(SCENE_STORM_SOUND, 64, 256);
    if (frame == 20) {
        for (i = 0; i < 3; i++) {
            float *next = SCENE_PARTY[i == 2 ? 0 : i + 1].transform.coordinates;
            p = SCENE_PARTY[i].transform.coordinates;
            n = SCENE_STORM_DIRS[i];
            angle = SCENE_DIRECTION_ANGLE(n[0], n[2]);
            SCENE_START_EFFECT(SCENE_FLIGHT_OBJECTS[i], 20, p[0] + n[0] * 10, p[1], p[2] + n[2] * 10, 0,
                               angle, 0, 0.5f, 0.5f, 0.5f);
            func_002DD038(delta, next, p);
            SCENE_DIRECTION_MATRIX(SCENE_STORM_MATRICES[i], delta);
            SCENE_BEAM(p, next, 10, SCENE_BURST_TEXTURE, 0, 1, 5);
        }
        SCENE_BEAM_COUNT = 3;
    }
    if (frame >= 20) {
        if (frame < 120)
            spawnStormBeams(frame);
        if (frame < 184) {
            for (i = 3; i < 512; i++)
                if (SCENE_BEAMS[i].active && ++SCENE_BEAMS[i].age >= SCENE_BEAMS[i].lifetime)
                    SCENE_BEAMS[i].active = 0;
            if (frame >= 35) {
                t = frame - 35;
                color = t * 96 / 85;
                if (color > 96)
                    color = 96;
                life = 30 - t * 30 / 85;
                if (life < 4)
                    life = 4;
                k = t >> 2;
                if (k > 20)
                    k = 20;
                for (i = 0; i < 3; i++)
                    if (SCENE_BEAMS[i].active) {
                        SCENE_BEAMS[i].subdivisions = k;
                        SCENE_BEAMS[i].lifetime = life;
                        SCENE_BEAMS[i].color = (u32)color * 0x01010101;
                        if (++SCENE_BEAMS[i].age >= life)
                            SCENE_BEAMS[i].age = 0;
                    }
            }
        }
        if (frame == 150) {
            float *layer = (float *)SCENE_GET_LAYER(0);
            for (i = 0; i < 3; i++) {
                SCENE_CAMERA_KEYS[0][i] = layer[36 + i];
                SCENE_CAMERA_KEYS[1][i] = layer[40 + i];
            }
            func_002D02E8(SCENE_FORMATION_SOUND, 20, 24, 256);
            for (i = 0; i < 3; i++)
                SCENE_SHOW_ACTOR(&SCENE_PARTY[i], 0);
        }
        t = frame - 150;
        if (t >= 0 && t <= 70) {
            int yaw = (int)((t / 70.0f) * 16384) + 0x4000;
            SCENE_CIRCLE_PARTY(SCENE_PARTY, 3, formationCenter, 0, 0x8000,
                               sampleAngle(yaw) * 112.32000000000001);
            for (i = 0; i < 3; i++) {
                SCENE_BEAMS[i].from = SCENE_TRAILS[i].position = SCENE_PARTY[i].transform.position;
                SCENE_BEAMS[i].to = SCENE_PARTY[i == 2 ? 0 : i + 1].transform.position;
            }
            if (t < 30)
                for (i = 0; i < 3; i++)
                    for (j = 0; j < 4; j++)
                        ((u16 *)(SCENE_ASCENT_OBJECTS[i] + 0x70))[j] = (int)(4096.0f - (t << 12) / 30.0f);
        }
        t = 250 - frame;
        if (t > 0 && t <= 60)
            for (i = 0; i < 3; i++) {
                if (!SCENE_BEAMS[i].active)
                    continue;
                SCENE_BEAMS[i].color = (u32)(t * 96 / 60) * 0x01010101;
                SCENE_BEAMS[i].subdivisions = t / 3;
                SCENE_BEAMS[i].width = t / 12.0f;
            }
        else if (!t)
            SCENE_CLEAR_BEAMS();
        switch (frame) {
        case 184:
            SCENE_START_EFFECT(SCENE_BURST_B, 15, 0, formationCenter[1], 0, 0, 0, 0, 0.4f, 0.4f, 0.4f);
            break;
        case 194:
            for (i = 0; i < 3; i++)
                resetParticle(SCENE_ASCENT_OBJECTS[i]);
            SCENE_RESET_SPRITES();
            break;
        case 274:
            func_002DD0B0(SCENE_FINISH_PATH[0], formationCenter);
            func_002DD0B0(SCENE_FINISH_PATH[1], formationCenter);
            SCENE_FINISH_PATH[1][1] += 2000;
            SCENE_START_SPRITE(SCENE_SPRITES, SCENE_FINISH_PATH, 2, 60, 0, 0, SCENE_BURST_TEXTURE, 0x10808ca0,
                               0, 8, 4, -0.4f, 0.08f);
            SCENE_START_EFFECT(SCENE_BURST_A, 14, 0, formationCenter[1] + 100, 0, 0, 0, 0, 1, 1, 1);
            break;
        }
    }
    if ((s16)++SCENE_STORM_FRAME >= 304)
        SCENE_STATE = 21;
}

int UPDATE_FORMATION_SCENE(void)
{
    int i;
    if (!SCENE_RESOURCE_READY) {
        if (func_0029B830(SCENE_CHARACTER))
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
    D_006A3BC4 = Sg_GetCurExecFrames() == 0;
    if (!SCENE_PARTICLES_READY) {
        if (func_002D0570(256))
            return 0;
        SCENE_PARTICLES_READY = 1;
        _pppInitData(SCENE_PARTICLE_DATA, SCENE_PARTICLE_FILE);
        pppInitEnv(SCENE_PARTICLE_ENV, SCENE_PARTICLE_DATA, SCENE_PARTICLE_WORKSPACE, 0x80000);
    }
    switch (SCENE_STATE) {
    /* Start the full or abbreviated opening. */
    case 0:
#ifdef SCENE_SHORT_OPENING
    {
        int i;
        if (!SCENE_OPENING_STARTED) {
            SCENE_OPENING_STARTED = 1;
            SCENE_RESET_SCRIPT();
            SCENE_SELECT_VIEW(0);
            func_002D02E8(SCENE_FORMATION_SOUND, 0, 29, 256);
#ifdef SCENE_MODEL_PARTS
            if (SCENE_ENABLE_PART_A || SCENE_ENABLE_PART_B)
                for (i = 4; i <= 7; i++)
                    graphicCharacterInstanceSetMeshSegmentAlpha(SCENE_TARGETS[0].model, i, 1);
#endif
        }
        if (!D_006A3BC4 && (s16)++SCENE_OPENING_FRAME >= 20) {
            yiRenderDisable(1);
            yiRenderDisable(4);
            yiRenderDisable(16);
            yiGetBackColor(SCENE_BACK_COLOR);
            func_00173650(SCENE_BLACK);
            SCENE_HIDE_TARGETS(SCENE_TARGETS, SCENE_ACTOR_COUNT);
            SCENE_SHOW_ACTOR(&SCENE_EXTRA_ACTOR, 0);
            SCENE_SHOW_ACTORS(SCENE_AUX_ACTORS, SCENE_AUX_COUNT, 0);
            for (i = 0; i < 3; i++)
                SCENE_SHOW_ACTOR(&SCENE_PARTY[i], 0);
            SCENE_STATE = 21;
        }
        break;
    }
#else
    {
        float scale;
        int i, layer;
        if (!SCENE_OPENING_STARTED) {
            SCENE_OPENING_STARTED = 1;
#ifdef SCENE_MODEL_PARTS
            if (SCENE_ENABLE_PART_A || SCENE_ENABLE_PART_B)
                for (i = 4; i <= 7; i++)
                    graphicCharacterInstanceSetMeshSegmentAlpha(SCENE_TARGETS[0].model, i, 1);
#endif
            func_0014D3F0(7, 0, SCENE_MOTION_RESOURCE);
            SCENE_SELECT_VIEW(0);
            SCENE_HIDE_TARGETS(SCENE_TARGETS, SCENE_ACTOR_COUNT);
            SCENE_SHOW_ACTOR(&SCENE_PARTY[1], 0);
            SCENE_SHOW_ACTOR(&SCENE_PARTY[2], 0);
            SCENE_SHOW_ACTOR(&SCENE_EXTRA_ACTOR, 0);
            SCENE_SHOW_ACTORS(SCENE_AUX_ACTORS, SCENE_AUX_COUNT, 0);
            SCENE_PREPARE_ACTORS(SCENE_PARTY, 3);
            SCENE_PREPARE_ACTORS(SCENE_TARGETS, SCENE_ACTOR_COUNT);
            SCENE_OPENING_REMAINING = SCENE_SET_MOTION(SCENE_PARTY, 192);
            SCENE_PARTY[0].transform.position = SCENE_FORMATION_ORIGIN.position;
            SCENE_SET_CENTER(formationCenter, SCENE_PARTY[0].yaw);
            SCENE_START_SCRIPT(SCENE_OPENING_SCRIPT);
        }
        if (D_006A3BC4)
            break;
        if (SCENE_OPENING_MODE == 2 && !SCENE_OPENING_BUSY)
            SCENE_UPDATE_OPENING();
        if (SCENE_OPENING_REMAINING == 62) {
            op_oef2_se_on(SCENE_OPENING_SOUND, 64, 256);
            SCENE_START_EFFECT(SCENE_OPENING_PARTICLE, 10, formationCenter[0], formationCenter[1],
                               formationCenter[2], 0, SCENE_PARTY[0].yaw, 0, 0.2f, 0.2f, 0.2f);
        } else if (SCENE_OPENING_REMAINING == 25) {
            func_00107428(SCENE_PARTY[0].model, 5, 0, formationCenter);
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
        break;
    }
#endif
    case 1:
        if (!D_006A3BC4)
            SCENE_STATE_FRAME++;
        if (SCENE_TIME_LINE.clock[2] >= (s32)((u32)SCENE_TIME_LINE.clock[1] - 0x2d000))
            SCENE_STATE = 3;
        break;
    /* Gather the party and scale the target formation. */
    case 3: {
        int i, frame, motion, threshold;
        union {
            float f;
            u32 bits;
        } root;
        float scale, pos[4];
        if (!SCENE_GATHER_STARTED) {
            SCENE_GATHER_STARTED = 1;
            resetParticle(SCENE_TIME_LINE.particle);
            func_002D02E8(SCENE_FORMATION_SOUND, 0, 3, 256);
            formationCenter[0] = formationCenter[1] = formationCenter[2] = 0;
            SCENE_SET_CENTER(formationCenter, 0);
            SCENE_START_SCRIPT(SCENE_GATHER_SCRIPT);
            SCENE_RESET_ACTOR(SCENE_PARTY, 0);
            yiRenderDisable(1);
            yiRenderDisable(4);
            yiRenderDisable(16);
            yiGetBackColor(SCENE_BACK_COLOR);
            func_00173650(SCENE_BLACK);
            SCENE_UPDATE_OPENING();
            for (i = 0; i < 3; i++)
                SCENE_SHOW_ACTOR(&SCENE_PARTY[i], 1);
            SCENE_SELECT_VIEW(1);
            SCENE_SET_MOTION(&SCENE_PARTY[0], 194);
            SCENE_SET_MOTION(&SCENE_PARTY[1], 192);
            SCENE_SET_MOTION(&SCENE_PARTY[2], 192);
            SCENE_CIRCLE_PARTY(SCENE_PARTY, 3, formationCenter, 0, 0x8000, 100);
            SCENE_TARGET_CIRCLE(SCENE_TARGETS, SCENE_ACTOR_COUNT, formationCenter, 0, 0, 25);
            SCENE_START_EFFECT(SCENE_BURST_BASE, 0, formationCenter[0], -410, formationCenter[2], 0, 5461, 0,
                               0.051f, 0.051f, 0.051f);
        }
        if (D_006A3BC4)
            break;
        root.f = SCENE_FRAME_RATIO((s16)SCENE_GATHER_FRAME - 205, 60);
        if (!SCENE_GATHER_FRAME)
            op_oef2_se_on(SCENE_GATHER_SOUND, 64, 256);
        VU0_ABM_SQRT(root.bits, root.bits);
        frame = (s16)++SCENE_GATHER_FRAME;
        switch (frame) {
        case 90:
            for (i = 0; i < 3; i++) {
                Actor *a = &SCENE_PARTY[i];
                SCENE_EFFECT_OFFSET(pos, a->yaw, 2 * a->width);
                pos[0] += a->transform.coordinates[0];
                pos[1] = a->transform.coordinates[1] - a->height * 0.25f;
                pos[2] += a->transform.coordinates[2];
                SCENE_START_EFFECT(SCENE_ASCENT_OBJECTS[i], SCENE_GATHER_EFFECTS[i], pos[0], pos[1], pos[2],
                                   0, -a->yaw - 0x4000, 0, 0.5f, 0.5f, 0.5f);
            }
            break;
        case 110:
            SCENE_START_EFFECT(SCENE_GATHER_SCALE_EFFECT, 16, 0, 0, 0, 0, 0, 0, 0.5f, 0.5f, 0.5f);
            break;
        case 215:
            SCENE_START_EFFECT(SCENE_FORMATION_EFFECT, 2, 0, 0, 0, 0, -5461, 0, 0.5f, 0.5f, 0.5f);
            break;
        case 278:
            resetParticle(SCENE_GATHER_SCALE_EFFECT);
            break;
        }
        if ((s16)SCENE_GATHER_FRAME >= 260) {
            if (SCENE_GATHER_FRAME == 260) {
                SCENE_SET_MOTION(&SCENE_PARTY[0], 195);
                SCENE_SET_MOTION(&SCENE_PARTY[1], 193);
                SCENE_SET_MOTION(&SCENE_PARTY[2], 193);
            }
            for (i = 0; i < 3; i++) {
                Actor *a = &SCENE_PARTY[i];
                motion = i == 0 ? 195 : 193;
                threshold = i == 0 ? 23 : i == 1 ? 20 : 28;
                if (a->motion == motion && (s32)a->frame >= threshold) {
                    if (a->frame == a->endFrame)
                        SCENE_SET_MOTION(a, motion + 1);
                } else if (a->motion != motion + 1)
                    continue;
                SCENE_MOVE_ALONG_PATH(a,
                                      i == 0   ? SCENE_DESCENT_PATH0
                                      : i == 1 ? SCENE_DESCENT_PATH1
                                               : SCENE_DESCENT_PATH2,
                                      4, 0.06f);
                a->transform.coordinates[1] -= i == 0 ? 1.5f : 5.0f;
            }
        }
        if ((s16)SCENE_GATHER_FRAME >= 205) {
            float *size = (float *)(SCENE_GATHER_SCALE_EFFECT + 0x60);
            size[0] = size[1] = size[2] = root.f * 0.5f;
        }
        scale = root.f * 0.5f + 0.5f;
        SCENE_TARGET_CIRCLE(SCENE_TARGETS, SCENE_ACTOR_COUNT, formationCenter, (u16)(SCENE_GATHER_FRAME << 8),
                            0, scale * 25);
#ifndef SCENE_MODEL_PARTS
        scale = root.f / 3.0f + 1.0f / 3.0f;
#endif
        for (i = 0; i < SCENE_ACTOR_COUNT; i++)
            SCENE_TARGETS[i].scaledRadius = SCENE_TARGETS[i].radius * scale;
        if ((s16)SCENE_GATHER_FRAME >= 320)
            SCENE_STATE = 6;
        break;
    }
    /* Move the three actors down their individual paths. */
    case 6: {
        int i;
        if (!SCENE_DESCENT_STARTED) {
            func_002D02E8(SCENE_FORMATION_SOUND, 5, 9, 256);
            SCENE_DESCENT_STARTED = 1;
            formationCenter[1] = -400.0f;
            SCENE_SET_CENTER(formationCenter, 0);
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
        if (D_006A3BC4)
            break;
        if (SCENE_DESCENT_FRAME == 0)
            op_oef2_se_on(SCENE_DESCENT_SOUND, 64, 256);
        if (SCENE_DESCENT_FRAME == 45) {
            SCENE_RESET_PATH();
            SCENE_PLACE_ACTOR(&SCENE_PARTY[0], 0, -390, 0);
            SCENE_PARTY[0].yaw = 0x4000;
            SCENE_PLACE_ACTOR(&SCENE_PARTY[1], 15, -405, 0);
            SCENE_PLACE_ACTOR(&SCENE_PARTY[2], -15, -400, 0);
        }
        for (i = 0; i < 3; i++) {
            SCENE_MOVE_ALONG_PATH(&SCENE_PARTY[i],
                                  i == 0   ? SCENE_DESCENT_PATH0
                                  : i == 1 ? SCENE_DESCENT_PATH1
                                           : SCENE_DESCENT_PATH2,
                                  4, 0.06f);
            SCENE_PARTY[i].transform.coordinates[1] -= i == 0 ? 1.5f : 5.0f;
        }
        if ((s16)++SCENE_DESCENT_FRAME >= 105)
            SCENE_STATE = 8;
        break;
    }
    /* Advance the ascent animations and trigger their effects. */
    case 8: {
        int i, phase, motion, delay, period, active;
        if (!SCENE_ASCENT_STARTED) {
            SCENE_ASCENT_STARTED = 1;
            SCENE_START_SCRIPT(SCENE_ASCENT_SCRIPT);
            SCENE_RESET_PATH();
            for (i = 0; i < 3; i++)
                SCENE_PARTY[i].phase = SCENE_PARTY[i].age = 0;
            SCENE_CIRCLE_PARTY(SCENE_PARTY, 3, formationCenter, 0, 0x8000, 72);
            SCENE_PARTY[0].transform.coordinates[1] = -275;
        }
        if (D_006A3BC4)
            break;
        if (SCENE_ASCENT_FRAME == 85)
            op_oef2_se_on(SCENE_ASCENT_SOUND, 64, 256);
        for (i = 0; i < 3; i++) {
            Actor *actor = &SCENE_PARTY[i];
            motion = i == 0 ? 196 : 194;
            delay = i == 0 ? 50 : 20;
            period = i == 0 ? 44 : 30;
            phase = 0;
            active = 0;
            if (actor->motion == motion) {
                if (actor->age == delay)
                    SCENE_SET_MOTION(actor, motion + 1);
                active = 1;
            } else if (actor->motion == motion + 1) {
                if ((s32)actor->frame < actor->endFrame) {
                    phase = (int)(((u32)actor->age - delay) << 15) / period;
                    active = 1;
                } else
                    SCENE_SET_MOTION(actor, motion + 2);
            } else if (i == 2 && actor->motion == 197 && (s32)actor->frame >= actor->endFrame)
                SCENE_SET_MOTION(actor, 198);
            if (active) {
                SCENE_MOVE_ALONG_PATH(actor,
                                      i == 0   ? SCENE_DESCENT_PATH0
                                      : i == 1 ? SCENE_DESCENT_PATH1
                                               : SCENE_DESCENT_PATH2,
                                      4, 0.06f);
                actor->transform.coordinates[1] =
                    -550.0f - (1.0f - sampleAngle(((int)actor->age << 14) / (delay + period))) * -275.0f -
                    (sampleAngle(phase + 0x4000) + 1.0f) * 20.0f;
            }
            actor->age++;
        }
        switch (SCENE_ASCENT_FRAME) {
        case 105:
            func_0014D3F0(7, 1, SCENE_MOTION_RESOURCE);
            SCENE_SET_MOTION(&SCENE_PARTY[2], 197);
            break;
        case 125:
            SCENE_START_EFFECT(SCENE_ASCENT_FLASH, 13, SCENE_PARTY[2].transform.coordinates[0],
                               SCENE_PARTY[2].transform.coordinates[1] + 8,
                               SCENE_PARTY[2].transform.coordinates[2], 0, 0, 0, 0.05f, 0.05f, 0.05f);
            break;
        case 165:
            for (i = 0; i < 3; i++)
                SCENE_START_EFFECT(SCENE_ASCENT_OBJECTS[i], 18, SCENE_PARTY[i].transform.coordinates[0],
                                   SCENE_PARTY[i].transform.coordinates[1],
                                   SCENE_PARTY[i].transform.coordinates[2], 0, 0, 0, 0.084f, 0.084f, 0.084f);
            break;
        case 225:
            func_002D02E8(SCENE_FORMATION_SOUND, 10, 14, 256);
            break;
        }
        if ((s16)++SCENE_ASCENT_FRAME >= 265)
            SCENE_STATE = 9;
        break;
    }
    /* Follow the second actor's joint, then sample the effect spline. */
    case 9: {
        Actor *a = &SCENE_PARTY[1];
        const float ground = -2954.7095f;
        int i;
        if (!SCENE_FLIGHT_STARTED) {
            SCENE_FLIGHT_STARTED = 1;
            resetParticle(SCENE_FORMATION_EFFECT);
            SCENE_START_SCRIPT(SCENE_FLIGHT_SCRIPT);
            SCENE_START_EFFECT(SCENE_FORMATION_PARTICLES, 5, 0, ground, 0, 0, 0, 0, 0.195998f, 0.195998f,
                               0.195998f);
            SCENE_SET_MOTION(a, 197);
            SCENE_FLIGHT_STEP = 0;
            SCENE_FLIGHT_ELAPSED = -1;
            SCENE_FLIGHT_ARMED = 0;
        }
        if (D_006A3BC4)
            break;
        if (!SCENE_FLIGHT_FRAME)
            op_oef2_se_on(SCENE_FLIGHT_SOUND, 64, 256);
        switch (a->motion) {
        case 197:
            if (a->frame == (u32)a->endFrame - 10) {
                SCENE_START_EFFECT(SCENE_ASCENT_FLASH, 7, 0, 0, 0, 0, 0, 0, 0.05f, 0.05f, 0.05f);
            } else if ((s32)a->frame >= a->endFrame)
                SCENE_SET_MOTION(a, 198);
            break;
        case 198:
            if ((s32)a->frame >= 28)
                SCENE_SET_MOTION(a, 199);
            break;
        case 199:
            if ((s32)a->frame >= 23 && !SCENE_FLIGHT_ARMED) {
                func_00107428(a->model, 123, 0, SCENE_FLIGHT_POINTS[0]);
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
            break;
        }
        if (*(u16 *)(SCENE_ASCENT_FLASH + 0x1e)) {
            if (!SCENE_FLIGHT_ARMED)
                func_00107428(a->model, 123, 0, (float *)(SCENE_ASCENT_FLASH + 0x40));
            else if (SCENE_FLIGHT_STEP >= 51)
                resetParticle(SCENE_ASCENT_FLASH);
            else
                op_spline_xyz(SCENE_ASCENT_FLASH + 0x40, SCENE_FLIGHT_POINTS, SCENE_FLIGHT_SPLINE, 3,
                              SCENE_FLIGHT_STEP++ / 50.0f);
            *(float *)(SCENE_ASCENT_FLASH + 0x4c) = 1;
        }
        if (SCENE_FLIGHT_FRAME == 131) {
            op_oef2_se_on(SCENE_IMPACT_SOUND, 64, 256);
            SCENE_START_EFFECT(SCENE_BURST_A, 4, 0, ground, 0, 0, 0, 0, 1.1f, 1.1f, 1.1f);
        } else if (SCENE_FLIGHT_FRAME == 151) {
            for (i = 0; i < 3; i++) {
                float *p = SCENE_FLIGHT_PATHS[i][0];
                SCENE_START_EFFECT(SCENE_FLIGHT_OBJECTS[i], 3, p[0], p[1], p[2], 0, 0, 0, 1.2f, 1.2f, 1.2f);
                SCENE_START_SPRITE(&SCENE_SPRITES[i], p, 3, 76, 0, 0, SCENE_FORMATION_TEXTURE,
                                   SCENE_SPRITE_STYLE[i], SCENE_SPRITE_COLOR[i], 4, 2, -0.2f, 0.04f);
            }
        }
        if (SCENE_FLIGHT_ELAPSED >= 0)
            SCENE_FLIGHT_ELAPSED++;
        if ((s16)++SCENE_FLIGHT_FRAME >= 190)
            SCENE_STATE = 13;
        break;
    }
    /* Place the three actors and start their marker sprites. */
    case 13:
        if (!SCENE_FORMATION_STARTED) {
            int i;
            formationCenter[1] = -2400.0f;
            SCENE_SET_CENTER(formationCenter, 0);
            func_002D02E8(SCENE_FORMATION_SOUND, 15, 15, 256);
            SCENE_SET_MOTION(&SCENE_PARTY[0], 198);
            SCENE_SET_MOTION(&SCENE_PARTY[1], 196);
            SCENE_SET_MOTION(&SCENE_PARTY[2], 196);
            SCENE_FORMATION_STARTED = 1;
            SCENE_RESET_SPRITES();
            SCENE_CIRCLE_PARTY(SCENE_PARTY, 3, formationCenter, 0, 0x8000, 72.0f);
            D_006A3924 = SCENE_PARTICLE_ENV;
            _pppAllFreePObject(SCENE_FORMATION_PARTICLES);
            *(u16 *)(SCENE_FORMATION_PARTICLES + 0x1e) = 0;
            SCENE_START_SCRIPT(SCENE_FORMATION_SCRIPT);
            for (i = 0; i < 3; i++) {
                SCENE_TRAILS[i].position = SCENE_PARTY[i].transform.position;
                SCENE_MARKERS[i].position = SCENE_PARTY[i].transform.position;
                SCENE_START_SPRITE(&SCENE_SPRITES[i], &SCENE_MARKERS[i], 4, 64, 0, 0, SCENE_FORMATION_TEXTURE,
                                   SCENE_SPRITE_STYLE[i], SCENE_SPRITE_COLOR[i], 2, 2.0f, -0.2f, 0.04f);
            }
            SCENE_START_EFFECT(SCENE_FORMATION_EFFECT, 21, 0, 0, 0, 0, 0, 0, 0.5f, 0.5f, 0.5f);
        }
        if (!D_006A3BC4 && (s16)++SCENE_FORMATION_FRAME >= 60)
            SCENE_STATE = 16;
        break;
    case 16:
        storm();
        break;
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
            func_002D02E8(SCENE_FORMATION_SOUND, 30, 32, 256);
            SCENE_RESET_SPRITES();
            formationCenter[0] = formationCenter[1] = formationCenter[2] = 0;
            formationCenter[3] = 1;
            SCENE_SET_CENTER(formationCenter, 0);
#ifdef SCENE_SHORT_OPENING
            for (i = 0; i < SCENE_ACTOR_COUNT; i++) {
#ifdef SCENE_MODEL_PARTS
                SCENE_TARGETS[i].scaledRadius = SCENE_TARGETS[i].radius * 0.5f;
#else
                SCENE_TARGETS[i].scaledRadius = SCENE_TARGETS[i].radius * (1.0f / 3.0f);
#endif
            }
            SCENE_PREPARE_ACTORS(SCENE_PARTY, 3);
            SCENE_PREPARE_ACTORS(SCENE_TARGETS, SCENE_ACTOR_COUNT);
            SCENE_START_EFFECT(SCENE_BURST_BASE, 0, formationCenter[0], -410, formationCenter[2], 0, 5461, 0,
                               0.051f, 0.051f, 0.051f);
#else
            resetParticle(SCENE_BURST_A);
            resetParticle(SCENE_BURST_B);
            resetParticle(SCENE_FORMATION_PARTICLES);
#endif
            SCENE_START_SCRIPT(SCENE_BURST_SCRIPT);
            centerEffect(SCENE_FORMATION_EFFECT, 21, 0.5f);
            SCENE_SELECT_VIEW(1);
            SCENE_TARGET_CIRCLE(SCENE_TARGETS, SCENE_ACTOR_COUNT, formationCenter, 0, 0, 10.0f);
        }
        if (D_006A3BC4)
            break;
        if (!SCENE_BURST_FRAME) {
#ifndef SCENE_SHORT_OPENING
            op_oef2_se_on(SCENE_BURST_SOUND, 64, 256);
#endif
            func_0014D3F0(7, 2, SCENE_MOTION_RESOURCE);
        }
#ifdef SCENE_SHORT_OPENING
        if (SCENE_BURST_FRAME == 5)
            op_oef2_se_on(SCENE_BURST_SOUND, 64, 256);
#endif
        if (SCENE_BURST_FRAME == delay) {
            func_002DD0B0(SCENE_BURST_POSITIONS[0], formationCenter);
            func_002DD0B0(SCENE_BURST_POSITIONS[1], formationCenter);
            SCENE_BURST_POSITIONS[0][1] -= 2000;
            SCENE_START_SPRITE(SCENE_SPRITES, SCENE_BURST_POSITIONS, 2, 15, 0, 0, SCENE_BURST_TEXTURE,
                               0x40808ca0, 0x02000000, 4, 5.6f, -0.4f, 0.08f);
        }
        frame = (s16)SCENE_BURST_FRAME;
        if (frame >= delay + 15 && frame < delay + 30) {
            scale = (1.0f - (frame - delay - 15) / 15.0f) * 5.0f;
            SCENE_SET_LAYER_SCALE(SCENE_GET_LAYER(0), 1, 1, scale, scale);
        } else if (frame >= delay + 55) {
            scale = 1.0f - (frame / 150);
            SCENE_SET_LAYER_SCALE(SCENE_GET_LAYER(0), 1, 1, scale, scale);
            if (FFXGetLang() != 1) {
                if (!SCENE_BURST_DELAY && (s16)SCENE_BURST_SHOTS > 0) {
                    SCENE_BURST_DELAY = (int)(((func_001ACED8() - 1.0f) * 10.0f + 20.0f) / SCENE_ACTOR_COUNT);
                    func_001C5E90(SCENE_CHARACTER,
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
        break;
    }
    case 23:
        sparks();
        break;
    /* Finish the actor animations and fade the effect layer. */
    case 24: {
        float offset[4], matrix[4][4], right[4], left[4], scale;
        int i, j;
        if (!SCENE_FINALE_STARTED) {
            SCENE_FINALE_STARTED = 1;
            SCENE_SELECT_VIEW(0);
            func_002DD0B0(formationCenter, SCENE_ORIGINAL_CENTER);
            for (i = 0; i < 3; i++) {
                SCENE_PARTY[i].transform.position = SCENE_FORMATION_ORIGIN.position;
                SCENE_PARTY[i].yaw = SCENE_PARTY[0].yaw;
            }
            offset[0] = 9.5f;
            offset[1] = 0;
            offset[2] = 10.5f;
            offset[3] = 1;
            func_0026BE48(matrix, 0x4000 - SCENE_PARTY[0].yaw);
            func_002DCE08(offset, matrix, offset);
            SCENE_PARTY[1].transform.coordinates[0] += offset[0];
            SCENE_PARTY[1].transform.coordinates[2] += offset[2];
            SCENE_SHOW_ACTOR(&SCENE_PARTY[1], 1);
            SCENE_SET_MOTION(&SCENE_PARTY[1], 200);
            SCENE_SET_CENTER(formationCenter, SCENE_PARTY[0].yaw);
            SCENE_START_SCRIPT(SCENE_FINALE_SCRIPT);
        }
        if (D_006A3BC4)
            break;
        if (SCENE_FINALE_FRAME == 0) {
            op_oef2_se_on(SCENE_FINALE_SOUND, 64, 256);
            func_0014D3F0(7, 3, SCENE_MOTION_RESOURCE);
        }
        for (i = 0; i < 3; i++) {
            Actor *actor = &SCENE_PARTY[i];
            if (i != 1 && SCENE_FINALE_FRAME == 40) {
                SCENE_SHOW_ACTOR(actor, 1);
                SCENE_SET_MOTION(actor, 200);
            }
            if (actor->motion != 200)
                continue;
            if (i == 0 && actor->frame == 17) {
                SCENE_START_EFFECT(SCENE_FINALE_EFFECT_A, 11, actor->transform.coordinates[0],
                                   actor->transform.coordinates[1] - 0.1f, actor->transform.coordinates[2], 0,
                                   0, 0, 0.17f, 0.17f, 0.17f);
                SCENE_FADE_FRAME = 0;
            } else if (i == 2 && actor->frame == 84) {
                func_00107428(actor->model, 28, 0, right);
                func_00107428(actor->model, 17, 0, left);
                for (j = 0; j < 3; j++)
                    right[j] = (right[j] + left[j]) * 0.5f;
                SCENE_START_EFFECT(SCENE_FINALE_EFFECT_B, 19, right[0], right[1], right[2], 0, 0, 0, 0.1f,
                                   0.1f, 0.1f);
            } else if (actor->frame == actor->endFrame) {
                SCENE_SET_MOTION(actor, 201);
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
        break;
    }
    case 100:
        func_002B2F18(SCENE_SOUND_HANDLE);
        yiRenderEnable(1);
        yiRenderEnable(4);
        yiRenderEnable(16);
        func_00173650(SCENE_BACK_COLOR);
        SCENE_APPLY_ACTORS(SCENE_PARTY, 3);
        SCENE_APPLY_ACTORS(SCENE_TARGETS, SCENE_ACTOR_COUNT);
        SCENE_RESET_ACTOR(SCENE_PARTY, 0);
        SCENE_RESET_VIEW(0);
        MsEffectTerminate(SCENE_CHARACTER);
        break;
    }
    if (!D_006A3BC4) {
        SCENE_UPDATE_SCENE();
        for (i = 0; i < 3; i++)
            SCENE_PARTY[i].frame++;
        for (i = 0; i < SCENE_ACTOR_COUNT; i++)
            SCENE_TARGETS[i].frame++;
        SCENE_UPDATE_PARTICLES();
    }
    SCENE_DRAW_ACTORS(SCENE_PARTY, 3);
    SCENE_DRAW_ACTORS(SCENE_TARGETS, SCENE_ACTOR_COUNT);
    if (SCENE_SECONDARY_ENABLED)
        SCENE_DRAW_SECONDARY();
    return 0;
}
