#include "m2c_prelude.h"

extern void FUN_00266cd0(void *);
extern void FUN_00267300(void *);
extern void begin_fade_decrement_with_callbacks(s32, s32, s32);
extern void cleanup_audio_routes(s32);
extern s32 dispatch_registered_resource_format(u8 *);
extern void release_file_request(void *, s32);
extern void relocate_resource_graph(void *);
extern void request_audio_resource_on_route(s32, s32, s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);
extern u8 *D_004707D8;
extern f32 D_004E0610[];
typedef void (*Callback)(u8 *);
extern void FUN_00267910(u8 *);

void FUN_002679f0(u8 *task)
{
    u8 *requests;
    u8 *slot;
    u8 *data;
    s32 countdown;
    data = *(u8 **)(task + 0x30);
    requests = D_004707D8;
    countdown = *(s32 *)(task + 0x34);
    slot = task + 0x30;
    if (countdown != 0) {
        if (countdown == 9) {
            cleanup_audio_routes(-1);
        }
        *(s32 *)(slot + 4) = (s32)((u32)*(s32 *)(slot + 4) - 1u);
        return;
    }
    /* Mode setup queues all four requests before starting this task. */
    if (*(s16 *)(*(u8 **)(requests + 0xC) + 4) != 3)
        return;
    {
        begin_fade_decrement_with_callbacks(-1, 0, 0);
        /* Keep the loaded payloads; release only their request records. */
        set_audio_route_gain(0, D_004E0610[0]);
        request_audio_resource_on_route(0, 0x210A3, 0);
        set_audio_route_state(0, 0);
        *(void **)(data + 0) = *(void **)(*(u8 **)(requests + 0) + 0x54);
        *(void **)(*(u8 **)(requests + 0) + 0x54) = 0;
        release_file_request(*(void **)(requests + 0), 0);
        *(void **)(requests + 0) = 0;
        *(void **)(data + 4) = *(void **)(*(u8 **)(requests + 4) + 0x54);
        *(void **)(*(u8 **)(requests + 4) + 0x54) = 0;
        release_file_request(*(void **)(requests + 4), 0);
        *(void **)(requests + 4) = 0;
        *(void **)(data + 8) = *(void **)(*(u8 **)(requests + 8) + 0x54);
        *(void **)(*(u8 **)(requests + 8) + 0x54) = 0;
        release_file_request(*(void **)(requests + 8), 0);
        *(void **)(requests + 8) = 0;
        *(void **)(data + 0xC) = *(void **)(*(u8 **)(requests + 0xC) + 0x54);
        *(void **)(*(u8 **)(requests + 0xC) + 0x54) = 0;
        release_file_request(*(void **)(requests + 0xC), 0);
        *(void **)(requests + 0xC) = 0;
        relocate_resource_graph(*(void **)(data + 0));
        dispatch_registered_resource_format(*(u8 **)(data + 4));
        dispatch_registered_resource_format(*(u8 **)(data + 8));
        dispatch_registered_resource_format(*(u8 **)(data + 0xC));
        FUN_00267300(data);
        FUN_00266cd0(data);
        *(s16 *)(data + 0x94) = 2;
        *(f32 *)(data + 0xA0) = 35.0f;
        *(Callback *)(task + 0x1C) = FUN_00267910 == 0 ? (Callback)0 : FUN_00267910;
    }
}
