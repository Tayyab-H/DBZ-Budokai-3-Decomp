#include "m2c_prelude.h"

void FUN_0026b770(void);
void FUN_0026b880(void);
s32 query_render_animation_mask(s32, f32);
u8 *register_tcb(void (*)(), s32, s32, s32, s32, void *);
void request_audio_resource_on_route(s32, s32, s32);
void set_audio_route_gain(s32, f32);
void set_audio_route_state(s32, s32);
extern s32 D_00452EC0[];
extern f32 D_004703BC;
extern u8 *D_004707E0;
extern f32 D_004E0618[];
extern u8 D_0046B450[];
extern void FUN_00269ac0();
extern void FUN_0026bd50();

void FUN_0026d030(u8 *arg0)
{
    u8 *state = arg0 + 0x30;
    s32 mask;
    s32 audio;
    u8 *tcb;
    void (*callback)();
    mask = -1;
    mask &= query_render_animation_mask(*(s32 *)(*(u8 **)(*(u8 **)(D_004707E0 + 0x24) + 0x1C) + 8), (f32)*(s32 *)(D_004707E0 + 0x98) * D_004703BC);
    FUN_0026b770();
    FUN_0026b880();
    if (mask == 0xFF) {
        *(s32 *)(D_004707E0 + 0x15C) = 0;
        *(s32 *)(state + 0) = 0;
        *(s32 *)(state + 8) = 0;
        *(s32 *)(state + 0xC) = 4;
        tcb = register_tcb(FUN_00269ac0, 0, 0x3100, 0x200, 1, D_0046B450);
        *(s32 *)(tcb + 0x30) = 0x3C;
        *(s32 *)(D_004707E0 + 0x1C0) = 0;
        tcb = D_004707E0;
        *(s32 *)(tcb + 0x190) = 0;
        *(s32 *)(tcb + 0x188) = 0;
        audio = *D_00452EC0;
        set_audio_route_gain(1, *D_004E0618);
        set_audio_route_state(1, 0);
        request_audio_resource_on_route(1, audio | 0x20000, 0);
        if (FUN_0026bd50 == 0)
            callback = 0;
        else
            callback = FUN_0026bd50;
        *(void (**)())(arg0 + 0x1C) = callback;
    }
}
