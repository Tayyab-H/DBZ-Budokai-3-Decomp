#include "m2c_prelude.h"

M2C_UNK append_descriptor_record_to_owner();
s32 func_208950();
M2C_UNK memset_001258f8();
extern s32 D_00470660;
extern u8 *D_00526040[];

u8 *create_nested_resource_descriptor_record(s32 arg0, u8 *arg1) {
    u8 *temp_s0;
    u8 *var_a1;

    temp_s0 = D_00526040[D_00470660];
    D_00470660 += 1;
    if (D_00470660 >= 0x100) {
        D_00470660 = 0;
    }
    memset_001258f8(temp_s0, 0, 0x50);
    M2C_FIELD(temp_s0, s32 *, 0x10) = arg0;
    M2C_FIELD(temp_s0, u8 **, 0x14) = arg1;
    M2C_FIELD(temp_s0, u8 **, 0x28) = (u8 *) (temp_s0 + 0x30);
    M2C_FIELD(temp_s0, u8 **, 0x34) = (u8 *) (temp_s0 + 0x28);
    M2C_FIELD(temp_s0, u8 **, 0x3C) = (u8 *) (temp_s0 + 0x44);
    M2C_FIELD(temp_s0, u8 **, 0x48) = (u8 *) (temp_s0 + 0x3C);
    var_a1 = M2C_FIELD(arg1, u8 **, 0x24);
    if (var_a1 != NULL) {
loop_4:
        if ((M2C_FIELD(var_a1, s32 *, 4) & 0xFFFF0000) == 0x20000) {
            M2C_FIELD(temp_s0, s32 *, 0x1C) = func_208950(arg0, var_a1);
        } else {
            var_a1 = M2C_FIELD(var_a1, u8 **, 0x28);
            if (var_a1 == NULL) {

            } else {
                goto loop_4;
            }
        }
    }
    append_descriptor_record_to_owner(arg0, temp_s0);
    return temp_s0;
}
