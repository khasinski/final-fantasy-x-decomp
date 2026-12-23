#include "ego.h"

extern EgoClass g_ego_chr_draw_class; /* EgoChrDraw */

typedef struct EgoChrDraw {
    EgoClass *klass;
    struct EgoChrDraw *next;
    struct EgoChrDraw *prev;
    struct EgoChrDraw *head;
    struct EgoChrDraw *tail;
    struct EgoChrDraw *parent;
    u16 count;
    u8 f1A;
    u8 f1B;
    s32 f1C;
    s32 f20;
    s32 f24;
} EgoChrDraw;

typedef struct {
    EgoChrDraw *node;
    EgoChrDraw *parent;
    s32 f8;
    s32 fC;
    s32 f10;
} Arg4DC8_09247_4dc8;

void EgoChrDraw_init(Arg4DC8_09247_4dc8 *arg) {
    EgoChrDraw *node = arg->node;
    EgoChrDraw *parent = arg->parent;
    s32 a, b, c;

    node->klass = &g_ego_chr_draw_class;
    node->f1A = 0xFF;
    node->tail = node;
    node->head = node;
    node->parent = parent;
    node->f1B = 0;
    if (parent != 0) {
        node->next = parent;
        node->prev = parent->tail;
        if (parent->tail == parent) {
            parent->head = node;
        } else {
            parent->tail->next = node;
        }
        parent->tail = node;
        parent->count++;
    }
    a = arg->f8;
    b = arg->fC;
    c = arg->f10;
    node->f1C = a;
    node->f20 = b;
    node->f24 = c;
}
