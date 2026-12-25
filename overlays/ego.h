#ifndef FFX_EGO_H
#define FFX_EGO_H

#include "common.h"

struct EgoIter;
struct EgoShortVisit;
struct EgoChrOriginVisit;
struct EgoTaskMsg;
struct EgoListItm;
struct EgoTaskTag;

/* Ego scenes use both short and full node visit packets. A task instead receives
 * the address of a link for removal and a two-word message for execution. */
typedef union EgoMethod {
    void (*visit)(struct EgoIter *);
    void (*visitShort)(struct EgoShortVisit *);
    void (*visitOrigin)(struct EgoChrOriginVisit *);
    void (*unlink)(struct EgoListItm **);
    void (*run)(struct EgoTaskMsg *);
    void (*runTasks)(struct EgoTaskTag **);
    void (*stub)(void);
} EgoMethod;

/* Variable-length record. 'base' is inferred from the links, not traversed
 * by dispatch. EgoBs2 points at a zero word at its own +0x1C. */
typedef struct EgoClass {
    char name[16];
    u32 methodCount;
    struct EgoClass *base;
    EgoMethod methods[0];
} EgoClass;

/* Method names are descriptive. Slot zero is class-specific. */
enum {
    EGO_NODE_VISIT = 1,
    EGO_LIST_UNLINK = 1,
    EGO_TASK_RUN = 2,
    EGO_TASK_TAG_RUN = 1
};

/* An EgoTask starts with an EgoListItm. The sentinel in EgoTaskTag is
 * only the list prefix, so it may never receive the task's third method. */
typedef struct EgoListItm {
    EgoClass *klass;
    struct EgoListItm *next;
    struct EgoListItm *prev;
} EgoListItm;

typedef struct EgoTaskTag {
    EgoClass *klass;
    EgoListItm ring;
    u32 flags;                  /* bit 0: empty */
} EgoTaskTag;

typedef struct EgoTaskArg {
    EgoTaskTag *task;
    EgoListItm *link;
} EgoTaskArg;

typedef struct EgoTaskMsg {
    struct EgoTask *obj;
    int removed;
} EgoTaskMsg;

typedef struct EgoTaskCall {
    struct EgoTask *task;
    void *context;
} EgoTaskCall;

typedef struct EgoTask {
    EgoListItm link;
    u32 flags;                  /* bit 0: unlink on the next pass */
    void (*func)(EgoTaskCall *);
    void *context;
} EgoTask;

typedef struct EgoTaskInit {
    EgoTask *obj;
    void (*func)(EgoTaskCall *);
    void *context;
} EgoTaskInit;

#if defined(__R5900__)
typedef char EgoClassLayout[
    offsetof(EgoClass, methodCount) == 0x10 &&
    offsetof(EgoClass, base) == 0x14 &&
    offsetof(EgoClass, methods) == 0x18 &&
    offsetof(EgoClass, methods[EGO_NODE_VISIT]) == 0x1C &&
    offsetof(EgoClass, methods[EGO_TASK_RUN]) == 0x20 &&
    sizeof(EgoMethod) == 4 ? 1 : -1];
typedef char EgoTaskLayout[
    sizeof(EgoListItm) == 0x0C &&
    offsetof(EgoTaskTag, ring) == 0x04 &&
    offsetof(EgoTaskTag, flags) == 0x10 &&
    offsetof(EgoTask, flags) == 0x0C &&
    offsetof(EgoTask, func) == 0x10 &&
    offsetof(EgoTask, context) == 0x14 &&
    sizeof(EgoTask) == 0x18 ? 1 : -1];
#endif

#endif
