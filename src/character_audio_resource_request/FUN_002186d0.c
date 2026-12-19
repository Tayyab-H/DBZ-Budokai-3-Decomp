#include "m2c_prelude.h"
void cleanup_audio_routes(s32);
void retire_tcb_record(void *);
void set_audio_route_gain(s32, f32);
void set_audio_route_state(s32, s32);
extern u8 *D_00470570;

void FUN_002186d0(u8 *arg0)
{
    f32 ratio;
    f32 updated;
    f32 current;
    f32 limit;
    u8 *route;
    u8 *state;
    s32 id;
    s32 mode;
    ratio = *(f32 *)(arg0 + 0x3C) / *(f32 *)(arg0 + 0x40);
    route = *(u8 **)(arg0 + 0x30);
    *(f32 *)(route + 0) = *(f32 *)(arg0 + 0x34) * (1.0f - ratio) + *(f32 *)(arg0 + 0x38) * ratio;
    id = *(s32 *)(route + 8);
    state = arg0 + 0x30;
    if (id >= 0 && id < 5) {
        set_audio_route_gain(id, *(f32 *)(route + 0) * *(f32 *)(route + 4));
    }
    route = *(u8 **)state;
    mode = *(s32 *)(route + 0xC);
    if (mode == 2 && (mode == 2 || mode == 1)) {
        set_audio_route_state(*(s32 *)(route + 8), 0);
        *(s32 *)(route + 0xC) = 3;
    }
    current = *(f32 *)(state + 0xC);
    if (!(current < *(f32 *)(state + 0x10))) {
        if (*(f32 *)(state + 8) <= 0.0f) {
            route = *(u8 **)state;
            id = *(s32 *)(route + 8);
            if (id >= 0 && id < 5) cleanup_audio_routes(id);
            id = *(s32 *)(route + 8);
            if (id != 0 && id != 1) *(s32 *)(route + 8) = -1;
            *(s32 *)(route + 0xC) = 0;
            *(s32 *)(route + 0x10) = 0;
            *(s16 *)(route + 0x14) = -1;
            *(s16 *)(route + 0x16) = -1;
            *(f32 *)(route + 0x18) = -1.0f;
        }
        *(s32 *)(*(u8 **)state + 0x1C) = 0;
        retire_tcb_record(arg0);
    } else {
        *(f32 *)(state + 0xC) = current + *(f32 *)(D_00470570 + 0x88F0);
        limit = *(f32 *)(state + 0x10);
        updated = *(f32 *)(state + 0xC);
        *(f32 *)(state + 0xC) = updated < limit ? updated : limit;
    }
}
