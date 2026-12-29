#ifndef FFX_W3_H

#define FFX_W3_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

/* Constructors and lookups use the same IDs in RcbgObject.id. */
enum {
    RCBG_OBJ_FP_TEXTURE = 0x20006, /* rcbgFpTrxTexNew */
    RCBG_OBJ_FP_CONTROLLER = 0x20008 /* shared by maps 97, 173, 565 and 566 */
};

/* The background and its current scene, or 0. The game tests g_pMainWork and the background again at every use. */
#define RCBG_PRE() (g_pMainWork != 0 ? g_pMainWork->core : 0)
#define RCBG_SCENE() (RCBG_PRE() != 0 ? RCBG_PRE()->pool : 0)

#endif
