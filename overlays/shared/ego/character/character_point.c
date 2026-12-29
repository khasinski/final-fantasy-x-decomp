/* Shared P6 -O0 helper: 2-arg forwarder (hash 483eef, 84B). */

extern void EgoChr_get_point_thunk(void *);

void ego_chr_get_point(register void *chr, register void *out)
{
    void *msg[2];

    msg[0] = chr;
    msg[1] = out;
    EgoChr_get_point_thunk(msg);
}
