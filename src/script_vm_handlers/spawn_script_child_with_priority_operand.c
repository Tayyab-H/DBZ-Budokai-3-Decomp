#include "m2c_prelude.h"

s32 create_script_vm_thread();
s32 read_script_operand_word();

s32 spawn_script_child_with_priority_operand(void **arg0, void *arg1, s32 arg2) {
    M2C_UNK (*temp_v1)(s32, void *);
    s32 temp_s0;
    s32 temp_v0;

    temp_s0 = read_script_operand_word(arg1, arg2);
    temp_v0 = create_script_vm_thread(*arg0, M2C_FIELD(arg1, s32 *, 0x20) + temp_s0, read_script_operand_word(arg1, arg2));
    temp_v1 = M2C_FIELD(*arg0, M2C_UNK (**)(s32, void *), 0x50);
    if (temp_v1 != NULL) {
        temp_v1(temp_v0 + 0x30, arg1);
    }
    return 1;
}
