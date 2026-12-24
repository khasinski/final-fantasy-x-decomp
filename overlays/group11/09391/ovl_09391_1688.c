/* Shared 09391/09535 target index lookup (112 B, same as ovl_09053_f3_01b015c0). */

extern int g_target_count;
extern int effect_target_get_chr_id(int);

int effect_targets_find_chr_index(int chr)
{
    int n = g_target_count;
    int found = 0;
    int i;

    for (i = 0; i < n; i++) {
        if (chr == effect_target_get_chr_id(i)) {
            found = i;
            break;
        }
    }
    return found;
}
