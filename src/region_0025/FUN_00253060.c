#include "m2c_prelude.h"

void unregister_callback_record_for_context_index(u32 active_context_selector, u32 record_index);

s32 FUN_00253060(void *arg0, void *arg1) {
    void *temp_v0;

    temp_v0 = M2C_FIELD(arg1, void **, 0x2C);
    unregister_callback_record_for_context_index(M2C_FIELD(temp_v0, s32 *, 4), M2C_FIELD(temp_v0, s32 *, 0));
    return 1;
}
