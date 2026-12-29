#ifndef OVL_QWORD_H
#define OVL_QWORD_H

#include "common.h"

typedef union {
    u_long128 q;
    unsigned long d[2];
    u32 w[4];
    float f[4];
} Qword;

#endif /* OVL_QWORD_H */
