#include "arcs.h"

/* Adds an arc with the parameters of `source`, over the oldest one when the list is full. */
void opus_arc_emit(OpusArcList *list, ScriptSub *source)
{
    OpusArc *arc;

    arc = list->arcs;
    arc += list->head % list->count;
    arc->y = source->pos[1];
    arc->x = source->params[1].xyz[0] * (1.0f / 256.0f);
    arc->z = source->params[1].xyz[2] * (1.0f / 256.0f);
    arc->scale = source->params[0].w * (1.0f / 16.0f);
    arc->sweep = source->params[0].xyz[2];
    arc->phase = source->params[0].xyz[0];
    arc->phaseStep = (int)source->params[0].xyz[1] * (1.0f / 256.0f);
    if (arc->sweep < 0.0f) {
        arc->sweep = 0;
    }
    arc->lifetime = (int)source->params[1].w + 16;
    arc->color = source->data.draw.color;
    arc->fadeIn = 8;
    list->head++;
}
