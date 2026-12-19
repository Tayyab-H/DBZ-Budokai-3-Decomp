#include "m2c_prelude.h"

s32 FUN_002408c0();
M2C_UNK memcpy_00125740();
M2C_UNK memset_001258f8();
extern M2C_UNK D_0046A450[];
extern M2C_UNK *D_0046FDFC;
extern M2C_UNK D_00470698;
extern M2C_UNK D_004706A0;

s32 FUN_0021d170(u8 *arg0) {
    M2C_UNK *temp_s0;
    s32 temp_v0;
    s32 var_s0;
    u8 *temp_s1;

    temp_s0 = D_0046FDFC;
    temp_s1 = temp_s0 + 0x37C;
    memset_001258f8(temp_s0, 0, 0xF00);
    memset_001258f8(&D_00470698, 0, 4);
    memset_001258f8(&D_004706A0, 0, 8);
    M2C_FIELD(temp_s1, s16 *, 0) = (s16) M2C_FIELD(arg0, s16 *, 0x152);
    M2C_FIELD(temp_s1, s16 *, 2) = (s16) M2C_FIELD(arg0, s16 *, 0x15A);
    M2C_FIELD(D_0046FDFC, f32 *, 0xDF4) = (f32) M2C_FIELD(arg0, s32 *, 0x15C);
    memcpy_00125740(D_0046FDFC + 0x32C, arg0 + 0x10, 0x140);
    if (M2C_FIELD(temp_s0, s16 *, 0xDF0) == 3) {
        M2C_FIELD(temp_s0, s16 *, 0xE52) = 0;
    }
    var_s0 = 0;
    ((M2C_UNK (*)())(*(s32 *)(&(*D_0046A450) + (M2C_FIELD(temp_s1, s16 *, 0) * 1))))();
    temp_v0 = FUN_002408c0();
    if (temp_v0 != 0) {
        var_s0 = temp_v0;
    }
    return var_s0;
}
