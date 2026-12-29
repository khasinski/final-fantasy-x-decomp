#include "shared/target/target_list_scene.h"

float Ch_GetFixHeight(struct Chr *);
float Ch_GetThicknessBtl(struct Chr *);

float effect_target_get_height(int i)
{
    return Ch_GetFixHeight(effect_target_get_handle(i));
}

float effect_target_get_thickness(int i)
{
    return Ch_GetThicknessBtl(effect_target_get_handle(i));
}
