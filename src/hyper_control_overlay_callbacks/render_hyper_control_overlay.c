#include "m2c_prelude.h"

M2C_UNK emit_tiled_quad_packet(s32, s32, s32, s32, s32, float);
M2C_UNK queue_zbuf_register_update();

void render_hyper_control_overlay(s32 arg0) {
    queue_zbuf_register_update(0, 1);
    emit_tiled_quad_packet(0x900, arg0 + 0x30, -1, 0x44, 0, 0.0f);
    queue_zbuf_register_update(0, 0);
}
