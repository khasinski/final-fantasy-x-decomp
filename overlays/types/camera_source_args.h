#ifndef OVERLAYS_TYPES_ARG0CE8_H
#define OVERLAYS_TYPES_ARG0CE8_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef union Arg0CE8 {
    struct {
        union Arg0CE8 *obj;
        void *val;
    } arg;
    Obj0CE8 obj;
} Arg0CE8;

#endif
