#include "m2c_prelude.h"
typedef struct Obj_0026E000_a0 Obj_0026E000_a0;

/* 0x20 bytes; used by 1 functions; e.g. arg:0026E000:arg0, arg:00276CE0:arg0, stack:00276DC0:0xc0 */
struct Obj_0026E000_a0 {
    s32 unk_0; /* 0x0 */
    u8 pad_4[0x18];
    s32 unk_1C; /* 0x1c */
};
typedef char dbz_size_check_Obj_0026E000_a0[1 - 2 * (sizeof(Obj_0026E000_a0) != 0x20)];


M2C_UNK FUN_0026e000();
M2C_UNK func_276CE0();
extern M2C_UNK D_004E0660[];

void FUN_00276ce0(Obj_0026E000_a0 *arg0, s32 arg1) {
    u8 *var_a0_2;
    s32 temp_a1;
    s32 var_a0;
    s32 var_v1;
    u8 *temp_v1;

    var_a0 = 0;
loop_1:
    temp_a1 = M2C_FIELD(((u8 *)arg0 + (var_a0 * 4)), s32 *, 4);
    if (temp_a1 > 0) {
        temp_v1 = (u8 *)D_004E0660 + (temp_a1 * 0x28);
        if ((M2C_FIELD(temp_v1, u16 *, 0x10) == arg1) || (M2C_FIELD(temp_v1, u16 *, 0x12) == arg1)) {
            func_276CE0(arg0, temp_a1);
            var_a0 = 0;
        }
        var_a0 += 1;
        if (var_a0 < 7) {
            goto loop_1;
        }
    }
    var_v1 = 0;
    var_a0_2 = arg0;
loop_7:
    if (M2C_FIELD(var_a0_2, s32 *, 4) == arg1) {
        *(s32 *)((var_v1 << 2) + (u32)arg0 + 4) = -1;
    } else {
        var_v1 += 1;
        var_a0_2 += 4;
        if (var_v1 < 7) {
            goto loop_7;
        }
    }
    FUN_0026e000(arg0, 0xF0);
}
