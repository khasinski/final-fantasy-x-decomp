#ifndef FFX_TRANSFORM_NODE_INIT_H
#define FFX_TRANSFORM_NODE_INIT_H

/* The constructor attaches the object to its parent, then installs its
 * position, rotation and scale components at offsets 0x140, 0x148 and 0x144. */
typedef struct {
    void *object;
    void *parent;
    void *position;
    void *rotation;
    void *scale;
} TransformNodeInit;

#endif
