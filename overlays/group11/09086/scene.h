#ifndef FFX_ANIMA_SUMMON_SCENE_H
#define FFX_ANIMA_SUMMON_SCENE_H

#include "shared/ego/task_and_control_init.h"
#include "shared/character/character_node_init.h"

/* The camera task follows this work area at 0x01B05330. */
typedef struct AnimaScene {
    EgoVec offsetStep;                /* 0x000 */
    EgoVec offsetAcceleration;
    EgoIVec rotationStep;
    EgoVec positions[4];              /* 0x090 */
    EgoVec scales[4];
    EgoVec scaleSteps[4];
    EgoIVec rotations[4];
    EgoIVec rotationSteps[4];
    EgoStdMat transforms[4];          /* 0x450 */
    EgoOmd models[4];                 /* 0x990 */
    EgoVec actorPosition;             /* 0xA30 */
    EgoVec actorScale;
    EgoStdMat actorTransform;
    EgoNdPart actorParticles;         /* 0xBE0 */
    EgoNdPart eventParticles;
    EgoStdMat eventTransform;
    EgoVec eventPosition;             /* 0xF30 */
    EgoVec eventScale;
    u8 padF90[0x2B60 - 0xF90];
    EgoTask task;                     /* 0x2B60 */
    u32 state;
    float time, timer;
    s32 index, frames;
} AnimaScene;

extern struct Oef2Hdr *g_effect_oef2, *g_model_se_oef2;
extern struct HeapMgr g_particle_heap_mgr;
extern struct HeapCfg *g_particle_cfg;
extern EgoNode g_scene_root;
extern EgoStdMat g_prop_mat;
extern EgoFloat4 g_anima_start_pos;
extern EgoIVec g_anima_rot;
extern EgoChr g_ego_chrs[2];
extern EgoVec g_prop_pos_offset;
extern EgoIVec g_prop_rot;
extern EgoVec g_anima_pos, g_anima_scale;

void anima_summon_event_scene_task(EgoTaskCall *);
void anima_summon_event_scene_start(AnimaScene *);

#if defined(__R5900__)
typedef char AnimaSceneLayout[
    sizeof(EgoChr) == 0xA0 &&
    offsetof(AnimaScene, transforms) == 0x450 &&
    offsetof(AnimaScene, models) == 0x990 &&
    offsetof(AnimaScene, actorPosition) == 0xA30 &&
    offsetof(AnimaScene, eventPosition) == 0xF30 &&
    offsetof(AnimaScene, task) == 0x2B60 &&
    offsetof(AnimaScene, state) == 0x2B78 &&
    sizeof(AnimaScene) == 0x2B90 ? 1 : -1];
#endif

#endif
