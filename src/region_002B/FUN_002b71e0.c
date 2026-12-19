#include "m2c_prelude.h"

void FUN_002b71e0(void *arg0, s16 selection_resource_id, s16 costume) {
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 0x30);
    M2C_FIELD(temp_a0, s32 *, 0xBC) = 0;
    M2C_FIELD(temp_a0, s32 *, 0xC0) = 0x40000000;
}
