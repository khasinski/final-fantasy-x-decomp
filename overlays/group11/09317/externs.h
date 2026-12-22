#ifndef OVL_09317_EXTERNS_H
#define OVL_09317_EXTERNS_H

#include "ego.h"

typedef struct {
    EgoTask task;
    s32 state18;
    u8 pad1C[0x14];
    s32 w30;
    void *p34;
} SceneTask09317;

extern EgoTaskTag D_01B00990;
extern void func_01B0DA80(EgoTaskInit *);
extern void func_01B0DE88(EgoTaskArg *);

#endif /* OVL_09317_EXTERNS_H */
