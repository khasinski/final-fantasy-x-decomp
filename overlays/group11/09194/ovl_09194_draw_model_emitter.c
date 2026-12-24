#define MODEL_EMITTER_DRAW model_emitter_draw
#define VISIT_ATTACHMENT EgoStdMat_visit_thunk
#define VISIT_TRAIL EgoLzrMv_visit
#define QUERY_TRAIL EgoRing_get_spans
#define UPDATE_EMITTER EgoLzr_draw_gap_trail
#define ROTATIONS g_ego_rot_mtx_funcs
#include "../../draw_model_emitter.inc.c"
