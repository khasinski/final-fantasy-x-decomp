#ifndef FFX_09114_IXION_VISIT_H
#define FFX_09114_IXION_VISIT_H

#include "shared/ego/node/short_visit.h"

/* The scene sends the same short visit to a character, a matrix or the
 * camera. Only the common prefix of an EgoIter is present. Use the typed
 * EgoShortVisit when dispatching through the node's method table. */
typedef struct {
    void *node;
    u8 done;
    u8 mark;
} IxionVisit;

#if defined(__R5900__)
typedef char IxionVisitLayout[
    sizeof(IxionVisit) == 8 && sizeof(IxionVisit) == sizeof(EgoShortVisit) &&
    offsetof(IxionVisit, node) == offsetof(EgoShortVisit, cur) &&
    offsetof(IxionVisit, done) == offsetof(EgoShortVisit, done) &&
    offsetof(IxionVisit, mark) == offsetof(EgoShortVisit, mark) &&
    offsetof(IxionVisit, node) == offsetof(EgoIter, cur) &&
    offsetof(IxionVisit, done) == offsetof(EgoIter, done) &&
    offsetof(IxionVisit, mark) == offsetof(EgoIter, mark) ? 1 : -1];
#endif

#endif
