#ifndef OVERLAYS_TYPES_OVL9141S3_H
#define OVERLAYS_TYPES_OVL9141S3_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x30];
    u8 b30;             /* 0x30 */
} Ovl9141S3;

#endif
