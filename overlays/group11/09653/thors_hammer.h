#ifndef FFX_09653_THORS_HAMMER_H
#define FFX_09653_THORS_HAMMER_H

#ifndef TARGET_GROUP_HEIGHT_OFFSET
#define TARGET_GROUP_HEIGHT_OFFSET
#endif
#include "target_group.h"
#include "ego_objects.h"

/* Objects of the short version of Thor's Hammer. */

struct Pool;

/* Lightning along the arcs. */
typedef struct {
    EgoTask task;
    u32 state;
    u8 pad1C[0x2C];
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
    int stateFrames;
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

extern struct Oef2Hdr *D_01B00848;
extern s32 D_01B00850[2];               /* bones of the hands */
extern ParticlePathTiming D_01B00860;
extern ParticlePathTiming D_01B008B0;
extern int D_01B0090C;                  /* battle id of the caster */
extern EgoVec D_01B00A30;               /* origin */
extern EgoVec D_01B00A60;               /* scale 1 */
extern EgoStdMat D_01B00AC0;            /* world */
extern EgoNode D_01B00D00;
extern EgoNode D_01B00D20;
extern EgoNode D_01B00D40;
extern EgoNode D_01B00D60;
extern struct Pool D_01B00D80;
extern struct Pool D_01B01FE0;
extern ParticleNode D_01B05130;
extern ParticleNode D_01B05190;
extern LinkedEffectNode D_01B051F0[2];
extern ParticleTracker D_01B05290[2];   /* 0: lightning, 1: camera */
extern TargetGroup D_01B05450;
extern EgoBoneMat D_01B06BE0;
extern ModelLight D_01B06D40;
extern EgoVec D_01B06E00;               /* center of the targets */
extern BlurNode D_01B06E40;
extern ColorTransition D_01B06F40;
extern EgoChr D_01B07000;               /* summoner */
extern EgoChr D_01B070A0;               /* caster */
extern SceneTranslation D_01B07140;     /* hammer */
extern SceneTranslation D_01B07190[3];  /* point at a bone; target and eye of the camera */
extern EgoVec D_01B07280[10];           /* positions and scales; 4: caster, 9: camera */
extern EgoIVec D_01B07760[2];           /* rotation of the caster and of the camera */
extern EgoStdMat D_01B077C0[8];         /* 6: caster, 7: camera */
extern EgoNdPart D_01B08CC0[6];
extern EgoSe D_01B09B30[3];
extern ShortHits D_01B09BD8;
extern ShortCaster D_01B09DD0;
extern ShortArcs D_01B09E08;
extern ShortCamera D_01B09E50;
extern struct HeapMgr D_01B1B6F0;
extern EgoPartRes *D_01B1B71C;

extern void thors_hammer_short_caster_start(ShortCaster *, EgoChr *);
extern void thors_hammer_short_hits_start(ShortHits *, TargetGroup *);
extern void thors_hammer_short_arcs_start(ShortArcs *, ParticleNode *, ParticleNode *, LinkedEffectNode *,
                                          LinkedEffectNode *, ParticleTracker *);

#endif
