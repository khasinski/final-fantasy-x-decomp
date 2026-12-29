#ifndef OVERLAYS_TYPES_LINKMSG_H
#define OVERLAYS_TYPES_LINKMSG_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct { LinkObj *obj; FlagObj *grp; void *a; void *b; void *c; } LinkMsg;

#endif
