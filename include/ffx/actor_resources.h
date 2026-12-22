#ifndef FFX_ACTOR_RESOURCES_H
#define FFX_ACTOR_RESOURCES_H

#include "common.h"

void AtelClearCameraMatrixFlag(void);
void Snd3dFootRequest(Snd3dWork *work, int b, int c);
int AtelGetInWater(void);
AtelSoundTable *AtelGetBinHdrSoundTable(ScrBlobQ *p);
void Atel_SetEventWaterFlag(int v);

#endif
