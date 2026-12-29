#ifndef FFX_09194_ENERGY_RAY_H
#define FFX_09194_ENERGY_RAY_H

#include "energy_ray_beam.h"
#include "energy_ray_vector_node.h"
#include "shared/ego/transform_node_init.h"
#include "shared/ego/math/look_ang.h"

/* EgoChrMat uses character scale in thousandths. Its visit message
 * carries the same two bytes as the other short node visits. */
typedef struct {
    EgoStdMat *node;
    u8 done;
    u8 mark;
} EgoChrMatVisit;

/* EgoCamera.flags */
enum {
    EGO_CAMERA_TARGET = 1,        /* the task sets the eye; look at `target` or `fixedTarget`, not at `transform` */
    EGO_CAMERA_FIXED_TARGET = 2   /* at `fixedTarget` */
};

/* g_camera at 01B00D10 ends where g_caster_ground_pos begins (01B00F80). */
typedef struct {
    EgoVec eye;
    EgoStdMat transform;          /* 0x030 */
    EgoVec position;              /* 0x180 */
    EgoVec scale;                 /* 0x1B0 */
    EgoIVec rotation;             /* 0x1E0 */
    EgoVec offset;                /* 0x210 of the eye in the space of `transform` */
    EgoVec *target;               /* 0x240 */
    u8 pad244[0x0C];
    EgoFloat4 fixedTarget;        /* 0x250 */
    int id;                       /* 0x260 of the battle camera */
    u8 flags;
} EgoCamera;

typedef struct {
    EgoCamera *obj;
    EgoNode *parent;
} EgoCameraInit;

#if defined(__R5900__)
typedef char EnergyRayCameraLayout[
    sizeof(EgoChrMatVisit) == 8 && offsetof(EgoChrMatVisit, mark) == 5 &&
    sizeof(EgoCameraInit) == 8 && sizeof(EgoCamera) == 0x270 &&
    offsetof(EgoCamera, transform.parent) == 0x15C &&
    offsetof(EgoCamera, position.v.x) == 0x1A0 &&
    offsetof(EgoCamera, scale.v.w) == 0x1DC &&
    offsetof(EgoCamera, rotation.v.x) == 0x200 &&
    offsetof(EgoCamera, offset.v.z) == 0x238 &&
    offsetof(EgoCamera, target) == 0x240 &&
    offsetof(EgoCamera, flags) == 0x264 ? 1 : -1];
#endif

/* The constructor treats the ring buffer base as a byte-addressed uptr
 * (used with stride arithmetic by TrailRing) and takes typed transform pointers.
 * The update and draw callbacks view this same layout through TrailAttachment. */
typedef struct {
    EgoNode node;
    uptr buf;
    s16 max;
    u16 stride, head, count, tail;
    u8 pad2A[6];
    float samples[10][4];
    float direction[4];
    EgoStdMat *root;
    EgoStdMat *tip;
    float elapsedSquared;
    float elapsed;
    u16 sampleCount, recording;
    EgoChr *character;
    u32 mode;
    s32 hit;
    MdcHdr *collision;
} EgoLzrMv;

/* This scene and the shared beam constructor use the two-matrix variant. */
typedef EnergyRayLongBeam EnergyRayBeam;

typedef struct EnergyRayScene {
    EgoTask task;
    float time;
    u8 state;
    u8 pad1D[3];
    EgoLookAng casterLook;      /* turns the caster towards the targets */
    EgoLookAng chargeLook;      /* turns `chargeRotation` */
    EgoVec chargeScale;         /* the particles at the beam origin */
    EgoIVec chargeRotation;
    EgoStdMat chargeTransform;
    EgoNdPart chargeParticle;
    EgoVec takeoffScale;        /* the particles on the ground below the caster */
    EgoStdMat takeoffTransform;
    EgoNdPart takeoffParticle;
    EgoFloat4 velocity;
    EnergyRayBeam beam;
} EnergyRayScene;

#if defined(_R5900) || defined(__R5900__)
typedef char EnergyRayLayout[
    sizeof(EgoLzrMv) == sizeof(TrailAttachment) &&
    offsetof(EgoLzrMv, root) == offsetof(TrailAttachment, root) &&
    offsetof(EgoLzrMv, collision) == offsetof(TrailAttachment, collision) &&
    offsetof(EnergyRayScene, velocity) == 0x610 &&
    offsetof(EnergyRayScene, beam) == 0x620 &&
    offsetof(EnergyRayBeam, emitter) == 0x430 &&
    offsetof(EnergyRayBeam, emitter.samples) == 0x460 &&
    offsetof(EnergyRayBeam, laser) == 0x540 &&
    offsetof(EnergyRayBeam, laser.gapOpacity) == 0xE78 &&
    offsetof(EnergyRayBeam, hitScale) == 0xEA0 &&
    offsetof(EnergyRayBeam, hitMats) == 0x1080 &&
    offsetof(EnergyRayBeam, hitParts) == 0x1DA0 &&
    offsetof(EnergyRayBeam, hitPos) == 0x27A0 &&
    offsetof(EnergyRayBeam, spin) == 0x2C80 &&
    offsetof(EnergyRayBeam, time) == 0x2CA0 ? 1 : -1];
#endif

void energy_ray_scene_start(EnergyRayScene *);
void energy_ray_scene_task(EgoTaskCall *);
void energy_ray_camera_task(EgoTaskCall *);

#endif
