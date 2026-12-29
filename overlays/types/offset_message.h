#ifndef OVERLAYS_TYPES_OFFSETMSG_H
#define OVERLAYS_TYPES_OFFSETMSG_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct { OffsetObj *obj; FlagObj *grp; LinkObj *link; } OffsetMsg;

#endif
