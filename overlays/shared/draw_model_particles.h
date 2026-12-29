#ifndef FFX_DRAW_MODEL_PARTICLES_H
#define FFX_DRAW_MODEL_PARTICLES_H

#include "model_particle_mesh.h"

extern u8 MESH_MODEL_TABLE[];
extern MESH_SCENE *MESH_WORK;
extern void MESH_PREPARE(void);
extern MeshModelEntry *MESH_MODEL_ENTRY(void *, s32);
extern void sceVu0UnitMatrix(float *);
extern void MESH_ROTATE(float *, float *);
extern void sceVu0MulMatrix(float *, float *, float *);
extern void sceVu0ApplyMatrix(float *, float *, float *);
extern void sceVu0ScaleVectorXYZ(float *, float *, float);
extern void MESH_SCALE(float *, float);
extern void MESH_DRAW(MeshModel *, float *);

#endif
