#ifndef OVL_09086_EXTERNS_H
#define OVL_09086_EXTERNS_H

/* Shared extern declarations for overlay container 09086. */
struct EgoVec;
struct EgoIVec;
struct EgoStdMat;
struct EgoTaskTag;
struct EgoNode;
struct EgoBonePos;
struct EgoSumVec;
extern struct EgoVec g_ego_unit_scale;
extern struct EgoIVec g_root_rot;
extern struct EgoStdMat g_root_mat;
extern struct EgoTaskTag g_task_tag;
extern struct EgoNode g_effect_root;
extern struct EgoStdMat g_scene_origin_pos_mat;
extern struct EgoSumVec g_prop_pos;
extern struct EgoBonePos g_anima_bone_pos;
extern void fn_01b12760(void *);
extern struct EgoVec g_root_pos;
extern int g_camera_state;
extern struct EgoNode g_scene_root;
extern struct EgoStdMat g_prop_mat;

#endif /* OVL_09086_EXTERNS_H */
