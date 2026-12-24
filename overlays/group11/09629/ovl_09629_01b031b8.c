#include "common.h"
#include "ovl_resident.h"

typedef struct { u16 a, b, c, d; } Entry8;

extern u8 draws_sword_fp_enable_task[];
extern u8 g_task_tag[];
extern Entry8 g_fp_id_pairs[];
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);

static __inline__ void call_d050(void *a, void *b, void *c) { void *m[3]; m[0] = a; m[1] = b; m[2] = c; EgoTask_init(m); }
static __inline__ void call_d458(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; EgoTaskTag_push_back(m); }

void draws_sword_fp_enable_start(u8 *s0, int s1)
{
    call_d050(s0, draws_sword_fp_enable_task, s0);
    call_d458(g_task_tag, s0);
    pppFpIDon(g_fp_id_pairs[s1].a);
    *(int *)(s0 + 0x3C) = s1;
    *(int *)(s0 + 0x18) = 0;
}
