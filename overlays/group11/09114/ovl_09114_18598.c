typedef unsigned char u8;
typedef struct { u8 pad[60]; float f3c; void *f40; } Obj_09114;
extern void EgoNode_attach(void *);
void EgoRtPos2_init_base(register void **a0) {
    EgoNode_attach(a0);
    ((Obj_09114 *)a0[0])->f3c = 1.0f;
    ((Obj_09114 *)a0[0])->f40 = a0[2];
}
