#include "m2c_prelude.h"
#include "chooser_tcb.h"

M2C_UNK FUN_00133b50();
void emit_tiled_quad_packet(s32, s32, s32, s32, s32, float);
M2C_UNK flush_render_queue_records();

void FUN_00309de0(tcb_record *task) {
    flush_render_queue_records();
    FUN_00133b50(0, 0);
    emit_tiled_quad_packet(0x900, (s32)(u32)((u8 *)task + 0x30), -1, 0x44, 0, 0.0f);
}
