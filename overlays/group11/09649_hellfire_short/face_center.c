#include "common.h"

#include "group11/09351_hellfire/facing_vector.h"

extern int MsSetChrTargetDir(int id, int on, float f);
extern int effect_target_get_chr_id(int);
extern void effect_target_get_pos(int, void *, int);
extern void effect_get_map_center(void *);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);

#include "group11/09351_hellfire/hellfire_face_map_center.inc.c"
