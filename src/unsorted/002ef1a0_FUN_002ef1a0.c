#include "m2c_prelude.h"
typedef struct {
    u16 action;
    u8 payload[30];
} ActionEntry;
typedef struct {
    u8 header_and_intro[0x3048];
    ActionEntry entries[30];
} ActionTable;
typedef char ActionTableSize[(sizeof(ActionTable) == 0x3408) ? 1 : -1];
typedef struct {
    u8 pad0[0x244];
    ActionTable *table;
} Context;
extern signed char D_004B4BE4[];
extern u32 advance_pseudorandom_state(s32);
s16 FUN_002ef1a0(Context *ctx, s16 action, s16 current, s16 desired, u16 disabled)
{
    const s16 thresholds[15] = {31, 36, 41, 46, 51, 56, 61, 66, 71, 76, 81, 86, 91, 96, 100};
    s16 group;
    s16 index;
    s16 result = -1;
    s16 difference;

    if (current > 99)
        current = 99;
    if (desired > 99)
        desired = 99;

    /* The final threshold is 100, so the loop always selects a group. */
    for (index = 0; index < 15; ++index) {
        if (desired < thresholds[index]) {
            group = index;
            break;
        }
    }
    if (group > 14)
        group = 14;
    if (disabled & (1 << group))
        return -1;
    if (group == 5 && D_004B4BE4[0] < 2)
        return -1;

    difference = (s16)(desired - current);
    if (difference <= 0)
        difference = 1;
    else if (difference > 10)
        difference = 10;

    if ((advance_pseudorandom_state(16) & 255) < (u32)(difference * 3)) {
        u16 entry_action;
        s32 entry_offset;
        ActionTable *table;

        table = ctx->table;
        result = (s16)(group * 2);
        entry_offset = result * sizeof(ActionEntry);
        entry_action = *(u16 *)((u8 *)table + entry_offset + 0x3048);
        if (entry_action == action)
            result = (s16)(result + 1);
    }
    return result;
}
