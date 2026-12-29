#ifndef FFX_OP_TIMED_H
#define FFX_OP_TIMED_H

#include "common.h"

/* Each EE argument holds a pointer or a 32-bit value such as a slot or priority. */
typedef void (*OpTimedHandler)(void *firstValue, void *secondValue);

/* Registration returns a bank-local ID or -1. A zero count repeats until removal. */
s32 op_func_ot_set(OpTimedHandler fn, void *firstValue, void *secondValue, u16 count, s32 bank);
s32 op_func_before_ot_set(OpTimedHandler fn, void *firstValue, void *secondValue, u16 count);
s32 op_func_after_ot3d_set(OpTimedHandler fn, void *firstValue, void *secondValue, u16 count);
s32 op_func_before_wot_set(OpTimedHandler fn, void *firstValue, void *secondValue, u16 count);
s32 op_func_final_set(OpTimedHandler fn, void *firstValue, void *secondValue, u16 count);
void op_func_ot_free(u32 id, s32 bank);
void op_func_before_ot_free(u32 id);
void op_func_after_ot3d_free(u32 id);
void op_func_before_wot_free(u32 id);
void op_func_final_free(u32 id);

#endif
