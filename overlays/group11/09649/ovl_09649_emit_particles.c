#define PARTICLE_SCENE ParticleScene9649
#define MODEL_ID 4
#define ROTATION -0.122173056f
#define HORIZONTAL_SPEED 0.05f
#define VERTICAL_SPEED -2.0f
#define VERTICAL_JITTER 0.5f
#define EMIT_PARTICLES func_01B02DB8
#define EFFECT D_01B0B1F8
#define RESOURCES D_01B0B130
#define OBJECTS D_01B008F0
#define INIT_MODEL particle_mgr_start
#define MODEL_UPDATE particle_model_inv_cam_mtx
#define INIT_COLOR effect_color_flash_start
#define SET_OBJECT effect_target_set_damage_motion
#define INIT_BURST effect_zoom_blur_start
#include "../../emit_model_particles.inc.c"
