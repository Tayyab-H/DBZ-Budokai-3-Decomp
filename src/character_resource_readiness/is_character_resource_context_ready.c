#include "m2c_prelude.h"

s32 is_character_model_resource_ready();
s32 is_character_resource_load_ready();

s32 is_character_resource_context_ready(void *arg0) {
    if (arg0 == NULL) {
        return 1;
    }
    if (M2C_FIELD(arg0, s32 *, 0x20) == 0) {
        return 1;
    }
    if ((is_character_model_resource_ready(M2C_FIELD(arg0, s32 *, 0)) != 0) && (is_character_resource_load_ready(M2C_FIELD(arg0, s32 *, 4)) != 0)) {
        return 1;
    }
    return 0;
}
