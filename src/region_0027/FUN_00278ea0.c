#include "m2c_prelude.h"
M2C_UNK FUN_00277010();
M2C_UNK FUN_00277310();
s32 query_render_animation_mask(s32, f32);
extern f32 D_004703BC;
extern u8 *D_0047080C;
extern void FUN_00279010();

void FUN_00278ea0(u8 *arg0)
{
    u8 *render;
    u8 *state;
    s32 mask;
    void (*callback)();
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
    mask &= query_render_animation_mask((*(s32 **)(render + 0x1C))[0x4C / 4], (f32)*(s32 *)(D_0047080C + 0x1C0) * D_004703BC);
    mask &= query_render_animation_mask((*(s32 **)(render + 0x1C))[0x5C / 4], (f32)*(s32 *)(state + 8) * D_004703BC);
    mask &= query_render_animation_mask((*(s32 **)(render + 0x1C))[0x68 / 4], (f32)*(s32 *)(state + 8) * D_004703BC);
    if (mask == 0xFF) {
        callback = &FUN_00279010;
        if (&FUN_00279010 == (void *)0)
            callback = (void *)0;
        *(void (**)())(arg0 + 0x1C) = callback;
    }
}
