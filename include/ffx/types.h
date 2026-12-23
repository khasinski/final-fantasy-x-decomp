#ifndef FFX_TYPES_H
#define FFX_TYPES_H

/* Shared structs/typedefs of the whole image. One definition per type; area-specific record types that no global or
 * prototype refers to stay in the w<N>.h of their area. The names describe the use; the ones without
 * evidence are marked where they are defined. */

#include "common.h"
#include "ffx/op_timed.h"
#include "ffx/op_runtime.h"
#include "ffx/model_draw_types.h"
#include "ffx/shape_animation.h"
#include "ffx/particle_slot.h"
#include "ffx/sif_command.h"

#include "ffx/types_core.h"
#include "ffx/types_chr.h"
#include "ffx/types_atel.h"
#include "ffx/types_task.h"
#include "ffx/types_battle.h"
#include "ffx/types_save.h"
#include "ffx/types_battle_scene.h"
#include "ffx/types_menu.h"
#include "ffx/types_abm.h"
#include "ffx/types_op.h"
#include "ffx/types_particle.h"
#include "ffx/types_platform.h"

#endif /* FFX_TYPES_H */
