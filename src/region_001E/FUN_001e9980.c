#include "m2c_prelude.h"
M2C_UNK FUN_00143870();
M2C_UNK FUN_001439c0();
M2C_UNK FUN_00143b50();
M2C_UNK release_file_work_reference();
M2C_UNK retire_tcb_record();
extern s32 D_00470328;
extern s32 D_00470570;
extern s32 D_004705D4;
void FUN_001e9980(u8 *arg0)
{
    u8 *entry = (u8 *)(D_00470570 + 0x290);
    s32 *state = (s32 *)(arg0 + 0x30);
    s32 count, index, i;
    u8 *selected;
    if (D_00470328 != 0) return;
    count = state[2];
    index = state[1];
    if (index >= count) {
        for (i = 0; i < count; i++) {
            if (*(s32 *)(entry + 0x30) != 0) {
                release_file_work_reference(*(s32 *)(entry + 0x30));
                *(s32 *)(entry + 0x30) = 0;
            }
            FUN_00143b50(*(s32 *)(entry + 0x20) + 9, *(s32 *)entry);
            entry += 0xCC;
            count = state[2];
        }
        retire_tcb_record(arg0);
        D_004705D4 = 0;
        return;
    }
    switch (state[0]) {
    case 0:
        selected = (u8 *)(index * 0xCC);
        selected += (s32)entry;
        if (*(s32 *)(selected + 0x30) == 0) {
            state[1] = index + 1;
            break;
        }
        state[0] = 1;
    case 1:
        FUN_001439c0(entry + state[1] * 0xCC);
        state[0] = 2;
        break;
    case 2:
        FUN_00143870(entry + index * 0xCC + 0x20);
        state[0] = 0;
        state[1]++;
        break;
    }
}
