#include "m2c_prelude.h"

void FUN_00226030(s32, void *);
void FUN_00243de0(s32, void *);
void retire_tcb_record(s32);
extern u8 *D_00470570;

void reset_character_animation_event_state(u8 *state, s32 retire)
{
    s32 action[12];
    s32 event[4];
    s32 task;
    *(volatile s8 *)(state + 0x2010) = 0;
    event[0] = *(s32 *)(state + 0x1350);
    event[1] = *(volatile s8 *)(state + 0x2010);
    FUN_00226030(0x35, event);
    *(f32 *)(state + 0x17E0) = -1.0f;
    if (retire && (task = *(s32 *)(state + 0x1AB4)) != 0) {
        retire_tcb_record(task);
        *(s32 *)(state + 0x1AB4) = 0;
    }
    if (*(s16 *)(D_00470570 + 0x8944) == 0) {
        action[4] = *(s32 *)(state + 0x1350);
        action[5] = 2;
        FUN_00243de0(2, action);
    }
}
