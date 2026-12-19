#include "m2c_prelude.h"

M2C_UNK FUN_0028df20();
M2C_UNK release_file_request();
M2C_UNK retire_tcb_record();
extern s32 D_00470944;

void FUN_002e3ef0(void) {
    s32 *var_s1;
    s32 temp_a0;
    s32 var_s0;

    var_s0 = 0;
    var_s1 = (int *) (D_00470944 + 0x30);
    do {
        temp_a0 = *var_s1;
        if (temp_a0 != 0) {
            release_file_request(temp_a0, 0);
        }
        var_s0 += 1;
        var_s1 += 1;
    } while (var_s0 < 3);
    retire_tcb_record(D_00470944);
    D_00470944 = 0;
    FUN_0028df20();
}
