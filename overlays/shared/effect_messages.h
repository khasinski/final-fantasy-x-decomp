#ifndef OVL_MSG_TYPES_H
#define OVL_MSG_TYPES_H

#include "common.h"

typedef struct {
    int w0;
    int count;
} OvlHdr;

typedef struct {
    void *a;
    void *b;
    void *c;
    void *d;
    void *e;
    void *f;
} Args6;

typedef struct {
    void *a;
    void *b;
    void *c;
    void *d;
    u8 e;
    u8 pad[3];
} Msg3550;

typedef struct {
    void *a;
    void *b;
    float c;
    float d;
} Msg7ab0;

typedef struct {
    void *a;
    void *b;
    float c;
} Msg79d0;

typedef struct {
    void *node;
    u8 dirty;
    u8 tick;
    u16 pad06;
    u32 pad08;
    u32 pad0C;
} CtxTick;

typedef struct {
    void *w00;
    void *w04;
    float f08;
    float f0C;
} ArgRotF;

typedef struct {
    void *p00;
} Arg4;

#endif /* OVL_MSG_TYPES_H */
