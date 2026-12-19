#include "m2c_prelude.h"

#include "progress_menu_task.h"

typedef struct { u8 bytes[0x64]; } FileRequestSlot;

extern s32 FUN_0026d510(void);
extern void FUN_0026d570(s32);
extern void FUN_0026d610(s32);
extern void FUN_002840b0(s32);
extern u8 *FUN_002c0510(u8 *, s32, const void *);
extern s32 dispatch_registered_resource_format(u8 *);
extern void release_file_request(FileRequestSlot *, s32);
extern s32 request_audio_resource_on_route(s32, u32, s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, char);
extern void FUN_00276400(MenuTask *);
extern void FUN_00276610(MenuTask *);

extern u8 *volatile D_00470808;
extern f32 D_004E0618[];

#define FIELD(base, type, offset) M2C_FIELD(base, type *, offset)

void FUN_00276840(u8 *task_bytes)
{
    s32 *timer = (s32 *)(task_bytes + 0x30);
    s32 index;
    s32 offset;
    u8 *slot;

    if (FIELD(FIELD(D_00470808, u8 *, 0xC), s16, 4) != 3)
        return;

    index = 0;
    offset = 0;
    do {
        slot = D_00470808 + offset;
        FIELD(slot, u8 *, 0x10) = FIELD(FIELD(slot, FileRequestSlot *, 0), u8 *, 0x40);
        FIELD(FIELD(D_00470808 + offset, FileRequestSlot *, 0), u8 *, 0x40) = 0;
        release_file_request(FIELD(D_00470808 + offset, FileRequestSlot *, 0), 0);
        FIELD(D_00470808 + offset, FileRequestSlot *, 0) = 0;
        dispatch_registered_resource_format(
            FIELD(FIELD(D_00470808 + offset, u8 *, 0x10), u8 *, 0x50));
        FUN_0026d610(FIELD(D_00470808 + offset, s32, 0x10));
        index += 1;
        offset += 4;
    } while (index < 4);

    slot = D_00470808;
    FIELD(slot, u8 *, 0x28) = FIELD(FIELD(slot, u8 *, 0x10), u8 *, 0x50);
    slot = D_00470808;
    FIELD(slot, u8 *, 0x2C) = FIELD(FIELD(slot, u8 *, 0x14), u8 *, 0x50);
    slot = D_00470808;
    FIELD(slot, u8 *, 0x30) = FIELD(FIELD(slot, u8 *, 0x18), u8 *, 0x50);
    slot = D_00470808;
    FIELD(slot, u8 *, 0x34) = FIELD(FIELD(slot, u8 *, 0x1C), u8 *, 0x50);
    slot = FUN_002c0510(FIELD(D_00470808, u8 *, 0x34), 0x3010, 0);
    FIELD(D_00470808, u8 *, 0x24) = slot;
    FIELD(FIELD(D_00470808, u8 *, 0x24), s16, 0x3A) = 3;

    if (FUN_0026d510() != 0) {
        MenuStep step = FUN_00276400;
        *timer = 0;
        ((MenuTask *)task_bytes)->step.menu = step == 0 ? 0 : step;
        set_audio_route_gain(1, D_004E0618[0]);
        set_audio_route_state(1, 0);
        request_audio_resource_on_route(1, 0x210BBu, 0);
        return;
    }

    FUN_0026d570(1);
    FUN_002840b0(0);
    ((MenuTask *)task_bytes)->step.menu = FUN_00276610 == 0 ? 0 : FUN_00276610;
}
