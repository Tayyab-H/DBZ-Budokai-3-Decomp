typedef unsigned int u32;
typedef unsigned char u8;
extern u8 *D_00470570;
extern u32 D_0051CD2C[4];
extern void FUN_0012f2c0(void);
extern int update_render_state_token_pair(u32, u32);
extern void queue_zbuf_register_update(u32, u32);
extern void emit_tiled_quad_packet(float, int, float *, int, int, int);
extern void flush_render_packet_batch(void);
extern void set_render_control_flag_0x80(u32);
extern void push_vu_register_state(u32);
extern void pop_vu_register_states(u32);
extern void FUN_001f64e0(void);
void background_post_draw_callback(void)
{
    float color[4];
    int saved;
    if (*(signed char *)(D_00470570 + 0x8975) != 1) {
        FUN_0012f2c0();
        if (*(float *)(D_00470570 + 0x892c) > 0.0f) {
            color[0] = (float)(u32)D_00470570[0x8928] / 255.0f;
            color[1] = (float)(u32)D_00470570[0x8929] / 255.0f;
            color[2] = (float)(u32)D_00470570[0x892a] / 255.0f;
            color[3] = *(float *)(D_00470570 + 0x892c);
            saved = update_render_state_token_pair(0, 0);
            update_render_state_token_pair(0, 0x33001);
            queue_zbuf_register_update(0, 1);
            emit_tiled_quad_packet(0.0f, 0x1900, color, -1, 0x44, 0);
            flush_render_packet_batch();
            queue_zbuf_register_update(0, 0);
            update_render_state_token_pair(0, saved);
        }
        set_render_control_flag_0x80(0);
        push_vu_register_state(0);
        if (D_0051CD2C[0] & 1)
            FUN_001f64e0();
        pop_vu_register_states(1);
    }
}
