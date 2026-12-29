#ifndef FFX_OP_RUNTIME_H
#define FFX_OP_RUNTIME_H

#include "common.h"

/* g_OpRuntimeState is cleared as a single 0xa0-byte block during OP initialization.
 * DEBT(NAME): primary and mirror describe the two dispatcher paths. */
typedef struct OpRuntimeState {
    u8 pauseMasks[2];           /* updates pause when the masks overlap */
    u8 pad02[0xA];
    s8 b0C;
    s8 userNameMatch;           /* seven-byte prefix checked against g_OpUserNameYonishi */
    u8 pad0E[2];
    s8 mirror;
    s8 b11;                     /* reset by overlay initialization */
    u8 pad12[2];
    s8 primary;
    s8 fileReadEnabled;         /* op_file_read does nothing without it */
    u8 pad16[2];
    int cameraHandle;
    s32 showTestText;
    u8 pad20[0x1F];
    s8 debugControls;           /* the pad controls the effects, the debug menu is off */
    u8 pad40[4];
    u8 effectViewer;            /* the program is one of the effect viewers */
    u8 pad45[0x5B];
} OpRuntimeState;

extern OpRuntimeState g_OpRuntimeState;

#endif
