#include "m2c_prelude.h"

s32 is_character_resource_load_ready(u8 *arg0) {
    u8 *temp_v0;

    if ((arg0 == NULL) || (M2C_FIELD(arg0, s32 *, 0x98) != 0) || (temp_v0 = M2C_FIELD(arg0, u8 **, 0x94), (temp_v0 == NULL)) || (M2C_FIELD(temp_v0, s16 *, 4) == 3)) {
        return 1;
    }
    return 0;
}
