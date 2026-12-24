typedef unsigned char u8;
typedef unsigned short u16;

extern int g_ovl_state;
extern int g_ovl_arg0;
extern int g_packet_buf_start;
extern void *g_ovl_handle;
extern void *g_ovl_table;
extern void *g_sys_table_ptr;
extern u8 g_root_mat[];
extern u8 g_task_tag[];
extern u8 g_ego_visit_mark;
extern u8 g_scene_root[];
extern u8 g_effect_root[];

extern void ego_sync_camera_and_pause(void);
extern void EgoTaskTag_run_tasks(void *msg);
extern void EgoStdMat_visit_thunk(void *msg);
extern void EgoCtrl_visit(void *msg);
extern void fn_sys_1cddd8(void *handle);

typedef struct {
    void *obj;
    u8 pad4;
    u8 cnt;
    u8 pad6[2];
} EgoMsg8;

int ego_effect_tick(void) {
    if (g_ovl_state < 4) {
        return 0;
    }
    {
        EgoMsg8 m0;
        void *m1[4];
        g_sys_table_ptr = &g_ovl_table;
        g_ovl_arg0 = g_packet_buf_start;
        ego_sync_camera_and_pause();

        g_ego_visit_mark = (u8)(g_ego_visit_mark + 1);
        m1[0] = g_task_tag;
        EgoTaskTag_run_tasks(m1);

        m0.obj = g_root_mat;
        m0.cnt = g_ego_visit_mark;
        EgoStdMat_visit_thunk(&m0);

        m0.obj = g_scene_root;
        m0.cnt = g_ego_visit_mark;
        EgoCtrl_visit(&m0);

        m0.obj = g_effect_root;
        m0.cnt = g_ego_visit_mark;
        EgoCtrl_visit(&m0);

        if ((*(int *)(g_task_tag + 16) & 1) != 0) {
            if (*(u16 *)(g_effect_root + 24) == 0) {
                fn_sys_1cddd8(g_ovl_handle);
            }
        }
        return 0;
    }
}
