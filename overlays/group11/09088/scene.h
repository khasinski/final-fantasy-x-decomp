#ifndef FFX_09088_SCENE_H
#define FFX_09088_SCENE_H

#include "common.h"
#include "ffx/script_slot.h"

struct Chr;

typedef struct {
    int a, b, c;
    int hits;
} TargetDamage;

typedef struct {
    int caster;
    int count;
    u8 *order;
    int mode;
    struct Chr *casterObj;
    u8 ids[32];
    /* Empty entries carry the integer sentinel -1. */
    union {
        struct Chr *objects[32];
        int handles[32];
    } byId;
    TargetDamage damage[5];
    int totalHits;
} SceneTargets;

enum {
    MOTION_SPEED = 0xFFFE,
    MOTION_SKIP = 0xFFFF,
    MOTION_END = -1,
    MOTION_WAIT = -2,
    MOTION_END_ALT = -3,
    MOTION_STOP = -4
};

typedef struct {
    u16 motion;
    s16 duration;
} MotionCommand;

typedef struct {
    MotionCommand *commands;
    int chr;
    int index;
    int finished;
    s16 wait;
    u16 elapsed;
} MotionSequence;

typedef struct {
    int op, arg;
} SoundCommand;

typedef struct {
    void *resource;
    SoundCommand *commands;
    int index;
    int wait;
    u16 flags;
} SoundSequence;

typedef struct {
    u8 pad00[0x10];
    u8 (*records)[32];
    int *values;
} SceneResource;

typedef int (*SceneCallback)(void);
typedef struct {
    u8 pad00[0x0C];
    SceneCallback update;
    SceneCallback draw;
} SceneDispatch;

extern SceneTargets D_01B00620;
extern SceneDispatch D_01B00000;
extern int D_01B02C40, D_01B02C44;

int effect_run_update_tasks(void);
int func_01B008D8(int);
void effect_save_screen_color_no_bg(void);
void effect_restore_screen_color_no_bg(void);
void effect_list_pool_init(void);
int effect_run_camera_tasks(void);
int effect_simple_single_particle_start(void);
void effect_targets_init_battle(int effect);
int effect_target_get_chr_id(int index);
struct Chr *effect_target_get_handle(int index);
struct Chr *effect_chr_get_handle(int id);
void effect_target_get_pos(int index, float *out, int mode);
void effect_motion_seq_set_speed_battle(MotionSequence *seq, int speed);
void effect_motion_seq_end_battle(MotionSequence *seq, int mode);
void effect_se_play_simple(void *resource, int index);

struct HeapCfg;

typedef struct PoolNode {
    struct PoolNode *prev;
    struct PoolNode *next;
    /* DEBT(TYPE): The payload shares its pointer type with the list cursor. */
    struct PoolNode *val;
} PoolNode;

typedef struct {
    /* The list header reuses a node. prev is the head, next the tail,
     * and val the iteration cursor. EE GCC relies on that aliasing. */
    PoolNode links;
    int count;
} ParticleList;

typedef struct {
    u8 pad00[0x1C];
    struct HeapCfg *cfg;
    ParticleList list;
} ParticleManager;

typedef struct SceneParticle {
    u8 pad00[0x50];
    float position[4];
    s32 angles[4];
    float scaleX;
    float scaleY;
    float scaleZ;
    float scaleW;
    float basisX[4];
    float basisY[4];
    float basisZ[4];
    u8 padB0[0x10];
    float rotation[4];
    float translation[4];
    float offset[4];
    float color[4];
    void (*onFrame)(struct SceneParticle *);
    void (*onTick)(struct SceneParticle *);
    ScriptSlotCallback *slotCallbacks;
    PartCallback *partCallbacks;
    SoundSequence *sound;
    s32 delay;
    s32 frame;
    s32 trigger;
    int chr;
    u16 flags;
    u8 mode;
} SceneParticle;

extern ParticleManager *g_PppCurrentHeapMgr;
void particle_mgr_init(ParticleManager *, void *, void *, int);
SceneParticle *particle_mgr_start(ParticleManager *, SceneParticle *, int, int, int, int, float);
void effect_list_init(ParticleList *);
int effect_list_push_back(ParticleList *, void *);
int effect_list_remove(ParticleList *, void *);
void effect_list_iter_next(ParticleList *);
void *effect_list_iter_get(ParticleList *);

#endif
