#include "m2c_prelude.h"
#include <stddef.h>

typedef struct CallbackSlot {
    u8 initial[0x0c];
    s32 active;
    s32 slot_key;
    u32 retire_match_mask;
    u32 retire_match_value;
    u8 remaining[0x40];
} CallbackSlot;

typedef char CallbackSlotLayout[
    (sizeof(CallbackSlot) == 0x5c && offsetof(CallbackSlot, active) == 0x0c
    && offsetof(CallbackSlot, slot_key) == 0x10
    && offsetof(CallbackSlot, retire_match_mask) == 0x14
    && offsetof(CallbackSlot, retire_match_value) == 0x18) ? 1 : -1];

extern s32 D_004704B8;
extern CallbackSlot *D_004704D4;

s32 claim_tcb_callback_slot(s32 slot_key, u32 retire_match_mask, u32 retire_match_value)
{
    s32 i;

    for (i = 0; i < D_004704B8; ++i) {
        if (D_004704D4[i].active == 0) {
            D_004704D4[i].active = 1;
            if (slot_key < 0)
                slot_key = (s32)((u32)i * 0x100u + 0x8000u);
            D_004704D4[i].slot_key = slot_key;
            D_004704D4[i].retire_match_mask = retire_match_mask;
            D_004704D4[i].retire_match_value = retire_match_value;
            return i;
        }
    }
    return -1;
}
