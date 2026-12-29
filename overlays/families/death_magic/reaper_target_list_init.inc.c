/* One function shared by containers 09487, 09730: the includer defines SHARED_FN and declares the types and externs. */
int SHARED_FN(Elem3900 *p)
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
            p->f00 = id;
            MsGetDamageStatus(a, id, &flag, 0, 0, 0, 0, 0);
            p->f08 = 0x23;
            p->f04 = flag & 1;
            Ch_OptposGet(MsGetChrHandle(p->f00), 0x10, p->f10);
            death_fury_ppp_start_part(p->f20, p->f10);
            i++;
            p++;
            n = g_hit_target_count;
        } while (i < n);
    }
    return 1;
}
