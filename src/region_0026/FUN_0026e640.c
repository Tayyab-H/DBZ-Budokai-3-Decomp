#include "m2c_prelude.h"
M2C_UNK FUN_0026d6a0();
s32 FUN_002b4c80();
M2C_UNK build_and_dispatch_render_records_from_source_graph(s32, s32, f32);
M2C_UNK load_default_render_state_record();
M2C_UNK pop_render_state_record();
M2C_UNK push_render_state_record();
s32 query_render_animation_mask(s32, f32);
M2C_UNK queue_zbuf_register_update();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704, D_00470708, D_0047070C;
extern u8 *D_004707F4;

void FUN_0026e640(u8 *arg0) {
    s32 temp_a0;
    s32 mask;
    s8 **temp_s2;
    u8 *temp_s0;
    temp_a0 = M2C_FIELD(D_004707F4, s32 *, 0x1C);
    D_00470704 = temp_a0;
    D_0047070C = 0x11401100;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0, 0x11401100);
    D_00470238 = 0;
    queue_zbuf_register_update(0, 1);
    push_render_state_record(0);
    load_default_render_state_record(0);
    temp_s0 = D_004707F4 + 0x28;
    build_and_dispatch_render_records_from_source_graph(
        M2C_FIELD(M2C_FIELD(M2C_FIELD(D_004707F4, u8 **, 0x18), u8 **, 0x14), s32 *, M2C_FIELD(D_004707F4, s32 *, 0x28) * 4),
        1, (f32) M2C_FIELD(D_004707F4, s32 *, 0x30) * D_004703BC);
    M2C_FIELD(temp_s0, s32 *, 8) = M2C_FIELD(temp_s0, s32 *, 8) + 1;
    pop_render_state_record();
    queue_zbuf_register_update(0, 0);
    mask = -1;
    temp_s2 = (s8 **) (M2C_FIELD(D_004707F4, u8 **, 0x14) + 0x30);
    mask &= query_render_animation_mask(
        M2C_FIELD(M2C_FIELD(M2C_FIELD(D_004707F4, u8 **, 0x18), u8 **, 0x1C), s32 *, 0xC),
        (f32) M2C_FIELD(D_004707F4, s32 *, 0x30) * D_004703BC);
    if (mask == 0xFF && **temp_s2 >= 7 && FUN_002b4c80(0) == 9) {
        FUN_0026d6a0();
        M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    }
}
