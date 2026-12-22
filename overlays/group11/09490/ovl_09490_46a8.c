#include "p8_types.h"

/* Polymorphic 8-byte tail-call thunk shared across 24 containers (calls different targets). */
extern void func_01B03E00(float *);

void func_01B046A8(P8PObj *obj) {
    func_01B03E00(obj->trans.f);
}
