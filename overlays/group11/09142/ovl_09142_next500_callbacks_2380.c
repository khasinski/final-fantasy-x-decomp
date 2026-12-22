/* Overlay 09142: optional callbacks and particle cleanup. */
extern void *g_PppCurrentHeapMgr;
extern unsigned char D_01B00878[];
void _pppAllFreePObject(void *);
int func_01B02380(void *p)
{
    g_PppCurrentHeapMgr = D_01B00878;
    _pppAllFreePObject(p);
    return 1;
}
