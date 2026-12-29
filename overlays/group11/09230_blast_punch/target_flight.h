#ifndef FFX_09230_TARGET_FLIGHT_H
#define FFX_09230_TARGET_FLIGHT_H

#include "shared/ego/effect_scheduler.h"

/* What a flight goes to. */
enum {
    GO_TGT_POSITION, GO_TGT_BOTTOM, GO_TGT_OPTPOS, GO_TGT_CENTER, GO_TGT_TOP
};

/* Point that flies from `origin` straight to a character. */
typedef struct {
    EgoVec base;
    EgoFloat4 origin;           /* 0x30 */
    float direction[4];         /* 0x40 [3] is the way done so far */
    float speed;                /* 0x50 */
    float acceleration;         /* 0x54 */
    EgoNode *source;            /* 0x58 EgoChr */
    int index;                  /* 0x5C for GO_TGT_OPTPOS */
    u8 mode;                    /* 0x60 GO_TGT_* */
    u8 finished;                /* 0x61 */
} EgoGoTgt;

#endif
