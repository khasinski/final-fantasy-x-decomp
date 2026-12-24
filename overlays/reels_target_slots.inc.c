/* Reads the targets of each script and stores them as indices of the scene. */
void reels_overdrive_build_target_slots(void)
{
    s32 target_count;
    s32 script_index;
    ReelsScene *scene = g_scene;
    s32 sceneTargets = g_target_count;
    FlightSlot *slot = scene->slots;
    s32 count = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        u8 *targets = MsGetTargetListWakka(g_effect_id, &target_count, i, &script_index);
        if (script_index != 0) {
            s32 j;
            slot->scriptIndex = script_index;
            slot->count = target_count;
            for (j = 0; j < target_count; j++) {
                s32 k;
                for (k = 0; k < sceneTargets; k++) {
                    if (targets[j] == effect_target_get_chr_id(k)) {
                        slot->targets[j] = k;
                        break;
                    }
                }
            }
            count++;
            slot++;
        }
    }

    scene->count = count;
}
