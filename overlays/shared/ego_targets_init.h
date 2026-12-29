#ifndef FFX_EGO_TARGETS_INIT_H
#define FFX_EGO_TARGETS_INIT_H

/* Both entry points in 09047 save the effect id before creating the root transform. */
void ego_targets_init_battle(int id);
void ego_targets_init_simple(int id);

#endif
