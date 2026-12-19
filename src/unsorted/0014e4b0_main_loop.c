#include "m2c_prelude.h"

void FUN_0012ecb0(void);
void FUN_001a1f90(void);
void FUN_001a3520(void);
s32 advance_pseudorandom_state(s32);
void begin_render_packet_frame(void);
void initialize_runtime(void);
void *memset_001258f8(void *, s32, u32);
void queue_gs_frame_state_packet(void);
void run_tcb_list_frame(void);
void service_gs_display_frame_work(void);
void service_sound_rpc_transfer(void);
void update_file_service(void);
extern u8 D_0047A5C0[0x700];

void main_loop(void)
{
    initialize_runtime();
    for (;;) {
        service_gs_display_frame_work();
        memset_001258f8(D_0047A5C0, 0, 0x700);
        update_file_service();
        FUN_001a1f90();
        FUN_001a3520();
        begin_render_packet_frame();
        queue_gs_frame_state_packet();
        run_tcb_list_frame();
        service_sound_rpc_transfer();
        advance_pseudorandom_state(0x20);
        FUN_0012ecb0();
    }
}
