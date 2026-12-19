#include "m2c_prelude.h"
#include "character_audio_resource_request.h"
typedef struct tcb_record tcb_record;
extern tcb_record *register_tcb(void (*)(tcb_record *),
    void (*)(tcb_record *), u32, u32, u32, const char *);

extern void FUN_002186d0(u8 *arg0);
extern char D_0046A3B8[];

void FUN_00218c40(s32 route_address, s32 unused_a1, s32 unused_a2,
    s32 unused_a3, f32 destination_gain, f32 duration)
{
    CharacterAudioResourceRequestRecord *route =
        (CharacterAudioResourceRequestRecord *)(u32)route_address;
    CharacterAudioFadeTaskContext *task;

    (void)unused_a1;
    (void)unused_a2;
    (void)unused_a3;
    if (route->unknown_1c != 0) {
        task = (CharacterAudioFadeTaskContext *)(u32)route->unknown_1c;
    } else {
        task = (CharacterAudioFadeTaskContext *)(void *)register_tcb(
            (void (*)(tcb_record *))FUN_002186d0, 0, 0x4080u, 0x20u, 0x00800002u, D_0046A3B8);
    }
    task->request_record_30 = route;
    task->route_gain_factor_34 = route->route_gain_factor_00;
    task->destination_gain_38 = destination_gain;
    task->elapsed_3c = 0.0f;
    task->duration_40 = duration;
    route->unknown_1c = (u32)task;
}
