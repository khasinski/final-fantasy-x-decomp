#ifndef FFX_GUIDE_ACTOR_H
#define FFX_GUIDE_ACTOR_H

typedef struct GuideMapActorInfo {
    int id;
    int flags;
    float x, y, z;
    float dir;
} GuideMapActorInfo;

void AtelGetActorStartPos(int id, float *x, float *y, float *z);
void AtelGetActorEndPos(int id, float *x, float *y, float *z);
float AtelGetGuideMapAngEx(int mapIndex);
int AtelGetGuideMapActorInfo(int idx, GuideMapActorInfo *out);
int AtelGetGideMapActorInfo(int idx, GuideMapActorInfo *out);

#endif
