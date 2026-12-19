#include "m2c_prelude.h"

f32 floorf_0011f320(f32);
void set_render_record_value(void *, s32, f32);
void set_resource_translation_context(s32, s32);
void update_render_animation_node(void *);
extern void *D_0046FDFC;
extern s32 D_00470238;
extern void *D_0047068C;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

void FUN_0021b420(void)
{
    void *temp_s0;
    f32 state;
    f32 *value_ptr;
    f32 value;
    f32 scaled;
    f32 rounded;
    s32 frame;
    s32 resource;

    temp_s0 = D_0046FDFC;
    state = *(f32 *)((u8 *)temp_s0 + 0xDF4);
    value_ptr = (f32 *)((u8 *)temp_s0 + 0x640);
    if (state == -2.0f || state == -1.0f) {
        return;
    }
    value = *value_ptr;
    if (value < 0.0f) {
        value = 0.0f;
    }
    scaled = value / 60.0f;
    rounded = floorf_0011f320(scaled);
    if (rounded < scaled) {
        rounded += 1.0f;
    }
    frame = (s32)rounded;
    if (*(f32 *)((u8 *)D_0047068C + 0x10) != (f32)frame) {
        resource = *(s32 *)((u8 *)temp_s0 + 0xE60);
        D_00470704 = resource;
        D_0047070C = 0x04000000;
        D_00470708 = 0;
        set_resource_translation_context(resource, 0x04000000);
        D_00470238 = 0;
        set_render_record_value(D_0047068C, 1, (f32)frame);
        update_render_animation_node(D_0047068C);
    }
}
