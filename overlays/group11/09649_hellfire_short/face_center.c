#include "common.h"

#include "group11/09351_hellfire/facing_vector.h"

extern int MsSetChrTargetDir(int id, int on, float f);
extern int effect_target_get_chr_id(int);
extern void effect_target_get_pos(int, void *, int);
extern void effect_get_map_center(void *);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);

#define SHARED_FN hellfire_face_map_center
#define SHARED_S1 effect_target_get_pos
#define SHARED_S2 effect_get_map_center
#define SHARED_S3 vec3_dir_to_pitch_yaw
#define SHARED_S4 effect_target_get_chr_id
#include "group11/09351_hellfire/hellfire_face_map_center.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
