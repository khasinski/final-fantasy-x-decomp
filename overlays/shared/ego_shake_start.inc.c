/* One function shared by containers 09557, 09621: the includer defines SHARED_FN and declares the types and externs. */
void SHARED_FN(Arg4328 *a)
{
    Target4328 *d = a->dst;
    d->f1C = a->f04;
    d->f20 = a->f08 - a->f04;
    d->f24 = a->f0C;
    d->f28 = a->f10 - a->f0C;
    d->f30 = a->f1C;
    d->f2C = a->f1C;
    d->f38 = a->f18;
    d->f3C = a->f18 - a->f14;
    d->b40 |= 1;
    if (a->w20 != 0) {
        d->b40 |= 2;
    }
}
