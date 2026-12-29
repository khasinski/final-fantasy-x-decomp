#define PARTICLE_SCENE ParticleScene9607
#define MODEL_ID 8
#define ROTATION -0.08726647f
#define HORIZONTAL_SPEED 0.12f
#define VERTICAL_SPEED -6.0f
#define VERTICAL_JITTER 1.0f
#define EMIT_PARTICLES hellfire_slab_emitter_throw_step
#define EFFECT g_scene_work
#define RESOURCES g_particle_mgr
#define OBJECTS g_targets
#define INIT_MODEL particle_mgr_start
#define MODEL_UPDATE particle_model_inv_cam_mtx
#define INIT_COLOR effect_color_flash_start
#define SET_OBJECT effect_target_set_damage_motion
#define INIT_BURST effect_zoom_blur_start
#include "group11/09351_hellfire/model_particles_emit.inc.c"
