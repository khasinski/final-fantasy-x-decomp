#ifndef ATEL_NATIVE_TABLE_H
#define ATEL_NATIVE_TABLE_H

#include "ffx/types.h"

/* AtelCallNative, AtelPollNative and AtelCallNativeWithResult use separate
 * callback slots. Many EE handlers omit unused trailing arguments. Cast
 * only when storing a callback, leaving its actual prototype intact. */
#define ATEL_INT(fn)         { 0, 0, 0, (AtelIntResult)(fn) }
#define ATEL_FLOAT(fn)       { 0, 0, (AtelFloatResult)(fn), 0 }
#define ATEL_WAIT(fn)        { (AtelInvoke)(fn), (AtelPoll)fn##_Poll, 0, 0 }
#define ATEL_WAIT_RESULT(fn) { (AtelInvoke)(fn), (AtelPoll)fn##_Poll, 0, (AtelIntResult)fn##_Result }

typedef int AtelIntHandler(Actor *, AtelOpState *, ScriptCtx *);
typedef float AtelFloatHandler(Actor *, AtelOpState *, ScriptCtx *);

#endif
