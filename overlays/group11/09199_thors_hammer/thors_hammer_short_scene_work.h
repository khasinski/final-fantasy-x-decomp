#ifndef FFX_09653_THORS_HAMMER_H
#define FFX_09653_THORS_HAMMER_H

#ifndef TARGET_GROUP_HEIGHT_OFFSET
#define TARGET_GROUP_HEIGHT_OFFSET
#endif
#include "shared/ego/character/target_group.h"
#include "shared/ego/objects.h"

/* Objects of the short version of Thor's Hammer. */

struct Pool;

/* Lightning along the arcs. */
typedef struct {
    EgoTask task;
    u32 state;
    LinkedEffectNode *firstTarget;
    LinkedEffectNode *lastTarget;   /* 0x20 */
    ParticleNode *arc;
    ParticleNode *thinArcs;
    ParticleTracker *tracker;       /* 0x2C head of the lightning */
    u8 pad30[0x0C];
    int totalFrames;                /* 0x3C */
    int stateFrames;                /* 0x40 */
    u8 pad44[4];
} ShortArcs;

typedef struct {
    EgoTask task;
    u32 state;
    u8 pad1C[0x18];
    int totalFrames;            /* 0x34 */
    int stateFrames;            /* 0x38 */
} ShortCamera;

/* Tasks of the caster and of the hits. */
typedef struct {
    EgoTask task;
    u32 state;
    EgoChr *chr;
    u8 pad20[0x0C];
    int stateFrames;            /* 0x2C */
    int frames;                 /* 0x30 */
} ShortCaster;

typedef struct {
    EgoTask task;
    u32 state;
    TargetGroup *targets;
    u8 pad20[0x0C];
    int stateFrames;            /* 0x2C */
    int frames;                 /* 0x30 */
    int pending;                /* 0x34 targets that still have to land, one bit each */
    EgoSe sounds[8];
} ShortHits;

extern void EgoChr_play_motion_thunk(void *);

static __inline__ void ego_chr_play_motion_thunk(EgoChr *chr, int motion)
{
    struct { EgoChr *chr; int motion; } m;
    m.chr = chr;
    m.motion = motion;
    EgoChr_play_motion_thunk(&m);
}

extern EgoTaskTag g_task_tag;
extern struct Oef2Hdr *g_effect_oef2;
extern s32 g_caster_part_bones[2];               /* bones of the hands */
extern ParticlePathTiming g_main_arc_path_params;
extern ParticlePathTiming g_extra_arc_path_params;
extern int g_caster_id;                  /* battle id of the caster */
extern EgoVec g_root_pos;               /* origin */
extern EgoVec g_ego_unit_scale;               /* scale 1 */
extern EgoStdMat g_root_mat;            /* world */
extern EgoNode g_scene_root;
extern EgoNode g_precam_scene_root;
extern EgoNode g_effect_root;
extern EgoNode g_precam_effect_root;
extern struct Pool g_main_arc_pool;
extern struct Pool g_extra_arc_pool;
extern ParticleNode g_main_arc;
extern ParticleNode g_extra_arcs;
extern LinkedEffectNode g_arc_targets[2];
extern ParticleTracker g_arc_trackers[2];   /* 0: lightning, 1: camera */
extern TargetGroup g_target_group;
extern EgoBoneMat g_caster_bone_mat;
extern ModelLight g_bg_light;
extern EgoVec g_target_center;               /* center of the targets */
extern BlurNode g_screen_blur;
extern ColorTransition g_screen_flash;
extern EgoChr g_summoner_ego_chr;               /* summoner */
extern EgoChr g_caster_ego_chr;               /* caster */
extern SceneTranslation g_arc_origin_pos;     /* hammer */
extern SceneTranslation g_offset_positions[3];  /* point at a bone; target and eye of the camera */
extern EgoVec g_scene_vecs[10];           /* positions and scales; 4: caster, 9: camera */
extern EgoIVec g_scene_rots[2];           /* rotation of the caster and of the camera */
extern EgoStdMat g_scene_mats[8];         /* 6: caster, 7: camera */
extern EgoNdPart g_scene_parts[6];
extern EgoSe g_scene_ses[3];
extern ShortHits g_hits_task;
extern ShortCaster g_caster_task;
extern ShortArcs g_arcs_task;
extern ShortCamera g_camera_task;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern void thors_hammer_short_caster_start(ShortCaster *, EgoChr *);
extern void thors_hammer_short_hits_start(ShortHits *, TargetGroup *);
extern void thors_hammer_short_arcs_start(ShortArcs *, ParticleNode *, ParticleNode *, LinkedEffectNode *,
                                          LinkedEffectNode *, ParticleTracker *);

#endif
