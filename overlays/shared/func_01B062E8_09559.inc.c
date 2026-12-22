/* One function shared by containers 09559, 09711: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(ChrMin *c, int a1, int n, float scale)
{
    int nbones;
    PartEnt *p;
    float r;

    nbones = Ch_GetNbElem(c->hnd);
    while (--n != -1) {
        p = SHARED_S1();
        if (p == 0) {
            break;
        }
        p->a2c = 0;
        p->cb = SHARED_S2;
        p->a28 = a1;
        p->col = 0x40808080;
        r = frnd() - 1.0f;
        p->s4a = 0;
        p->s48 = 0;
        p->f34 = scale * r;
        p->s40 = func_001ACEA0();
        r = frnd() - 1.0f;
        Ch_ElemGetPos(c->hnd, (int)(r * (float)nbones), 0, (struct Vec4 *)p);
        p->pos[3] = 1.0f;
    }
}
