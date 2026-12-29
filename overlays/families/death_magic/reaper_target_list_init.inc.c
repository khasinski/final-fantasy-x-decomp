/* One function shared by containers 09487, 09730; the includer declares the types and externs. */
int reaper_targets_init(ReaperTarget *target)
{
    int flag;
    int i;

    g_hit_target_count = g_target_count;
    g_hit_started_count = 1;
    i = 0;
    if (g_hit_target_count > 0) {
        int n;
        do {
            int id = g_target_ids[i];
            int a = g_effect_id;
            target->id = id;
            MsGetDamageStatus(a, id, &flag, 0, 0, 0, 0, 0);
            target->framesLeft = REAPER_FRAMES;
            target->damageFlag = flag & 1;
            Ch_OptposGet(MsGetChrHandle(target->id), 0x10, target->position);
            death_fury_ppp_start_part(target->part, target->position);
            i++;
            target++;
            n = g_hit_target_count;
        } while (i < n);
    }
    return 1;
}
