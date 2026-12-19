#include "m2c_prelude.h"

M2C_UNK FUN_00277010();
M2C_UNK FUN_00277310();
s32 query_render_animation_mask(s32, f32);
extern f32 D_004703BC;
extern u8 *D_0047080C;

void FUN_00278d40(u8 *arg0)
{
    u8 *render;
    u8 *state;
    s32 mask;
    *(s32 *)(D_0047080C + 0xA0) += 1;
    *(s32 *)(D_0047080C + 0x100) += 1;
    *(s32 *)(D_0047080C + 0x130) += 1;
    *(s32 *)(D_0047080C + 0x190) += 1;
    *(s32 *)(D_0047080C + 0xD0) += 1;
    FUN_00277310();
    *(s32 *)(D_0047080C + 0x1C0) += 1;
    *(s32 *)(D_0047080C + 0x220) += 1;
    *(s32 *)(D_0047080C + 0x250) += 1;
    *(s32 *)(D_0047080C + 0x1F0) += 1;
    FUN_00277010();
    mask = -1;
    render = *(u8 **)(D_0047080C + 0x28);
    state = D_0047080C + 0x1B8;
    mask &= query_render_animation_mask(*(s32 *)(*(u8 **)(render + 0x1C) + 0x54), (f32)*(s32 *)(D_0047080C + 0x1C0) * D_004703BC);
    mask &= query_render_animation_mask(*(s32 *)(*(u8 **)(render + 0x1C) + 0x60), (f32)*(s32 *)(state + 8) * D_004703BC);
    mask &= query_render_animation_mask(*(s32 *)(*(u8 **)(render + 0x1C) + 0x6C), (f32)*(s32 *)(state + 8) * D_004703BC);
    if (mask == 0xFF) {
        (*(void (**)(u8 *))(arg0 + 0x48))(arg0);
    }
}
