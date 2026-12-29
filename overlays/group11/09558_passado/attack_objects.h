#ifndef FFX_09558_SCENE_H
#define FFX_09558_SCENE_H

#include "character_overlay.h"
#include "shared/ego/objects.h"
#include "shared/ego/character/tgts.h"

/* Objects of Passado: the caster glows and shoots needles at the target. */

/* Plays the motions of the caster; the scene writes `state` to start one. */
typedef struct {
    EgoTask task;
    u32 state;                  /* 0x18; 20000: finished */
    s32 timer;
    EgoChr *source;
    u8 pad24[12];
} Animation;

typedef struct {
    EgoTask task;
    u32 state;
    s32 timer;
    EgoStdMat transform;
    EgoVec origin, scale;
    EgoNdPart part;
} AttachedEffect;

/* One hit on the target. */
typedef struct {
    EgoTask task;
    u32 state;
    s32 timer;
    EgoStdMat transform;
    EgoStdMat *target;
    u8 pad174[12];
    EgoVec origin, scale;
    EgoNdPart part;
} SecondaryEffect;

typedef struct EffectBatch {
    EgoTask task;
    u32 state;
    s32 timer;
    s32 count;                  /* needles that are left */
    u8 pad24[0x0C];
    EgoStdMat transform;
    EgoStdMat *source;
    EgoStdMat *target;
    u8 pad188[0x08];
    EgoVec origin;
    EgoVec scale;
    EgoNdPart part;
    EgoChr *targetChr;
    EgoIVec *rotation;
    u8 pad2F8[0x08];
    MeshEffect meshes[5];
    SecondaryEffect secondary[5];
} EffectBatch;

enum { EMITTER_VOLLEYS = 1 };

typedef struct {
    EgoTask task;
    u32 state;
    s32 timer, count;
    EgoStdMat *source, *target;
    EgoChr *targetChr;
    EgoIVec *rotation;
    u8 pad34[12];
    EffectBatch batch[EMITTER_VOLLEYS];
} Emitter;

typedef struct {
    EgoTask task;
    u32 state;
    s32 frame, timer;
    u8 pad24[12];
    EgoTgts targets;
    EgoChr character;
    EgoVec origin, scale, targetOrigin, targetScale;
    EgoIVec rotation;
    EgoStdMat source, target;
    Animation animation;
    AttachedEffect attached;
    Emitter emitter;
    CharacterEffect model;
} EffectScene;

extern struct Oef2Hdr *g_effect_oef2;
extern s32 g_caster_id;
extern u8 g_target_ids;
extern EgoVec g_root_pos;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern ModelLight g_bg_light;
extern EgoSe g_start_se;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;
extern u8 g_glow_mdc_buf[];

void passado_needle_hit_task(EgoTaskCall *);
#ifdef FFX_EFFECT_JP
void passado_needle_hit_start(SecondaryEffect *, EgoStdMat *, EgoChr *, EgoIVec *);
#else
void passado_needle_hit_start(SecondaryEffect *, EgoStdMat *, EgoChr *, EgoIVec *, s32);
#endif
void passado_mindy_anim_task(EgoTaskCall *);
void passado_mindy_anim_start(Animation *, EgoChr *);
void passado_chr_glow_start(CharacterEffect *, EgoChr *, EgoStdMat *, MdcHdr *, s32);
void passado_muzzle_aura_task(EgoTaskCall *);
void passado_muzzle_aura_start(AttachedEffect *, EgoStdMat *);
void passado_volley_task(EgoTaskCall *);
void passado_volley_start(EffectBatch *, EgoStdMat *, EgoStdMat *, EgoChr *, EgoIVec *);
void passado_emitter_start(Emitter *, EgoStdMat *, EgoStdMat *, EgoChr *, EgoIVec *);

#endif
