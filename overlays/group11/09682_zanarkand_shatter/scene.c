/* Effect 09682: one particle effect at a fixed place of the map; it has no targets and no battle command uses it.
 * This file sets up the scene and runs its short script: after 20 frames the script starts the particle through
 * shatter.c, and 80 frames later it stops. The effect ends when the script and the particle are both done. */
#define SPAWN_SCENE_INIT znkd_shatter_scene_init
#define SPAWN_SCENE_SCRIPT_TASK znkd_shatter_script_task
#define SPAWN_SCENE_PARTICLES_TASK znkd_shatter_particles_task
#define SPAWN_SCENE_WORK_INIT znkd_shatter_work_init
#define SPAWN_SCENE_CLEANUP znkd_shatter_cleanup_stub
#define SPAWN_SCENE_WORK ParticleSpawnScene
#include "shared/particle/particle_spawn_scene.inc.c"
