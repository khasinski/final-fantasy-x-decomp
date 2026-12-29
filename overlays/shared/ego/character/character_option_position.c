/* Shared P6 -O0 helper: 3-arg forwarder (hash 21db7c, 100B). */

extern void EgoChr_get_optpos_thunk(void *);

void ego_chr_get_optpos(register void *chr, register int optIndex, register void *out)
{
    struct {
        void *chr;
        int optIndex;
        void *out;
    } msg;

    msg.chr = chr;
    msg.optIndex = optIndex;
    msg.out = out;
    EgoChr_get_optpos_thunk(&msg);
}
