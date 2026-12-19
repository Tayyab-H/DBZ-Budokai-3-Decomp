#include "m2c_prelude.h"
void FUN_00273e20();
void FUN_00274120();
s32 query_render_animation_mask(s32, f32);
extern f32 D_004703BC;
extern u8 *D_00470808;
extern void FUN_002759f0();

void FUN_00274e70(u8 *arg0)
{
    u8 *render;
    u8 *state;
    s32 mask;
    void (*callback)();
    *(s32 *)(D_00470808 + 0x1D4) += 1;
    *(s32 *)(D_00470808 + 0x204) += 1;
    *(s32 *)(D_00470808 + 0x234) += 1;
    *(s32 *)(D_00470808 + 0x264) += 1;
    *(s32 *)(D_00470808 + 0x294) += 1;
    *(s32 *)(D_00470808 + 0x2C4) += 1;
    *(s32 *)(D_00470808 + 0x3B4) += 1;
    FUN_00274120();
    *(s32 *)(D_00470808 + 0x2F4) += 1;
    *(s32 *)(D_00470808 + 0x324) += 1;
    *(s32 *)(D_00470808 + 0x354) += 1;
    *(s32 *)(D_00470808 + 0x384) += 1;
    FUN_00273e20();
    mask = -1;
    render = *(u8 **)(D_00470808 + 0x28);
    state = D_00470808 + 0x2EC;
    mask &= query_render_animation_mask((*(s32 **)(render + 0x1C))[*(s32 *)(D_00470808 + 0x2FC)], (f32)*(s32 *)(D_00470808 + 0x2F4) * D_004703BC);
    mask &= query_render_animation_mask((*(s32 **)(render + 0x1C))[*(s32 *)(state + 0x14)], (f32)*(s32 *)(state + 8) * D_004703BC);
    mask &= query_render_animation_mask((*(s32 **)(render + 0x1C))[*(s32 *)(D_00470808 + 0x31C)], (f32)*(s32 *)(D_00470808 + 0x324) * D_004703BC);
    mask &= query_render_animation_mask((*(s32 **)(render + 0x1C))[*(s32 *)(D_00470808 + 0x34C)], (f32)*(s32 *)(D_00470808 + 0x354) * D_004703BC);
    if (mask == 0xFF) {
        callback = &FUN_002759f0;
        if (&FUN_002759f0 == (void *)0)
            callback = (void *)0;
        *(void (**)())(arg0 + 0x1C) = callback;
    }
}
