#include "m2c_prelude.h"

s32 FUN_0026d510();
M2C_UNK FUN_0026d530();
M2C_UNK FUN_00277310();
void build_and_dispatch_render_records_from_source_graph(s32, s32, f32);
M2C_UNK load_default_render_state_record();
M2C_UNK pop_render_state_record();
M2C_UNK push_render_state_record();
s32 query_render_animation_mask(s32, f32);
M2C_UNK queue_zbuf_register_update();
M2C_UNK request_audio_resource_on_route();
void set_audio_route_gain(s32, f32);
M2C_UNK set_audio_route_state();
M2C_UNK set_resource_translation_context();
extern s32 D_00453288[];
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_0047080C;
extern f32 D_004E0618[];
extern void FUN_002778d0();

void FUN_00277a90(u8 *arg0)
{
    u8 *render;
    u8 *state;
    s32 resource;
    void (*callback)();
    *(s32 *)(D_0047080C + 0xA0) += 1;
    *(s32 *)(D_0047080C + 0x100) += 1;
    *(s32 *)(D_0047080C + 0x130) += 1;
    *(s32 *)(D_0047080C + 0x190) += 1;
    *(s32 *)(D_0047080C + 0xD0) += 1;
    FUN_00277310();
    *(s32 *)(D_0047080C + 0x160) += 1;
    resource = *(s32 *)(D_0047080C + 0x2C);
    D_00470704 = resource;
    D_0047070C = 0x11401400;
    D_00470708 = 0;
    set_resource_translation_context(resource, 0x11401400);
    D_00470238 = 0;
    queue_zbuf_register_update(0, 1);
    render = *(u8 **)(D_0047080C + 0x28);
    push_render_state_record(0);
    load_default_render_state_record(0);
    build_and_dispatch_render_records_from_source_graph(
        (*(s32 **)(render + 0x14))[*(s32 *)(D_0047080C + 0x158)], 1,
        (f32)*(s32 *)(D_0047080C + 0x160) * D_004703BC);
    pop_render_state_record();
    queue_zbuf_register_update(0, 0);
    if (query_render_animation_mask(
        (*(s32 **)(*(u8 **)(D_0047080C + 0x28) + 0x1C))[*(s32 *)(D_0047080C + 0xC8)],
        (f32)*(s32 *)(D_0047080C + 0xD0) * D_004703BC) == 0xFF)
    {
        state = D_0047080C + 0xC8;
        *(s32 *)(state + 0x10) = (FUN_0026d510() & 0xFF) + 6;
        FUN_0026d530(2, 6);
        resource = D_00453288[FUN_0026d510() & 0xFF];
        set_audio_route_gain(1, D_004E0618[0]);
        set_audio_route_state(1, 0);
        request_audio_resource_on_route(1, resource | 0x20000, 0);
        callback = &FUN_002778d0;
        if (&FUN_002778d0 == (void *)0)
            callback = (void *)0;
        *(void (**)())(arg0 + 0x1C) = callback;
    }
}
