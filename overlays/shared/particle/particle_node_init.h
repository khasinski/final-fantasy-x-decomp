#ifndef FFX_PARTICLE_NODE_INIT_H
#define FFX_PARTICLE_NODE_INIT_H

#include "shared/ego/ego.h"

/* ParticleNode.flags */
#define EGO_TH_START_PATH 1 /* start a path at the next visit */

typedef struct ParticleNode ParticleNode;

/* EgoThCst, the emitter of homing paths */
struct ParticleNode {
    EgoClass *klass;
    ParticleNode *prev;
    ParticleNode *next;
    ParticleNode *tail;
    ParticleNode *head;
    ParticleNode *parent;
    u16 child_count;
    u8 mark;
    u8 flag1B;
    u32 pad1C;
    float tintR;
    float tintG;
    float tintB;
    float tintA;
    struct {
        struct ParticlePath *path;
        u8 flag;
        u8 pad05[0x0B];
    } pathState;
    struct ParticlePathTiming *timing;
    void *origin;       /* EgoVec */
    void *transform;    /* EgoBoneMat or EgoStdMat */
    void *target;       /* LinkedEffectNode */
    void *pool;
    u8 flags;
};

typedef struct {
    ParticleNode *node;
    ParticleNode *parent;
    void *target;
    void *origin;
    void *pool;
    void *timing;
    void *transform;
} ParticleNodeInit;

#endif
