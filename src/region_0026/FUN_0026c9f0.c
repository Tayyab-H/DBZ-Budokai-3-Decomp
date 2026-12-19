#include "m2c_prelude.h"

void FUN_0026b770(void);
void FUN_0026b880(void);
void FUN_0027a2d0(void);
void FUN_0028dfc0(s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 query_render_animation_mask(s32, f32);
void request_audio_resource_on_route(s32, s32, s32);
void set_audio_route_gain(s32, f32);
void set_audio_route_state(s32, s32);
extern s32 D_00452ECC[];
extern f32 D_004703BC;
extern u8 *D_004707E0;
extern f32 D_004E0618[];
extern void FUN_0026bd50(u8 *);

void FUN_0026c9f0(u8 *arg0)
{
    s32 temp_s2;
    u8 *temp_s0;
    void (*callback)(u8 *);
    u8 *state;
    temp_s0 = arg0 + 0x30;
    FUN_0026b770();
    FUN_0026b880();
    if (query_render_animation_mask(
        *(s32 *)(*(u8 **)(*(u8 **)(D_004707E0 + 0x24) + 0x1C) + *(s32 *)(D_004707E0 + 0x120) * 4),
        (f32)*(s32 *)(D_004707E0 + 0x128) * D_004703BC) == 0xFF)
    {
        *(s32 *)(D_004707E0 + 0x15C) = 0;
        *(s32 *)(D_004707E0 + 0x1C0) = 3;
        state = D_004707E0;
        *(s32 *)(state + 0x190) = 3;
        *(s32 *)(state + 0x188) = 0;
        temp_s2 = *D_00452ECC;
        set_audio_route_gain(1, *D_004E0618);
        set_audio_route_state(1, 0);
        request_audio_resource_on_route(1, temp_s2 | 0x20000, 0);
        *(s32 *)temp_s0 = 0;
        *(s32 *)(temp_s0 + 8) = *(s32 *)(D_004707E0 + 0x50);
        *(s32 *)(temp_s0 + 0xC) = 4;
        FUN_0027a2d0();
        FUN_0028dfc0(6, 0, 0, 0, 0, 0, 0, 0, 0x1F);
        callback = FUN_0026bd50;
        if (FUN_0026bd50 == 0) {
            callback = 0;
        }
        *(void (**)(u8 *))(arg0 + 0x1C) = callback;
    }
}
