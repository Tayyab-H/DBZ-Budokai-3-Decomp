#include "m2c_prelude.h"

s32 are_character_auxiliary_resources_ready();

s32 is_character_model_resource_ready(void *arg0) {
    void *temp_v0;

    if ((arg0 == NULL) || (M2C_FIELD(arg0, s32 *, 0x74) != 0)) {
        return 1;
    }
    temp_v0 = M2C_FIELD(arg0, void **, 0x70);
    if ((temp_v0 != NULL) && (M2C_FIELD(temp_v0, s16 *, 4) != 3)) {
        return 0;
    }
    if (are_character_auxiliary_resources_ready(M2C_FIELD(arg0, s32 *, 0x58)) == 0) {
        return 0;
    }
    return 1;
}
