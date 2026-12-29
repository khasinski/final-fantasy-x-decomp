#ifndef FFX_EGO_API_H
#define FFX_EGO_API_H

/* Shared prototypes for Ego runtime thunks and battle-effect helpers that are
 * not declared in task_and_control_init.h / visit.h / tgts.h. Each Ego thunk takes
 * a pointer to an argument block on the caller's stack. */

void EgoNode_attach(void *msg);
void EgoNode_detach(void *msg);
void EgoCtrl_init(void *msg);
void EgoTaskTag_init(void *msg);
void EgoVec_init(void *msg);
void EgoChrPos_init(void *msg);
void EgoChrAng_init(void *msg);
void EgoChrScl_init(void *msg);
void EgoStdMat_init(void *msg);
void EgoTask_init(void *msg);
void EgoTaskTag_push_back(void *msg);
void EgoListItm_unlink(void *msg);
void EgoVec_visit(void *msg);
void EgoTgts_init(void *msg);
void EgoThCst_init(void *msg);
void EgoChrPos2_init(void *msg);
void EgoBonePos_init(void *msg);
void EgoOptpos_init(void *msg);
void EgoRtPos_init(void *msg);
void EgoChr_play_motion_thunk(void *msg);
void EgoChr_check_motion_thunk(void *msg);
void EgoChr_get_center_pos_thunk(void *msg);
void EgoChr_play_motion_loop_thunk(void *msg);
void EgoChr_get_yaw16_to_pos_thunk(void *msg);
void EgoChr_start_lerp_offset_thunk(void *msg);
void EgoChr_face_pos_thunk(void *msg);
void EgoChr_get_optpos_thunk(void *msg);
void EgoChr_start_motion_move_thunk(void *msg);
void EgoChrDraw_init(void *msg);
void EgoChrDraw_mark_done(void *msg);
void EgoChrs_init(void *msg);
void EgoTgts64_init_random(void *msg);
void EgoMoveVec_init(void *msg);
void EgoMoveVec_rebind(void *msg);
void EgoOfsIVec_init(void *msg);
void EgoSpinAng_init(void *msg);

void ego_effect_start_task(void *eff);
void ego_effect_scene_task(void *task);
void ego_effect_start_task_clear_frame(void);
void ego_effect_start_task_reset_frame(void *eff);
void ego_group_effect_start(void *eff);
void ego_sync_camera_and_pause(void);
float ego_vec_angle_xz(void *v);

#endif /* FFX_EGO_API_H */
