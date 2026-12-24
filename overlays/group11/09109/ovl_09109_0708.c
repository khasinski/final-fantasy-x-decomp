/* Shared buffer swap helper (44 B, 09109 @ 0x01B00708, 34 open containers). */

extern void shape_draw_work_reset(void);
extern void *g_shape_packet_buf;
extern void *g_shape_packet_ptr;

void shape_draw_work_reset_packet(void)
{
    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
}
