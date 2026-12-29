#ifndef FFX_PARTICLE_DRAW_SETUP_H
#define FFX_PARTICLE_DRAW_SETUP_H

#include "model_particle_mesh.h"

typedef struct {
    float matrix[4][4];
    u8 pad40[0x106];
    u8 active;
} ParticleMeshTransform;

extern void *Sg_PacketGetPtr(void);
extern void sceVu0MulMatrix(void *, void *, void *);

static inline void InitParticleDraw(OverlayDraw *draw)
{
    draw->flags = 0x20C;
    draw->packetStart = Sg_PacketGetPtr();
    draw->alphaMode = 0;
    draw->alphaFix = 128;
    draw->unused0A = 0;
    draw->textureOffset = 0;
    draw->paletteOffset = 0;
    draw->u = 0;
    draw->v = 0;
    draw->red = 76;
    draw->green = 76;
    draw->blue = 76;
    draw->alpha = 128;
    draw->specularRed = 0;
    draw->specularGreen = 0;
    draw->specularBlue = 0;
    draw->specularAlpha = 0;
    draw->matrix = 0;
    draw->clearPacket = 0.0f;
    draw->clearPoints = 0.0f;
    draw->clear3C = 0.0f;
    draw->otIndex = 0;
    draw->depthBias = 0;
    draw->clear44 = 0.0f;
    draw->clear48 = 0.0f;
}

#endif
