#ifndef FFX_IXION_SCENE_H
#define FFX_IXION_SCENE_H

#include "shared/ego/ego.h"
#include "tasks.h"
#include "shared/ego/character/effect_character.h"
#include "shared/task/scene_translation.h"

extern ComponentTransformNode g_root_mat;
extern EgoNode g_effect_root;
extern EgoChr g_target_ego_chr;
extern SceneTranslation g_offset_positions[4];
extern ComponentTransformNode g_scene_mats[12];
void ixion_summon_camera_task(EgoTaskCall *);
void ixion_summon_scene_task(EgoTaskCall *);
void ixion_summon_camera_start(IxionCamera *);
void ixion_summon_scene_start(IxionAction *);

#endif
