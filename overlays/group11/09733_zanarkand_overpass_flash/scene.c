/* Effect 09733: one particle part at a fixed place of a map; no battle command uses it. The init starts a short
 * effect script and the particle task. The script only starts the part, which flash_fade.c fades out over its
 * last 64 frames, and waits 260 frames. The effect ends when the script and the particles are finished. 09732 is
 * built the same way. */
#define SPAWN_SCENE_INIT overpass_expl2_scene_init
#define SPAWN_SCENE_SCRIPT_TASK overpass_expl2_script_task
#define SPAWN_SCENE_PARTICLES_TASK overpass_expl2_particles_task
#define SPAWN_SCENE_WORK_INIT overpass_expl2_work_init
#define SPAWN_SCENE_CLEANUP overpass_expl2_cleanup_stub
#define SPAWN_SCENE_WORK ParticleSpawnScene3
#include "shared/particle/particle_spawn_scene.inc.c"
