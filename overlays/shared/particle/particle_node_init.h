#ifndef FFX_PARTICLE_NODE_INIT_H
#define FFX_PARTICLE_NODE_INIT_H

#include "shared/ego/ego.h"

typedef struct ParticleNode ParticleNode;

struct ParticleNode {
    EgoClass *klass;
    ParticleNode *prev;
    ParticleNode *next;
    ParticleNode *tail;
    ParticleNode *head;
    ParticleNode *parent;
    u16 child_count;
    u8 flag1A;
    u8 flag1B;
    u32 pad1C;
    float f20;
    float f24;
    float f28;
    float f2C;
    struct {
        struct ParticlePath *path;
        u8 flag;
        u8 pad05[0x0B];
    } pathState;
    struct ParticlePathTiming *p40;
    void *p44;
    void *p48;
    void *p4C;
    void *pool;
    u8 flag54;
};

typedef struct {
    ParticleNode *node;
    ParticleNode *parent;
    void *p4C;
    void *p44;
    void *pool;
    void *p40;
    void *p48;
} ParticleNodeInit;

#endif
