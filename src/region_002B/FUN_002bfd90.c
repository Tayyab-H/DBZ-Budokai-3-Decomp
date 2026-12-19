#include "m2c_prelude.h"

M2C_UNK FUN_00209450();
M2C_UNK FUN_00214fd0();
M2C_UNK FUN_00215230();
M2C_UNK FUN_00243f20();
M2C_UNK FUN_002bea30();
M2C_UNK FUN_002ca440();
M2C_UNK memset_001258f8();
M2C_UNK retire_tcb_records_by_masks();
M2C_UNK set_record_word_0x38_to_minus_one();
extern s32 D_0046FDCC;
extern u8 *D_0047011C;

void FUN_002bfd90(void) {
    s32 temp_a0;

    FUN_00215230(-1, -1);
    FUN_00214fd0();
    retire_tcb_records_by_masks(0x400, 0x20000, 0);
    memset_001258f8(D_0046FDCC, 0, 0xA0);
    M2C_FIELD(D_0047011C, s32 *, 0x1BC) = (s32) (M2C_FIELD(D_0047011C, s32 *, 0x1BC) & ~2);
    temp_a0 = M2C_FIELD(D_0047011C, s32 *, 0x1A4);
    if (temp_a0 != 0) {
        set_record_word_0x38_to_minus_one(temp_a0);
        M2C_FIELD(D_0047011C, s32 *, 0x1A4) = 0;
    }
    FUN_00209450(0x400010, 1);
    FUN_00209450(0x400020, 1);
    FUN_00209450(0x400008, 1);
    FUN_00243f20();
    FUN_002ca440();
    FUN_002bea30();
}
