/* Overlay 09395: optional callbacks and particle cleanup. */
extern void *g_PppCurrentHeapMgr;
extern unsigned char D_01B009D8[];
void _pppAllFreePObject(void *);
int func_01B02CC8(void *p)
{
    g_PppCurrentHeapMgr = D_01B009D8;
    _pppAllFreePObject(p);
    return 1;
}
