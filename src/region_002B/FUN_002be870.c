#include "m2c_prelude.h"

typedef struct {
    u8 pad[0x24];
    s32 flags;
    u16 id;
    u16 value;
    u16 count;
    u16 pad2;
} Params;

M2C_UNK FUN_002bdf50();
M2C_UNK memset_001258f8();
M2C_UNK set_record_word_0x38_to_minus_one();
extern s32 D_00456140[];
extern s32 D_004562B4[];
extern u8 *D_0046FE44;
extern u8 *D_0047011C;

void FUN_002be870(u8 *arg0)
{
    Params sp50;
    Params sp20;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 var_v0;
    u8 *temp_s0;
    temp_a0 = *(s32 *)(arg0 + 0x14);
    temp_s0 = D_0046FE44;
    switch (temp_a0) {
    case 0:
        break;
    case 1:
        *(s32 *)(temp_s0 + 0x2C) |= 0x20;
        temp_a0_2 = *(s32 *)(D_0047011C + 0x1B0);
        if (temp_a0_2 != 0) {
            set_record_word_0x38_to_minus_one(temp_a0_2);
            *(s32 *)(D_0047011C + 0x1B0) = 0;
        }
        temp_a0_3 = *(s32 *)(D_0047011C + 0x1B8);
        if (temp_a0_3 != 0) {
            set_record_word_0x38_to_minus_one(temp_a0_3);
            *(s32 *)(D_0047011C + 0x1B8) = 0;
        }
        memset_001258f8(&sp50, 0, 0x30);
        if (*(s16 *)(D_0046FE44 + 0x36) == 7 && *(s16 *)(D_0046FE44 + 0x34) == 4)
            var_v0 = *D_004562B4;
        else
            var_v0 = D_00456140[*(s16 *)(D_0046FE44 + (0x36 & 0xFFFFFFFFu))];
        sp50.value = var_v0;
        sp50.count = 0xC;
        sp50.flags = 0x400020;
        FUN_002bdf50(D_0047011C + 0x1B0, &sp50);
        memset_001258f8(&sp20, 0, 0x30);
        sp20.value = 0x14;
        sp20.flags = 0x400020;
        FUN_002bdf50(D_0047011C + 0x1B8, &sp20);
        return;
    case 2:
        if (*(s32 *)(temp_s0 + 0x2C) & 0x20) {
            temp_a0_4 = *(s32 *)(D_0047011C + 0x1B0);
            if (temp_a0_4 != 0) {
                set_record_word_0x38_to_minus_one(temp_a0_4);
                *(s32 *)(D_0047011C + 0x1B0) = 0;
            }
            temp_a0_5 = *(s32 *)(D_0047011C + 0x1B8);
            if (temp_a0_5 != 0) {
                set_record_word_0x38_to_minus_one(temp_a0_5);
                *(s32 *)(D_0047011C + 0x1B8) = 0;
            }
            *(s32 *)(temp_s0 + 0x2C) &= ~0x20;
        }
        break;
    }
}
