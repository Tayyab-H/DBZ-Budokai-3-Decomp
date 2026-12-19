#include "m2c_prelude.h"

M2C_UNK FUN_00133b50();
M2C_UNK emit_tiled_quad_packet(s32, s32, s32, s32, s32, float);
M2C_UNK flush_render_queue_records();

void FUN_00307cf0(s32 arg0) {
    flush_render_queue_records();
    FUN_00133b50(0, 0);
    emit_tiled_quad_packet(0x900, arg0 + 0x30, -1, 0x44, 0, 0.0f);
}
