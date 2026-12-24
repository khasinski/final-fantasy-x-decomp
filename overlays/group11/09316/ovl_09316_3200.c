/* EE Battle-Effect Overlay: group 0x11, file 09316 (0x01B03200..0x01B03380)
 * Shared across open battle-effect containers (2 functions, 384 bytes)
 */
#include "ego_chrs.h"

extern EgoClass g_ego_chrs_class; /* EgoChrs */

u8 *MsGetBattleList(int chr, int *out_cnt);
void EgoChr_init(void *m);
void EgoChr_detach_thunk(void *m);
void EgoChr_restore_thunk(void *m);

void EgoChrs_init(EgoChrsInit *a0)
{
    struct {
        EgoChr *item;
        EgoNode *parent;
        int idx;
        u8 flag;
    } m;
    EgoChrs *s = a0->group;
    EgoNode *p = a0->parent;
    u8 *list;
    int i;

    s->node.klass = &g_ego_chrs_class;
    s->node.mark = 0xFF;
    s->node.last = &s->node;
    s->node.first = &s->node;
    s->node.parent = p;
    s->node.b1B = 0;
    if (p != 0) {
        s->node.next = p;
        s->node.prev = p->last;
        if (p->last == p) {
            p->first = &s->node;
        } else {
            p->last->next = &s->node;
        }
        p->last = &s->node;
        p->count++;
    }
    s->casterId = a0->casterId;
    s->listMode = a0->listMode;
    list = MsGetBattleList(a0->listMode, &s->count);
    for (i = 0; i < s->count; i++) {
        int idx = list[i];
        m.item = &s->chrs[i];
        m.parent = a0->parent;
        m.idx = idx;
        m.flag = 0;
        EgoChr_init(&m);
    }
}

void EgoChrs_cleanup(EgoChrs **a0)
{
    EgoChr *m0;
    EgoChr *m1;
    EgoChrs *s = *a0;
    EgoChr *it = s->chrs;
    int i;

    for (i = 0; i < s->count; i++, it++) {
        m0 = it;
        EgoChr_detach_thunk(&m0);
        m1 = it;
        EgoChr_restore_thunk(&m1);
    }
}
