#include "m2c_prelude.h"

M2C_UNK register_dynamic_callback_record_for_index();
extern s32 D_0051CD14[];
extern s32 D_0051CD20[];

void register_dynamic_callback_records_for_active_context(void) {
    s32 temp_s1;
    s32 var_s0;
    u8 *temp_v1;

    temp_v1 = M2C_FIELD(((*D_0051CD14) + ((*D_0051CD20) * 0x24)), u8 **, 4);
    temp_s1 = M2C_FIELD(temp_v1, s32 *, 0x90);
    var_s0 = temp_s1 - M2C_FIELD(temp_v1, s32 *, 0x88);
    if (var_s0 < temp_s1) {
        do {
            register_dynamic_callback_record_for_index(var_s0);
            var_s0 += 1;
        } while (var_s0 < temp_s1);
    }
}
