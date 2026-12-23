#ifndef FFX_SCENE_ANIMATION_RESTART_H
#define FFX_SCENE_ANIMATION_RESTART_H

#include "effect_resource_nodes.h"
#include "particle_node_init.h"

/* State 32 starts the animation in slot 2 with program 10.
 * DEBT(ORDER): Both pointers refer to the same command. Keep resource and
 * transform stores relative to the frame while data uses the call argument. */
static inline void prepareProgram10(AnimationNodeInit *command, AnimationNodeInit *message,
                                    AnimationNode *object, void *data, AnimationPrograms *programs,
                                    ComponentTransformNode *transform, ParticleNode *owner)
{
    AnimationPrograms *resource = programs;
    ComponentTransformNode *node = transform;
    void *table = data;
    message->parent = owner;
    message->index = 10;
    command->resource = resource;
    message->data = table;
    command->transform = node;
    message->object = object;
}

/* Program 4 starts slot 0 directly in scenes 09653 and 09657.
 * DEBT(ORDER): The two pointers alias the same command. Keep frame-relative
 * stores separate from stores through the call argument. */
static inline void prepareProgram4(AnimationNodeInit *command, AnimationNodeInit *message,
                                   AnimationNode *object, ComponentTransformNode *transform,
                                   AnimationPrograms *programs, void *table, ParticleNode *owner)
{
    /* DEBT(REG): Keep the data address in v0 while a1 carries the program index. */
    register void *data __asm__("$2") = table;
    command->object = object;
    message->parent = owner;
    command->transform = transform;
    command->resource = programs;
    message->data = data;
    message->index = 4;
}

/* Restart slot 0 with program 4 or slot 4 with program 6.
 * DEBT(ORDER): The two pointers alias the same command. Keep the stack-relative
 * stores separate from stores through the call argument. */
static inline void prepareRestart(AnimationNodeInit *command, AnimationNodeInit *message,
                                  AnimationNode *object, ComponentTransformNode *transform,
                                  AnimationPrograms *programs, void *table, ParticleNode *owner, int index)
{
    AnimationPrograms *resource = programs;
    /* DEBT(REG): Keep the data address in a1 through the transform store. */
    void *data = table;
    /* DEBT(REG): Use v1 for the parent while a0 holds the animation node. */
    register ParticleNode *parent __asm__("$3") = owner;
    command->object = object;
    message->parent = parent;
    command->transform = transform;
    command->resource = resource;
    message->data = data;
    message->index = index;
}

/* State 61 restarts the resource before resetting its countdown. */
static inline void restartSceneResource(ResourceNodeInit *message, ResourceNode *node,
                                        void (*start)(ResourceNodeInit *))
{
    ResourceNodeInit *arg;
    arg = message;
    /* DEBT(ORDER): Leave the object store in the call delay slot. */
    message->object = node;
    start(arg);
}

#endif
