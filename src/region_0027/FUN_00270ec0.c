#include "m2c_prelude.h"

M2C_UNK FUN_0026d320();
u8 *acquire_render_record_buffer(s32, float);
M2C_UNK enqueue_render_graph_record();
M2C_UNK prepare_and_render_timeline_record(s32, float);
M2C_UNK render_record_if_active();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;
extern u8 *D_004707FC;
extern M2C_UNK D_004E0660[];

void FUN_00270ec0(u32 *arg0)
{
    s32 temp_a0;
    u32 temp_a2;
    s32 temp_v1;
    u8 *resources;
    u8 *temp_s1;
    u8 *record;
    temp_a2 = *arg0;
    resources = *(u8 **)(D_004707FC + 0x20);
    temp_a2 = *arg0;
    temp_a0 = *(s32 *)(D_004707FC + 0x28);
    temp_s1 = (u8 *)D_004E0660 + temp_a2 * 0x28;
    D_00470704 = temp_a0;
    D_0047070C = 0x11401380;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0, 0x11401380, temp_a2, D_004707FC);
    D_00470238 = 0;
    record = acquire_render_record_buffer(*(s32 *)(*(u8 **)(resources + 0x1C) + 0xF0), 0.0f);
    *(s16 *)(record + 0x18) = (s16)*arg0;
    FUN_0026d320(record, *(s32 *)(D_004707FC + 0x28), *(s16 *)(record + 0x18), 9);
    *(f32 *)(record + 0x38) *= 0.8f;
    render_record_if_active(record);
    enqueue_render_graph_record(record, 1);
    temp_a0 = *(s32 *)(D_004707FC + 0x24);
    D_00470704 = temp_a0;
    D_0047070C = 0x11401300;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0, 0x11401300);
    D_00470238 = 0;
    prepare_and_render_timeline_record(*(s32 *)(*(u8 **)(resources + 0x1C) + 0x1C), (float)(temp_s1[0xA] & 3));
    temp_v1 = (*(u8 **)(D_004707FC + 0x54))[*arg0];
    if (temp_v1 > 0) {
        prepare_and_render_timeline_record(*(s32 *)(*(u8 **)(resources + 0x1C) + 0x18), (float)(temp_v1 - 1));
    }
    temp_v1 = temp_s1[8] & 7;
    if (temp_v1 > 0) {
        prepare_and_render_timeline_record(*(s32 *)(*(u8 **)(resources + 0x1C) + 0x2C), (float)(temp_v1 - 1));
    }
    if (temp_s1[0xB] & 8) {
        prepare_and_render_timeline_record(*(s32 *)(*(u8 **)(resources + 0x1C) + 0x30), 0.0f);
    }
    if (!(temp_s1[0xB] & 1)) {
        prepare_and_render_timeline_record(*(s32 *)(*(u8 **)(resources + 0x1C) + 0x34), 0.0f);
    }
}
